#include "field/map/ov000_021fbb2c.h"
#include "engine/bg/bg_layers.h"
#include "engine/data.h"
#include "engine/libs.h"
#include "engine/palette/palette_buffers.h"
#include "engine/palette/palette_fade.h"
#include "engine/script/interpreter.h"
#include "engine/system/display.h"
#include "engine/system/system.h"
#include "engine/ui/dial.h"
#include "engine/ui/gauge.h"
#include "field/actors/actor_commands.h"
#include "field/actors/actor_tasks.h"
#include "field/event_scripts/data.h"
#include "field/map/data.h"
#include "field/map/map.h"
#include "field/map/map_character.h"
#include "field/map/map_files.h"
#include "m2c_macros.h"
#include "nitro/gx.h"

/* Updates the sub screen's map each frame: clamps its scroll and its layers'
 * scroll, uploads their tiles to VRAM and sets their backgrounds' offsets. */
void tickSubMap(void) {
    /* match depends on the pointers' declaration order: it maps them to the
     * original's registers. */
    s16 *pX0;
    s16 *pY0;
    s16 *pX1;
    s16 *pY1;
    s16 *pX2;
    s16 *pY2;
    s16 *pAbbee;
    s16 *pAbf2;
    struct VramCopy copy;

    getCurrentTask();
    CLEAR(&copy, sizeof(copy));
    if (data_021ab7a8 == NULL) {
        return;
    }
    func_ov000_021fcb90();
    pX0    = &data_021abc02;
    pY0    = &data_021abc0e;
    pX1    = &data_021abc06;
    pY1    = &data_021abc12;
    pX2    = &data_021abc0a;
    pY2    = &data_021abc16;
    pAbbee = &data_021abbee;
    pAbf2  = &data_021abbf2;
    if (*pAbbee < 0) {
        *pAbbee = 0;
    }
    if (*pAbf2 < 0) {
        *pAbf2 = 0;
    }
    if (*pAbbee > SUB_MAP_STATE.width * 8 - 0x100) {
        *pAbbee = SUB_MAP_STATE.width * 8 - 0x100;
    }
    if (*pAbf2 > SUB_MAP_STATE.height * 8 - 0xC0) {
        *pAbf2 = SUB_MAP_STATE.height * 8 - 0xC0;
    }
    if (M2C_FIELD(data_021ab7a8, u16 *, 6) != 0) {
        if (*pX0 < 0) {
            *pX0 = SUB_MAP_STATE.layerWidth[0] * 8;
        }
        if (*pY0 < 0) {
            *pY0 = SUB_MAP_STATE.layerHeight[0] * 8;
        }
        if (*pX0 > SUB_MAP_STATE.layerWidth[0] * 8) {
            *pX0 = 0;
        }
        if (*pY0 > SUB_MAP_STATE.layerHeight[0] * 8) {
            *pY0 = 0;
        }
    } else {
        if (*pX0 < 0) {
            *pX0 = 0;
        }
        if (*pY0 < 0) {
            *pY0 = 0;
        }
        if (*pX0 > SUB_MAP_STATE.layerWidth[0] * 8 - 0x100) {
            *pX0 = SUB_MAP_STATE.layerWidth[0] * 8 - 0x100;
        }
        if (*pY0 > SUB_MAP_STATE.layerHeight[0] * 8 - 0xC0) {
            *pY0 = SUB_MAP_STATE.layerHeight[0] * 8 - 0xC0;
        }
    }
    if (M2C_FIELD(data_021ab7a8, u16 *, 0x12) != 0) {
        if (*pX1 < 0) {
            *pX1 = SUB_MAP_STATE.layerWidth[1] * 8;
        }
        if (*pY1 < 0) {
            *pY1 = SUB_MAP_STATE.layerHeight[1] * 8;
        }
        if (*pX1 > SUB_MAP_STATE.layerWidth[1] * 8) {
            *pX1 = 0;
        }
        if (*pY1 > SUB_MAP_STATE.layerHeight[1] * 8) {
            *pY1 = 0;
        }
    } else {
        if (*pX1 < 0) {
            *pX1 = 0;
        }
        if (*pY1 < 0) {
            *pY1 = 0;
        }
        if (*pX1 > SUB_MAP_STATE.layerWidth[1] * 8 - 0x100) {
            *pX1 = SUB_MAP_STATE.layerWidth[1] * 8 - 0x100;
        }
        if (*pY1 > SUB_MAP_STATE.layerHeight[1] * 8 - 0xC0) {
            *pY1 = SUB_MAP_STATE.layerHeight[1] * 8 - 0xC0;
        }
    }
    if (M2C_FIELD(data_021ab7a8, u16 *, 0x1E) != 0) {
        if (*pX2 < 0) {
            *pX2 = SUB_MAP_STATE.layerWidth[2] * 8;
        }
        if (*pY2 < 0) {
            *pY2 = SUB_MAP_STATE.layerHeight[2] * 8;
        }
        if (*pX2 > SUB_MAP_STATE.layerWidth[2] * 8) {
            *pX2 = 0;
        }
        if (*pY2 > SUB_MAP_STATE.layerHeight[2] * 8) {
            *pY2 = 0;
        }
    } else {
        if (*pX2 < 0) {
            *pX2 = 0;
        }
        if (*pY2 < 0) {
            *pY2 = 0;
        }
        if (*pX2 > SUB_MAP_STATE.layerWidth[2] * 8 - 0x100) {
            *pX2 = SUB_MAP_STATE.layerWidth[2] * 8 - 0x100;
        }
        if (*pY2 > SUB_MAP_STATE.layerHeight[2] * 8 - 0xC0) {
            *pY2 = SUB_MAP_STATE.layerHeight[2] * 8 - 0xC0;
        }
    }
    if (data_ov000_0220d89c != NULL) {
        func_0204306c(data_ov000_0220d89c->data, data_021abd68, SUB_MAP_STATE.layerX[0].part.whole >> 3,
                      SUB_MAP_STATE.layerY[0].part.whole >> 3, SUB_MAP_STATE.layerWidth[0], SUB_MAP_STATE.layerHeight[0]);
        copy.src  = data_021abd68;
        copy.dest = (void *) func_020db6ac();
        copy.size = 0x1000;
        queueVramTransfer(&copy);
        setSubBgOffset(2, (s16) (SUB_MAP_STATE.layerX[0].part.whole & 7), (s16) (SUB_MAP_STATE.layerY[0].part.whole & 7));
    }
    if (data_ov000_0220d8a8 != NULL) {
        void *buffer = data_021acd68;

        func_0204306c(data_ov000_0220d8a8->data, buffer, SUB_MAP_STATE.layerX[1].part.whole >> 3,
                      SUB_MAP_STATE.layerY[1].part.whole >> 3, SUB_MAP_STATE.layerWidth[1], SUB_MAP_STATE.layerHeight[1]);
        copy.src  = buffer;
        copy.dest = (void *) func_020db5a0();
        copy.size = 0x1000;
        queueVramTransfer(&copy);
        setSubBgOffset(3, (s16) (SUB_MAP_STATE.layerX[1].part.whole & 7), (s16) (SUB_MAP_STATE.layerY[1].part.whole & 7));
    }
    if (data_ov000_0220d870 != NULL) {
        void *buffer = data_021add68;

        func_0204306c(data_ov000_0220d870->data, buffer, SUB_MAP_STATE.layerX[2].part.whole >> 3,
                      SUB_MAP_STATE.layerY[2].part.whole >> 3, SUB_MAP_STATE.layerWidth[2], SUB_MAP_STATE.layerHeight[2]);
        copy.src  = buffer;
        copy.dest = (void *) func_020db7b8();
        copy.size = 0x1000;
        queueVramTransfer(&copy);
        setSubBgOffset(1, (s16) (SUB_MAP_STATE.layerX[2].part.whole & 7), (s16) (SUB_MAP_STATE.layerY[2].part.whole & 7));
    }
}

