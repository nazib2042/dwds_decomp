#define BATTLE_UNIT_PANEL_DRAW_SOURCE
#include "battle/unit_panel_draw.h"

#undef BATTLE_UNIT_PANEL_DRAW_SOURCE
#include "battle/battle_state.h"
#include "battle/exp_level_up.h"
#include "battle/link_party.h"
/* sprite_slots.h declares queueSlotSprite's id and palette s16; its definition
 * reads them as the u16 the callers widen to. */
#define queueSlotSprite queueSlotSprite_s16
#include "battle/sprite_slots.h"
#undef queueSlotSprite
#include "battle/unit_panels.h"
#include "engine/data.h"
#include "engine/digimon/game_data.h"
#include "engine/palette/palette_fade.h"
#include "engine/palette/palette_upload.h"
#include "engine/text/print_text.h"
#include "engine/text/text_banks.h"
#include "engine/text/text_object.h"
#include "engine/ui/gauge.h"

/* match depends on u16 sprite ids and palettes: the callers widen them from
 * int, as sprite_slots.h's s16 declaration would sign-extend them instead. */
s32 queueSlotSprite(u16 spriteId, s16 x, s16 y, u16 palette, u16 unk12, s32 handle);

/* match depends on the u16 return type: display_modes.h declares it s32, which
 * would truncate each caller's id. */
u16 getSpeciesUnkC(s32 species);

/* text_object.h does not declare drawTextCanvasSprites yet. */
void drawTextCanvasSprites(void *picture, s16 x, s16 y);

/* Sets up the panel's number sprites with the given number of digits. The
 * second is left only for the panels with one number. */
void initUnitPanelNumbers(struct UnitPanel *panel, s32 digits) {
    struct NumberSprite *number;

    number          = &panel->numbers[0];
    number->unk00   = 0;
    number->unk01   = 4;
    number->unk02   = 0xFFFF;
    number->palette = 1;
    number->unk05   = 0;
    number->digits  = digits;
    number->value   = 0;
    number->unk0C   = 0;
    number->unk10   = 1;
    number->unk14   = 0;
    number->unk16   = 0;
    initNumberSprite(number);
    if (panel->flags & UNIT_PANEL_ONE_NUMBER) {
        return;
    }
    number          = &panel->numbers[1];
    number->unk00   = 1;
    number->unk01   = 4;
    number->unk02   = 0xFFFF;
    number->palette = 1;
    number->unk05   = 0;
    number->digits  = digits;
    number->value   = 0;
    number->unk0C   = 0;
    number->unk10   = 1;
    number->unk14   = 0;
    number->unk16   = 0;
    initNumberSprite(number);
}

/* Frees the sprite VRAM of the panel's numbers. */
void freeUnitPanelNumbers(struct UnitPanel *panel) {
    if (!(panel->flags & UNIT_PANEL_ONE_NUMBER)) {
        freeNumberTiles(&panel->numbers[1]);
    }
    freeNumberTiles(&panel->numbers[0]);
}

/* Sets the panel's positions to the origin and its position to (x, y), shifted
 * up for the panels of the later layouts. */
void initUnitPanelPosition(struct UnitPanel *panel, s16 x, s16 y) {
    s32 offset;

    /* match depends on the chained assignments: the rightmost field stores the
     * zero that the left one reads back. */
    panel->pos.x.value = panel->pos.y.value = 0;
    panel->unk1D8.x.value = panel->unk1D8.y.value = 0;
    panel->numberPos0.x.value = panel->numberPos1.y.value = 0;
    panel->unk1E8.x.value = panel->numberPos1.y.value = 0;
    panel->numberPos1.x.value = panel->numberPos1.y.value = 0;
    panel->spritePos1.x.value = panel->spritePos1.y.value = 0;
    panel->spritePos2.x.value = panel->spritePos2.y.value = 0;
    panel->textPos.x.value = panel->textPos.y.value = 0;
    panel->unk210.x.value = panel->unk210.y.value = 0;
    if (panel->unk4 == 1 || panel->unk4 == 2) {
        offset = 0;
    } else if (panel->unk4 == 3 || panel->unk4 == 4) {
        offset = -0x30;
    }
    /* match depends on the offset being left unset for the other layouts: the
     * original keeps whatever the register holds. */
    panel->pos.x.part.whole = x + offset;
    panel->pos.y.part.whole = y;
}

