#include "battle/battle_mode/battle.h"
#include "battle/battle_mode/battle_bg.h"
#include "battle/battle_mode/battle_end.h"
#include "battle/battle_mode/battle_end_flow.h"
#include "battle/battle_mode/data.h"
#include "battle/battle_mode/enemy_ai.h"
#include "battle/battle_mode/enemy_marks.h"
#include "battle/battle_mode/panels.h"
#include "battle/battle_mode/turn_order.h"
#include "battle/battle_state.h"
#include "battle/link_party.h"
#include "battle/sprite_slots.h"
#include "engine/bg/bg_affine.h"
#include "engine/bg/bg_layers.h"
#include "engine/data.h"
#include "engine/debug/debug_print.h"
#include "engine/digimon/game_data.h"
#include "engine/digimon/species_flags.h"
#include "engine/libs.h"
#include "engine/system/display.h"
#include "engine/system/system.h"
#include "engine/ui/gauge.h"
#include "link/link_session.h"
#include "nitro/gx.h"
#include "nitro/pad.h"

u8 tickStatChangeTimer(struct Battle *, s32);
u8 fillBattleUnitFromSource(u8 unit);
void initBattleUnitStats(u8 unit);

/* The battle's task: follows the link battle's packets, runs the battle's
 * phases from its start to its end, and shows the screen that chooses the
 * debug battle. match depends on the declaration order and on the enemy
 * loop's own index and count, which give the original's registers. */
