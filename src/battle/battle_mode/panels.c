#include "battle/battle_mode/panels.h"
#include "battle/ability_bonus.h"
#include "battle/battle_mode/battle.h"
#include "battle/battle_mode/battle_bg.h"
#include "battle/battle_mode/data.h"
#include "battle/battle_mode/map_scroll.h"

#define queueDelayedSound func_ov002_02247b34_s16
#include "battle/battle_mode/turn_order.h"
#undef queueDelayedSound
#include "battle/battle_state.h"
#include "battle/characters/chr.h"
#include "battle/characters/chr_draw.h"
#include "battle/characters/chr_system.h"
#include "battle/characters/data.h"
#include "battle/characters/fade_sprite_slot.h"
#include "battle/characters/move_script.h"
#include "battle/exp_level_up.h"
#include "battle/link_party.h"
#include "battle/sprite_slots.h"
#include "battle/unit_panel_draw.h"
#include "battle/unit_panels.h"
#include "engine/bg/bg_affine.h"
#include "engine/bg/bg_layers.h"
#include "engine/digimon/game_data.h"
#include "engine/libs.h"
#include "engine/palette/palette_fade.h"
#include "engine/palette/palette_upload.h"
#include "engine/save/game_state.h"
#include "engine/sprite/sprite.h"
#include "engine/system/display.h"
#include "engine/system/system.h"
#include "engine/text/font.h"
#include "engine/text/print_text.h"
#include "engine/text/text_banks.h"
#include "engine/text/text_labels.h"
#include "engine/text/text_object.h"
#include "engine/text/window_text.h"
#include "engine/ui/buttons.h"
#include "engine/ui/gauge.h"
#include "items/inventory.h"
#include "link/link_transfer.h"
#include "link/wifi.h"

/* match depends on the u16 return type: display_modes.h declares it s32, which
 * would truncate each caller's id. */
u16 getSpeciesUnkC(s32 species);

/* The battle's other data, not declared in data.h yet. */
extern s16 data_ov002_02258a10[];
extern s16 data_ov002_02258a34[];
extern s16 data_ov002_02258b28[][2];
extern struct WindowLayout data_ov002_02258cd0;
extern s32 data_ov002_02259d34[];

/* The battle's functions in other files, not declared in their headers yet. */
void fillBattleRewardEnemyRates(struct Battle *battle);
u8 fillBattleUnitFromSource(u8 unit);
void initBattleUnitStats(u8 unit);
void setupBattleScene(struct BattleTask *task);

/* match depends on the u16 frames parameter: turn_order.h declares it s16,
 * which would sign-extend the callers' anonymous u16 frame counts instead. */
BOOL queueDelayedSound(s16 value, u16 frames);

/* Not declared in the headers yet. */
u16 showSpriteNumber(s16 value, s16 x, s16 y, s32 halfWidth);

/* One of Battle.unk3614's 50 four-byte counts: an id and how many are left. */
struct BattleCount {
    u16 id;
    u8 count;
    u8 unk3;
};

/* Battle.unk3614's two sets of 50 counts, the stock's and its copy. */
struct BattleCounts {
    u8 unk0[0x3614];
    struct BattleCount counts[50];
    struct BattleCount copies[50];
};

/* Whether the battle's flag 0x10 is clear. match depends on the inline
 * predicate returning BOOL: the original materializes the flag test. */
static inline BOOL isBattleFlag0x10Clear(void) {
    if (!(getBattleFlags() & 0x10)) {
        return TRUE;
    }
    return FALSE;
}

/* The battle's tail fields, which data.h leaves inside unk4F08/unk545F. */
struct BattleTailFields {
    /* 0x0000 */ u8 pad[0x545C];
    /* 0x545C */ s8 unk545C;
    /* 0x545D */ s8 unk545D;
    /* 0x545E */ u8 pad2[2];
    /* 0x5460 */ s32 unk5460;
};
#define BATTLE_TAIL(battle) ((struct BattleTailFields *) (battle))
#define BATTLE_UNK545C(battle) (BATTLE_TAIL(battle)->unk545C)
#define BATTLE_UNK545D(battle) (BATTLE_TAIL(battle)->unk545D)
#define BATTLE_UNK5460(battle) (BATTLE_TAIL(battle)->unk5460)

/* The battle task's timer at 0x4C, which data.h does not declare. */
#define TASK_UNK4C(task) (*(s32 *) ((u8 *) (task) + 0x4C))

/* Each enemy unit's count at Battle.unk6C2C, read as its low s16. */
#define BATTLE_UNIT_COUNT_VALUE(battle, i) ((s16) (*(s32 *) ((u8 *) (battle) + 0x6C2C + (i) * 4)))

/* Battle.unk4568's opening scroll target: coordinates, frame count and the
 * rest of its byte array. */
struct BattleScrollFields {
    /* 0x0000 */ u8 pad[0x4568];
    /* 0x4568 */ union Fixed16 x;
    /* 0x456C */ union Fixed16 y;
    /* 0x4570 */ u16 frames;
    /* 0x4572 */ u8 unkA[0xA];
};
#define BATTLE_SCROLL ((struct BattleScrollFields *) BATTLE)

/* data.h keeps the battle panel's sprites and first windows inside unk01, its
 * unit as a signed byte, and its position in unk1F4. */
#define PANEL_UNIT(panel) (*(s8 *) ((u8 *) (panel) + 0x01))
#define PANEL_SPRITE0(panel) (*(s32 *) ((u8 *) (panel) + 0x04))
#define PANEL_SPRITE1(panel) (*(s32 *) ((u8 *) (panel) + 0x08))
#define PANEL_WINDOW(panel, offset) ((struct TextWindow *) ((u8 *) (panel) + (offset)))
#define PANEL_X(panel) (((s16 *) (panel)->unk1F4)[0])
#define PANEL_Y(panel) (((s16 *) (panel)->unk1F4)[1])

/* Sets up the first unit's panel at (x, y): its name, species and icon
 * sprites, its two numbers and its three texts. match depends on the
 * declaration order of the locals: it gives the original's registers. */
void setupFirstBattlePanel(s16 x, s16 y) {
    u8 icon;
    s32 oneNumber;
    u16 speciesSprite;
    u16 *name;
    u16 text[12];
    s32 spriteId;
    u16 *p;
    struct UnitStatus *status;
    struct Digimon *digimon;
    struct UnitPanel *panel;
    s32 i;
    struct EnemyData *enemy;

    panel        = &data_ov002_0225a7c8;
    status       = getUnitStatus(panel->unit);
    panel->unk4  = 1;
    panel->flags = 0;
    initUnitPanelPosition(panel, x, y);
    panel->sprites[0] = 1;
    if (panel->sprites[0] != 0xFF) {
        releaseSlotSprite(panel->sprites[0]);
    }
    if (panel->unit <= LAST_ALLY_UNIT) {
        spriteId      = 0x14D;
        digimon       = (struct Digimon *) getDigimon(status->unk14);
        name          = (u16 *) getDigimonName(status->unk14);
        p             = name;
        speciesSprite = getSpeciesUnkC(digimon->species);
        icon          = digimon->unk1A;
        oneNumber     = 0;
    } else if (isLocalBattle()) {
        spriteId      = 0x14E;
        enemy         = getEnemyData(status->unk14);
        name          = (u16 *) getSpeciesShortName((s16) status->unk14);
        p             = name;
        speciesSprite = getSpeciesUnkC(*(u16 *) enemy);
        icon          = enemy->unk03;
        oneNumber     = 1;
    } else {
        spriteId      = 0x14E;
        digimon       = findLinkPartyDigimon(status->unk14);
        name          = (u16 *) digimon->name;
        p             = name;
        speciesSprite = getSpeciesUnkC(digimon->species);
        icon          = digimon->unk1A;
        oneNumber     = 1;
    }
    queueSlotSprite((u16) spriteId, panel->pos.x.part.whole, panel->pos.y.part.whole, 2, 0, panel->sprites[0]);
    showSlotSprite(panel->sprites[0]);
    setSlotSpriteUnk29(panel->sprites[0], 0xA);
    if (panel->unit <= LAST_ALLY_UNIT) {
        formatNumber(status->shown0, 4, text, 0);
        text[5] = 0;
        text[4] = text[5];
        formatNumber(status->unk6, 4, text + 6, 0);
        panel->unk1D8.x.part.whole = panel->pos.x.part.whole + 0x35;
        panel->unk1D8.y.part.whole = panel->pos.y.part.whole - 0x17;
        printRawText(&panel->unkC[0], text);
        drawTextCanvasSprites(&panel->unkC[0], panel->unk1D8.x.part.whole, panel->unk1D8.y.part.whole);
    }
    if (oneNumber == 1) {
        panel->flags |= 0x80;
    }
    initUnitPanelNumbers(panel, 4);
    if (panel->unit <= LAST_ALLY_UNIT) {
        panel->numberPos0.x.part.whole = panel->pos.x.part.whole + 0x40;
        panel->numberPos0.y.part.whole = panel->pos.y.part.whole - 0x20;
    } else {
        panel->numberPos0.x.part.whole = panel->pos.x.part.whole + 0x40;
        panel->numberPos0.y.part.whole = panel->pos.y.part.whole - 0x18;
    }
    panel->numbers[0].value = status->shown0;
    panel->numbers[0].unk0C = status->unk6;
    panel->numbers[0].unk10 = status->unk6;
    panel->numbers[0].x     = panel->numberPos0.x.part.whole;
    panel->numbers[0].y     = panel->numberPos0.y.part.whole;
    redrawNumberSprites(&panel->numbers[0]);
    if (panel->unit <= LAST_ALLY_UNIT) {
        formatNumber(status->shown1, 4, text, 0);
        text[5] = 0;
        text[4] = text[5];
        formatNumber(status->unkC, 4, text + 6, 0);
        panel->unk1E8.x.part.whole = panel->pos.x.part.whole + 0x35;
        panel->unk1E8.y.part.whole = panel->pos.y.part.whole - 7;
        printRawText(&panel->unkC[0x28], text);
        drawTextCanvasSprites(&panel->unkC[0x28], panel->unk1E8.x.part.whole, panel->unk1E8.y.part.whole);
        panel->numberPos1.x.part.whole = panel->pos.x.part.whole + 0x40;
        panel->numberPos1.y.part.whole = panel->pos.y.part.whole - 0x10;
        panel->numbers[1].value        = status->shown1;
        panel->numbers[1].unk0C        = status->unkC;
        panel->numbers[1].unk10        = status->unkC;
        panel->numbers[1].x            = panel->numberPos1.x.part.whole;
        panel->numbers[1].y            = panel->numberPos1.y.part.whole;
        redrawNumberSprites(&panel->numbers[1]);
    }
    panel->sprites[1]              = 3;
    panel->spritePos1.x.part.whole = panel->pos.x.part.whole;
    panel->spritePos1.y.part.whole = panel->pos.y.part.whole - 0x10;
    queueSlotSprite(0x157, panel->spritePos1.x.part.whole, panel->spritePos1.y.part.whole, 4, 0, panel->sprites[1]);
    showSlotSprite(panel->sprites[1]);
    if (status->unk10 == 0xFF) {
        setSlotSpriteAnimation(panel->sprites[1], icon);
    } else {
        setSlotSpriteAnimation(panel->sprites[1], (u16) (status->unk10 + 9));
    }
    setSlotSpriteUnk29(panel->sprites[1], 0xA);
    panel->sprites[2]              = 2;
    panel->spritePos2.x.part.whole = panel->pos.x.part.whole + 0x10;
    panel->spritePos2.y.part.whole = panel->pos.y.part.whole - 0x20;
    queueSlotSprite(speciesSprite, panel->spritePos2.x.part.whole, panel->spritePos2.y.part.whole, 5, 0, panel->sprites[2]);
    showSlotSprite(panel->sprites[2]);
    setSlotSpriteUnk29(panel->sprites[2], 0xA);
    formatNumber(((u8 *) status)[0x12], 2, text, 0);
    panel->textPos.x.part.whole = panel->pos.x.part.whole + 8;
    panel->textPos.y.part.whole = panel->pos.y.part.whole + 4;
    printRawText(&panel->text, text);
    drawTextCanvasSprites(&panel->text, panel->textPos.x.part.whole, panel->textPos.y.part.whole);
    queueSlotSprite(0x1E6, panel->textPos.x.part.whole - 0x18, panel->textPos.y.part.whole + 8, 4, 0, 4);
    showSlotSprite(4);
    setSlotSpriteUnk29(4, 0xA);
    for (i = 0; i < 8; i++) {
        if (*p++ == 0xFFFF) {
            break;
        }
    }
    panel->unk210.x.part.whole = panel->pos.x.part.whole + 0x18;
    panel->unk210.y.part.whole = panel->pos.y.part.whole;
    panel->unk8 = startMainSpriteTextTask(name, panel->unk210.x.part.whole, panel->unk210.y.part.whole, 0, 0, 0, 1, 0);
    panel->unk210.x.part.whole = panel->pos.x.part.whole + 0x54 - getSpriteTextUnk3C(panel->unk8);
    setSpriteTextPosition(panel->unk8, panel->unk210.x, panel->unk210.y);
    panel->flags |= 0x11;
}