/* Hands the unit to a free panel slot. */
void bindUnitPanel(s8 unit) {
    struct UnitPanel *panel = &UNIT_PANELS[allocUnitPanelSlot(unit)];

    panel->unit       = unit;
    panel->sprites[1] = 0xFF;
}

/* Shows the unit's panel at (x, y): picks its sprite and number of digits,
 * sets up its two numbers, its three sprites and its text. */
void showUnitPanelAt(s8 unit, s16 x, s16 y) {
    s32 digits;
    s32 kind;
    s32 spriteId;
    struct UnitStatus *status;
    struct UnitPanel *panel;
    s32 index;
    s32 palette;
    BOOL oneNumber;
    u16 animation;
    u16 speciesSprite;
    u16 text[10];
    struct Digimon *digimon;
    struct EnemyData *enemy;
    s32 offsetX;
    s32 offsetY;

    index             = findUnitPanel(unit);
    panel             = &UNIT_PANELS[index];
    status            = &UNIT_STATUS[panel->unit];
    palette           = index + 5;
    panel->timer      = 0;
    panel->flags      = 0;
    panel->sprites[0] = palette;
    if (panel->sprites[0] != 0xFF) {
        releaseSlotSprite(panel->sprites[0]);
    }
    if (panel->unit <= 5) {
        spriteId      = 0x151;
        digimon       = getDigimon(status->unk14);
        speciesSprite = getSpeciesUnkC(digimon->species);
        animation     = digimon->unk1A;
        kind          = 1;
        digits        = 4;
        oneNumber     = FALSE;
    } else if (!(getBattleFlags() & BATTLE_FLAG_LINK)) {
        kind = getSpeciesGroupCount(status->unk14);
        if (kind == 2) {
            spriteId = 0x153;
            digits   = 0xA;
        } else if (kind == 3) {
            spriteId = 0x154;
            digits   = 0x10;
        } else if (kind == 4) {
            spriteId = 0x155;
            digits   = 0x16;
        } else if (kind == 5) {
            spriteId = 0x156;
            digits   = 0x1C;
        } else {
            spriteId = 0x152;
            digits   = 4;
            kind     = 1;
        }
        enemy = getEnemyData(status->unk14);
        /* The enemy record's id at 0 is a halfword. */
        speciesSprite = getSpeciesUnkC(*(u16 *) enemy);
        animation     = enemy->unk03;
        oneNumber     = TRUE;
    } else {
        spriteId      = 0x152;
        digimon       = findLinkPartyDigimon(status->unk14);
        speciesSprite = getSpeciesUnkC(digimon->species);
        animation     = digimon->unk1A;
        kind          = 1;
        oneNumber     = TRUE;
        digits        = 4;
    }
    panel->unk4 = kind;
    initUnitPanelPosition(panel, x, y);
    queueSlotSprite(spriteId, panel->pos.x.part.whole, panel->pos.y.part.whole, 2, 0, panel->sprites[0]);
    showSlotSprite(panel->sprites[0]);
    if (oneNumber == TRUE) {
        panel->flags |= UNIT_PANEL_ONE_NUMBER;
    }
    initUnitPanelNumbers(panel, digits);
    /* match depends on the explicit layout if-chains: some layouts share their
     * offsets, but the original still compares each kind. */
    if (panel->unk4 == 1) {
        offsetX = 0x10;
        offsetY = -0x10;
    } else if (panel->unk4 == 2) {
        offsetX = 0x10;
        offsetY = -0x10;
    } else if (panel->unk4 == 3) {
        offsetX = 0x10;
        offsetY = -0x10;
    } else if (panel->unk4 == 4) {
        offsetX = 0x10;
        offsetY = -0x10;
    } else {
        offsetX = 0x10;
        offsetY = -0x10;
    }
    panel->numberPos0.x.part.whole = panel->pos.x.part.whole + offsetX;
    panel->numberPos0.y.part.whole = panel->pos.y.part.whole + offsetY;
    panel->numbers[0].value        = status->shown0;
    panel->numbers[0].unk0C        = status->unk6;
    panel->numbers[0].unk10        = status->unk6;
    panel->numbers[0].x            = panel->numberPos0.x.part.whole;
    panel->numbers[0].y            = panel->numberPos0.y.part.whole;
    redrawNumberSprites(&panel->numbers[0]);
    if (panel->unit <= 5) {
        if (panel->unk4 == 1) {
            offsetX = 0x10;
            offsetY = -8;
        } else if (panel->unk4 == 2) {
            offsetX = 0;
            offsetY = 0;
        } else if (panel->unk4 == 3) {
            offsetX = 0;
            offsetY = 0;
        } else if (panel->unk4 == 4) {
            offsetX = 0;
            offsetY = 0;
        } else {
            offsetX = 0;
            offsetY = 0;
        }
        panel->numberPos1.x.part.whole = panel->pos.x.part.whole + offsetX;
        panel->numberPos1.y.part.whole = panel->pos.y.part.whole + offsetY;
        panel->numbers[1].value        = status->shown1;
        panel->numbers[1].unk0C        = status->unkC;
        panel->numbers[1].unk10        = status->unkC;
        panel->numbers[1].x            = panel->numberPos1.x.part.whole;
        panel->numbers[1].y            = panel->numberPos1.y.part.whole;
        redrawNumberSprites(&panel->numbers[1]);
    }
    panel->sprites[1] = index + 0x15;
    if (panel->unk4 == 1) {
        offsetX = 0;
        offsetY = -0x18;
    } else if (panel->unk4 == 2) {
        offsetX = 0x10;
        offsetY = -0x18;
    } else if (panel->unk4 == 3) {
        offsetX = 0x28;
        offsetY = -0x18;
    } else if (panel->unk4 == 4) {
        offsetX = 0x40;
        offsetY = -0x18;
    } else {
        offsetX = 0x58;
        offsetY = -0x18;
    }
    panel->spritePos1.x.part.whole = panel->pos.x.part.whole + offsetX;
    panel->spritePos1.y.part.whole = panel->pos.y.part.whole + offsetY;
    queueSlotSprite(0x157, panel->spritePos1.x.part.whole, panel->spritePos1.y.part.whole, 4, 0, panel->sprites[1]);
    showSlotSprite(panel->sprites[1]);
    if (status->unk10 == 0xFF) {
        setSlotSpriteAnimation(panel->sprites[1], animation);
    } else {
        setSlotSpriteAnimation(panel->sprites[1], status->unk10 + 9);
    }
    panel->sprites[2] = index + 0xD;
    if (panel->unk4 == 1) {
        offsetX = 0x10;
        offsetY = -0x30;
    } else if (panel->unk4 == 2) {
        offsetX = 0x20;
        offsetY = -0x30;
    } else if (panel->unk4 == 3) {
        offsetX = 0x38;
        offsetY = -0x30;
    } else if (panel->unk4 == 4) {
        offsetX = 0x50;
        offsetY = -0x30;
    } else {
        offsetX = 0x68;
        offsetY = -0x30;
    }
    panel->spritePos2.x.part.whole = panel->pos.x.part.whole + offsetX;
    panel->spritePos2.y.part.whole = panel->pos.y.part.whole + offsetY;
    queueSlotSprite(speciesSprite, panel->spritePos2.x.part.whole, panel->spritePos2.y.part.whole, palette, 0,
                    panel->sprites[2]);
    showSlotSprite(panel->sprites[2]);
    if (status->unk2 <= 0) {
        panel->flags |= UNIT_PANEL_TIMER;
        panel->timer = 3;
    }
    /* match depends on reading the byte at 0x12: data.h declares unk12 a u16. */
    formatNumber(((u8 *) status)[0x12], 2, text, 0);
    text[2] = 0xFFFF;
    if (panel->unk4 == 1) {
        offsetX = 6;
        offsetY = -0x18;
    } else if (panel->unk4 == 2) {
        offsetX = 0x16;
        offsetY = -0x18;
    } else if (panel->unk4 == 3) {
        offsetX = 0x2E;
        offsetY = -0x18;
    } else if (panel->unk4 == 4) {
        offsetX = 0x46;
        offsetY = -0x18;
    } else {
        offsetX = 0x5E;
        offsetY = -0x18;
    }
    panel->textPos.x.part.whole = panel->pos.x.part.whole + offsetX;
    panel->textPos.y.part.whole = panel->pos.y.part.whole + offsetY;
    printRawText(&panel->text, text);
    drawTextCanvasSprites(&panel->text, panel->textPos.x.part.whole, panel->textPos.y.part.whole);
    panel->flags |= UNIT_PANEL_USED | UNIT_PANEL_SKIP_DRAW;
}