void tickBattleTask(void) {
    struct BattleTask *task;
    struct Digimon *digimon;
    s8 *action;
    s8 units[5];
    s32 party[10];
    s32 *ids;
    s32 count;
    s32 i;
    struct BattleUnit *ally;
    s32 enemyIndex;
    struct BattleUnit *enemy;
    s32 enemyCount;
    u16 slot;
    s32 result;
    u8 actionId;
    s8 unit;

    task = (struct BattleTask *) getCurrentTask();
    if (isLinkBattle()) {
        s32 link = getLinkSessionResultCode();

        if (task->unk2D == 0) {
            if (link == 3) {
                if (task->phase < 0x12) {
                    clearLinkSessionResultCode();
                }
                task->unk2D = 1;
            }
        } else if (task->unk2D == 1) {
            if (task->phase == 2 || task->phase == 3 || task->phase == 4 || task->phase == 6 || task->phase == 7 ||
                task->phase == 0xA || task->phase == 0xB || task->phase == 0xC) {
                task->unk2D = 2;
                task->phase = 0x13;
                task->step  = 0;
            } else if (task->phase == 0x11) {
                if (task->step >= 4 && task->step < 9) {
                    task->unk2D = 2;
                    if (task->step < 5) {
                        task->unk2E = 0;
                    } else {
                        task->unk2E = 1;
                    }
                    task->step = 0xA;
                }
            }
        }
        if (task->unk2D == 0) {
            receiveBattlePacket(task);
        }
    }

    for (i = 0; i < BATTLE_UNIT_COUNT; i++) {
        BATTLE->unk676E[i] = 0;
    }

    switch (task->phase) {
        case 0:
            initBattle(task);
            break;
        case 1:
            updateBattleOpening(task);
            break;
        case 2:
            exchangeBattleRandomTable(task);
            break;
        case 3:
            actionId = tickStatChangeTimer(BATTLE, BATTLE->turns[task->turn].unit);
            if (actionId != 0xFF && (actionId == 6 || actionId == 7)) {
                BATTLE->unk6BE4 = 1;
                BATTLE->unk6BE5 = 0;
            }
            task->phase = 4;
            break;
        case 4:
            if (BATTLE->unk6BE4 == 0) {
                BATTLE->unk6355 = 1;
                unit            = BATTLE->turns[task->turn].unit;
                if (tickStatusTimer(BATTLE, unit) != 0xFF) {
                    updateUnitPanelStatus(BATTLE->turns[task->turn].unit, 0);
                }
                result = getStatusSpecialAction(BATTLE, BATTLE->turns[task->turn].unit);
                if (result == 0) {
                    if (BATTLE->turns[task->turn].unit < 6) {
                        task->phase = 5;
                        task->step  = 0;
                    } else if (isLocalBattle()) {
                        task->phase = 8;
                        task->unk48 = 0x14;
                    } else {
                        task->phase = 7;
                    }
                } else {
                    /* match depends on the local pointer: it gives the original's
                     * base for the unit and halfword offset for the action. */
                    action                = BATTLE->unk3DF0;
                    action[0]             = BATTLE->turns[task->turn].unit;
                    *(u16 *) (action + 6) = result;
                    if (isLocalBattle()) {
                        task->phase = 0xB;
                    } else if (BATTLE->turns[task->turn].unit < 6) {
                        task->unk2A = 2;
                        task->phase = 6;
                    } else {
                        task->phase = 7;
                    }
                }
            }
            break;
        case 5:
            tickBattleActionSelect(task);
            break;
        case 6:
            if (task->unk2A != 2) {
                if (BATTLE->unk3DF8 != 0) {
                    task->phase = 0xA;
                } else {
                    task->phase = 0xB;
                }
            }
            break;
        case 7:
            if (BATTLE->unk6FCC[0] != 5 && task->packetType == 9 && BATTLE->unk6FCB == 2) {
                BATTLE->unk3DF0Unit = BATTLE->unk3DF0Unit + 6;
                if (BATTLE->unk3DF8 != 0) {
                    task->phase = 9;
                    task->step  = 0;
                } else {
                    task->phase = 0xB;
                }
            }
            break;
        case 8:
            if (task->unk48 > 0) {
                task->unk48--;
            } else {
                chooseEnemyAction(BATTLE, BATTLE->turns[task->turn].unit);
                task->phase = 0xB;
            }
            break;
        case 9:
            if (tickEnemyAction(task) == 1) {
                task->phase     = 0xB;
                BATTLE->unk3DF8 = 0;
            }
            break;
        case 10:
            if (BATTLE->unk6FCC[0] >= 0xB) {
                task->phase = 0xB;
            }
            break;
        case 11:
            BATTLE->unk6B10 = 0;
            closeFirstUnitPanel();
            releaseSlotSprite(0x1D);
            resolveBattleAction(BATTLE, BATTLE->turns[task->turn].unit);
            BATTLE->unk4562 = 3;
            task->phase++;
            /* fall through */
        case 12:
            buildActionResultDisplay();
            task->unk24 = BATTLE->unk4100;
            task->unk28 = 0;
            task->phase++;
            break;
        case 13:
            if (runBattleActionScript(task) == 1) {
                if (checkBattleEnd(0) == 1) {
                    if (isLocalBattle()) {
                        task->phase = 0x10;
                        task->step  = 0;
                        task->unk48 = 0x3C;
                    } else {
                        task->phase = 0x11;
                        task->step  = 0;
                    }
                } else {
                    if (areActivePartyDown() == 1) {
                        task->phase = 0xE;
                        task->step  = 0;
                    } else {
                        task->phase = 0xF;
                        task->step  = 0;
                    }
                    BATTLE->unk4562 = 0;
                }
            }
            break;
        case 14:
            runBenchUnitChoice(task);
            break;
        case 15:
            if (BATTLE->unk6BE4 == 0) {
                advanceNextTurnPanels(task);
            }
            break;
        case 16:
            runBattleVictoryFlow(task);
            break;
        case 17:
            runLinkBattleResultFlow(task);
            break;
        case 18:
            if (task->unk44 == 1) {
                stopDebugPrint();
                openDebugPrint(7);
                setDisplayFlag2();
                softReset();
            } else {
                if (isLocalBattle()) {
                    setLinkBattleResult(1);
                } else if (task->unk2D == 0) {
                    setLinkBattleResult(1);
                } else {
                    setLinkBattleResult(2);
                }
            }
            endTask(getCurrentTask());
            setEncounterBattleMode(0);
            break;
        case 19:
            runBattleEndMessage(task);
            break;
        case 20:
            if (getPadPressed() & PAD_BUTTON_A) {
                ((void (*)(u16, s32)) startEncounterBattle)(task->unk40, 0);
                ids = getBattleOpponentIds();
                for (i = 0; i < 5; i++) {
                    BATTLE->unk0004[i] = *ids++;
                }
                noop();
                for (i = 0; i < 10; i++) {
                    party[i] = 0;
                }
                for (i = 0; i < 4; i++) {
                    digimon = (struct Digimon *) getDigimonAt(i);
                    /* match depends on converting getRandom through s32: its
                     * result is taken as a u16 as an int declaration was. */
                    slot = (u16) (s32) getRandom(5);
                    /* match depends on checking for a free slot at the top:
                     * it keeps the original's slot address for the store. */
                    do {
                        if (party[slot] == 0) {
                            break;
                        }
                        slot++;
                        if (slot >= 5) {
                            slot = 0;
                        }
                    } while (1);
                    party[slot]           = digimon->id;
                    digimon->abilities[3] = -1;
                    digimon->abilities[2] = digimon->abilities[3];
                    digimon->abilities[1] = digimon->abilities[2];
                    digimon->abilities[0] = digimon->abilities[1];
                }
                copyPartyToSave(party);
                BATTLE->unk3614Id    = 0x31;
                BATTLE->unk3614Count = 0x63;
                for (i = 0; i < BATTLE_UNIT_COUNT; i++) {
                    if (fillBattleUnitFromSource(i) == 1) {
                        initBattleUnitStats(i);
                    }
                }
                count = 0;
                for (i = 0, ally = &BATTLE->units[0]; i <= LAST_ALLY_UNIT; i++, ally++) {
                    if (ally->unk00 != -1) {
                        BATTLE->unitOrder[0][count++] = i;
                    }
                }
                enemyCount = 0;
                for (enemyIndex = FIRST_ENEMY_UNIT, enemy = &BATTLE->units[FIRST_ENEMY_UNIT]; enemyIndex <= LAST_ENEMY_UNIT;
                     enemyIndex++, enemy++) {
                    if (enemy->unk00 != -1) {
                        BATTLE->unitOrder[1][enemyCount++] = enemyIndex;
                    }
                }
                setBattleMusicId(0x10);
                playBgm(getBattleMusicId());
                fillUnitsByModeBit(0, units);
                updateAdjacentAbilities(units);
                applyAdjacentAbilityBonuses(0);
                updateTurnIntervals(1);
                for (i = 0; i < TURN_COUNT; i++) {
                    selectNextTurn(&BATTLE->turns[i]);
                }
                ((void (*)(void *)) initBattleScreens)(task);
                ((void (*)(void *)) loadBattleBgs)(task);
                setupBattleScene(task);
                task->phase = 1;
                task->step  = 0;
            } else {
                if (getPadPressed() & 0x4) {
                    endTask(getCurrentTask());
                } else {
                    if (getPadPressed() & (PAD_KEY_RIGHT | PAD_KEY_DOWN)) {
                        task->unk40++;
                    }
                    if (getPadPressed() & (PAD_KEY_LEFT | PAD_KEY_UP)) {
                        task->unk40--;
                    }
                    if (task->unk40 < 0) {
                        task->unk40 = 0x177;
                    } else if (task->unk40 >= 0x178) {
                        task->unk40 = 0;
                    }
                }
            }
            setDebugPrintAttr(7);
            printDebugf(4, 9, data_ov002_0225a580, task->unk40);
            break;
    }

    updateBattleAutoScroll();
    updateEnemyUnitNumbers();
    if (BATTLE->unk45A4[1] != 0) {
        updateBattlePanelAnimation();
    }
    result = BATTLE->unk6BE4;
    if (result == 1) {
        advanceTurnEndPanels(task);
    } else if (result == 2) {
        rebuildFallenUnitPanels(task);
    }
    updateDelayedSounds();
    updateDisplayedUnitPanels();
    refreshBattlePanels();
    updateSpriteSlots();
    if (isLinkBattle()) {
        if (task->unk2D == 0) {
            sendBattlePacket(task);
        }
    }
}

