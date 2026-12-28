#include "engine/ui/dial.h"
#include "engine/data.h"
#include "engine/input/touch.h"
#include "engine/libs.h"
#include "engine/system/setup.h"
#include "engine/system/system.h"
#include "field/map/map_state.h"

/* Opens a dial with params and returns its task id, or -1 when all four are
 * open. */
s32 openDial(struct DialParams *params) {
    s32 *idSlot;
    struct DialTask *dial;
    s32 i;

    idSlot = NULL;
    for (i = 0; i < DIAL_COUNT; i++) {
        if (DIAL_TASK_IDS[i] == -1) {
            idSlot = &DIAL_TASK_IDS[i];
            break;
        }
    }
    if (idSlot == NULL) {
        return -1;
    }
    dial        = createTask(tickDial, 0xF00B);
    *idSlot     = getTaskId(dial);
    dial->unk1C = 0;
    dial->unk1E = 0;
    dial->unk1F = 0;
    dial->unk22 = 0;
    dial->unk20 = dial->unk22;
    dial->unk24 = 0;
    dial->unk26 = 0;
    dial->unk28 = 0;
    dial->unk2A = params->unk0;
    dial->unk2C = params->unk2;
    dial->unk2E = params->unk4;
    dial->unk30 = params->unk6;
    dial->angle = 0;
    dial->count = params->count;
    dial->step  = 0x100 / params->count;
    dial->unk38 = params->unk8;
    dial->unk3E = 0;
    dial->unk3C = 0;
    dial->unk3F = 0;
    setDialValue(*idSlot, params->value);
    return *idSlot;
}

/* Closes a dial. */
void closeDial(s32 id) {
    endDialTask(id);
}

/* A dial's task: turns it while it is not stopped. */
void tickDial(void) {
    struct DialTask *dial = (struct DialTask *) getCurrentTask();
    if (dial->unk1C != 0) {
        return;
    }
    updateDial(dial);
}

/* A dial's per-frame update: steps its snap timer, snaps its angle to the
 * nearest position and follows the touch around the ring. */