/* Takes the unit's panel off the screen and frees what it uses. */
void hideUnitPanel(s8 unit) {
    s32 index               = findUnitPanel(unit);
    struct UnitPanel *panel = &UNIT_PANELS[index];

    if (!(panel->flags & UNIT_PANEL_USED)) {
        return;
    }
    releaseSlotSprite(panel->sprites[2]);
    releaseSlotSprite(panel->sprites[1]);
    releaseSlotSprite(panel->sprites[0]);
    freeUnitPanelNumbers(panel);
    panel->flags &= ~UNIT_PANEL_USED;
    freeUnitPanelSlot(unit);
}

/* Sets up the panel's sprites' and text's positions around its position at
 * (x, y), for its layout. */
void layoutUnitPanelAt(s8 unit, s16 x, s16 y) {
    struct UnitPanel *panel = &UNIT_PANELS[findUnitPanel(unit)];
    s32 offsetX;
    s32 offsetY;

    /* match depends on the chained assignments: the rightmost field stores the
     * zero that the left one reads back. */
    panel->pos.x.value = panel->pos.y.value = 0;
    panel->unk1D8.x.value = panel->unk1D8.y.value = 0;
    panel->numberPos0.x.value = panel->numberPos1.y.value = 0;
    panel->unk1E8.x.value = panel->numberPos1.y.value = 0;
    panel->numberPos1.x.value = panel->numberPos1.y.value = 0;
    panel->spritePos1.x.value = panel->spritePos1.y.value = 0;
    panel->spritePos2.x.value = panel->spritePos2.y.value = 0;
    panel->textPos.x.value = panel->textPos.y.value = 0;
    panel->unk210.x.value = panel->unk210.y.value = 0;
    panel->pos.x.part.whole                       = x;
    panel->pos.y.part.whole                       = y;
    setSlotSpritePosition(panel->sprites[0], panel->pos.x.part.whole, panel->pos.y.part.whole);
    /* match depends on the explicit layout if-chains: some layouts share their
     * offsets, but the original still compares each kind. */
    if (panel->unk4 == 1) {
        offsetX = 0x10;
        offsetY = -0x10;
    } else if (panel->unk4 == 2) {
        offsetX = 0x10;
        offsetY = -0x10;
    } else if (panel->unk4 == 3) {
        offsetX = 0x10;
        offsetY = -0x10;
    } else if (panel->unk4 == 4) {
        offsetX = 0x10;
        offsetY = -0x10;
    } else {
        offsetX = 0x10;
        offsetY = -0x10;
    }
    panel->numberPos0.x.part.whole = panel->pos.x.part.whole + offsetX;
    panel->numberPos0.y.part.whole = panel->pos.y.part.whole + offsetY;
    setNumberPosition(&panel->numbers[0], panel->numberPos0.x.part.whole, panel->numberPos0.y.part.whole);
    if (panel->unit <= 5) {
        if (panel->unk4 == 1) {
            offsetX = 0x10;
            offsetY = -8;
        } else if (panel->unk4 == 2) {
            offsetX = 0;
            offsetY = 0;
        } else if (panel->unk4 == 3) {
            offsetX = 0;
            offsetY = 0;
        } else if (panel->unk4 == 4) {
            offsetX = 0;
            offsetY = 0;
        } else {
            offsetX = 0;
            offsetY = 0;
        }
        panel->numberPos1.x.part.whole = panel->pos.x.part.whole + offsetX;
        panel->numberPos1.y.part.whole = panel->pos.y.part.whole + offsetY;
        setNumberPosition(&panel->numbers[1], panel->numberPos1.x.part.whole, panel->numberPos1.y.part.whole);
    }
    if (panel->unk4 == 1) {
        offsetX = 0;
        offsetY = -0x18;
    } else if (panel->unk4 == 2) {
        offsetX = 0x10;
        offsetY = -0x18;
    } else if (panel->unk4 == 3) {
        offsetX = 0x28;
        offsetY = -0x18;
    } else if (panel->unk4 == 4) {
        offsetX = 0x40;
        offsetY = -0x18;
    } else {
        offsetX = 0x58;
        offsetY = -0x18;
    }
    panel->spritePos1.x.part.whole = panel->pos.x.part.whole + offsetX;
    panel->spritePos1.y.part.whole = panel->pos.y.part.whole + offsetY;
    setSlotSpritePosition(panel->sprites[1], panel->spritePos1.x.part.whole, panel->spritePos1.y.part.whole);
    if (panel->unk4 == 1) {
        offsetX = 0x10;
        offsetY = -0x30;
    } else if (panel->unk4 == 2) {
        offsetX = 0x20;
        offsetY = -0x30;
    } else if (panel->unk4 == 3) {
        offsetX = 0x38;
        offsetY = -0x30;
    } else if (panel->unk4 == 4) {
        offsetX = 0x50;
        offsetY = -0x30;
    } else {
        offsetX = 0x68;
        offsetY = -0x30;
    }
    panel->spritePos2.x.part.whole = panel->pos.x.part.whole + offsetX;
    panel->spritePos2.y.part.whole = panel->pos.y.part.whole + offsetY;
    setSlotSpritePosition(panel->sprites[2], panel->spritePos2.x.part.whole, panel->spritePos2.y.part.whole);
    if (panel->unk4 == 1) {
        offsetX = 6;
        offsetY = -0x18;
    } else if (panel->unk4 == 2) {
        offsetX = 0x16;
        offsetY = -0x18;
    } else if (panel->unk4 == 3) {
        offsetX = 0x2E;
        offsetY = -0x18;
    } else if (panel->unk4 == 4) {
        offsetX = 0x46;
        offsetY = -0x18;
    } else {
        offsetX = 0x5E;
        offsetY = -0x18;
    }
    panel->textPos.x.part.whole = panel->pos.x.part.whole + offsetX;
    panel->textPos.y.part.whole = panel->pos.y.part.whole + offsetY;
    repositionTextCanvasSprites(&panel->text, panel->textPos.x.part.whole, panel->textPos.y.part.whole);
}