/* The battle's state. */
struct Battle *getBattle(void) {
    return &data_ov002_0225b488;
}

/* A number below range from the battle's table of random numbers, which both
 * DS of a link battle share. */
s32 getBattleRandom(s32 range) {
    u32 value = BATTLE->randomTable[BATTLE->randomIndex] % range;

    BATTLE->randomIndex++;
    if (BATTLE->randomIndex >= BATTLE_RANDOM_COUNT) {
        BATTLE->randomIndex = 0;
    }
    return value;
}

/* Loads the palette, characters and screen of entry index of data_0213537c. */
void loadBattleBgGraphics(s32 index, struct BgGraphics *gfx) {
    const char **files = getBgGraphicsFiles(index);

    gfx->paletteFile = loadPaletteFile(&gfx->palette, files[0]);
    gfx->charFile    = loadCharFile(&gfx->chars, files[1]);
    gfx->screenFile  = loadScreenFile(&gfx->screen, files[2]);
}

/* Frees the files that loadBattleBgGraphics loaded. */
void freeBattleBgGraphics(struct BgGraphics *gfx) {
    void *file;

    file = gfx->paletteFile;
    heapFree(file);
    file = gfx->charFile;
    heapFree(file);
    file = gfx->screenFile;
    heapFree(file);
}

/* Sets the display that setBattleDispSelect picked, at the vblank. */
void applyBattleDispSelect(void) {
    GX_SetDispSelect(BATTLE->dispSelect);
}

/* The overlay 2 data object sections, in mwccarm's section order. */
struct Battle data_ov002_0225b488;

char data_ov002_0225a580[] = "Encount No: %d";