void updateDial(struct DialTask *dial) {
    s16 x = -1;
    s16 y = -1;
    s32 i;
    s32 moved;
    s32 distance;
    s16 rounded;
    s16 *angle;
    s32 length;
    s16 dir;

    if (dial->unk3E != 0) {
        dial->unk3E++;
        if (dial->unk3E % 3 != 0) {
            /* match depends on: *= -1 rather than unary minus, so the
             * compiler reuses the -1 in r5. */
            dial->unk3C *= -1;
        }
        if (dial->unk3E >= 12) {
            dial->unk3E = 0;
            dial->unk3C = 0;
            dial->unk1F = 0;
        }
    }
    if (dial->unk1F == 1) {
        dial->angle = (s16) dial->angle % 256;
        rounded     = (s16) ((dial->angle + dial->step / 2) % 256);
        moved       = 0;
        for (i = 0; i < dial->count; i++) {
            /* match depends on: the upper bounds on the left of > and on
             * moved = 1 after the snap, which keep the compares and the
             * constant loads as the original's. */
            if (dial->step * i <= rounded && dial->step * i + dial->step / 2 > rounded) {
                dial->angle += 4;
                if ((dial->angle + dial->step / 2) % 256 >= dial->step * i + dial->step / 2) {
                    dial->angle = dial->step * i;
                    dial->unk3E = 1;
                    dial->unk3C = 1;
                }
                moved = 1;
                break;
            }
            if (dial->step * i + dial->step / 2 < rounded && dial->step * (i + 1) > rounded) {
                dial->angle -= 4;
                if ((dial->angle + dial->step / 2) % 256 <= dial->step * i + dial->step / 2) {
                    dial->angle = dial->step * i;
                    dial->unk3E = 1;
                    dial->unk3C = 1;
                }
                moved = 1;
                break;
            }
        }
        if (moved == 0) {
            dial->unk1F = 0;
        }
        /* match depends on: normalizing dial->angle and using the pointer
         * only in the branch reloads the angle from memory. */
        angle       = &dial->angle;
        dial->angle = (s16) dial->angle % 256;
        if (dial->angle < 0) {
            *angle += 0x100;
        }
    }
    if (getTouchReleased() != 0) {
        dial->unk1F = 1;
        dial->unk1E = 0;
        dial->unk3F = 0;
        dial->value = getNearestDialPosition(dial);
        return;
    }
    if (getTouchHeld() != 0) {
        x = getTouchX();
        y = getTouchY();
    }
    /* The fixed-point distance in 256ths is kept for the direction. */
    length = (s32) _fmul(256.0f, func_0202d600((x - dial->unk2A) * (x - dial->unk2A) + (y - dial->unk2C) * (y - dial->unk2C)));
    distance = length / 256;
    if (distance <= dial->unk30 || distance >= dial->unk2E) {
        dial->unk1E = 0;
        if (getTouchPressed() != 0) {
            dial->unk3F = 1;
        }
        dial->value = getNearestDialPosition(dial);
        return;
    }
    if (dial->unk3F == 1) {
        dial->value = getNearestDialPosition(dial);
        return;
    }
    if (dial->unk1E == 0) {
        dial->unk1F = 0;
        dial->unk1E = 1;
        dial->unk20 = x;
        dial->unk22 = y;
        dial->unk24 = length;
        dir = getDirectionAngle((s16) (((y - dial->unk2C) << 16) / length), (s16) (((x - dial->unk2A) << 16) / length));
        dial->unk26 = dir;
        dial->unk28 = dial->angle;
        return;
    }
    dir         = getDirectionAngle((s16) (((y - dial->unk2C) << 16) / length), (s16) (((x - dial->unk2A) << 16) / length));
    dial->angle = dial->unk28 + (dial->unk26 - dir);
    angle       = &dial->angle;
    dial->angle = (s16) dial->angle % 256;
    if (dial->angle < 0) {
        *angle += 0x100;
    }
    dial->value = getNearestDialPosition(dial);
}

/* Looks a dial up. */
struct DialTask *getDial(s32 id) {
    return findDial(id);
}

/* The angle a dial shows. */
s16 getDialAngle(s32 id) {
    struct DialTask *dial;

    dial = findDial(id);
    if (dial != NULL) {
        return dial->angle + dial->unk3C;
    }
    return 0;
}

/* The dial position nearest the angle when it is near a position, else -1. */
s16 getNearestDialPosition(struct DialTask *dial) {
    s16 step    = dial->step;
    s16 rounded = (s16) (dial->angle + step / 2) % 256;
    s32 half;
    s32 remainder;

    if (dial != NULL) {
        remainder = dial->angle % step;
        half      = dial->unk38 / 2;
        if (remainder <= half || remainder >= step - half) {
            return (s16) (rounded / step);
        }
        return -1;
    }
    return -1;
}

/* Turns a dial to a position. */
void setDialValue(s32 id, s16 value) {
    struct DialTask *dial = findDial(id);
    if (dial == NULL) {
        return;
    }
    dial->angle = (s16) (value * dial->step) % 256;
    dial->value = value;
}

/* Turns a dial by delta and updates its position. */
void turnDial(s32 id, s32 delta) {
    struct DialTask *dial;
    s16 *angle;

    dial = findDial(id);
    if (dial == NULL) {
        return;
    }
    angle  = &dial->angle;
    *angle = *angle + delta;
    if (dial->angle < 0) {
        *angle += 0x100;
    }
    dial->angle = (s16) dial->angle % 256;
    dial->value = getNearestDialPosition(dial);
}

/* The position of a dial. */
s16 getDialValue(s32 id) {
    return findDial(id)->value;
}