/* Sets up one of the panels after the first at (x, y): its name, species and
 * icon sprites, its two numbers and its text label. match depends on the
 * declaration order of the locals: it gives the original's registers. */
void setupBattlePanel(u8 index, s16 x, s16 y) {
    u16 speciesSprite;
    s32 spriteId;
    u16 *p;
    struct Digimon *digimon;
    u8 icon;
    struct EnemyData *enemy;
    struct UnitStatus *status;
    struct UnitPanel *panel;
    s32 i;
    u16 *text;

    panel        = &data_ov002_0225a9e8[index];
    status       = getUnitStatus(panel->unit);
    panel->unk4  = 1;
    panel->flags = 0;
    initUnitPanelPosition(panel, x, y);
    panel->sprites[0] = index + 0x81;
    if (panel->sprites[0] != 0xFF) {
        releaseSlotSprite(panel->sprites[0]);
    }
    if (panel->unit <= LAST_ALLY_UNIT) {
        spriteId      = 0x14F;
        digimon       = (struct Digimon *) getDigimon(status->unk14);
        text          = (u16 *) getDigimonName(status->unk14);
        p             = text;
        speciesSprite = getSpeciesUnkC(digimon->species);
        icon          = digimon->unk1A;
    } else if (isLocalBattle()) {
        spriteId      = 0x150;
        enemy         = getEnemyData(status->unk14);
        text          = (u16 *) getSpeciesShortName((s16) status->unk14);
        p             = text;
        speciesSprite = getSpeciesUnkC(*(u16 *) enemy);
        icon          = enemy->unk03;
    } else {
        spriteId      = 0x150;
        digimon       = findLinkPartyDigimon(status->unk14);
        text          = (u16 *) digimon->name;
        p             = text;
        speciesSprite = getSpeciesUnkC(digimon->species);
        icon          = digimon->unk1A;
    }
    createSlotSprite((u16) spriteId, panel->pos.x.part.whole, panel->pos.y.part.whole, 7, 0, panel->sprites[0]);
    showSlotSprite(panel->sprites[0]);
    loadSubSpritePalette((u16) (panel->sprites[0] - SUB_SPRITE_HANDLE), 8);
    if (panel->unit <= LAST_ALLY_UNIT) {
        panel->numberPos0.x.part.whole = panel->pos.x.part.whole + 0x40;
        panel->numberPos0.y.part.whole = panel->pos.y.part.whole - 0x20;
    } else {
        panel->numberPos0.x.part.whole = panel->pos.x.part.whole + 0x40;
        panel->numberPos0.y.part.whole = panel->pos.y.part.whole - 0x18;
    }
    panel->numbers[0].value = status->shown0;
    panel->numbers[0].unk0C = status->unk6;
    panel->numbers[0].unk10 = status->unk6;
    panel->numbers[0].x     = panel->numberPos0.x.part.whole;
    panel->numbers[0].y     = panel->numberPos0.y.part.whole;
    redrawNumberSprites(&panel->numbers[0]);
    if (panel->unit <= LAST_ALLY_UNIT) {
        panel->numberPos1.x.part.whole = panel->pos.x.part.whole + 0x40;
        panel->numberPos1.y.part.whole = panel->pos.y.part.whole - 0x18;
        panel->numbers[1].value        = status->shown1;
        panel->numbers[1].unk0C        = status->unkC;
        panel->numbers[1].unk10        = status->unkC;
        panel->numbers[1].x            = panel->numberPos1.x.part.whole;
        panel->numbers[1].y            = panel->numberPos1.y.part.whole;
        redrawNumberSprites(&panel->numbers[1]);
    }
    panel->sprites[1]              = index + 0x8B;
    panel->spritePos1.x.part.whole = panel->pos.x.part.whole;
    panel->spritePos1.y.part.whole = panel->pos.y.part.whole - 0x10;
    createSlotSprite(0x157, panel->spritePos1.x.part.whole, panel->spritePos1.y.part.whole, 9, 0, panel->sprites[1]);
    showSlotSprite(panel->sprites[1]);
    if (status->unk10 == 0xFF) {
        setSlotSpriteAnimation(panel->sprites[1], icon);
    } else {
        setSlotSpriteAnimation(panel->sprites[1], (u16) (status->unk10 + 9));
    }
    panel->sprites[2]              = index + 0x86;
    panel->spritePos2.x.part.whole = panel->pos.x.part.whole + 0x10;
    panel->spritePos2.y.part.whole = panel->pos.y.part.whole - 0x20;
    createSlotSprite(speciesSprite, panel->spritePos2.x.part.whole, panel->spritePos2.y.part.whole, (u16) (index + 0xA), 0,
                     panel->sprites[2]);
    showSlotSprite(panel->sprites[2]);
    for (i = 0; i < 8; i++) {
        if (*p++ == 0xFFFF) {
            break;
        }
    }
    panel->unk210.x.part.whole = panel->pos.x.part.whole + 0x20;
    panel->unk210.y.part.whole = panel->pos.y.part.whole - 0x10;
    panel->unk8 = startSubSpriteTextTask(text, panel->unk210.x.part.whole, panel->unk210.y.part.whole, 0, 0, 0, 1, 1);
    panel->unk210.x.part.whole = panel->pos.x.part.whole + 0x5E - getSpriteTextUnk3C(panel->unk8);
    setSpriteTextPosition(panel->unk8, panel->unk210.x, panel->unk210.y);
    panel->flags = 0x11;
}

/* Closes the first unit's panel. */
void closeFirstUnitPanel(void) {
    struct UnitPanel *panel = &data_ov002_0225a7c8;

    if (!(panel->flags & 1)) {
        return;
    }
    releaseSlotSprite(4);
    releaseSlotSprite(panel->sprites[2]);
    releaseSlotSprite(panel->sprites[1]);
    releaseSlotSprite(panel->sprites[0]);
    freeMainSpriteText(panel->unk8);
    freeUnitPanelNumbers(panel);
    panel->sprites[0] = 0xFF;
    panel->sprites[1] = 0xFF;
    panel->flags &= ~1;
}

/* Closes one of the panels after the first. */
void closeUnitPanel(s32 index) {
    struct UnitPanel *panel = &data_ov002_0225a9e8[index];

    if (!(panel->flags & 1)) {
        return;
    }
    releaseSlotSprite(panel->sprites[2]);
    releaseSlotSprite(panel->sprites[1]);
    releaseSlotSprite(panel->sprites[0]);
    freeSubSpriteText(panel->unk8);
    panel->flags &= ~1;
}

/* Moves the first panel, closing it after the move if mode is 1 and holding
 * its text back until then if mode is 2. */
void moveFirstBattlePanel(s32 closeAfterMove, union Fixed16 dx, union Fixed16 dy, u16 frames, u16 delay) {
    struct UnitPanel *panel = &data_ov002_0225a7c8;

    panel->velocity.x.value = dx.value;
    panel->velocity.y.value = dy.value;
    panel->moveFrames       = frames;
    panel->moveDelay        = delay;
    panel->flags |= UNIT_PANEL_MOVING;
    if (closeAfterMove == 1) {
        panel->flags |= UNIT_PANEL_CLOSE_AFTER_MOVE;
        return;
    }
    if (closeAfterMove == 2) {
        panel->flags |= UNIT_PANEL_TEXT_AFTER_MOVE;
    }
}

/* Moves one of the panels after the first by dx, dy, closing or holding its
 * text back after the move for mode 1. */
void moveBattlePanel(s32 closeAfterMove, s32 index, union Fixed16 dx, union Fixed16 dy, u16 frames, u16 delay) {
    struct UnitPanel *panel = &data_ov002_0225a9e8[index];

    panel->velocity.x.value = dx.value;
    panel->velocity.y.value = dy.value;
    panel->moveFrames       = frames;
    panel->moveDelay        = delay;
    panel->flags |= UNIT_PANEL_MOVING;
    if (closeAfterMove == 1) {
        panel->flags |= UNIT_PANEL_CLOSE_AFTER_MOVE;
    }
}

/* Whether the panel has stopped moving. */
BOOL isBattlePanelStill(s32 index) {
    if (!(data_ov002_0225a9e8[index].flags & 2)) {
        return TRUE;
    }
    return FALSE;
}

