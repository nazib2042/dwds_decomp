#include "engine/bg/bg_layers.h"
#include "engine/data.h"
#include "engine/libs.h"
#include "engine/system/display.h"
#include "engine/system/system.h"
#include "field/actors/actor_files.h"
#include "field/map/data.h"
#include "field/map/map_character.h"
#include "m2c_macros.h"
#include "types.h"

struct MapFileLayer {
    u16 unk0;
    s16 unk2;
    s16 unk4;
    u16 unk6;
    s16 unk8;
    s16 unkA;
};

struct MapFileData {
    struct MapFileLayer layers[3];
    s16 unk24;
    s16 unk26;
    u16 unk28;
};


void func_ov000_021fd41c(void);

/* Updates the main screen's map scroll from its leader and its layers' scroll
 * from their map file. */
void func_ov000_021fd41c(void) {
    struct Actor *actor;
    s16 x;
    s16 y;
    s32 dx;
    s32 dy;

    actor = findMainActor(2);
    if (actor != NULL) {
        MAIN_MAP_STATE.distanceX -= MAIN_MAP_STATE.stepX;
        MAIN_MAP_STATE.distanceY -= MAIN_MAP_STATE.stepY;
        if (MAIN_MAP_STATE.directionX < 0) {
            if (MAIN_MAP_STATE.distanceX <= 0) {
                MAIN_MAP_STATE.distanceX = 0;
                MAIN_MAP_STATE.stepX     = 0;
            }
        } else if (MAIN_MAP_STATE.directionX > 0) {
            if (MAIN_MAP_STATE.distanceX >= 0) {
                MAIN_MAP_STATE.distanceX = 0;
                MAIN_MAP_STATE.stepX     = 0;
            }
        }
        if (MAIN_MAP_STATE.directionY < 0) {
            if (MAIN_MAP_STATE.distanceY <= 0) {
                MAIN_MAP_STATE.distanceY = 0;
                MAIN_MAP_STATE.stepY     = 0;
            }
        } else if (MAIN_MAP_STATE.directionY > 0) {
            if (MAIN_MAP_STATE.distanceY >= 0) {
                MAIN_MAP_STATE.distanceY = 0;
                MAIN_MAP_STATE.stepY     = 0;
            }
        }
        MAIN_MAP_STATE.x.part.whole = data_ov000_0220d860 +
                                     (actor->x - 0x80 - M2C_FIELD(&MAIN_MAP_STATE, s16 *, 0x3E));
        MAIN_MAP_STATE.y.part.whole = data_ov000_0220d86c +
                                     (actor->y - 0x60 - M2C_FIELD(&MAIN_MAP_STATE, s16 *, 0x42));
        if (M2C_FIELD(data_021ab7b0, u16 *, 0x6) == 0) {
            MAIN_MAP_STATE.layerX[0].part.whole =
                data_ov000_0220d860 + (actor->x - 0x80 - M2C_FIELD(&MAIN_MAP_STATE, s16 *, 0x3E));
            MAIN_MAP_STATE.layerY[0].part.whole =
                data_ov000_0220d86c + (actor->y - 0x60 - M2C_FIELD(&MAIN_MAP_STATE, s16 *, 0x42));
        } else {
            dx = M2C_FIELD(data_021ab7b0, s16 *, 2);
            dy = M2C_FIELD(data_021ab7b0, s16 *, 4);
            MAIN_MAP_STATE.layerX[0].value +=
                (dx / 100) * 0x10000 - (dx % 100) * 0x10000 / 100;
            MAIN_MAP_STATE.layerY[0].value +=
                (dy / 100) * 0x10000 + (dy % 100) * 0x10000 / 100;
        }
        if (M2C_FIELD(data_021ab7b0, u16 *, 0x12) == 0) {
            MAIN_MAP_STATE.layerX[1].part.whole =
                data_ov000_0220d860 + (actor->x - 0x80 - M2C_FIELD(&MAIN_MAP_STATE, s16 *, 0x3E));
            MAIN_MAP_STATE.layerY[1].part.whole =
                data_ov000_0220d86c + (actor->y - 0x60 - M2C_FIELD(&MAIN_MAP_STATE, s16 *, 0x42));
        } else {
            dx = M2C_FIELD(data_021ab7b0, s16 *, 14);
            dy = M2C_FIELD(data_021ab7b0, s16 *, 16);
            MAIN_MAP_STATE.layerX[1].value +=
                (dx / 100) * 0x10000 - (dx % 100) * 0x10000 / 100;
            MAIN_MAP_STATE.layerY[1].value +=
                (dy / 100) * 0x10000 + (dy % 100) * 0x10000 / 100;
        }
        if (M2C_FIELD(data_021ab7b0, u16 *, 0x1e) == 0) {
            MAIN_MAP_STATE.layerX[2].part.whole =
                data_ov000_0220d860 + (actor->x - 0x80 - M2C_FIELD(&MAIN_MAP_STATE, s16 *, 0x3E));
            MAIN_MAP_STATE.layerY[2].part.whole =
                data_ov000_0220d86c + (actor->y - 0x60 - M2C_FIELD(&MAIN_MAP_STATE, s16 *, 0x42));
        } else {
            dx = M2C_FIELD(data_021ab7b0, s16 *, 26);
            dy = M2C_FIELD(data_021ab7b0, s16 *, 28);
            MAIN_MAP_STATE.layerX[2].value +=
                (dx / 100) * 0x10000 - (dx % 100) * 0x10000 / 100;
            MAIN_MAP_STATE.layerY[2].value +=
                (dy / 100) * 0x10000 + (dy % 100) * 0x10000 / 100;
        }
        if (actor->velX > 0) {
            data_ov000_0220d860++;
        } else if (actor->velX < 0) {
            data_ov000_0220d860--;
        }
        if (actor->velY > 0) {
            data_ov000_0220d86c++;
        } else if (actor->velY < 0) {
            data_ov000_0220d86c--;
        }
        if (data_ov000_0220d860 >= 0x1E) {
            data_ov000_0220d860 = 0x1E;
        } else if (data_ov000_0220d860 <= -0x1E) {
            data_ov000_0220d860 = -0x1E;
        }
        if (data_ov000_0220d86c >= 0) {
            data_ov000_0220d86c = 0;
        } else if (data_ov000_0220d86c <= -0xF) {
            data_ov000_0220d86c = -0xF;
        }
        MAIN_MAP_STATE.targetX.value      = 0;
        MAIN_MAP_STATE.targetY.value      = 0;
        MAIN_MAP_STATE.targetX.part.whole = MAIN_MAP_STATE.x.part.whole;
        MAIN_MAP_STATE.targetY.part.whole = MAIN_MAP_STATE.y.part.whole;
        return;
    }
    MAIN_MAP_STATE.distanceX -= MAIN_MAP_STATE.stepX;
    MAIN_MAP_STATE.distanceY -= MAIN_MAP_STATE.stepY;
    if (MAIN_MAP_STATE.directionX < 0) {
        if (MAIN_MAP_STATE.distanceX <= 0) {
            MAIN_MAP_STATE.distanceX = 0;
            MAIN_MAP_STATE.stepX     = 0;
        }
    } else if (MAIN_MAP_STATE.directionX > 0) {
        if (MAIN_MAP_STATE.distanceX >= 0) {
            MAIN_MAP_STATE.distanceX = 0;
            MAIN_MAP_STATE.stepX     = 0;
        }
    } else {
        MAIN_MAP_STATE.distanceX = 0;
        MAIN_MAP_STATE.stepX     = 0;
    }
    if (MAIN_MAP_STATE.directionY < 0) {
        if (MAIN_MAP_STATE.distanceY <= 0) {
            MAIN_MAP_STATE.distanceY = 0;
            MAIN_MAP_STATE.stepY     = 0;
        }
    } else if (MAIN_MAP_STATE.directionY > 0) {
        if (MAIN_MAP_STATE.distanceY >= 0) {
            MAIN_MAP_STATE.distanceY = 0;
            MAIN_MAP_STATE.stepY     = 0;
        }
    } else {
        MAIN_MAP_STATE.distanceY = 0;
        MAIN_MAP_STATE.stepY     = 0;
    }
    x = MAIN_MAP_STATE.targetX.part.whole - M2C_FIELD(&MAIN_MAP_STATE, s16 *, 0x3E);
    y = MAIN_MAP_STATE.targetY.part.whole - M2C_FIELD(&MAIN_MAP_STATE, s16 *, 0x42);
    MAIN_MAP_STATE.x.part.whole = x;
    MAIN_MAP_STATE.y.part.whole = y;
    if (M2C_FIELD(data_021ab7b0, u16 *, 0x6) == 0) {
        MAIN_MAP_STATE.layerX[0].part.whole = x;
        MAIN_MAP_STATE.layerY[0].part.whole = y;
    } else {
        dx = M2C_FIELD(data_021ab7b0, s16 *, 2);
        dy = M2C_FIELD(data_021ab7b0, s16 *, 4);
        MAIN_MAP_STATE.layerX[0].value +=
            (dx / 100) * 0x10000 - (dx % 100) * 0x10000 / 100;
        MAIN_MAP_STATE.layerY[0].value +=
            (dy / 100) * 0x10000 + (dy % 100) * 0x10000 / 100;
    }
    if (M2C_FIELD(data_021ab7b0, u16 *, 0x12) == 0) {
        MAIN_MAP_STATE.layerX[1].part.whole =
            MAIN_MAP_STATE.targetX.part.whole - M2C_FIELD(&MAIN_MAP_STATE, s16 *, 0x3E);
        MAIN_MAP_STATE.layerY[1].part.whole =
            MAIN_MAP_STATE.targetY.part.whole - M2C_FIELD(&MAIN_MAP_STATE, s16 *, 0x42);
    } else {
        dx = M2C_FIELD(data_021ab7b0, s16 *, 14);
        dy = M2C_FIELD(data_021ab7b0, s16 *, 16);
        MAIN_MAP_STATE.layerX[1].value +=
            (dx / 100) * 0x10000 - (dx % 100) * 0x10000 / 100;
        MAIN_MAP_STATE.layerY[1].value +=
            (dy / 100) * 0x10000 + (dy % 100) * 0x10000 / 100;
    }
    if (M2C_FIELD(data_021ab7b0, u16 *, 0x1e) == 0) {
        MAIN_MAP_STATE.layerX[2].part.whole =
            MAIN_MAP_STATE.targetX.part.whole - M2C_FIELD(&MAIN_MAP_STATE, s16 *, 0x3E);
        MAIN_MAP_STATE.layerY[2].part.whole =
            MAIN_MAP_STATE.targetY.part.whole - M2C_FIELD(&MAIN_MAP_STATE, s16 *, 0x42);
    } else {
        dx = M2C_FIELD(data_021ab7b0, s16 *, 26);
        dy = M2C_FIELD(data_021ab7b0, s16 *, 28);
        MAIN_MAP_STATE.layerX[2].value +=
            (dx / 100) * 0x10000 - (dx % 100) * 0x10000 / 100;
        MAIN_MAP_STATE.layerY[2].value +=
            (dy / 100) * 0x10000 + (dy % 100) * 0x10000 / 100;
    }
}

