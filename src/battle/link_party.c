#include "battle/link_party.h"
#include "battle/battle_mode/battle.h"
#include "battle/battle_mode/data.h"
#include "battle/battle_mode/link_wait.h"
#include "battle/battle_mode/start_battle.h"
#include "battle/battle_state.h"
#include "engine/bg/bg_layers.h"
#include "engine/data.h"
#include "engine/libs.h"
#include "engine/palette/palette_fade.h"
#include "engine/palette/palette_upload.h"
#include "engine/script/interpreter.h"
#include "engine/sprite/sprite_create.h"
#include "engine/system/system.h"
#include "engine/ui/buttons.h"
#include "engine/ui/gauge.h"
#include "engine/window/message_box.h"
#include "field/actors/actor_commands.h"
#include "field/actors/actor_save_flash.h"
#include "field/actors/actor_tasks.h"
#include "field/map/map.h"
#include "field/map/map_character.h"
#include "field/map/map_state.h"
#include "link/link_session.h"

/* Whether the battle's flag 0x20 is clear. match depends on the inline
 * predicate returning BOOL: the original materializes the flag test. */
static inline BOOL isBattleFlag0x20Clear(void) {
    if (!(getBattleFlags() & 0x20)) {
        return TRUE;
    }
    return FALSE;
}

/* Leaves the field for a scripted battle: plays the battle's sound, fades the
 * screens out, releases the field, runs the battle and returns to the field. */
void runScriptedBattleTask(void) {
    s32 wait;
    BOOL won;
    struct StateTask *task;
    struct Battle *battle;

    task = (struct StateTask *) getCurrentTask();
    wait = task->wait;
    if (wait > 0) {
        task->wait = wait - 1;
        return;
    }
    switch (task->state) {
        case 0:
            pauseScripts();
            loadOverlay(OVERLAY_MODE_BATTLE);
            playSound(0x23);
            fadeOutMainPalette(0, 0x100, 0x7FFF, 0, 4);
            fadeOutMainPalette(0x900, 0x100, 0x7FFF, 0, 4);
            fadeOutMainPalette(0xA00, 0x800, 0x7FFF, 0, 4);
            fadeOutSubPalette(0, 0x100, 0x7FFF, 0, 4);
            fadeOutSubPalette(0x900, 0x100, 0x7FFF, 0, 4);
            fadeOutSubPalette(0xA00, 0x800, 0x7FFF, 0, 4);
            task->wait  = 0xA;
            task->state = task->state + 1;
            return;
        case 1:
            lockMainPalettes();
            lockSubPalettes();
            saveSubMapState();
            saveSubActors();
            task->state = task->state + 1;
            return;
        case 2:
            freeMainSprites();
            freeSubSprites();
            endSubActorTask();
            stopSubMapSpriteTask();
            stopSubMapTask();
            task->state = task->state + 1;
            return;
        case 3:
            loadOverlay(OVERLAY_MODE_BATTLE_CHARS);
            task->state = task->state + 1;
            /* fall through */
        case 4:
            startBattleTask(0);
            task->state = task->state + 1;
            return;
        case 5:
            /* match depends on reading data_021bc1b0 and battle->result as
             * u8: the original uses ldrb. */
            if ((u8) data_021bc1b0 == 0) {
                return;
            }
            clearMainScreenPalettesAndGraphics();
            clearSubScreenPalettesAndGraphics();
            battle = getBattle();
            setScriptGlobal(SCRIPT_GLOBAL(22), (u8) battle->result);
            won = FALSE;
            if ((u8) battle->result == BATTLE_LOST && isBattleFlag0x20Clear()) {
                setGameFlag(0x3F1);
                setGameFlag(0x3F8);
                setGameFlag(0x3F9);
                setGameFlag(0x3ED);
                won = TRUE;
            }
            loadOverlay(OVERLAY_MODE_FIELD);
            loadOverlay(OVERLAY_MODE_SCRIPTS);
            restoreSubMap();
            if (won == TRUE) {
                hideSubActor(3);
                hideSubActor(2);
                hideSubActor(1);
            }
            fadeInMainPalette(0, 0x100, 0, 0, 4);
            fadeInMainPalette(0x900, 0x100, 0, 0, 4);
            fadeInMainPalette(0xA00, 0x800, 0, 0, 4);
            fadeInSubPalette(0, 0x100, 0, 0, 4);
            fadeInSubPalette(0x900, 0x100, 0, 0, 4);
            fadeInSubPalette(0xA00, 0x800, 0, 0, 4);
            task->wait  = 0x20;
            task->state = 1000;
            return;
        case 1000:
            setScriptGlobal(SCRIPT_GLOBAL(9), 1);
            endTask(task);
            resumeScripts();
            startSubMapScrollEffects();
            return;
    }
}