/* Sets the palette of one of the panels after the first. */
void setBattlePanelPalette(s32 index, u16 palette, u16 unk12) {
    struct UnitPanel *panel = &data_ov002_0225a9e8[index];

    setSlotSpritePalette(panel->sprites[0], palette, unk12);
}

/* Copies a unit's HP, MP, level, status and id into its panel's status, and,
 * for an enemy of a species group, from its enemy instead; then sets the
 * numbers rolling toward the new values and updates the status icon. match
 * depends on the declaration order of the locals: it gives the original's
 * registers. */
void updateUnitPanelStatus(s8 unit, s32 value) {
    struct BattleUnit *battleUnit;
    struct BattleStats *stats;
    struct UnitStatus *status;
    struct BattleUnit *enemy;
    s32 i;
    s32 id;

    status     = getUnitStatus(unit);
    battleUnit = &BATTLE->units[unit];
    stats      = &battleUnit->stats;
    if (getSpeciesGroupCount(stats->id) >= 2) {
        id    = getSpeciesGroupFirstId(stats->id);
        enemy = &BATTLE->units[FIRST_ENEMY_UNIT];
        for (i = FIRST_ENEMY_UNIT; i <= LAST_ENEMY_UNIT; i++, enemy++) {
            if (enemy->stats.id == id) {
                break;
            }
        }
        if (i == LAST_ENEMY_UNIT + 1) {
            return;
        }
        battleUnit = enemy;
        stats      = &enemy->stats;
    }
    status->unk0   = status->unk2;
    status->shown0 = status->unk2;
    status->unk2   = stats->hp;
    status->unk6   = stats->maxHp;
    status->shown1 = status->unk8;
    status->unk8   = stats->mp;
    status->unkC   = stats->maxMp;
    if (value == 0) {
        status->shownUnk10 = status->unk10;
        status->unk10      = stats->unk58;
        if (status->unk10 == 2) {
            status->unk10 = 0xFF;
        }
    }
    ((u8 *) status)[0x12] = stats->unk06[0];
    status->unk14         = battleUnit->unk04;
    if (status->shown0 == status->unk2) {
        status->rollFrames0 = 0;
    } else {
        status->rollFrames0                                = 30;
        status->roll0.value                                = 0;
        status->roll0.part.whole                           = status->shown0;
        ((union Fixed16 *) &status->rollStep0)->part.whole = status->unk2 - status->shown0;
        status->rollStep0                                  = status->rollStep0 / status->rollFrames0;
    }
    if (status->shown1 == status->unk8) {
        status->rollFrames1 = 0;
    } else {
        status->rollFrames1                                = 30;
        status->roll1.value                                = 0;
        status->roll1.part.whole                           = status->shown1;
        ((union Fixed16 *) &status->rollStep1)->part.whole = status->unk8 - status->shown1;
        status->rollStep1                                  = status->rollStep1 / status->rollFrames1;
    }
}

/* Changes a unit's HP by value, clamps it to its maximum, refreshes its MP
 * fields and status, and sets its numbers rolling. match depends on the
 * declaration order of the locals: it gives the original's registers. */
void changeUnitPanelHp(s8 unit, s32 flag, s32 value) {
    struct BattleUnit *battleUnit;
    struct BattleStats *stats;
    struct UnitStatus *status;
    struct BattleUnit *enemy;
    s32 i;
    s32 id;

    status     = getUnitStatus(unit);
    battleUnit = &BATTLE->units[unit];
    stats      = &battleUnit->stats;
    if (getSpeciesGroupCount(stats->id) >= 2) {
        id    = getSpeciesGroupFirstId(stats->id);
        enemy = &BATTLE->units[FIRST_ENEMY_UNIT];
        for (i = FIRST_ENEMY_UNIT; i <= LAST_ENEMY_UNIT; i++, enemy++) {
            if (enemy->stats.id == id) {
                break;
            }
        }
        if (i == LAST_ENEMY_UNIT + 1) {
            return;
        }
        battleUnit = enemy;
        stats      = &enemy->stats;
    }
    if (BATTLE->unk676E[unit] == 0) {
        status->unk0          = status->unk2;
        status->shown0        = status->unk2;
        BATTLE->unk676E[unit] = 1;
    }
    status->unk2 = status->unk2 + value;
    status->unk6 = stats->maxHp;
    if (status->unk2 < 0) {
        status->unk2 = 0;
    }
    if (stats->maxHp < status->unk2) {
        status->unk2 = stats->maxHp;
    }
    status->shown1 = status->unk8;
    status->unk8   = stats->mp;
    status->unkC   = stats->maxMp;
    if (flag == 0) {
        status->shownUnk10 = status->unk10;
        status->unk10      = stats->unk58;
        if (status->unk10 == 2) {
            status->unk10 = 0xFF;
        }
    }
    ((u8 *) status)[0x12] = stats->unk06[0];
    status->unk14         = battleUnit->unk04;
    if (status->shown0 == status->unk2) {
        status->rollFrames0 = 0;
    } else {
        status->rollFrames0                                = 30;
        status->roll0.value                                = 0;
        status->roll0.part.whole                           = status->shown0;
        ((union Fixed16 *) &status->rollStep0)->part.whole = status->unk2 - status->shown0;
        status->rollStep0                                  = status->rollStep0 / status->rollFrames0;
    }
    if (status->shown1 == status->unk8) {
        status->rollFrames1 = 0;
    } else {
        status->rollFrames1                                = 30;
        status->roll1.value                                = 0;
        status->roll1.part.whole                           = status->shown1;
        ((union Fixed16 *) &status->rollStep1)->part.whole = status->unk8 - status->shown1;
        status->rollStep1                                  = status->rollStep1 / status->rollFrames1;
    }
}

/* Changes a unit's MP by value, clamps it to its maximum, refreshes its
 * status, and sets its numbers rolling. match depends on the declaration order
 * of the locals: it gives the original's registers. */
void changeUnitPanelMp(s8 unit, s32 flag, s32 value) {
    struct BattleUnit *battleUnit;
    struct BattleStats *stats;
    struct UnitStatus *status;
    struct BattleUnit *enemy;
    s32 i;
    s32 id;

    status     = getUnitStatus(unit);
    battleUnit = &BATTLE->units[unit];
    stats      = &battleUnit->stats;
    if (getSpeciesGroupCount(stats->id) >= 2) {
        id    = getSpeciesGroupFirstId(stats->id);
        enemy = &BATTLE->units[FIRST_ENEMY_UNIT];
        for (i = FIRST_ENEMY_UNIT; i <= LAST_ENEMY_UNIT; i++, enemy++) {
            if (enemy->stats.id == id) {
                break;
            }
        }
        if (i == LAST_ENEMY_UNIT + 1) {
            return;
        }
        battleUnit = enemy;
        stats      = &enemy->stats;
    }
    if (BATTLE->unk676E[unit] == 0) {
        status->shown1        = status->unk8;
        BATTLE->unk676E[unit] = 1;
    }
    status->unk8 = status->unk8 + value;
    status->unkC = stats->maxMp;
    if (status->unk8 < 0) {
        status->unk8 = 0;
    }
    if (stats->maxMp < status->unk8) {
        status->unk8 = stats->maxMp;
    }
    if (flag == 0) {
        status->shownUnk10 = status->unk10;
        status->unk10      = stats->unk58;
        if (status->unk10 == 2) {
            status->unk10 = 0xFF;
        }
    }
    ((u8 *) status)[0x12] = stats->unk06[0];
    status->unk14         = battleUnit->unk04;
    if (status->shown0 == status->unk2) {
        status->rollFrames0 = 0;
    } else {
        status->rollFrames0                                = 30;
        status->roll0.value                                = 0;
        status->roll0.part.whole                           = status->shown0;
        ((union Fixed16 *) &status->rollStep0)->part.whole = status->unk2 - status->shown0;
        status->rollStep0                                  = status->rollStep0 / status->rollFrames0;
    }
    if (status->shown1 == status->unk8) {
        status->rollFrames1 = 0;
    } else {
        status->rollFrames1                                = 30;
        status->roll1.value                                = 0;
        status->roll1.part.whole                           = status->shown1;
        ((union Fixed16 *) &status->rollStep1)->part.whole = status->unk8 - status->shown1;
        status->rollStep1                                  = status->rollStep1 / status->rollFrames1;
    }
}

/* Sets up the battle panels' three text windows and two numbers for each unit
 * the first side brings. match depends on the locals' declaration order and
 * the loop's increment order: they give the original's registers. */
void initBattlePanels(void) {
    s32 i;
    struct BattlePanel *panel;
    s32 offset;
    struct TextWindow *text;
    struct Font *font;

    for (i = 0, offset = 0; i < 3; offset += sizeof(struct BattlePanel), i++) {
        if (BATTLE->unitOrder[0][i] == -1) {
            return;
        }
        panel        = (struct BattlePanel *) ((u8 *) BATTLE->panels + offset);
        font         = getMainCharGfxSlot(4);
        text         = PANEL_WINDOW(panel, 0x34);
        text->unk4   = 3;
        text->unk6   = 0;
        text->unkA   = 0xFFFF;
        text->font   = 4;
        text->width  = (font->charWidth * 9 + 8) / 8;
        text->height = 1;
        text->unk1C  = (void *) -1;
        text->unk20  = (void *) -1;
        text->unk24  = 0;
        text->unk26  = 0;
        text->flags  = 3;
        initTextCanvas(text);
        text         = PANEL_WINDOW(panel, 0x5C);
        text->unk4   = 3;
        text->unk6   = 0;
        text->unkA   = 0xFFFF;
        text->font   = 4;
        text->width  = (font->charWidth * 9 + 8) / 8;
        text->height = 1;
        text->unk1C  = (void *) -1;
        text->unk20  = (void *) -1;
        text->unk24  = 0;
        text->unk26  = 0;
        text->flags  = 3;
        initTextCanvas(text);
        font         = getMainCharGfxSlot(5);
        text         = PANEL_WINDOW(panel, 0x84);
        text->unk4   = 3;
        text->unk6   = 0;
        text->unkA   = 0xFFFF;
        text->font   = 5;
        text->width  = (font->charWidth * 2 + 8) / 8;
        text->height = 1;
        text->unk1C  = (void *) -1;
        text->unk20  = (void *) -1;
        text->unk24  = 0;
        text->unk26  = 0;
        text->flags  = 3;
        initTextCanvas(text);
        initBattlePanelNumbers(panel);
        panel->flags |= 1;
    }
}