/* Starts the main screen's map's scrolling animations from data_021ab7b0. */
void func_ov000_021fc028(void) {
    s16 length;
    s16 end;
    s16 step;
    u16 kind;
    s16 start;
    u16 character;
    s32 i;
    u8 *entry;

    if (data_021ab7b0 == NULL) {
        return;
    }
    entry = (u8 *) data_021ab7b0 + 0x2A;
    for (i = 0; i < 8; i++, entry += 0xC) {
        character = M2C_FIELD(entry, u16 *, 0);
        if (character == 0xFFFF) {
            continue;
        }
        start  = M2C_FIELD(entry, s16 *, 2);
        end    = M2C_FIELD(entry, s16 *, 4);
        step   = 0x2710;
        length = end - start;
        if (length < 0) {
            start = end;
            length *= -1;
            step *= -1;
        }
        kind = M2C_FIELD(entry, u16 *, 8);
        switch (kind) {
            case 0:
                if (data_021ab808[i] == -1) {
                    data_021ab808[i] = func_02083ea8((s16) (start + (character << 4)), (s16) (length + 1),
                                                     M2C_FIELD(entry, s16 *, 0xA), M2C_FIELD(entry, s16 *, 6), step);
                }
                break;
            case 1:
                if (data_021ab808[i] == -1) {
                    data_021ab808[i] = func_02083b6c((s16) (start + (character << 4)), (s16) (length + 1),
                                                     M2C_FIELD(entry, s16 *, 0xA), M2C_FIELD(entry, s16 *, 6), step);
                }
                break;
        }
    }
}