/* Leaves the field for a link battle: fades the screens out, releases the
 * field, waits for the link and the preparation, runs the battle and returns
 * to the field, or goes back to the preparation for another battle. */
void runLinkBattleTask(void) {
    s32 wait;
    u8 result;
    struct StateTask *task;
    struct Battle *battle;

    task = (struct StateTask *) getCurrentTask();
    wait = task->wait;
    if (wait > 0) {
        task->wait = wait - 1;
        return;
    }
    switch (task->state) {
        case 0:
            pauseScripts();
            loadOverlay(OVERLAY_MODE_BATTLE);
            fadeOutMainPalette(0, 0x100, 0, 0, 4);
            fadeOutMainPalette(0x900, 0x100, 0, 0, 4);
            fadeOutMainPalette(0xA00, 0x800, 0, 0, 4);
            fadeOutSubPalette(0, 0x100, 0, 0, 4);
            fadeOutSubPalette(0x900, 0x100, 0, 0, 4);
            fadeOutSubPalette(0xA00, 0x800, 0, 0, 4);
            task->wait  = 0x20;
            task->state = task->state + 1;
            return;
        case 1:
            saveSubMapState();
            saveSubActors();
            task->state = task->state + 1;
            return;
        case 2:
            freeMainSprites();
            freeSubSprites();
            endSubActorTask();
            stopSubMapSpriteTask();
            stopSubMapTask();
            task->state = task->state + 1;
            return;
        case 3:
            loadOverlay(OVERLAY_MODE_BATTLE_CHARS);
            task->state = task->state + 1;
            /* fall through */
        case 4:
            startLinkWaitTask();
            task->state = task->state + 1;
            return;
        case 5:
            result = getLinkWaitResult();
            if (result == LINK_OK) {
                clearMainScreenGraphics();
                clearSubScreenGraphics();
                task->state = task->state + 1;
                return;
            }
            if (result == LINK_FAILED) {
                task->state = 1000;
            }
            return;
        case 6:
            lockMainPalettes();
            lockSubPalettes();
            startLinkSetupTask();
            task->state = task->state + 1;
            return;
        case 7:
            result = getLinkSetupResult();
            if (result == LINK_OK) {
                setBattleFlags(0x4E);
                setBattleBgId(0x43);
                setBattleMusicId(0x14);
                lockMainPalettes();
                lockSubPalettes();
                startBattleTask(0);
                task->state = task->state + 1;
                return;
            }
            if (result == LINK_FAILED) {
                task->state = 1000;
            }
            return;
        case 8:
            /* match depends on reading data_021bc1b0 and battle->result as
             * u8: the original uses ldrb. */
            if ((u8) data_021bc1b0 == 1) {
                clearMainScreenPalettesAndGraphics();
                clearSubScreenPalettesAndGraphics();
                battle = getBattle();
                /* match depends on reading the byte at 0x6FC9, inside
                 * Battle's unk6C44: 1 starts another link battle. */
                if (((u8 *) battle)[0x6FC9] == 1) {
                    task->state = 6;
                    return;
                }
                setScriptGlobal(SCRIPT_GLOBAL(22), (u8) battle->result);
                task->state = 1000;
                return;
            }
            if ((u8) data_021bc1b0 == 2) {
                task->state = 1000;
            }
            return;
        case 1000:
            endLinkSession();
            lockMainPalettes();
            lockSubPalettes();
            task->state = task->state + 1;
            return;
        case 1001:
            if (isLinkSessionEnded() == 0) {
                return;
            }
            clearMainScreenPalettesAndGraphics();
            clearSubScreenPalettesAndGraphics();
            loadOverlay(OVERLAY_MODE_FIELD);
            loadOverlay(OVERLAY_MODE_SCRIPTS);
            restoreSubMap();
            unlockMainPalettes();
            unlockSubPalettes();
            fadeInMainPalette(0, 0x100, 0, 0, 4);
            fadeInMainPalette(0x900, 0x100, 0, 0, 4);
            fadeInMainPalette(0xA00, 0x800, 0, 0, 4);
            fadeInSubPalette(0, 0x100, 0, 0, 4);
            fadeInSubPalette(0x900, 0x100, 0, 0, 4);
            fadeInSubPalette(0xA00, 0x800, 0, 0, 4);
            task->wait  = 0x20;
            task->state = 1002;
            return;
        case 1002:
            setScriptGlobal(SCRIPT_GLOBAL(9), 1);
            endTask(task);
            resumeScripts();
            startSubMapScrollEffects();
            return;
    }
}

