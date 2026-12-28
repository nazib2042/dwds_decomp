#include "battle/battle_mode/map_scroll.h"
#include "battle/battle_mode/battle_end_flow.h"
#include "battle/battle_mode/battle_map.h"
#include "battle/battle_mode/data.h"
#include "engine/bg/bg_layers.h"
#include "engine/data.h"
#include "engine/input/touch.h"
#include "engine/libs.h"
#include "engine/system/display.h"
#include "engine/system/system.h"
#include "engine/ui/dial.h"
#include "field/map/map_task_end.h"
#include "nitro/g2d.h"

/* Frees the battle map's files, its layers' files and puts its scroll back to
 * the start. */
void freeBattleMap(void) {
    s32 i;

    getCurrentTask();
    if (data_ov002_0225a780.paletteFile != NULL) {
        heapFree(data_ov002_0225a780.paletteFile);
        data_ov002_0225a780.paletteFile = NULL;
    }
    if (data_ov002_0225a780.charFile != NULL) {
        heapFree(data_ov002_0225a780.charFile);
        data_ov002_0225a780.charFile = NULL;
    }
    if (data_ov002_0225a780.screenFile != NULL) {
        heapFree(data_ov002_0225a780.screenFile);
        data_ov002_0225a780.screenFile = NULL;
    }
    if (data_ov002_0225a798.paletteFile != NULL) {
        heapFree(data_ov002_0225a798.paletteFile);
        data_ov002_0225a798.paletteFile = NULL;
    }
    if (data_ov002_0225a798.charFile != NULL) {
        heapFree(data_ov002_0225a798.charFile);
        data_ov002_0225a798.charFile = NULL;
    }
    if (data_ov002_0225a798.screenFile != NULL) {
        heapFree(data_ov002_0225a798.screenFile);
        data_ov002_0225a798.screenFile = NULL;
    }
    for (i = 0; i < 8; i++) {
        if (data_021ab8e8[i].charsFile != NULL) {
            heapFree(data_021ab8e8[i].charsFile);
            data_021ab8e8[i].charsFile = NULL;
        }
        if (data_021ab8e8[i].anim != NULL) {
            heapFree(data_021ab8e8[i].anim);
            data_021ab8e8[i].anim = NULL;
        }
        if (data_021ab868[i].charsFile != NULL) {
            heapFree(data_021ab868[i].charsFile);
            data_021ab868[i].charsFile = NULL;
        }
        if (data_021ab868[i].anim != NULL) {
            heapFree(data_021ab868[i].anim);
            data_021ab868[i].anim = NULL;
        }
    }
    resetMapScroll();
}

/* Updates the battle map's layers, their scroll and the screen backgrounds'
 * offsets each frame. */