/* Moves the unit's panel by (dx, dy) a frame after delay frames, for the given
 * number of frames, closing it when it stops if closeAfterMove is 1. */
void startUnitPanelMove(s32 closeAfterMove, s8 unit, union Fixed16 dx, union Fixed16 dy, u16 frames, u16 delay) {
    struct UnitPanel *panel = &UNIT_PANELS[findUnitPanel(unit)];

    panel->velocity.x = dx;
    panel->velocity.y = dy;
    panel->moveFrames = frames;
    panel->moveDelay  = delay;
    panel->flags |= UNIT_PANEL_MOVING;
    if (closeAfterMove == 1) {
        panel->flags |= UNIT_PANEL_CLOSE_AFTER_MOVE;
    }
}

/* Whether the unit's panel is not moving. */
s32 isUnitPanelStill(s8 unit) {
    if (!(UNIT_PANELS[findUnitPanel(unit)].flags & UNIT_PANEL_MOVING)) {
        return 1;
    }
    return 0;
}

/* Sets the priority of the unit's panel and marks it changed. match depends on
 * the u16 parameter: it stores value without narrowing, while the header keeps
 * s32 for the callers that pass a whole word. */
void applyUnitPanelPriority(s8 unit, u16 value) {
    struct UnitPanel *panel = &UNIT_PANELS[findUnitPanel(unit)];

    setSlotSpritePriority(panel->sprites[0], value);
    panel->numbers[0].unk14 = value;
    panel->numbers[1].unk14 = value;
    setSlotSpritePriority(panel->sprites[1], value);
    setSlotSpritePriority(panel->sprites[2], value);
    panel->text.unk26 = value;
    panel->flags |= UNIT_PANEL_MARK_CHANGED;
}

