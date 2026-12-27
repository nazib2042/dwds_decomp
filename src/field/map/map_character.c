#include "field/map/map_character.h"
#include "engine/bg/bg_layers.h"
#include "engine/data.h"
#include "engine/libs.h"
#include "engine/system/system.h"
#include "field/actors/actor_files.h"
#include "field/map/data.h"
#include "field/map/map_sprite.h"
#include "field/map/map_sprite_draw.h"
#include "field/map/map_state.h"
#include "field/map/map_task_end.h"

/* Scrolls the sub screen's map to (x, y) over value frames; -1 stops it
 * where it is. The destination is measured from the layer the map's data
 * selects. */
void func_ov000_021fb95c(s16 x, s16 y, s16 value) {
    union Fixed16 dx;
    union Fixed16 dy;
    s16 length;

    SUB_MAP_STATE.targetX.value      = 0;
    SUB_MAP_STATE.targetY.value      = 0;
    SUB_MAP_STATE.targetX.part.whole = x;
    SUB_MAP_STATE.targetY.part.whole = y;
    if (value != -1) {
        if (data_021ab7a8->layers[0].unk6 == 0) {
            dx.part.whole = x - SUB_MAP_STATE.layerX[0].part.whole;
            dy.part.whole = y - SUB_MAP_STATE.layerY[0].part.whole;
            length        = func_0202d600((x - SUB_MAP_STATE.layerX[0].part.whole) * (x - SUB_MAP_STATE.layerX[0].part.whole) +
                                          (y - SUB_MAP_STATE.layerY[0].part.whole) * (y - SUB_MAP_STATE.layerY[0].part.whole));
        } else if (data_021ab7a8->layers[1].unk6 == 0) {
            dx.part.whole = x - SUB_MAP_STATE.layerX[1].part.whole;
            dy.part.whole = y - SUB_MAP_STATE.layerY[1].part.whole;
            length        = func_0202d600((x - SUB_MAP_STATE.layerX[1].part.whole) * (x - SUB_MAP_STATE.layerX[1].part.whole) +
                                          (y - SUB_MAP_STATE.layerY[1].part.whole) * (y - SUB_MAP_STATE.layerY[1].part.whole));
        } else if (data_021ab7a8->layers[2].unk6 == 0) {
            dx.part.whole = x - SUB_MAP_STATE.layerX[2].part.whole;
            dy.part.whole = y - SUB_MAP_STATE.layerY[2].part.whole;
            length        = func_0202d600((x - SUB_MAP_STATE.layerX[2].part.whole) * (x - SUB_MAP_STATE.layerX[2].part.whole) +
                                          (y - SUB_MAP_STATE.layerY[2].part.whole) * (y - SUB_MAP_STATE.layerY[2].part.whole));
        }
        if (length == 0) {
            length = 1;
        }
        SUB_MAP_STATE.stepX      = value * _s32_div_f(dx.value, length);
        SUB_MAP_STATE.stepY      = value * _s32_div_f(dy.value, length);
        SUB_MAP_STATE.distanceX  = dx.value;
        SUB_MAP_STATE.distanceY  = dy.value;
        SUB_MAP_STATE.directionX = 0;
        SUB_MAP_STATE.directionY = 0;
        if (dx.part.whole > 0) {
            SUB_MAP_STATE.directionX = -1;
        } else if (dx.part.whole < 0) {
            SUB_MAP_STATE.directionX = 1;
        }
        if (dy.part.whole > 0) {
            SUB_MAP_STATE.directionY = -1;
        } else if (dy.part.whole < 0) {
            SUB_MAP_STATE.directionY = 1;
        }
    } else {
        SUB_MAP_STATE.distanceX  = 0;
        SUB_MAP_STATE.distanceY  = 0;
        SUB_MAP_STATE.stepX      = 0;
        SUB_MAP_STATE.stepY      = 0;
        SUB_MAP_STATE.directionX = 0;
        SUB_MAP_STATE.directionY = 0;
    }
}

/* Scrolls the main screen's map to (x, y) over value frames; -1 stops it
 * where it is. */