void updateBattleMapScroll(void) {
    struct VramCopy copy;
    s16 *x0;
    s16 *y0;
    s16 *x1;
    s16 *y1;
    s32 scale;

    findTask(data_ov002_0225a770);
    getCurrentTask();
    CLEAR(&copy, sizeof(copy));
    updateMapLayerAnims();
    BATTLE_MAP_SCROLL.y[1].part.whole = BATTLE_MAP_SCROLL.y[0].part.whole;
    scale = _s32_div_f(BATTLE_MAP_SCROLL.x[0].part.whole * 1000, BATTLE_MAP_SCROLL.width[0] * 8 - 256);
    BATTLE_MAP_SCROLL.x[1].part.whole = (u32) (scale * (BATTLE_MAP_SCROLL.width[1] * 8 - 256)) / 1000;
    x0                                = &BATTLE_MAP_SCROLL.x[0].part.whole;
    y0                                = &BATTLE_MAP_SCROLL.y[0].part.whole;
    x1                                = &BATTLE_MAP_SCROLL.x[1].part.whole;
    y1                                = &BATTLE_MAP_SCROLL.y[1].part.whole;
    if (*x0 < 0) {
        *x0 = 0;
    }
    if (*y0 < 0) {
        *y0 = 0;
    }
    if (*x0 > BATTLE_MAP_SCROLL.width[0] * 8 - 256) {
        *x0 = BATTLE_MAP_SCROLL.width[0] * 8 - 256;
    }
    if (*y0 > BATTLE_MAP_SCROLL.height[0] * 8 - 192) {
        *y0 = BATTLE_MAP_SCROLL.height[0] * 8 - 192;
    }
    if (*x1 < 0) {
        *x1 = 0;
    }
    if (*y1 < 0) {
        *y1 = 0;
    }
    if (*x1 > BATTLE_MAP_SCROLL.width[1] * 8 - 256) {
        *x1 = BATTLE_MAP_SCROLL.width[1] * 8 - 256;
    }
    if (*y1 > BATTLE_MAP_SCROLL.height[1] * 8 - 192) {
        *y1 = BATTLE_MAP_SCROLL.height[1] * 8 - 192;
    }
    if (data_ov002_0225a774 != NULL) {
        copyWrappedMapLayerWindow(data_ov002_0225a774->data, data_021afd68, BATTLE_MAP_SCROLL.x[0].part.whole >> 3,
                                  BATTLE_MAP_SCROLL.y[0].part.whole >> 3, BATTLE_MAP_SCROLL.width[0],
                                  BATTLE_MAP_SCROLL.height[0]);
        copy.src  = data_021afd68;
        copy.dest = (void *) G2_GetBG3ScrPtr();
        copy.size = 0x1000;
        queueVramTransfer(&copy);
    }
    if (data_ov002_0225a768 != NULL) {
        void *buffer = data_021b0d68;

        copyWrappedMapLayerWindow(data_ov002_0225a768->data, buffer, BATTLE_MAP_SCROLL.x[1].part.whole >> 3,
                                  BATTLE_MAP_SCROLL.y[1].part.whole >> 3, BATTLE_MAP_SCROLL.width[1],
                                  BATTLE_MAP_SCROLL.height[1]);
        copy.src  = buffer;
        copy.dest = (void *) G2_GetBG2ScrPtr();
        copy.size = 0x1000;
        queueVramTransfer(&copy);
    }
    setMainBgOffset(3, (s16) (BATTLE_MAP_SCROLL.x[0].part.whole & 7), (s16) (BATTLE_MAP_SCROLL.y[0].part.whole & 7));
    setMainBgOffset(2, (s16) (BATTLE_MAP_SCROLL.x[1].part.whole & 7), (s16) (BATTLE_MAP_SCROLL.y[1].part.whole & 7));
}

/* The map's scroll task, which startMapScrollTask starts: from its second
 * frame on, the stylus scrolls the map. */
void tickMapScrollTask(void) {
    struct MapScrollTask *task = (struct MapScrollTask *) getCurrentTask();

    switch (task->step) {
        case 0:
            task->step++;
            break;
        case 1:
            scrollMapByTouch();
            break;
    }
    updateBattleMapScroll();
}

/* While allowed, a touch near an edge of the screen scrolls the map toward it. */
void scrollMapByTouch(void) {
    u16 x;
    u16 y;

    if (TOUCH_SCROLL_ENABLED == 0) {
        return;
    }
    if (getTouchHeld() == 0) {
        return;
    }
    x = getTouchX();
    y = getTouchY();
    if (x < 120) {
        BATTLE_MAP_SCROLL.x[0].part.whole -= 2;
    } else if (x > 136) {
        BATTLE_MAP_SCROLL.x[0].part.whole += 2;
    }
    if (y < 90) {
        BATTLE_MAP_SCROLL.y[0].part.whole -= 2;
    } else if (y > 102) {
        BATTLE_MAP_SCROLL.y[0].part.whole += 2;
    }
}

/* Stops the stylus from scrolling the map. */
void disableTouchScroll(void) {
    TOUCH_SCROLL_ENABLED = 0;
}

/* Lets the stylus scroll the map. */
void enableTouchScroll(void) {
    TOUCH_SCROLL_ENABLED = 1;
}

/* Finds the step of a layer's animation that the given frame is in, or
 * 0xFFFF if its list ends first. */