/* Starts the sub screen's map's scrolling animations from data_021ab7a8. */
void func_ov000_021fbef8(void) {
    s16 length;
    s16 end;
    s16 step;
    u16 kind;
    s16 start;
    u16 character;
    s32 i;
    u8 *entry;

    if (data_021ab7a8 == NULL) {
        return;
    }
    entry = (u8 *) data_021ab7a8 + 0x2A;
    for (i = 0; i < 8; i++, entry += 0xC) {
        character = M2C_FIELD(entry, u16 *, 0);
        if (character == 0xFFFF) {
            continue;
        }
        start  = M2C_FIELD(entry, s16 *, 2);
        end    = M2C_FIELD(entry, s16 *, 4);
        step   = 0x2710;
        length = end - start;
        if (length < 0) {
            start = end;
            length *= -1;
            step *= -1;
        }
        kind = M2C_FIELD(entry, u16 *, 8);
        switch (kind) {
            case 0:
                if (data_021ab848[i] == -1) {
                    data_021ab848[i] = func_02083e78((s16) (start + (character << 4)), (s16) (length + 1),
                                                     M2C_FIELD(entry, s16 *, 0xA), M2C_FIELD(entry, s16 *, 6), step);
                }
                break;
            case 1:
                if (data_021ab848[i] == -1) {
                    data_021ab848[i] = func_02083b3c((s16) (start + (character << 4)), (s16) (length + 1),
                                                     M2C_FIELD(entry, s16 *, 0xA), M2C_FIELD(entry, s16 *, 6), step);
                }
                break;
        }
    }
}

/* Frees the main screen map's eight slots of data_021ab808 (from
 * func_02083ea8) and marks them empty. */
void func_ov000_021fbec0(void) {
    s32 i;

    for (i = 0; i < 8; i++) {
        if (data_021ab808[i] != -1) {
            stopMainPaletteEffectsButFades(data_021ab808[i]);
            data_021ab808[i] = -1;
        }
    }
}

/* The same for the sub screen's, data_021ab848 (from func_02083e78). */
void func_ov000_021fbe88(void) {
    s32 i;

    for (i = 0; i < 8; i++) {
        if (data_021ab848[i] != -1) {
            stopSubPaletteEffectsButFades(data_021ab848[i]);
            data_021ab848[i] = -1;
        }
    }
}

/* Stops the main screen's map: its sprites' task and its own task. */
void stopMainMap(void) {
    endMainActorTask();
    stopMainMapSpriteTask();
    stopMainMapTask();
}

/* Stops the sub screen's map: its sprites' task and its own task. */
void stopSubMap(void) {
    endSubActorTask();
    stopSubMapSpriteTask();
    stopSubMapTask();
}

/* Keeps an event script's offset (a script command's argument) at 0xD0 of
 * data_021e0bf8, for func_ov000_021fbd40. */
void func_ov000_021fbe30(s32 offset) {
    M2C_FIELD(&data_021e0bf8, s16 *, 0xD0) = findEventScript(offset);
}

/* Restores the sub screen's map state from the save data and saves its
 * rectangles. */
void func_ov000_021fbdf8(void) {
    func_02030f78((void *) ((s32) data_021e0cc8 + 0x2530), &SUB_MAP_STATE, 0x80);
    saveSubMapRects();
}