/* Frees the panels after the first, their text windows and their numbers. */
void freeBattlePanelWindows(void) {
    s32 i;
    struct BattlePanel *panel;

    for (i = 0; i < 3; i++) {
        panel = &BATTLE->panels[i];
        if (panel->flags & 1) {
            freeWindowImage(PANEL_WINDOW(panel, 0x34));
            freeWindowImage(PANEL_WINDOW(panel, 0x5C));
            freeWindowImage(PANEL_WINDOW(panel, 0x84));
            freeNumberTiles(&panel->numbers[1]);
            freeNumberTiles(&panel->numbers[0]);
        }
    }
}

/* Refreshes the shown battle panels whose unit changed: their icon and text,
 * or the position of their numbers. */
void refreshBattlePanels(void) {
    s32 i;
    struct BattlePanel *panel;
    struct UnitStatus *status;
    struct Digimon *digimon;

    for (i = 0, panel = &BATTLE->panels[0]; i < 3; i++, panel++) {
        if (!(panel->flags & 2)) {
            continue;
        }
        if (isUnitChanged(PANEL_UNIT(panel)) == 1) {
            status  = getUnitStatus(PANEL_UNIT(panel));
            digimon = (struct Digimon *) getDigimon(status->unk14);
            if (status->unk10 == 0xFF) {
                setSlotSpriteAnimation(PANEL_SPRITE1(panel), digimon->unk1A);
            } else {
                setSlotSpriteAnimation(PANEL_SPRITE1(panel), (u16) (status->unk10 + 9));
            }
            panel->numbers[0].value = status->shown0;
            redrawNumberSprites(&panel->numbers[0]);
            panel->numbers[1].value = status->shown1;
            redrawNumberSprites(&panel->numbers[1]);
            drawBattlePanelValues(PANEL_WINDOW(panel, 0x34), status->shown0, status->unk6);
            drawWindowImage((s16) ((PANEL_X(panel) + 8) / 8), (s16) ((PANEL_Y(panel) + 0x20) / 8), PANEL_WINDOW(panel, 0x34));
            drawBattlePanelValues(PANEL_WINDOW(panel, 0x5C), status->shown1, status->unkC);
            drawWindowImage((s16) ((PANEL_X(panel) + 0x40) / 8), (s16) ((PANEL_Y(panel) + 0x20) / 8),
                            PANEL_WINDOW(panel, 0x5C));
        } else {
            setNumberPosition(&panel->numbers[0], (s16) (PANEL_X(panel) + 0x10), (s16) (PANEL_Y(panel) + 0x18));
            setNumberPosition(&panel->numbers[1], (s16) (PANEL_X(panel) + 0x48), (s16) (PANEL_Y(panel) + 0x18));
        }
    }
}

/* Sets up the panel's two numbers, of four digits. */
void initBattlePanelNumbers(struct BattlePanel *panel) {
    struct NumberSprite *number;

    number          = &panel->numbers[0];
    number->unk00   = 0;
    number->unk01   = 4;
    number->unk02   = 0xFFFF;
    number->palette = 1;
    number->unk05   = 0;
    number->digits  = 4;
    number->value   = 0;
    number->unk0C   = 0;
    number->unk10   = 1;
    number->unk14   = 0;
    number->unk16   = 0;
    initNumberSpriteAlt((u8 *) number);
    number          = &panel->numbers[1];
    number->unk00   = 1;
    number->unk01   = 4;
    number->unk02   = 0xFFFF;
    number->palette = 1;
    number->unk05   = 0;
    number->digits  = 4;
    number->value   = 0;
    number->unk0C   = 0;
    number->unk10   = 1;
    number->unk14   = 0;
    number->unk16   = 0;
    initNumberSpriteAlt((u8 *) number);
}

/* Draws the two values as four digits each, separated by a slash, into the
 * window. match depends on the declaration order of the locals and on writing
 * the last digits through the buffer: they give the original's registers and
 * address instructions. */
void drawBattlePanelValues(struct TextWindow *window, u16 value, u16 max) {
    u16 buffer[10];
    u16 d2;
    s32 i;
    u16 d1;
    u16 v2;
    u16 v1;
    s32 j;

    i  = 0;
    v1 = value;
    d1 = 1000;
    for (; i < 4;) {
        if (v1 / d1 > 0) {
            break;
        }
        v1 = (u32) v1 % d1;
        d1 /= 10;
        buffer[i] = 0;
        i++;
    }
    if (i == 4) {
        i = 3;
    }
    formatNumber(value, 4 - i, buffer + i, 0);
    buffer[4] = 0xB;
    j         = 0;
    v2        = max;
    d2        = 1000;
    for (; j < 4;) {
        if (v2 / d2 > 0) {
            break;
        }
        v2 = (u32) v2 % d2;
        d2 /= 10;
        *(buffer + j + 5) = 0;
        j++;
    }
    if (j == 4) {
        j = 3;
    }
    formatNumber(max, 4 - j, &buffer[5 + j], 0);
    printRawText(window, buffer);
}

/* Sets up the three battle panels shown for the first side's units: their
 * name, level, HP and MP text, their sprites and their numbers. match depends
 * on the declaration order of the locals, the buffer's size and the loop's
 * increment order: they give the original's registers and stack frame. */
void initBattlePanelDisplay(void) {
    struct UnitStatus *status;
    s8 unitIndex;
    s32 offset;
    struct TextWindow *window;
    s32 y;
    u16 text[12];
    struct Digimon *digimon;
    struct BattlePanel *panel;
    s32 i;
    struct BattleUnit *unit;

    if (BATTLE->unk4B90 == 1) {
        for (i = 2; i >= 0; i--) {
            panel = &BATTLE->panels[i];
            if (panel->flags & 2) {
                panel->flags &= ~2;
            }
        }
    }
    for (i = 0, offset = 0, y = 8; i < 3; offset += sizeof(struct BattlePanel), y += 0x20, i++) {
        unitIndex = BATTLE->unitOrder[0][i];
        if (unitIndex == -1) {
            break;
        }
        panel = (struct BattlePanel *) ((u8 *) BATTLE->panels + offset);
        if (panel->flags & 2) {
            continue;
        }
        unit              = &BATTLE->units[unitIndex];
        status            = getUnitStatus(unitIndex);
        PANEL_UNIT(panel) = unitIndex;
        PANEL_X(panel)    = 0x80;
        PANEL_Y(panel)    = y;
        if (BATTLE->unk4B90 == 0) {
            PANEL_SPRITE0(panel) = i + 0x95;
            queueSlotSprite(0x3C9, PANEL_X(panel), PANEL_Y(panel), 9, 0, PANEL_SPRITE0(panel));
            setSlotSpritePriority(PANEL_SPRITE0(panel), 1);
            showSlotSprite(PANEL_SPRITE0(panel));
            window = PANEL_WINDOW(panel, 0x0C);
            copyWindowLayout(&data_ov002_02258cd0, window);
            initTextCanvas(window);
            printTextToCanvas(window, getDigimonName(unit->unk04), 0, 0x270F);
            drawWindowImage((s16) (PANEL_X(panel) / 8), (s16) ((PANEL_Y(panel) + 8) / 8), window);
            PANEL_SPRITE1(panel) = i + 0x98;
            queueSlotSprite(0x157, (s16) (PANEL_X(panel) + 0x48), (s16) (PANEL_Y(panel) + 0x18), 9, 0, PANEL_SPRITE1(panel));
            setSlotSpritePriority(PANEL_SPRITE1(panel), 1);
            showSlotSprite(PANEL_SPRITE1(panel));
            digimon = (struct Digimon *) getDigimon(status->unk14);
            if (status->unk10 == 0xFF) {
                setSlotSpriteAnimation(PANEL_SPRITE1(panel), digimon->unk1A);
            } else {
                setSlotSpriteAnimation(PANEL_SPRITE1(panel), (u16) (status->unk10 + 9));
            }
            window = PANEL_WINDOW(panel, 0x84);
            initTextCanvas(window);
            formatNumber(((u8 *) status)[0x12], 2, text, 0);
            printRawText(window, text);
            drawWindowImage((s16) ((PANEL_X(panel) + 0x60) / 8), (s16) ((PANEL_Y(panel) + 0x10) / 8), window);
        }
        panel->numbers[0].value = status->shown0;
        panel->numbers[0].unk0C = status->unk6;
        panel->numbers[0].unk10 = status->unk6;
        panel->numbers[0].x     = (s16) (PANEL_X(panel) + 0x10);
        panel->numbers[0].y     = (s16) (PANEL_Y(panel) + 0x18);
        redrawNumberSprites(&panel->numbers[0]);
        window = PANEL_WINDOW(panel, 0x34);
        initTextCanvas(window);
        drawBattlePanelValues(window, status->shown0, status->unk6);
        drawWindowImage((s16) ((PANEL_X(panel) + 8) / 8), (s16) ((PANEL_Y(panel) + 0x20) / 8), window);
        panel->numbers[1].value = status->shown1;
        panel->numbers[1].unk0C = status->unkC;
        panel->numbers[1].unk10 = status->unkC;
        panel->numbers[1].x     = (s16) (PANEL_X(panel) + 0x48);
        panel->numbers[1].y     = (s16) (PANEL_Y(panel) + 0x18);
        redrawNumberSprites(&panel->numbers[1]);
        window = PANEL_WINDOW(panel, 0x5C);
        initTextCanvas(window);
        drawBattlePanelValues(window, status->shown1, status->unkC);
        drawWindowImage((s16) ((PANEL_X(panel) + 0x40) / 8), (s16) ((PANEL_Y(panel) + 0x20) / 8), window);
        panel->flags = 2;
    }
    BATTLE->unk4B90 = 1;
}

/* Frees the battle panels' sprites and their first window when they are
 * shown, then clears the main screen's background 3. */
void clearBattlePanelSprites(void) {
    s32 i;
    struct BattlePanel *panel;

    for (i = 2; i >= 0; i--) {
        panel = &BATTLE->panels[i];
        if (panel->flags & 2) {
            releaseSlotSprite(PANEL_SPRITE0(panel));
            releaseSlotSprite(PANEL_SPRITE1(panel));
            freeWindowImage(PANEL_WINDOW(panel, 0x0C));
            panel->flags &= ~2;
        }
    }
    clearSubBgRect(3, 0xF, 2, 0x11, 0xC, 0);
    BATTLE->unk4B90 = 0;
}