u16 findMapLayerAnimStep(struct BattleMapLayerAnim *anim, u16 frame) {
    u16 i    = 0;
    u16 time = 0;

    for (;; i++) {
        if (anim->frames[i].duration == 0xFFFF) {
            return 0xFFFF;
        }
        time += anim->frames[i].duration;
        if (time >= frame) {
            return i;
        }
    }
}

/* Steps the battle map's animated layers and queues the tiles of each step
 * that changed to VRAM. */
void updateMapLayerAnims(void) {
    /* match depends on the separate anim2: it gives the original's registers
     * for the second loop. */
    struct VramCopy copy = {0};
    s32 i;
    u8 *data;
    u16 frame;
    struct BattleMapLayerAnim *anim;
    struct BattleMapLayerAnim *anim2;

    for (i = 0; i < (data_ov002_0225a760 >> 1); i++) {
        anim = data_021ab8e8[i].anim;
        if (anim == NULL) {
            continue;
        }
        data  = data_021ab8e8[i].chars->data;
        frame = findMapLayerAnimStep(anim, data_021ab8e8[i].time);
        if (frame == 0xFFFF) {
            data_021ab8e8[i].time = 0;
            frame                 = 0;
        }
        if (frame != data_021ab8e8[i].frame) {
            copy.src  = data + anim->frames[frame].firstTile * 32;
            copy.dest = (u8 *) G2_GetBG3CharPtr() + anim->destTile * 32;
            copy.size = (anim->frames[frame].lastTile - anim->frames[frame].firstTile) * 32;
            queueVramTransfer(&copy);
            data_021ab8e8[i].frame = frame;
        }
        data_021ab8e8[i].time++;
    }
    for (i = 0; i < (data_ov002_0225a760 >> 1); i++) {
        anim2 = data_021ab868[i].anim;
        if (anim2 == NULL) {
            continue;
        }
        data  = data_021ab868[i].chars->data;
        frame = findMapLayerAnimStep(anim2, data_021ab868[i].time);
        if (frame == 0xFFFF) {
            data_021ab868[i].time = 0;
            frame                 = 0;
        }
        if (frame != data_021ab868[i].frame) {
            copy.src  = data + anim2->frames[frame].firstTile * 32;
            copy.dest = (u8 *) G2_GetBG2CharPtr() + anim2->destTile * 32;
            copy.size = (anim2->frames[frame].lastTile - anim2->frames[frame].firstTile) * 32;
            queueVramTransfer(&copy);
            data_021ab868[i].frame = frame;
        }
        data_021ab868[i].time++;
    }
    if (data_ov002_0225a760 < 16) {
        data_ov002_0225a760++;
    }
}

/* Scrolls the map to (x, y). */
void setMapScroll(s16 x, s16 y) {
    BATTLE_MAP_SCROLL.x[0].part.whole = x;
    BATTLE_MAP_SCROLL.y[0].part.whole = y;
}

/* Scrolls the map by the given amount. */
void scrollMapBy(union Fixed16 dx, union Fixed16 dy) {
    BATTLE_MAP_SCROLL.x[0].value += dx.value;
    BATTLE_MAP_SCROLL.y[0].value += dy.value;
}

/* The overlay 2 data object sections, in mwccarm's section order. */
u16 data_ov002_0225a760;
struct NNSG2dPaletteData *data_ov002_0225a778;
struct CharacterData *data_ov002_0225a764;
struct CharacterData *data_ov002_0225a77c;
struct NNSG2dPaletteData *data_ov002_0225a76c;
s32 data_ov002_0225a770;
struct ScreenData *data_ov002_0225a774;
struct ScreenData *data_ov002_0225a768;
struct BgGraphics data_ov002_0225a798;
struct BgGraphics data_ov002_0225a780;

u16 data_ov002_02256f60[16] = {32767, 32767, 32767, 32767, 32767, 32767, 32767, 32767,
                               32767, 32767, 32767, 32767, 32767, 32767, 32767, 32767};