/* Sets the link battle's result (data_021bc1b0): 0 for a win, 1 or 2 for a loss. */
void setLinkBattleResult(s8 value) {
    data_021bc1b0 = value;
}

/* Clears the link partner's party: its ids, the ids of its Digimon and of the
 * entries in its three item tables. */
void clearLinkParty(void) {
    s32 i;

    for (i = 0; i < LINK_BATTLE_SLOT_COUNT; i++) {
        LINK_PARTY_IDS[i] = 0;
    }
    for (i = 0; i < LINK_PARTY_DIGIMON_COUNT; i++) {
        LINK_PARTY_DIGIMON[i].id = 0;
        LINK_PARTY_ITEMS0[i].id  = 0;
        LINK_PARTY_ITEMS1[i].id  = 0;
        LINK_PARTY_ITEMS2[i].id  = 0;
    }
}

/* The ids of the link partner's party. */
s32 *getLinkPartyIds(void) {
    return LINK_PARTY_IDS;
}

/* Sets the ids of the link partner's party: its first five slots, 0 for
 * none. */
void setLinkPartyIds(const s32 *ids) {
    s32 i;

    for (i = 0; i < LINK_BATTLE_SLOT_COUNT; i++) {
        LINK_PARTY_IDS[i] = *ids;
        ids++;
    }
}

/* The link partner's Digimon with the index. */
struct Digimon *getLinkPartyDigimon(s32 index) {
    return &LINK_PARTY_DIGIMON[index];
}

/* The link partner's Digimon with the id. */
struct Digimon *findLinkPartyDigimon(s32 id) {
    s32 i;

    for (i = 0; i < LINK_PARTY_DIGIMON_COUNT; i++) {
        if (LINK_PARTY_DIGIMON[i].id == id) {
            return &LINK_PARTY_DIGIMON[i];
        }
    }
    return NULL;
}

/* Sets the link partner's Digimon with the index. */
void setLinkPartyDigimon(s8 index, const struct Digimon *digimon) {
    memcpy(&LINK_PARTY_DIGIMON[index], digimon, sizeof(struct Digimon));
}

/* The item the link partner's Digimon with the id equips in its first slot. */
u16 getLinkPartyItem0(s32 id) {
    s32 i;
    struct LinkPartyItem *slot;

    slot = LINK_PARTY_ITEMS0;
    for (i = 0; i < LINK_PARTY_DIGIMON_COUNT; i++) {
        if (slot->id == id) {
            return slot->item;
        }
        slot++;
    }
    return NO_ITEM;
}

/* Records the item the link partner's Digimon with the id equips in its first
 * slot. */
s32 addLinkPartyItem0(s32 id, u16 item) {
    s32 i;
    struct LinkPartyItem *slot;

    slot = LINK_PARTY_ITEMS0;
    for (i = 0; i < LINK_PARTY_DIGIMON_COUNT; i++) {
        if (slot->id == 0) {
            slot->id   = id;
            slot->item = item;
            return TRUE;
        }
        slot++;
    }
    return FALSE;
}