void func_ov000_021fb830(s16 x, s16 y, s16 value) {
    union Fixed16 dx;
    union Fixed16 dy;
    s16 length;

    MAIN_MAP_STATE.targetX.value      = 0;
    MAIN_MAP_STATE.targetY.value      = 0;
    MAIN_MAP_STATE.targetX.part.whole = MAIN_MAP_STATE.layerX[0].part.whole + x;
    MAIN_MAP_STATE.targetY.part.whole = MAIN_MAP_STATE.layerY[0].part.whole + y;
    if (value != -1) {
        dx.part.whole = x;
        dy.part.whole = y;
        length        = func_0202d600(x * x + y * y);
        if (length == 0) {
            length = 1;
        }
        MAIN_MAP_STATE.stepX      = value * _s32_div_f(dx.value, length);
        MAIN_MAP_STATE.stepY      = value * _s32_div_f(dy.value, length);
        MAIN_MAP_STATE.distanceX  = dx.value;
        MAIN_MAP_STATE.distanceY  = dy.value;
        MAIN_MAP_STATE.directionX = 0;
        MAIN_MAP_STATE.directionY = 0;
        if (dx.part.whole > 0) {
            MAIN_MAP_STATE.directionX = -1;
        } else if (dx.part.whole < 0) {
            MAIN_MAP_STATE.directionX = 1;
        }
        if (dy.part.whole > 0) {
            MAIN_MAP_STATE.directionY = -1;
        } else if (dy.part.whole < 0) {
            MAIN_MAP_STATE.directionY = 1;
        }
    } else {
        MAIN_MAP_STATE.distanceX  = 0;
        MAIN_MAP_STATE.distanceY  = 0;
        MAIN_MAP_STATE.stepX      = 0;
        MAIN_MAP_STATE.stepY      = 0;
        MAIN_MAP_STATE.directionX = 0;
        MAIN_MAP_STATE.directionY = 0;
    }
}

/* Scrolls the sub screen's map by (x, y) over value frames; -1 stops it where
 * it is. */
void scrollSubMap(s16 x, s16 y, s16 value) {
    union Fixed16 dx;
    union Fixed16 dy;
    s16 length;

    SUB_MAP_STATE.targetX.value      = 0;
    SUB_MAP_STATE.targetY.value      = 0;
    SUB_MAP_STATE.targetX.part.whole = SUB_MAP_STATE.layerX[0].part.whole + x;
    SUB_MAP_STATE.targetY.part.whole = SUB_MAP_STATE.layerY[0].part.whole + y;
    if (value != -1) {
        dx.part.whole = x;
        dy.part.whole = y;
        length        = func_0202d600(x * x + y * y);
        if (length == 0) {
            length = 1;
        }
        SUB_MAP_STATE.stepX      = value * _s32_div_f(dx.value, length);
        SUB_MAP_STATE.stepY      = value * _s32_div_f(dy.value, length);
        SUB_MAP_STATE.distanceX  = dx.value;
        SUB_MAP_STATE.distanceY  = dy.value;
        SUB_MAP_STATE.directionX = 0;
        SUB_MAP_STATE.directionY = 0;
        if (dx.part.whole > 0) {
            SUB_MAP_STATE.directionX = -1;
        } else if (dx.part.whole < 0) {
            SUB_MAP_STATE.directionX = 1;
        }
        if (dy.part.whole > 0) {
            SUB_MAP_STATE.directionY = -1;
        } else if (dy.part.whole < 0) {
            SUB_MAP_STATE.directionY = 1;
        }
    } else {
        SUB_MAP_STATE.distanceX  = 0;
        SUB_MAP_STATE.distanceY  = 0;
        SUB_MAP_STATE.stepX      = 0;
        SUB_MAP_STATE.stepY      = 0;
        SUB_MAP_STATE.directionX = 0;
        SUB_MAP_STATE.directionY = 0;
    }
}

/* Stops the main screen's map scrolling where it is. */
void stopMainMapScroll(void) {
    MAIN_MAP_STATE.targetX.value      = 0;
    MAIN_MAP_STATE.targetY.value      = 0;
    MAIN_MAP_STATE.targetX.part.whole = MAIN_MAP_STATE.x.part.whole;
    MAIN_MAP_STATE.targetY.part.whole = MAIN_MAP_STATE.y.part.whole;
    MAIN_MAP_STATE.distanceX          = 0;
    MAIN_MAP_STATE.distanceY          = 0;
    MAIN_MAP_STATE.stepX              = 0;
    MAIN_MAP_STATE.stepY              = 0;
    MAIN_MAP_STATE.directionX         = 0;
    MAIN_MAP_STATE.directionY         = 0;
}

/* Whether the main screen's map has stopped scrolling. */
BOOL isMainMapScrollDone(void) {
    if (MAIN_MAP_STATE.distanceX == 0 && MAIN_MAP_STATE.distanceY == 0) {
        return TRUE;
    }
    return FALSE;
}

/* Whether the sub screen's map has stopped scrolling. */
BOOL isSubMapScrollDone(void) {
    if (SUB_MAP_STATE.distanceX == 0 && SUB_MAP_STATE.distanceY == 0) {
        return TRUE;
    }
    return FALSE;
}