/* Starts the sub screen's map anew from the copy of its state in
 * data_021e31f8, the task id aside, with its sprites, its colour and its
 * rectangles. */
void restoreSubMap(void) {
    /* The copy is a block of the save data, data_021e0cc8 + 0x2530. */
    struct MapState *saved = (struct MapState *) data_021e31f8;
    s32 taskId;

    REG_POWCNT1 |= REG_POWCNT1_DSEL_MASK; /* the main screen on the top LCD */
    startSubMap();
    startSubActorTask();
    startSubMapSpriteTask();
    loadSubMap(saved->id, 0, 0);
    taskId = SUB_MAP_STATE.taskId;
    loadSubPalette(0x4000, 1, (s32) &saved->color);
    func_02030f78(&SUB_MAP_STATE, saved, sizeof(struct MapState));
    SUB_MAP_STATE.taskId = taskId;
    restoreSubMapRects();
    func_020c26f8();
    func_020c26b8();
}

/* Restores the sub screen's map and sends the script thread to the event
 * script kept by func_ov000_021fbe30. */
void func_ov000_021fbd40(struct ScriptThread *thread) {
    s32 offset;

    restoreSubMap();
    offset     = getEventScriptOffset(M2C_FIELD(&data_021e0bf8, u16 *, 0xD0));
    thread->pc = (u16 *) (offset + (s32) EVENT_SCRIPTS);
}

/* Clears event flag 0x3E9. */
void func_ov000_021fbd2c(void) {
    clearGameFlag(0x3E9);
}

/* Sets one of the 16 values at 0x50 of the main screen's map state. */
void func_ov000_021fbd14(s32 index, s16 value) {
    if (index < 0x10) {
        MAIN_MAP_STATE.unk50[index] = value;
    }
}

/* The same for the sub screen's. */
void func_ov000_021fbcfc(s32 index, s16 value) {
    if (index < 0x10) {
        SUB_MAP_STATE.unk50[index] = value;
    }
}

/* Scrolls the main screen's map to (x, y) over value frames; -1 stops it. */
void func_ov000_021fbb2c(s16 x, s16 y, s32 value) {
    union Fixed16 dx;
    union Fixed16 dy;
    s16 length;

    MAIN_MAP_STATE.targetX.value      = 0;
    MAIN_MAP_STATE.targetY.value      = 0;
    MAIN_MAP_STATE.targetX.part.whole = x;
    MAIN_MAP_STATE.targetY.part.whole = y;
    if (value != -1) {
        if (M2C_FIELD(data_021ab7b0, u16 *, 0x6) == 0) {
            dx.part.whole = x - MAIN_MAP_STATE.layerX[0].part.whole;
            dy.part.whole = y - MAIN_MAP_STATE.layerY[0].part.whole;
            length = func_0202d600((x - MAIN_MAP_STATE.layerX[0].part.whole) * (x - MAIN_MAP_STATE.layerX[0].part.whole) +
                                   (y - MAIN_MAP_STATE.layerY[0].part.whole) * (y - MAIN_MAP_STATE.layerY[0].part.whole));
        } else if (M2C_FIELD(data_021ab7b0, u16 *, 0x12) == 0) {
            dx.part.whole = x - MAIN_MAP_STATE.layerX[1].part.whole;
            dy.part.whole = y - MAIN_MAP_STATE.layerY[1].part.whole;
            length = func_0202d600((x - MAIN_MAP_STATE.layerX[1].part.whole) * (x - MAIN_MAP_STATE.layerX[1].part.whole) +
                                   (y - MAIN_MAP_STATE.layerY[1].part.whole) * (y - MAIN_MAP_STATE.layerY[1].part.whole));
        } else if (M2C_FIELD(data_021ab7b0, u16 *, 0x1E) == 0) {
            dx.part.whole = x - MAIN_MAP_STATE.layerX[2].part.whole;
            dy.part.whole = y - MAIN_MAP_STATE.layerY[2].part.whole;
            length = func_0202d600((x - MAIN_MAP_STATE.layerX[2].part.whole) * (x - MAIN_MAP_STATE.layerX[2].part.whole) +
                                   (y - MAIN_MAP_STATE.layerY[2].part.whole) * (y - MAIN_MAP_STATE.layerY[2].part.whole));
        }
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