/* Finds the angle a normalized direction (x, y) points at, 0 to 255. */
s16 getDirectionAngle(s32 x, s32 y) {
    s32 i;

    if (x >= 0) {
        if (y >= 0) {
            for (i = 0; i <= 0x40; i++) {
                if (y < COSINE_TABLE[i]) {
                    continue;
                }
                if (x <= SINE_TABLE[i]) {
                    return (s16) i;
                }
            }
        } else if (y < 0) {
            for (i = 0x40; i <= 0x80; i++) {
                if (y < COSINE_TABLE[i]) {
                    continue;
                }
                if (x >= SINE_TABLE[i]) {
                    return (s16) i;
                }
            }
        }
    } else if (x < 0) {
        if (y <= 0) {
            for (i = 0x80; i <= 0xC0; i++) {
                if (y > COSINE_TABLE[i]) {
                    continue;
                }
                if (x >= SINE_TABLE[i]) {
                    return (s16) i;
                }
            }
        } else if (y >= 0) {
            for (i = 0xC0; i < 0x100; i++) {
                if (y <= COSINE_TABLE[i] && x <= SINE_TABLE[i]) {
                    return (s16) i;
                }
            }
            if (y <= COSINE_TABLE[0] && x <= SINE_TABLE[0]) {
                return (s16) i;
            }
        }
    }
    return 0;
}

/* Looks a dial up by its task id. */
struct DialTask *findDial(s32 id) {
    s32 i;

    if (id == -1) {
        return NULL;
    }
    for (i = 0; i < DIAL_COUNT; i++) {
        if (DIAL_TASK_IDS[i] == id) {
            return findTask(id);
        }
    }
    return NULL;
}

/* Ends a dial's task by its id. */
void endDialTask(s32 id) {
    s32 i;

    if (id == -1) {
        return;
    }
    for (i = 0; i < DIAL_COUNT; i++) {
        if (DIAL_TASK_IDS[i] == id) {
            endTaskById(id);
            DIAL_TASK_IDS[i] = -1;
            return;
        }
    }
}

/* Copies a 32 by 32 tile window of a map layer at (x, y), wrapping at width
 * and height, to dst and its extra column to dst + 0x400. */
void copyWrappedMapLayerWindow(u16 *src, u16 *dst, s32 x, s32 y, u16 width, u16 height) {
    /* match depends on: this order of initialized declarations and x2 being
     * u32 give the original's spill slots and instruction order. */
    u16 *dst2 = dst + 0x400;
    u32 x2    = x + 0x20;
    s16 endX  = x2;
    s16 endY  = y + 0x20;
    s32 i;
    s32 j;
    s32 row;
    s32 col;

    row = y;
    for (i = y; i < endY; i++, row++) {
        if (row >= height) {
            row %= height;
        }
        col = x;
        for (j = x; j < endX; j++, col++) {
            if (col >= width) {
                col %= width;
            }
            *dst++ = src[row * width + col];
        }
        col = x2;
        for (j = x2; j < endX + 1; j++, col++) {
            if (col >= width) {
                col %= width;
            }
            *dst2++ = src[row * width + col];
        }
        dst2 += 0x1f;
    }
}

/* The main screen map's scroll and size; a NULL leaves its value out. */
void getMainMapView(s32 *x, s32 *y, u16 *width, u16 *height) {
    if (x != NULL) {
        *x = MAIN_MAP_STATE.x.value;
    }
    if (y != NULL) {
        *y = MAIN_MAP_STATE.y.value;
    }
    if (width != NULL) {
        *width = MAIN_MAP_STATE.width;
    }
    if (height != NULL) {
        *height = MAIN_MAP_STATE.height;
    }
}

/* The same for the sub screen's map. */
void getSubMapView(s32 *x, s32 *y, u16 *width, u16 *height) {
    if (x != NULL) {
        *x = SUB_MAP_STATE.x.value;
    }
    if (y != NULL) {
        *y = SUB_MAP_STATE.y.value;
    }
    if (width != NULL) {
        *width = SUB_MAP_STATE.width;
    }
    if (height != NULL) {
        *height = SUB_MAP_STATE.height;
    }
}