/* Copies what a packet from the other DS carries into the battle. */
void receiveBattlePacket(struct BattleTask *task) {
    s32 aid;
    struct LinkPacket *packet;

    if (getPartnerLinkAid() == 1) {
        aid = 1;
    } else {
        aid = 0;
    }
    packet = (struct LinkPacket *) getReceivedPacket(aid);
    switch (packet->type) {
        case 9:
            memcpy(BATTLE->unk6FCC + packet->offset, packet->data, packet->size);
            break;
        case LINK_PACKET_RANDOM_TABLE:
            memcpy((u8 *) BATTLE->randomTable + packet->offset, packet->data, packet->size);
            task->received = 1;
            break;
        case 11:
            memcpy(BATTLE->unk3DF0 + packet->offset, packet->data, packet->size);
            task->received = 2;
            break;
        case 12:
            memcpy(&BATTLE->unk6FCF + packet->offset, packet->data, packet->size);
            break;
    }
    task->packetType = packet->type;
}

/* Sends the battle's phase or received action to the other DS when the link
 * is free, and sends the packet its received flag asks for. */
void sendBattlePacket(struct BattleTask *task) {
    if (isLinkTransferBusy() != 0) {
        return;
    }
    BATTLE->unk6C44[0x386] = task->phase;
    BATTLE->unk6FCB        = 0;
    if (task->unk2A == 0) {
        if (task->phase == 2) {
            if (BATTLE->unk6C44[0x384] == 1 && task->packetType == 9 && (u8) task->received == 1) {
                BATTLE->unk6FCB = 1;
            }
        } else if (task->phase == 7) {
            if (task->packetType == 9 && (u8) task->received == 2) {
                BATTLE->unk6FCB = 2;
            }
        }
        startLinkTransfer((s32) &BATTLE->unk6C44[0x386], 2, 9);
    } else if (task->unk2A == 1) {
        startLinkTransfer((s32) BATTLE->randomTable, 0x3C, LINK_PACKET_RANDOM_TABLE);
        task->unk2A = 0;
    } else if (task->unk2A == 2) {
        startLinkTransfer((s32) BATTLE->unk3DF0, 0xC, 11);
        task->unk2A = 0;
    } else if (task->unk2A == 3) {
        startLinkTransfer((s32) &BATTLE->unk6FCC[2], 1, 12);
        task->unk2A = 0;
    }
}

/* Initializes a battle: clears it, builds its units from the party and
 * enemies, sorts and lays out the turn order, sets up the screens in the
 * following steps, and starts the battle task's first phase. */
void initBattle(struct BattleTask *task) {
    s32 i;
    s32 j;
    s8 units[5];
    struct BattleUnit *unit;
    s32 *ids;
    struct BattleCount *counts;
    s32 count;
    s32 ci;

    switch (task->step) {
        case 0:
            loadOverlay(3);
            memset(BATTLE, 0, sizeof(struct Battle));
            clearItemCache();
            unit = BATTLE->units;
            for (i = 0; i < BATTLE_UNIT_COUNT; i++) {
                (unit++)->unk00 = -1;
            }
            counts = (struct BattleCount *) BATTLE->unk3614;
            for (i = 0; i < 50; i++) {
                (counts++)->id = 0xFFFF;
            }
            for (i = 0; i < 2; i++) {
                for (j = 0; j < UNITS_PER_SIDE; j++) {
                    BATTLE->unitOrder[i][j] = -1;
                }
            }
            initSpriteSlots();
            for (i = 0; i < 6; i++) {
                for (j = 0; j < 3; j++) {
                    u8 *p          = BATTLE->unk4100 + 0x3E8;
                    (&p[i * 3])[j] = 0;
                }
                *(s32 *) (BATTLE->unk4100 + 0x3FC + (u32) i * 8) = -1;
            }
            for (i = 0; i < DELAYED_VALUE_COUNT; i++) {
                BATTLE->delayedValues[i].value = -1;
            }
            BATTLE->unk4562      = 3;
            BATTLE->unk4568[0xA] = 0;
            BATTLE->unk45A4[1]   = 0;
            BATTLE->unk45A4[3]   = 0;
            if (isLinkBattle()) {
                if (getPartnerLinkAid() == 1) {
                    BATTLE->unk6C44[0x384] = 0;
                } else {
                    BATTLE->unk6C44[0x384] = 1;
                }
            }
            if (getEncounterBattleMode() == 0) {
                addBattleFlags(4);
            }
            loadTextBank(7);
            if (task->unk44 == 1) {
                task->phase = 0x14;
            } else {
                BATTLE->unk4F08[0x551] = 0;
                if (isLocalBattle()) {
                    ids = getBattleOpponentIds();
                    for (i = 0; i < 5; i++) {
                        BATTLE->unk0004[i] = *ids++;
                    }
                    for (i = 0; i < 5; i++) {
                        if (BATTLE->unk0004[i] != -1 && getSpeciesGroupCount(BATTLE->unk0004[i]) >= 2) {
                            BATTLE->unk4F08[0x551] = 1;
                            break;
                        }
                    }
                }
                for (i = 0; i < BATTLE_UNIT_COUNT; i++) {
                    if (fillBattleUnitFromSource((u8) i) == 1) {
                        initBattleUnitStats((u8) i);
                    }
                }
                if (isLocalBattle()) {
                    for (i = FIRST_ENEMY_UNIT, unit = &BATTLE->units[FIRST_ENEMY_UNIT]; i <= LAST_ENEMY_UNIT; i++, unit++) {
                        if (unit->unk00 == -1) {
                            continue;
                        }
                        updateUnitPanelStatus((s8) i, 0);
                        updateUnitPanelStatus((s8) i, 0);
                    }
                }
                {
                    s32 count;
                    count = 0;
                    for (i = 0, unit = &BATTLE->units[0]; i <= LAST_ALLY_UNIT; i++, unit++) {
                        if (unit->unk00 != -1) {
                            BATTLE->unitOrder[0][count++] = i;
                        }
                    }
                    BATTLE->unk4F08[0x550] = count;
                }
                {
                    s32 i;
                    struct BattleUnit *unit;
                    s32 count;

                    /* match depends on these scoped declarations and the
                     * initialization order that puts the count in r5. */
                    count = 0;
                    i     = FIRST_ENEMY_UNIT;
                    unit  = &BATTLE->units[FIRST_ENEMY_UNIT];
                    for (; i <= LAST_ENEMY_UNIT; i++, unit++) {
                        if (unit->unk00 != -1) {
                            BATTLE->unitOrder[1][count++] = i;
                        }
                    }
                }
                if (isLocalBattle() && isBattleFlag0x10Clear()) {
                    struct ItemSlot *slot;
                    ci   = 0;
                    slot = ITEM_STOCK;
                    for (i = 0; i < ITEM_ID_WEAPONS; i++, slot++) {
                        if (slot->item == 0x2F || slot->item == 0x30) {
                            continue;
                        }
                        if (slot->count <= 0) {
                            continue;
                        }
                        ((struct BattleCounts *) BATTLE)->counts[ci].id    = slot->item;
                        ((struct BattleCounts *) BATTLE)->copies[ci].id    = ((struct BattleCounts *) BATTLE)->counts[ci].id;
                        ((struct BattleCounts *) BATTLE)->counts[ci].count = (u8) slot->count;
                        ((struct BattleCounts *) BATTLE)->copies[ci].count =
                            ((struct BattleCounts *) BATTLE)->counts[ci].count;
                        ci++;
                    }
                }
                playBgm(getBattleMusicId());
                fillUnitsByModeBit(0, units);
                updateAdjacentAbilities(units);
                applyAdjacentAbilityBonuses(0);
                if (isLinkBattle()) {
                    fillUnitsByModeBit(1, units);
                    updateAdjacentAbilities(units);
                    applyAdjacentAbilityBonuses(1);
                }
                updateTurnIntervals(1);
                for (i = 0; i < TURN_COUNT; i++) {
                    selectNextTurn(&BATTLE->turns[i]);
                }
            }
            task->step++;
            setLinkBattleResult(0);
            break;
        case 1:
            initBattleScreens();
            task->step++;
            break;
        case 2:
            loadBattleBgs();
            task->step++;
            break;
        case 3:
            setupBattleScene(task);
            task->phase = 1;
            task->step  = 0;
            break;
    }
}

/* Updates the battle's opening sequence: the screen transitions, the units'
 * panels and the first turn's setup. match depends on the declarations and
 * statement order below: the coordinate pairs, the union temporaries and the
 * shared loop variables give the original's stack slots and registers. */