/* Sets up the unit's status for the Digimon id, with its maximum HP and MP. */
void initUnitPanelStatus(s8 unit, s32 id, s16 maxHp, s16 maxMp) {
    struct UnitStatus *status;
    struct Digimon *digimon;

    status             = &UNIT_STATUS[unit];
    digimon            = getDigimon(id);
    status->unk0       = maxHp;
    status->shown0     = maxHp;
    status->unk2       = digimon->hp;
    status->unk6       = digimon->maxHp;
    status->shown1     = maxMp;
    status->unk8       = digimon->mp;
    status->unkC       = digimon->maxMp;
    status->shownUnk10 = 0xFF;
    status->unk10      = 0xFF;
    /* match depends on writing the byte at 0x12: data.h declares unk12 a u16. */
    ((u8 *) status)[0x12] = digimon->level;
    status->unk14         = id;
    if (status->shown0 == status->unk2) {
        status->rollFrames0 = 0;
    } else {
        status->rollFrames0      = 30;
        status->roll0.value      = 0;
        status->roll0.part.whole = status->shown0;
        /* match depends on the Fixed16 whole part set before the division. */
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

/* The OBJ palette of the unit's panel: 5 on, one per panel. */
u8 getUnitPanelPalette(s8 unit) {
    return findUnitPanel(unit) + 5;
}

/* Hands the unit to the first free panel slot and returns it, or -1. */
s32 allocUnitPanelSlot(s8 unit) {
    s8 i;

    for (i = 0; i < UNIT_PANEL_COUNT; i++) {
        if (PANEL_UNITS[i] == -1) {
            PANEL_UNITS[i] = unit;
            return i;
        }
    }
    return -1;
}

/* Frees the unit's panel slot and returns whether it had one. */
s32 freeUnitPanelSlot(s8 unit) {
    s8 i;

    for (i = 0; i < UNIT_PANEL_COUNT; i++) {
        if (PANEL_UNITS[i] == unit) {
            PANEL_UNITS[i] = -1;
            return 1;
        }
    }
    return 0;
}

/* The index of the unit's panel, or -1. */
s32 findUnitPanel(s8 unit) {
    s8 i;

    for (i = 0; i < UNIT_PANEL_COUNT; i++) {
        if (PANEL_UNITS[i] == unit) {
            return i;
        }
    }
    return -1;
}

/* Redraws the unit's panel: its numbers, text and sprite animation. */
void redrawUnitPanel(s8 unit) {
    struct UnitPanel *panel   = &UNIT_PANELS[findUnitPanel(unit)];
    struct UnitStatus *status = &UNIT_STATUS[panel->unit];
    struct Digimon *digimon;
    struct EnemyData *enemy;
    u16 text[10];
    u8 animation;

    if (status->unk0 > 0 && status->shown0 <= 0) {
        shiftMainPalette((findUnitPanel(unit) + 5) * 0x10 + 0x900, 0x10, -11);
        markMainPalettesDirty();
        panel->flags |= UNIT_PANEL_TIMER;
        status->shownUnk10 = status->unk10 = 0xFF;
    } else if (status->unk0 <= 0 && status->shown0 > 0) {
        shiftMainPalette((findUnitPanel(unit) + 5) * 0x10 + 0x900, 0x10, 0);
        markMainPalettesDirty();
        panel->flags &= ~UNIT_PANEL_TIMER;
        status->shownUnk10 = status->unk10 = 0xFF;
    }
    panel->numbers[0].value = status->shown0;
    panel->numbers[0].x     = panel->numberPos0.x.part.whole;
    panel->numbers[0].y     = panel->numberPos0.y.part.whole;
    redrawNumberSprites(&panel->numbers[0]);
    if (panel->unit <= 5) {
        panel->numbers[1].value = status->shown1;
        panel->numbers[1].x     = panel->numberPos1.x.part.whole;
        panel->numbers[1].y     = panel->numberPos1.y.part.whole;
        redrawNumberSprites(&panel->numbers[1]);
    }
    if (!(panel->flags & UNIT_PANEL_TEXT_AFTER_MOVE)) {
        /* match depends on reading the byte at 0x12: data.h declares unk12 a u16. */
        formatNumber(((u8 *) status)[0x12], 2, text, 0);
        text[2] = 0xFFFF;
        printRawText(&panel->text, text);
        drawTextCanvasSprites(&panel->text, panel->textPos.x.part.whole, panel->textPos.y.part.whole);
    }
    panel->flags |= UNIT_PANEL_SKIP_DRAW;
    if (panel->unit <= 5) {
        digimon   = getDigimon(status->unk14);
        animation = digimon->unk1A;
    } else if (!(getBattleFlags() & BATTLE_FLAG_LINK)) {
        enemy     = getEnemyData(status->unk14);
        animation = enemy->unk03;
    } else {
        digimon   = findLinkPartyDigimon(status->unk14);
        animation = digimon->unk1A;
    }
    if (status->unk10 == 0xFF) {
        setSlotSpriteAnimation(panel->sprites[1], animation);
    } else {
        setSlotSpriteAnimation(panel->sprites[1], status->unk10 + 9);
    }
}