/* match depends on reading the map file through M2C_FIELD into s32 locals. */
/* Updates the sub screen's map scroll from its leader and its layers' scroll
 * from their map file. */
void func_ov000_021fcb90(void) {
    struct Actor *actor;
    s16 x;
    s16 y;
    s32 dx;
    s32 dy;

    actor = findSubActor(2);
    if (actor != NULL) {
        SUB_MAP_STATE.distanceX -= SUB_MAP_STATE.stepX;
        SUB_MAP_STATE.distanceY -= SUB_MAP_STATE.stepY;
        if (SUB_MAP_STATE.directionX < 0) {
            if (SUB_MAP_STATE.distanceX <= 0) {
                SUB_MAP_STATE.distanceX = 0;
                SUB_MAP_STATE.stepX     = 0;
            }
        } else if (SUB_MAP_STATE.directionX > 0) {
            if (SUB_MAP_STATE.distanceX >= 0) {
                SUB_MAP_STATE.distanceX = 0;
                SUB_MAP_STATE.stepX     = 0;
            }
        } else {
            SUB_MAP_STATE.distanceX = 0;
            SUB_MAP_STATE.stepX     = 0;
        }
        if (SUB_MAP_STATE.directionY < 0) {
            if (SUB_MAP_STATE.distanceY <= 0) {
                SUB_MAP_STATE.distanceY = 0;
                SUB_MAP_STATE.stepY     = 0;
            }
        } else if (SUB_MAP_STATE.directionY > 0) {
            if (SUB_MAP_STATE.distanceY >= 0) {
                SUB_MAP_STATE.distanceY = 0;
                SUB_MAP_STATE.stepY     = 0;
            }
        } else {
            SUB_MAP_STATE.distanceY = 0;
            SUB_MAP_STATE.stepY     = 0;
        }
        SUB_MAP_STATE.x.part.whole = data_ov000_0220d868 +
                                     (actor->x - 0x80 - M2C_FIELD(&SUB_MAP_STATE, s16 *, 0x3E));
        SUB_MAP_STATE.y.part.whole = data_ov000_0220d864 +
                                     (actor->y - 0x60 - M2C_FIELD(&SUB_MAP_STATE, s16 *, 0x42));
        if (M2C_FIELD(data_021ab7a8, u16 *, 0x6) == 0) {
            SUB_MAP_STATE.layerX[0].part.whole =
                data_ov000_0220d868 + (actor->x - 0x80 - M2C_FIELD(&SUB_MAP_STATE, s16 *, 0x3E));
            SUB_MAP_STATE.layerY[0].part.whole =
                data_ov000_0220d864 + (actor->y - 0x60 - M2C_FIELD(&SUB_MAP_STATE, s16 *, 0x42));
        } else {
            dx = M2C_FIELD(data_021ab7a8, s16 *, 2);
            dy = M2C_FIELD(data_021ab7a8, s16 *, 4);
            SUB_MAP_STATE.layerX[0].value +=
                (dx / 100) * 0x10000 - (dx % 100) * 0x10000 / 100;
            SUB_MAP_STATE.layerY[0].value +=
                (dy / 100) * 0x10000 + (dy % 100) * 0x10000 / 100;
        }
        if (M2C_FIELD(data_021ab7a8, u16 *, 0x12) == 0) {
            SUB_MAP_STATE.layerX[1].part.whole =
                data_ov000_0220d868 + (actor->x - 0x80 - M2C_FIELD(&SUB_MAP_STATE, s16 *, 0x3E));
            SUB_MAP_STATE.layerY[1].part.whole =
                data_ov000_0220d864 + (actor->y - 0x60 - M2C_FIELD(&SUB_MAP_STATE, s16 *, 0x42));
        } else {
            dx = M2C_FIELD(data_021ab7a8, s16 *, 14);
            dy = M2C_FIELD(data_021ab7a8, s16 *, 16);
            SUB_MAP_STATE.layerX[1].value +=
                (dx / 100) * 0x10000 - (dx % 100) * 0x10000 / 100;
            SUB_MAP_STATE.layerY[1].value +=
                (dy / 100) * 0x10000 + (dy % 100) * 0x10000 / 100;
        }
        if (M2C_FIELD(data_021ab7a8, u16 *, 0x1e) == 0) {
            SUB_MAP_STATE.layerX[2].part.whole =
                data_ov000_0220d868 + (actor->x - 0x80 - M2C_FIELD(&SUB_MAP_STATE, s16 *, 0x3E));
            SUB_MAP_STATE.layerY[2].part.whole =
                data_ov000_0220d864 + (actor->y - 0x60 - M2C_FIELD(&SUB_MAP_STATE, s16 *, 0x42));
        } else {
            dx = M2C_FIELD(data_021ab7a8, s16 *, 26);
            dy = M2C_FIELD(data_021ab7a8, s16 *, 28);
            SUB_MAP_STATE.layerX[2].value +=
                (dx / 100) * 0x10000 - (dx % 100) * 0x10000 / 100;
            SUB_MAP_STATE.layerY[2].value +=
                (dy / 100) * 0x10000 + (dy % 100) * 0x10000 / 100;
        }
        if (actor->velX > 0) {
            data_ov000_0220d868++;
        } else if (actor->velX < 0) {
            data_ov000_0220d868--;
        }
        if (actor->velY > 0) {
            data_ov000_0220d864++;
        } else if (actor->velY < 0) {
            data_ov000_0220d864--;
        }
        if (data_ov000_0220d868 >= 0x1E) {
            data_ov000_0220d868 = 0x1E;
        } else if (data_ov000_0220d868 <= -0x1E) {
            data_ov000_0220d868 = -0x1E;
        }
        if (data_ov000_0220d864 >= 0) {
            data_ov000_0220d864 = 0;
        } else if (data_ov000_0220d864 <= -0xF) {
            data_ov000_0220d864 = -0xF;
        }
        SUB_MAP_STATE.targetX.value      = 0;
        SUB_MAP_STATE.targetY.value      = 0;
        SUB_MAP_STATE.targetX.part.whole = SUB_MAP_STATE.x.part.whole;
        SUB_MAP_STATE.targetY.part.whole = SUB_MAP_STATE.y.part.whole;
        return;
    }
    SUB_MAP_STATE.distanceX -= SUB_MAP_STATE.stepX;
    SUB_MAP_STATE.distanceY -= SUB_MAP_STATE.stepY;
    if (SUB_MAP_STATE.directionX < 0) {
        if (SUB_MAP_STATE.distanceX <= 0) {
            SUB_MAP_STATE.distanceX = 0;
            SUB_MAP_STATE.stepX     = 0;
        }
    } else if (SUB_MAP_STATE.directionX > 0) {
        if (SUB_MAP_STATE.distanceX >= 0) {
            SUB_MAP_STATE.distanceX = 0;
            SUB_MAP_STATE.stepX     = 0;
        }
    } else {
        SUB_MAP_STATE.distanceX = 0;
        SUB_MAP_STATE.stepX     = 0;
    }
    if (SUB_MAP_STATE.directionY < 0) {
        if (SUB_MAP_STATE.distanceY <= 0) {
            SUB_MAP_STATE.distanceY = 0;
            SUB_MAP_STATE.stepY     = 0;
        }
    } else if (SUB_MAP_STATE.directionY > 0) {
        if (SUB_MAP_STATE.distanceY >= 0) {
            SUB_MAP_STATE.distanceY = 0;
            SUB_MAP_STATE.stepY     = 0;
        }
    } else {
        SUB_MAP_STATE.distanceY = 0;
        SUB_MAP_STATE.stepY     = 0;
    }
    x = SUB_MAP_STATE.targetX.part.whole - M2C_FIELD(&SUB_MAP_STATE, s16 *, 0x3E);
    y = SUB_MAP_STATE.targetY.part.whole - M2C_FIELD(&SUB_MAP_STATE, s16 *, 0x42);
    SUB_MAP_STATE.x.part.whole = x;
    SUB_MAP_STATE.y.part.whole = y;
    if (M2C_FIELD(data_021ab7a8, u16 *, 0x6) == 0) {
        SUB_MAP_STATE.layerX[0].part.whole = x;
        SUB_MAP_STATE.layerY[0].part.whole = y;
    } else {
        dx = M2C_FIELD(data_021ab7a8, s16 *, 2);
        dy = M2C_FIELD(data_021ab7a8, s16 *, 4);
        SUB_MAP_STATE.layerX[0].value +=
            (dx / 100) * 0x10000 - (dx % 100) * 0x10000 / 100;
        SUB_MAP_STATE.layerY[0].value +=
            (dy / 100) * 0x10000 + (dy % 100) * 0x10000 / 100;
    }
    if (M2C_FIELD(data_021ab7a8, u16 *, 0x12) == 0) {
        SUB_MAP_STATE.layerX[1].part.whole =
            SUB_MAP_STATE.targetX.part.whole - M2C_FIELD(&SUB_MAP_STATE, s16 *, 0x3E);
        SUB_MAP_STATE.layerY[1].part.whole =
            SUB_MAP_STATE.targetY.part.whole - M2C_FIELD(&SUB_MAP_STATE, s16 *, 0x42);
    } else {
        dx = M2C_FIELD(data_021ab7a8, s16 *, 14);
        dy = M2C_FIELD(data_021ab7a8, s16 *, 16);
        SUB_MAP_STATE.layerX[1].value +=
            (dx / 100) * 0x10000 - (dx % 100) * 0x10000 / 100;
        SUB_MAP_STATE.layerY[1].value +=
            (dy / 100) * 0x10000 + (dy % 100) * 0x10000 / 100;
    }
    if (M2C_FIELD(data_021ab7a8, u16 *, 0x1e) == 0) {
        SUB_MAP_STATE.layerX[2].part.whole =
            SUB_MAP_STATE.targetX.part.whole - M2C_FIELD(&SUB_MAP_STATE, s16 *, 0x3E);
        SUB_MAP_STATE.layerY[2].part.whole =
            SUB_MAP_STATE.targetY.part.whole - M2C_FIELD(&SUB_MAP_STATE, s16 *, 0x42);
    } else {
        dx = M2C_FIELD(data_021ab7a8, s16 *, 26);
        dy = M2C_FIELD(data_021ab7a8, s16 *, 28);
        SUB_MAP_STATE.layerX[2].value +=
            (dx / 100) * 0x10000 - (dx % 100) * 0x10000 / 100;
        SUB_MAP_STATE.layerY[2].value +=
            (dy / 100) * 0x10000 + (dy % 100) * 0x10000 / 100;
    }
}