void updateBattleOpening(struct BattleTask *task) {
    struct ScreenCopy copy;
    u16 text[10];
    s16 xa;
    s16 ya;
    s16 x;
    s16 y;
    union Fixed16 dx1;
    union Fixed16 dy1;
    union Fixed16 panelDy;
    union Fixed16 phase2Dy;
    union Fixed16 phase1Dy;
    union Fixed16 case7Dy;
    union Fixed16 dy2;
    union Fixed16 panelDx;
    union Fixed16 phase2Dx;
    union Fixed16 phase1Dx;
    union Fixed16 case7Dx;
    union Fixed16 dx2;
    s32 i;
    s32 j;
    struct BattleUnit *unit;
    u16 frames;
    s32 index;
    s32 bit;

    switch (task->step) {
        case 0:
            unlockMainPalettes();
            unlockSubPalettes();
            fadeInMainPalette(0, 0x100, 0x7fff, 0, 2);
            fadeInMainPalette(0x900, 0x100, 0x7fff, 0, 2);
            fadeInMainPalette(0xa00, 0x800, 0x7fff, 0, 2);
            fadeInSubPalette(0, 0x100, 0x7fff, 0, 2);
            fadeInSubPalette(0x900, 0x100, 0x7fff, 0, 2);
            fadeInSubPalette(0xa00, 0x800, 0x7fff, 0, 2);
            task->unk48 = 0x3c;
            disableTouchScroll();
            BATTLE->unk545F[0] = 0;
            task->step         = 1;
            task->unk1E[0]     = 0;
            break;
        case 1:
            task->unk48--;
            if (task->unk48 == 0) {
                task->step = 0xc;
                queueDelayedSound(0x24, 0);
            }
            break;
        case 2:
            BATTLE_UNK545C(BATTLE) = 1;
            BATTLE->unk4F08[0x552] = 0;
            if (BATTLE->unk4F08[0x551] == 1) {
                for (i = FIRST_ENEMY_UNIT, unit = &BATTLE->units[FIRST_ENEMY_UNIT]; i <= LAST_ENEMY_UNIT; i++, unit++) {
                    if (unit->unk00 == -1) {
                        continue;
                    }
                    if (unit->unk04 == getSpeciesGroupFirstId(unit->unk04)) {
                        break;
                    }
                    BATTLE->unk4F08[0x552]++;
                }
            }
            task->step = 3;
            /* fall through */
        case 3:
            if (BATTLE_UNK545C(BATTLE) < 0xd) {
                struct BattleBg *bg;

                bg = &BATTLE->unk10FC;
                if (BATTLE_UNK545C(BATTLE) == 0xc) {
                    queueDelayedSound(0x27, 0);
                    queueSlotSprite(0x165, 0xc0, 0x30, 3, 0, 0x30);
                    setSlotSpriteAnimation(0x30, 5);
                    setSlotSpritePriority(0x30, 1);
                    setSlotSpriteUnk29(0x30, 0x80);
                    showSlotSprite(0x30);
                    queueSlotSprite(0x165, 0xb8, 0x40, 3, 0, 0x31);
                    setSlotSpriteAnimation(0x31, 6);
                    setSlotSpritePriority(0x31, 1);
                    setSlotSpriteUnk29(0x31, 0x80);
                    showSlotSprite(0x31);
                }
                clearMainBgRect(1, 0, 0, 0x20, 0x20, 0);
                copy.bg        = 1;
                copy.unk2      = bg->unk218;
                copy.unk4      = 0xf;
                copy.x         = 0;
                copy.y         = 0xc - BATTLE_UNK545C(BATTLE);
                copy.srcX      = 0;
                copy.srcY      = 0;
                copy.width     = 0x20;
                copy.height    = BATTLE_UNK545C(BATTLE);
                copy.src       = bg->gfx.screen->data;
                copy.srcWidth  = 0x20;
                copy.srcHeight = 0x20;
                copyMainBgScreenAndFlush((u8 *) &copy);
                copy.bg        = 1;
                copy.unk2      = bg->unk218;
                copy.unk4      = 0xf;
                copy.x         = 0;
                copy.y         = 0xc;
                copy.srcX      = 0;
                copy.srcY      = 0x18 - BATTLE_UNK545C(BATTLE);
                copy.width     = 0x20;
                copy.height    = BATTLE_UNK545C(BATTLE);
                copy.src       = bg->gfx.screen->data;
                copy.srcWidth  = 0x20;
                copy.srcHeight = 0x20;
                copyMainBgScreenAndFlush((u8 *) &copy);
                BATTLE_UNK545C(BATTLE)++;
            } else {
                startMainBgEffectTask();
                setEffectTileOffset(0, 0);
                clearMainBgRect(0, 0, 0, 0x20, 0x20, 0);
                fillBattleRewardEnemyRates(BATTLE);
                task->step = 4;
            }
            break;
        case 4: {
            struct BattleUnit *unit;

            /* match depends on the block-local unit and the loop variables:
             * they give the original's registers. */
            index = 0;
            for (i = 0, unit = &BATTLE->units[FIRST_ENEMY_UNIT]; i < UNITS_PER_SIDE; i++, unit++) {
                if (unit->unk00 == -1) {
                    continue;
                }
                if (BATTLE->unk4F08[0x552] == index) {
                    for (bit = 0; bit < 5; bit++) {
                        if (unit->unk01 & (0x10 >> bit)) {
                            break;
                        }
                    }
                    break;
                }
                index = (index + 1) & 0xFF;
            }
            getChrPlacePosWithUnk18Offset((u16) bit, &xa, &ya);
            xa -= BATTLE_MAP_SCROLL.x[0].part.whole;
            ya -= BATTLE_MAP_SCROLL.y[0].part.whole;
            xa /= 8;
            ya /= 8;
            setEffectTileOffset((s16) (xa - 0x10), (s16) (ya - 0xc));
            runMoveScript(0x1ca);
            task->unk48 = 0x1e;
            task->step  = 5;
            break;
        }
        case 5:
            if (task->unk48 > 0) {
                task->unk48--;
                break;
            }
            queueSlotSprite(0x165, 0x78, 0xb0, 3, 0, 0x32);
            showSlotSprite(0x32);
            clearMainBattleChrFlags(BATTLE->unk4F08[0x552], 0x10);
            {
                struct BattleChr *chr;
                u16 value;

                chr             = (struct BattleChr *) getMainBattleChr(BATTLE->unk4F08[0x552]);
                BATTLE->unk545E = (u8) fadeInMainPalette((s16) ((chr->palette << 8) + 0xa00), 0x100, 0x7fff, 1, 1);
                index           = 0;
                /* match depends on initializing unit before the loop: it
                 * gives the original's registers. */
                unit = &BATTLE->units[FIRST_ENEMY_UNIT];
                for (i = 0; i < UNITS_PER_SIDE; i++, unit++) {
                    if (unit->unk00 == -1) {
                        continue;
                    }
                    if (BATTLE->unk4F08[0x552] == index) {
                        for (bit = 0; bit < 5; bit++) {
                            if (unit->unk01 & (0x10 >> bit)) {
                                break;
                            }
                        }
                        break;
                    }
                    index = (index + 1) & 0xFF;
                }
                if (isLocalBattle()) {
                    copyText((u16 *) getSpeciesShortName((s16) unit->unk04), text);
                } else {
                    copyText((u16 *) ((u8 *) findLinkPartyDigimon(unit->unk04) + 8), text);
                }
                BATTLE_UNK5460(BATTLE) = startMainSpriteTextTask(text, 0x10, 0x1d, 0, 0, 0, 1, 0);
                /* value = random 100..999? */
                j     = getRandom(10);
                i     = getRandom(9);
                value = (u16) (j + ((i + 1) * 100 + getRandom(10) * 10));
                showSpriteNumber((s16) value, 0x30, 0xab, 0);
            }
            queueDelayedSound(0x29, 0);
            task->unk48 = 0x3c;
            task->step  = 6;
            break;
        case 6:
            if (task->unk48 > 0) {
                u16 anim;

                if (task->unk48 == 0x3c) {
                    pauseMainPaletteEffects(BATTLE->unk545E);
                }
                task->unk48--;
                anim = (u16) (getRandom(9) + 1);
                if (anim == getSlotSpriteAnimation(0x2b)) {
                    anim = (u16) (anim + 1);
                }
                if (anim > 10) {
                    anim = 1;
                }
                setSlotSpriteAnimation(0x2b, anim);
                anim = (u16) (s32) getRandom(10);
                if (anim == getSlotSpriteAnimation(0x2c)) {
                    anim = (u16) (anim + 1);
                }
                if (anim > 10) {
                    anim = 0;
                }
                setSlotSpriteAnimation(0x2c, anim);
                anim = (u16) (s32) getRandom(10);
                if (anim == getSlotSpriteAnimation(0x2d)) {
                    anim = (u16) (anim + 1);
                }
                if (anim > 10) {
                    anim = 0;
                }
                setSlotSpriteAnimation(0x2d, anim);
                if (task->unk48 == 0) {
                    stopSound();
                }
                break;
            }
            resumeMainPaletteEffects(BATTLE->unk545E);
            if (isLocalBattle() && getEncounterBattleMode() == 1) {
                u16 value;
                u16 digit;

                /* match depends on using j for the leading count and index
                 * for the unit loop: they give the original's registers. */
                j = 0;
                for (index = 0, unit = &BATTLE->units[FIRST_ENEMY_UNIT]; index < UNITS_PER_SIDE; index++, unit++) {
                    if (unit->unk00 == -1) {
                        continue;
                    }
                    if (BATTLE->unk4F08[0x552] == j) {
                        break;
                    }
                    j = (j + 1) & 0xFF;
                }
                value = (u16) addSpeciesThirdCount(unit->unk04, BATTLE_UNIT_COUNT_VALUE(BATTLE, index));
                digit = value;
                if (value < 0x64) {
                    queueSlotSprite(0x165, 0x98, 0xa8, 3, 0, 0x33);
                    setSlotSpriteAnimation(0x33, 1);
                    showSlotSprite(0x33);
                    setSlotSpriteAnimation(0x32, 2);
                } else {
                    queueSlotSprite(0x165, 0xd0, 0xa8, 3, 0, 0x33);
                    setSlotSpriteAnimation(0x33, 3);
                    showSlotSprite(0x33);
                    setSlotSpriteAnimation(0x32, 4);
                }
                if (value >= 0x64) {
                    setSlotSpriteAnimation(0x2b, (u16) (value / 100));
                    digit %= 100;
                } else {
                    releaseSlotSprite(0x2b);
                }
                if (digit >= 0xa || value >= 0x64) {
                    setSlotSpriteAnimation(0x2c, (u16) (digit / 10));
                    digit = (u16) (digit % 10);
                } else {
                    releaseSlotSprite(0x2c);
                }
                setSlotSpriteAnimation(0x2d, digit);
            } else {
                setSlotSpriteAnimation(0x2b, 0xd);
                setSlotSpriteAnimation(0x2c, 0xd);
                setSlotSpriteAnimation(0x2d, 0xd);
                queueSlotSprite(0x165, 0x98, 0xa8, 3, 0, 0x33);
                setSlotSpriteAnimation(0x33, 1);
                showSlotSprite(0x33);
                setSlotSpriteAnimation(0x32, 2);
            }
            queueDelayedSound(0x2a, 0);
            task->step = 7;
            break;
        case 7:
            if (isMoveScriptDone() != 1) {
                break;
            }
            stopMainPaletteEffects(BATTLE->unk545E);
            freeMainSpriteText(BATTLE_UNK5460(BATTLE));
            for (i = 0; i < 3; i++) {
                releaseSlotSprite(i + 0x2b);
            }
            setMainBattleChrPriority(BATTLE->unk4F08[0x552], 3);
            BATTLE->unk4F08[0x552]++;
            if (BATTLE->unk4F08[0x553] <= BATTLE->unk4F08[0x552]) {
                stopMainBgEffectTask();
                for (i = 0x33; i >= 0x30; i--) {
                    releaseSlotSprite(i);
                }
                task->step = 9;
            } else {
                struct BattleUnit *unit;

                index = 0;
                for (i = 0, unit = &BATTLE->units[FIRST_ENEMY_UNIT]; i < UNITS_PER_SIDE; i++, unit++) {
                    if (unit->unk00 == -1) {
                        continue;
                    }
                    if (BATTLE->unk4F08[0x552] == index) {
                        for (bit = 0; bit < 5; bit++) {
                            if (unit->unk01 & (0x10 >> bit)) {
                                break;
                            }
                        }
                        break;
                    }
                    index = (index + 1) & 0xFF;
                }
                *(s32 *) (BATTLE->unk4568 + 4) = 0;
                *(s32 *) (BATTLE->unk4568 + 0) = *(s32 *) (BATTLE->unk4568 + 4);
                *(s16 *) (BATTLE->unk4568 + 2) = (s16) (data_ov002_02258a10[bit] - BATTLE_MAP_SCROLL.x[0].part.whole);
                *(s32 *) (BATTLE->unk4568 + 0) /= 10;
                *(s16 *) (BATTLE->unk4568 + 6) = (s16) (0x3c - BATTLE_MAP_SCROLL.y[0].part.whole);
                *(s32 *) (BATTLE->unk4568 + 4) /= 10;
                *(u16 *) (BATTLE->unk4568 + 8) = 0xa;
                BATTLE->unk4562                = 2;
                task->unk48                    = 0xa;
                task->step                     = 8;
            }
            break;
        case 8:
            task->unk48--;
            if (task->unk48 > 0) {
                break;
            }
            {
                struct BattleUnit *unit;

                index = 0;
                for (i = 0, unit = &BATTLE->units[FIRST_ENEMY_UNIT]; i < UNITS_PER_SIDE; i++, unit++) {
                    if (unit->unk00 == -1) {
                        continue;
                    }
                    if (BATTLE->unk4F08[0x552] == index) {
                        break;
                    }
                    index = (index + 1) & 0xFF;
                }
            }
            releaseSlotSprite(0x33);
            releaseSlotSprite(0x32);
            task->step = 4;
            break;
        case 9:
            if (BATTLE_UNK545C(BATTLE) < 0) {
                break;
            }
            {
                struct BattleBg *bg;

                bg = &BATTLE->unk10FC;
                clearMainBgRect(1, 0, 0, 0x20, 0x20, 0);
                if (BATTLE_UNK545C(BATTLE) >= 1) {
                    copy.bg        = 1;
                    copy.unk2      = bg->unk218;
                    copy.unk4      = 0xf;
                    copy.x         = 0;
                    copy.y         = 0xc - BATTLE_UNK545C(BATTLE);
                    copy.srcX      = 0;
                    copy.srcY      = 0;
                    copy.width     = 0x20;
                    copy.height    = BATTLE_UNK545C(BATTLE);
                    copy.src       = bg->gfx.screen->data;
                    copy.srcWidth  = 0x20;
                    copy.srcHeight = 0x20;
                    copyMainBgScreenAndFlush((u8 *) &copy);
                    copy.bg        = 1;
                    copy.unk2      = bg->unk218;
                    copy.unk4      = 0xf;
                    copy.x         = 0;
                    copy.y         = 0xc;
                    copy.srcX      = 0;
                    copy.srcY      = 0x18 - BATTLE_UNK545C(BATTLE);
                    copy.width     = 0x20;
                    copy.height    = BATTLE_UNK545C(BATTLE);
                    copy.src       = bg->gfx.screen->data;
                    copy.srcWidth  = 0x20;
                    copy.srcHeight = 0x20;
                    copyMainBgScreenAndFlush((u8 *) &copy);
                } else {
                    freeBattleBgGraphics(&bg->gfx);
                    popMainVramToMark(1, bg->unk218);
                    clearMainBgRect(0, 0, 0, 0x20, 0x20, 0);
                    setMainBgPriorities(1, 2, 0, 3);
                    setMainBattleChrsPriority(2);
                    task->step = 0xc;
                    if (task->step == 5) {
                        task->unk1E[0] = 6;
                    }
                }
            }
            BATTLE_UNK545C(BATTLE)--;
            break;
        case 10: {
            struct Turn *turn;
            s32 value;
            u16 digit;

            turn       = BATTLE->turns;
            task->turn = TURN_COUNT;
            index      = 0;
            for (i = 0; i < TURN_COUNT; i++, turn++) {
                for (j = 0; j < 3; j++) {
                    if (BATTLE->unitOrder[0][j] != -1 && turn->unit == BATTLE->unitOrder[0][j]) {
                        task->turn = i;
                        break;
                    }
                }
                if (task->turn != TURN_COUNT) {
                    break;
                }
                for (j = 0; j < 3; j++) {
                    if (BATTLE->unitOrder[1][j] != -1 && turn->unit == BATTLE->unitOrder[1][j]) {
                        task->turn = i;
                        break;
                    }
                }
                if (task->turn != TURN_COUNT) {
                    break;
                }
            }
            if (turn->unit <= LAST_ALLY_UNIT) {
                BATTLE->unk4562 = 0;
                BATTLE->unk4563 = 1;
            } else if (turn->unit >= FIRST_ENEMY_UNIT) {
                unit = &BATTLE->units[FIRST_ENEMY_UNIT];
                if (BATTLE->unk4F08[0x551] == 1) {
                    for (i = FIRST_ENEMY_UNIT; i <= LAST_ENEMY_UNIT; i++, unit++) {
                        if (unit->unk00 == -1) {
                            continue;
                        }
                        if (unit->unk04 != getSpeciesGroupFirstId(unit->unk04)) {
                            continue;
                        }
                        for (j = 0; j < 5; j++) {
                            if (unit->unk01 & (0x10 >> j)) {
                                getChrPlacePosWithUnk1COffset((u16) j, &x, &y);
                                break;
                            }
                        }
                        break;
                    }
                } else {
                    for (i = FIRST_ENEMY_UNIT; i <= LAST_ENEMY_UNIT; i++, unit++) {
                        if (unit->unk00 == -1) {
                            continue;
                        }
                        if (unit->unk00 != turn->unit) {
                            continue;
                        }
                        for (bit = 0; bit < 5; bit++) {
                            if (unit->unk01 & (0x10 >> bit)) {
                                getChrPlacePosWithUnk1COffset((u16) bit, &x, &y);
                                break;
                            }
                        }
                        break;
                    }
                }
                BATTLE_SCROLL->y.value      = 0;
                BATTLE_SCROLL->x.value      = BATTLE_SCROLL->y.value;
                BATTLE_SCROLL->x.part.whole = (s16) (x - 0x80);
                BATTLE_SCROLL->x.value -= BATTLE_MAP_SCROLL.x[0].value;
                BATTLE_SCROLL->x.value /= 22;
                BATTLE_SCROLL->y.part.whole = (s16) (y - 0x60);
                BATTLE_SCROLL->y.value -= BATTLE_MAP_SCROLL.y[0].value;
                BATTLE_SCROLL->y.value /= 22;
                BATTLE_SCROLL->frames = 0x16;
                BATTLE->unk4562       = 2;
            }
            task->step  = 0xb;
            task->unk48 = 0x14;
        }
            /* fall through */
        case 11:
            if (task->unk48 > 0) {
                task->unk48--;
            } else {
                task->phase = 2;
                task->step  = 0;
            }
            break;
        case 12:
            break;
    }

    switch (task->unk1E[0]) {
        case 0:
            BATTLE->unk545F[0]++;
            rotateSubBg3((s16) (0x500 - BATTLE->unk545F[0] * 0x20), (BATTLE->unk545F[0] * 0x10) & 0xFF);
            changeBattleSubBlendWeights((u32) BATTLE->unk545F[0] >> 1, 0);
            if (BATTLE->unk545F[0] == 0x20) {
                TASK_UNK4C(task) = 0x3c;
                task->step       = 2;
                task->unk1E[0]   = 1;
                rotateSubBg3(0x100, 0);
                setMainBgPriorities(0, 1, 2, 3);
                setMainBattleChrsPriority(1);
            }
            break;
        case 1:
            TASK_UNK4C(task)--;
            if (TASK_UNK4C(task) <= 0) {
                struct BattleBg *bg;

                bg = &BATTLE->bg[2];
                freeBattleBgGraphics(&bg->gfx);
                popSubVramToMark(2, bg->unk218);
                BATTLE_UNK545D(BATTLE) = 1;
                task->unk1E[0]         = 2;
            }
            break;
        case 2: {
            struct BattleBg *bg;

            bg = &BATTLE->bg[0];
            if (BATTLE_UNK545D(BATTLE) <= 9) {
                clearSubBgRect(0, 0, 0, 0x20, 0x20, 0);
                copy.bg        = 0;
                copy.unk2      = bg->unk218;
                copy.unk4      = 0;
                copy.x         = 0x17 - BATTLE_UNK545D(BATTLE);
                copy.y         = 0;
                copy.srcX      = 0;
                copy.srcY      = 0;
                copy.width     = BATTLE_UNK545D(BATTLE);
                copy.height    = 0x20;
                copy.src       = bg->gfx.screen->data;
                copy.srcWidth  = bg->gfx.screen->width / 8;
                copy.srcHeight = bg->gfx.screen->height / 8;
                copySubBgScreenAndFlush((u8 *) &copy);
                if (BATTLE_UNK545D(BATTLE) > 1) {
                    copy.bg        = 0;
                    copy.unk2      = bg->unk218;
                    copy.unk4      = 0;
                    copy.x         = 0x17;
                    copy.y         = 0;
                    copy.srcX      = 0x11 - (BATTLE_UNK545D(BATTLE) - 1);
                    copy.srcY      = 0;
                    copy.width     = BATTLE_UNK545D(BATTLE) - 1;
                    copy.height    = 0x20;
                    copy.src       = bg->gfx.screen->data;
                    copy.srcWidth  = bg->gfx.screen->width / 8;
                    copy.srcHeight = bg->gfx.screen->height / 8;
                    copySubBgScreenAndFlush((u8 *) &copy);
                }
                BATTLE_UNK545D(BATTLE)++;
            } else {
                freeBattleBgGraphics(&bg->gfx);
                popSubVramToMark(0, bg->unk218);
                BATTLE_UNK545D(BATTLE) = 1;
                task->unk1E[0]         = 3;
            }
            break;
        }
        case 3: {
            struct BattleBg *bg;

            bg = &BATTLE->bg[1];
            if (BATTLE_UNK545D(BATTLE) <= 4) {
                clearSubBgRect(1, 0, 0, 0x20, 0x20, 0);
                copy.bg        = 1;
                copy.unk2      = bg->unk218;
                copy.unk4      = 1;
                copy.x         = 0;
                copy.y         = 0x14 - BATTLE_UNK545D(BATTLE);
                copy.srcX      = 0;
                copy.srcY      = 0;
                copy.width     = 0x20;
                copy.height    = BATTLE_UNK545D(BATTLE);
                copy.src       = bg->gfx.screen->data;
                copy.srcWidth  = bg->gfx.screen->width / 8;
                copy.srcHeight = bg->gfx.screen->height / 8;
                copySubBgScreenAndFlush((u8 *) &copy);
                copy.bg        = 1;
                copy.unk2      = bg->unk218;
                copy.unk4      = 1;
                copy.x         = 0;
                copy.y         = 0x14;
                copy.srcX      = 0;
                copy.srcY      = 8 - BATTLE_UNK545D(BATTLE);
                copy.width     = 0x20;
                copy.height    = BATTLE_UNK545D(BATTLE);
                copy.src       = bg->gfx.screen->data;
                copy.srcWidth  = bg->gfx.screen->width / 8;
                copy.srcHeight = bg->gfx.screen->height / 8;
                copySubBgScreenAndFlush((u8 *) &copy);
                BATTLE_UNK545D(BATTLE)++;
            } else {
                freeBattleBgGraphics(&bg->gfx);
                popSubVramToMark(1, bg->unk218);
                BATTLE->unk545F[0] = 0;
                task->unk1E[0]     = 4;
            }
            break;
        }
        case 4:
            BATTLE->unk545F[0]++;
            rotateSubBg3((s16) (0x100 + BATTLE->unk545F[0] * 0x40), (0 - BATTLE->unk545F[0] * 0x10) & 0xFF);
            if (BATTLE->unk545F[0] == 0x40) {
                freeBattleBgGraphics(&BATTLE->bg[3].gfx);
                clearSubBgRect(3, 0, 0, 0x20, 0x20, 0);
                rotateSubBg3(0x100, 0);
                setBattleSubBg3Setup(3, 0);
                disableBattleSubBlend();
                if (task->step == 0xc) {
                    task->unk1E[0] = 6;
                } else {
                    task->unk1E[0] = 5;
                }
            } else {
                changeBattleSubBlendWeights(0x10 - ((u32) BATTLE->unk545F[0] >> 2), 0x10);
            }
            break;
        case 5:
            if (task->step == 0xc) {
                task->unk1E[0] = 6;
            }
            break;
        case 6: {
            u16 delay;

            showSlotSprite(0x80);
            dx1.value      = 0;
            dx1.part.whole = 8;
            dy1.value      = 0;
            moveSlotSprite(0, 0x80, dx1, dy1, 0xe, 0);
            dy2.value      = 0;
            dy2.part.whole = 4;
            dx2.value      = 0;
            delay          = 0;
            for (i = 0; i < 5; i++) {
                frames = (u16) _s32_div_f((data_ov002_02258a34 + 1)[i], dy2.part.whole);
                setupBattlePanel((u8) i, 0, 0);
                moveBattlePanel(0, (u8) i, dx2, dy2, frames, delay);
                queueDelayedSound(0x2c, (u16) (delay + frames));
                delay = (u16) (delay + frames / 2);
            }
            TASK_UNK4C(task) = delay;
            {
                struct BattleBg *bg;

                bg = &BATTLE->bg[3];
                loadBattleBgGraphics(data_ov002_02259d34[getBattleBgId()], &bg->gfx);
                bg->unk218 = (u16) loadSubBgChars(3, -1, bg->gfx.chars);
                loadSubPalette(0x30, 0x30, (s32) bg->gfx.palette->pRawData);
            }
            BATTLE_UNK545D(BATTLE) = 1;
            task->unk1E[0]         = 7;
        } break;
        case 7:
            TASK_UNK4C(task)--;
            if (TASK_UNK4C(task) <= 0) {
                case7Dy.value      = 0;
                case7Dy.part.whole = 4;
                case7Dx.value      = 0;
                frames             = (u16) _s32_div_f(data_ov002_02258a34[0] - data_ov002_02258a34[1], case7Dy.part.whole);
                moveBattlePanel(0, 0, case7Dx, case7Dy, frames, 0);
                TASK_UNK4C(task) = frames;
                task->unk1E[0]   = 8;
            }
            {
                struct BattleBg *bg;

                bg = &BATTLE->bg[3];
                if (BATTLE_UNK545D(BATTLE) <= 9) {
                    clearSubBgRect(3, 0, 0, 0x20, 0x20, 0);
                    copy.bg        = 3;
                    copy.unk2      = bg->unk218;
                    copy.unk4      = 3;
                    copy.x         = 0x17 - BATTLE_UNK545D(BATTLE);
                    copy.y         = 0;
                    copy.srcX      = 0;
                    copy.srcY      = 0;
                    copy.width     = BATTLE_UNK545D(BATTLE);
                    copy.height    = 0x20;
                    copy.src       = bg->gfx.screen->data;
                    copy.srcWidth  = bg->gfx.screen->width / 8;
                    copy.srcHeight = bg->gfx.screen->height / 8;
                    copySubBgScreenAndFlush((u8 *) &copy);
                    if (BATTLE_UNK545D(BATTLE) > 1) {
                        copy.bg        = 3;
                        copy.unk2      = bg->unk218;
                        copy.unk4      = 3;
                        copy.x         = 0x17;
                        copy.y         = 0;
                        copy.srcX      = 0x11 - (BATTLE_UNK545D(BATTLE) - 1);
                        copy.srcY      = 0;
                        copy.width     = BATTLE_UNK545D(BATTLE) - 1;
                        copy.height    = 0x20;
                        copy.src       = bg->gfx.screen->data;
                        copy.srcWidth  = bg->gfx.screen->width / 8;
                        copy.srcHeight = bg->gfx.screen->height / 8;
                        copySubBgScreenAndFlush((u8 *) &copy);
                    }
                    BATTLE_UNK545D(BATTLE)++;
                } else if (BATTLE_UNK545D(BATTLE) == 0xa) {
                    freeBattleBgGraphics(&bg->gfx);
                    initBattlePanelDisplay();
                    {
                        struct BattleUnit *unit;

                        j = 0;
                        for (i = FIRST_ENEMY_UNIT, unit = &BATTLE->units[FIRST_ENEMY_UNIT]; i < BATTLE_UNIT_COUNT;
                             i++, unit++) {
                            if (unit->unk00 != -1) {
                                showSlotSprite(j + 0x90);
                                j = (j + 1) & 0xFF;
                            }
                        }
                    }
                    BATTLE_UNK545D(BATTLE)++;
                }
            }
            break;
        case 8:
            TASK_UNK4C(task)--;
            if (TASK_UNK4C(task) > 0) {
                break;
            }
            setupFirstBattlePanel(0, -0x10);
            /* match depends on assigning dx before dy: it gives the original's
             * instruction order. */
            phase1Dx.value = 0;
            phase1Dy.value = 0x80000;
            moveFirstBattlePanel(2, phase1Dx, phase1Dy, 0x16, 0);
            queueSlotSprite(0x163, -0x60, 0xc0, 0xf, 0, 0x1d);
            showSlotSprite(0x1d);
            phase2Dx.value = 0x80000;
            phase2Dy.value = 0;
            moveSlotSprite(0, 0x1d, phase2Dx, phase2Dy, 0xc, 0);
            queueDelayedSound(0xe, 0);
            queueDelayedSound(0x2c, 0x14);
            for (i = 4; i >= 0; i--) {
                closeUnitPanel((u8) i);
            }
            {
                u8 panel;
                s32 turnIndex;
                u16 delay;

                panel     = 0;
                turnIndex = 0;
                delay     = 1;
                /* match depends on j and bit being the shared loop variables
                 * here: they give the original's registers. */
                while (turnIndex < TURN_COUNT) {
                    for (j = 3; j < 6; j++) {
                        if (BATTLE->turns[turnIndex].unit == BATTLE->unitOrder[0][j]) {
                            break;
                        }
                    }
                    if (j == 6) {
                        break;
                    }
                    turnIndex++;
                }
                turnIndex++;
                for (; turnIndex < TURN_COUNT; turnIndex++) {
                    for (bit = 3; bit < 6; bit++) {
                        if (BATTLE->turns[turnIndex].unit == BATTLE->unitOrder[0][bit]) {
                            break;
                        }
                    }
                    if (bit < 6) {
                        continue;
                    }
                    x = data_ov002_02258b28[panel][0];
                    y = data_ov002_02258b28[panel][1];
                    setUnitPanelUnit(panel, BATTLE->turns[turnIndex].unit);
                    setupBattlePanel(panel, x, y);
                    panelDy.value      = 0;
                    panelDy.part.whole = 4;
                    panelDx.value      = 0;
                    frames             = (u16) _s32_div_f(data_ov002_02258a34[panel + 1] - y, panelDy.part.whole);
                    moveBattlePanel(0, panel, panelDx, panelDy, frames, delay);
                    queueDelayedSound(0x2c, (u16) (delay + frames));
                    delay = (u16) (delay + frames / 2);
                    panel++;
                    if (panel == 5) {
                        break;
                    }
                }
                task->step     = 0xa;
                task->unk1E[0] = 9;
            }
            break;
        case 9:
            break;
    }
}