/* Clears both screens' map sprites, and the record of their graphics' VRAM. */
void initMapSprites(void) {
    s32 i;

    CLEAR(MAIN_MAP_SPRITES, sizeof(MAIN_MAP_SPRITES));
    for (i = 0; i < MAP_SPRITE_COUNT; i++) {
        MAIN_MAP_SPRITE_ORDER[i] = &MAIN_MAP_SPRITES[i];
    }
    func_02030f18(MAIN_MAP_SPRITES_ENDING, 0, sizeof(MAIN_MAP_SPRITES_ENDING));
    CLEAR(SUB_MAP_SPRITES, sizeof(SUB_MAP_SPRITES));
    for (i = 0; i < MAP_SPRITE_COUNT; i++) {
        SUB_MAP_SPRITE_ORDER[i] = &SUB_MAP_SPRITES[i];
    }
    func_02030f18(SUB_MAP_SPRITES_ENDING, 0, sizeof(SUB_MAP_SPRITES_ENDING));
    func_02030f18(MAIN_MAP_CHARACTER_VRAM, 0xFF, sizeof(MAIN_MAP_CHARACTER_VRAM));
    func_02030f18(SUB_MAP_CHARACTER_VRAM, 0xFF, sizeof(SUB_MAP_CHARACTER_VRAM));
    MAIN_MAP_SPRITE_TASK_ID   = -1;
    SUB_MAP_SPRITE_TASK_ID    = -1;
    MAIN_MAP_SPRITE_VRAM_USED = 0;
    SUB_MAP_SPRITE_VRAM_USED  = 0;
    MAIN_MAP_SPRITE_VRAM_BASE = -1;
    SUB_MAP_SPRITE_VRAM_BASE  = -1;
    MAIN_MAP_SPRITE_VRAM_SIZE = 0x80;
    SUB_MAP_SPRITE_VRAM_SIZE  = 0x80;
}

/* Starts the main screen's map sprites: the task that draws them, and the part
 * of the screen's sprite VRAM their graphics go to. */
void startMainMapSpriteTask(void) {
    struct Task *task = createTask(tickMainMapSprites, 0x11E);

    MAIN_MAP_SPRITE_TASK_ID   = getTaskId(task);
    task->onEnd               = NULL;
    MAIN_MAP_SPRITE_VRAM_BASE = allocMainVram(4, MAIN_MAP_SPRITE_VRAM_SIZE);
}

/* The same for the sub screen. */
void startSubMapSpriteTask(void) {
    struct Task *task = createTask(tickSubMapSprites, 0x11E);

    SUB_MAP_SPRITE_TASK_ID   = getTaskId(task);
    task->onEnd              = NULL;
    SUB_MAP_SPRITE_VRAM_BASE = allocSubVram(4, SUB_MAP_SPRITE_VRAM_SIZE);
}

/* Stops the main screen's map sprites' task and gives their VRAM back. */
void stopMainMapSpriteTask(void) {
    if (MAIN_MAP_SPRITE_TASK_ID == -1) {
        return;
    }
    endTaskById(MAIN_MAP_SPRITE_TASK_ID);
    MAIN_MAP_SPRITE_TASK_ID = -1;
    func_0208577c(4, (u16) MAIN_MAP_SPRITE_VRAM_BASE);
}

/* The same for the sub screen. */
void stopSubMapSpriteTask(void) {
    if (SUB_MAP_SPRITE_TASK_ID == -1) {
        return;
    }
    endTaskById(SUB_MAP_SPRITE_TASK_ID);
    SUB_MAP_SPRITE_TASK_ID = -1;
    func_02085710(4, (u16) SUB_MAP_SPRITE_VRAM_BASE);
}

/* Loads a map character for the sub screen's sprites: its graphics, into
 * VRAM, its animation and its palette. */
void loadSubMapCharacter(u16 character, s32 slot) {
    s32 palette = slot + 0x30;

    func_ov000_021fa780(character, palette);
    loadMapCharacterAnim(character);
    func_ov000_021fa628(character, palette);
}

/* Drops a map character's files and, once no sprite uses its graphics, their
 * VRAM on the main screen. */
void releaseMainMapCharacter(s32 character) {
    u16 graphics;
    u16 block;

    func_ov000_021fa444(character);
    graphics = data_02107f34[character].graphics;
    if (data_021ea308[graphics] != 0) {
        return;
    }
    block = MAIN_MAP_CHARACTER_VRAM[graphics];
    if (block == 0xFFFF) {
        return;
    }
    freeMainMapSpriteVram(block);
    MAIN_MAP_CHARACTER_VRAM[graphics] = 0xFFFF;
}

/* The same on the sub screen. */
void releaseSubMapCharacter(s32 character) {
    u16 graphics;
    u16 block;

    func_ov000_021fa444(character);
    graphics = data_02107f34[character].graphics;
    if (data_021ea308[graphics] != 0) {
        return;
    }
    block = SUB_MAP_CHARACTER_VRAM[graphics];
    if (block == 0xFFFF) {
        return;
    }
    freeSubMapSpriteVram(block);
    SUB_MAP_CHARACTER_VRAM[graphics] = 0xFFFF;
}

/* Map character path format strings. The order of the definitions is chosen
 * for mwccarm's section ordering. */
char data_ov000_022067a4[] = "/dat/mchr/";
char data_ov000_022067a0[] = "%xc";