/* Updates the main screen's map each frame: clamps its scroll and its layers'
 * scroll, uploads their tiles to VRAM and sets their backgrounds' offsets. */
void tickMainMap(void) {
    /* match depends on the pointers' declaration order: it maps them to the
     * original's registers. */
    s16 *pX0;
    s16 *pY0;
    s16 *pX1;
    s16 *pY1;
    s16 *pX2;
    s16 *pY2;
    s16 *pMainX;
    s16 *pMainY;
    struct VramCopy copy;

    getCurrentTask();
    CLEAR(&copy, sizeof(copy));
    if (data_021ab7b0 == NULL) {
        return;
    }
    func_ov000_021fd41c();
    pX0    = &MAIN_MAP_STATE.layerX[0].part.whole;
    pY0    = &MAIN_MAP_STATE.layerY[0].part.whole;
    pX1    = &MAIN_MAP_STATE.layerX[1].part.whole;
    pY1    = &MAIN_MAP_STATE.layerY[1].part.whole;
    pX2    = &MAIN_MAP_STATE.layerX[2].part.whole;
    pY2    = &MAIN_MAP_STATE.layerY[2].part.whole;
    pMainX = &MAIN_MAP_STATE.x.part.whole;
    pMainY = &MAIN_MAP_STATE.y.part.whole;
    if (*pMainX < 0) {
        *pMainX = 0;
    }
    if (*pMainY < 0) {
        *pMainY = 0;
    }
    if (*pMainX > MAIN_MAP_STATE.width * 8 - 0x100) {
        *pMainX = MAIN_MAP_STATE.width * 8 - 0x100;
    }
    if (*pMainY > MAIN_MAP_STATE.height * 8 - 0xC0) {
        *pMainY = MAIN_MAP_STATE.height * 8 - 0xC0;
    }
    if (M2C_FIELD(data_021ab7b0, u16 *, 6) != 0) {
        if (*pX0 < 0) {
            *pX0 = MAIN_MAP_STATE.layerWidth[0] * 8;
        }
        if (*pY0 < 0) {
            *pY0 = MAIN_MAP_STATE.layerHeight[0] * 8;
        }
        if (*pX0 > MAIN_MAP_STATE.layerWidth[0] * 8) {
            *pX0 = 0;
        }
        if (*pY0 > MAIN_MAP_STATE.layerHeight[0] * 8) {
            *pY0 = 0;
        }
    } else {
        if (*pX0 < 0) {
            *pX0 = 0;
        }
        if (*pY0 < 0) {
            *pY0 = 0;
        }
        if (*pX0 > MAIN_MAP_STATE.layerWidth[0] * 8 - 0x100) {
            *pX0 = MAIN_MAP_STATE.layerWidth[0] * 8 - 0x100;
        }
        if (*pY0 > MAIN_MAP_STATE.layerHeight[0] * 8 - 0xC0) {
            *pY0 = MAIN_MAP_STATE.layerHeight[0] * 8 - 0xC0;
        }
    }
    if (M2C_FIELD(data_021ab7b0, u16 *, 0x12) != 0) {
        if (*pX1 < 0) {
            *pX1 = MAIN_MAP_STATE.layerWidth[1] * 8;
        }
        if (*pY1 < 0) {
            *pY1 = MAIN_MAP_STATE.layerHeight[1] * 8;
        }
        if (*pX1 > MAIN_MAP_STATE.layerWidth[1] * 8) {
            *pX1 = 0;
        }
        if (*pY1 > MAIN_MAP_STATE.layerHeight[1] * 8) {
            *pY1 = 0;
        }
    } else {
        if (*pX1 < 0) {
            *pX1 = 0;
        }
        if (*pY1 < 0) {
            *pY1 = 0;
        }
        if (*pX1 > MAIN_MAP_STATE.layerWidth[1] * 8 - 0x100) {
            *pX1 = MAIN_MAP_STATE.layerWidth[1] * 8 - 0x100;
        }
        if (*pY1 > MAIN_MAP_STATE.layerHeight[1] * 8 - 0xC0) {
            *pY1 = MAIN_MAP_STATE.layerHeight[1] * 8 - 0xC0;
        }
    }
    if (M2C_FIELD(data_021ab7b0, u16 *, 0x1E) != 0) {
        if (*pX2 < 0) {
            *pX2 = MAIN_MAP_STATE.layerWidth[2] * 8;
        }
        if (*pY2 < 0) {
            *pY2 = MAIN_MAP_STATE.layerHeight[2] * 8;
        }
        if (*pX2 > MAIN_MAP_STATE.layerWidth[2] * 8) {
            *pX2 = 0;
        }
        if (*pY2 > MAIN_MAP_STATE.layerHeight[2] * 8) {
            *pY2 = 0;
        }
    } else {
        if (*pX2 < 0) {
            *pX2 = 0;
        }
        if (*pY2 < 0) {
            *pY2 = 0;
        }
        if (*pX2 > MAIN_MAP_STATE.layerWidth[2] * 8 - 0x100) {
            *pX2 = MAIN_MAP_STATE.layerWidth[2] * 8 - 0x100;
        }
        if (*pY2 > MAIN_MAP_STATE.layerHeight[2] * 8 - 0xC0) {
            *pY2 = MAIN_MAP_STATE.layerHeight[2] * 8 - 0xC0;
        }
    }
    if (data_ov000_0220d884 != NULL) {
        func_0204306c(data_ov000_0220d884->data, data_021afd68, MAIN_MAP_STATE.layerX[0].part.whole >> 3,
                      MAIN_MAP_STATE.layerY[0].part.whole >> 3, MAIN_MAP_STATE.layerWidth[0], MAIN_MAP_STATE.layerHeight[0]);
        copy.src  = data_021afd68;
        copy.dest = (void *) func_020db72c();
        copy.size = 0x1000;
        queueVramTransfer(&copy);
        setMainBgOffset(2, (s16) (MAIN_MAP_STATE.layerX[0].part.whole & 7),
                        (s16) (MAIN_MAP_STATE.layerY[0].part.whole & 7));
    }
    if (data_ov000_0220d878 != NULL) {
        void *buffer = data_021b0d68;

        func_0204306c(data_ov000_0220d878->data, buffer, MAIN_MAP_STATE.layerX[1].part.whole >> 3,
                      MAIN_MAP_STATE.layerY[1].part.whole >> 3, MAIN_MAP_STATE.layerWidth[1], MAIN_MAP_STATE.layerHeight[1]);
        copy.src  = buffer;
        copy.dest = (void *) func_020db620();
        copy.size = 0x1000;
        queueVramTransfer(&copy);
        setMainBgOffset(3, (s16) (MAIN_MAP_STATE.layerX[1].part.whole & 7),
                        (s16) (MAIN_MAP_STATE.layerY[1].part.whole & 7));
    }
    if (data_ov000_0220d8b4 != NULL) {
        void *buffer = data_021b1d68;

        func_0204306c(data_ov000_0220d8b4->data, buffer, MAIN_MAP_STATE.layerX[2].part.whole >> 3,
                      MAIN_MAP_STATE.layerY[2].part.whole >> 3, MAIN_MAP_STATE.layerWidth[2], MAIN_MAP_STATE.layerHeight[2]);
        copy.src  = buffer;
        copy.dest = (void *) func_020db7d8();
        copy.size = 0x1000;
        queueVramTransfer(&copy);
        setMainBgOffset(1, (s16) (MAIN_MAP_STATE.layerX[1].part.whole & 7),
                        (s16) (MAIN_MAP_STATE.layerY[1].part.whole & 7));
    }
}