/* Starts a link battle's exchange of the random numbers table and waits for
 * the other DS's table, or moves a local battle straight on. */
void exchangeBattleRandomTable(struct BattleTask *task) {
    s32 i;

    switch (task->step) {
        case 0:
            BATTLE->randomIndex = 0;
            if (isLocalBattle() || BATTLE->unk6C44[0x384] == 0) {
                for (i = 0; i < BATTLE_RANDOM_COUNT; i++) {
                    BATTLE->randomTable[i] = getRandom(0xFFFF);
                }
            }
            if (isLocalBattle()) {
                task->phase = 3;
                return;
            }
            if (BATTLE->unk6C44[0x384] == 0) {
                task->unk2A    = 1;
                task->received = 0;
                task->step++;
                return;
            }
            task->step++;
            if ((u8) task->received != 1) {
                task->received = 0;
            }
            break;
        case 1:
            if (BATTLE->unk6C44[0x384] == 0) {
                if (BATTLE->unk6FCC[0] != 2) {
                    return;
                }
                if (BATTLE->unk6FCC[1] == 1) {
                    task->received = 0;
                    task->phase    = 3;
                }
            } else {
                if (BATTLE->unk6FCC[0] != 2) {
                    return;
                }
                if (BATTLE->unk6FCB == 1) {
                    task->received = 0;
                    task->phase    = 3;
                }
            }
            break;
    }
}

/* The overlay 2 data object sections, in mwccarm's section order. */
u8 data_ov002_0225a7b0[5];
s16 data_ov002_0225a7b8[4][2];
struct UnitPanel data_ov002_0225a7c8;
struct UnitPanel data_ov002_0225a9e8[5];

struct TouchRect data_ov002_02258c64[3] = {
    {104, 136, 151, 184},
    {152, 136, 199, 184},
    {200, 136, 247, 184},
};
struct TouchRect data_ov002_02258c7c[5] = {
    {8, 80, 55, 128}, {56, 80, 103, 128}, {104, 80, 151, 128}, {152, 80, 199, 128}, {200, 80, 247, 128},
};
struct WindowLayout data_ov002_02258ca4 = {
    3, 21, {128, 0, 0, 0, 65535, 2, 0, 0, 25, 2, 0, 0, (void *) 0xffffffffu, (void *) 0xffffffffu, 0, 0}};
struct WindowLayout data_ov002_02258cd0 = {
    0, 0, {1, 3, 0, 0, 65535, 1, 0, 0, 9, 2, 0, 0, (void *) 0xffffffffu, (void *) 0xffffffffu, 0, 0}};
