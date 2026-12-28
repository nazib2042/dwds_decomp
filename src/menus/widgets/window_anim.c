#include "menus/widgets/window_anim.h"
#include "engine/bg/bg_affine.h"
#include "engine/bg/bg_layers.h"
#include "engine/data.h"
#include "engine/libs.h"
#include "engine/text/font.h"
#include "engine/window/window.h"
#include "engine/window/window_draw.h"
#include "menus/widgets/digimon_detail_draw.h"
#include "menus/widgets/icon_display.h"
#include "menus/widgets/item_displays.h"
#include "menus/widgets/item_menu_panel.h"
#include "menus/widgets/number_display.h"
#include "menus/widgets/skill_displays.h"
#include "menus/widgets/status_window_draw.h"

/* The menu displays' task: draws every display, then runs the windows'
 * slides and close animations. */
void tickMenuDisplays(void) {
    redrawDigimonDetails();
    redrawStatusWindows();
    drawNumberDisplays();
    redrawAbilityDisplay();
    redrawAbilityListDisplay();
    redrawMoveDisplay();
    redrawMoveListDisplay();
    redrawEquipmentDisplay();
    redrawEquippedDisplay();
    redrawItemRecordDisplay();
    redrawBagDisplay();
    redrawItemNameDisplay();
    redrawKeyItemDisplay();
    redrawItemMenuPanels();
    placeIconDisplaySprite();
    tickWindowSlides();
    tickWindowCloses();
}

/* Starts sliding a window to params' position, in one of 8 slots; does
 * nothing when every slot is busy. */
void startWindowSlide(const struct WindowSlideParams *params) {
    s32 i;
    struct WindowSlide *slide;
    struct Window *window;

    slide = WINDOW_SLIDES;
    for (i = 0; i < 8; i++) {
        if (slide->flags == 0) {
            break;
        }
        slide++;
    }
    if (i == 8) {
        return;
    }
    slide          = &WINDOW_SLIDES[i];
    window         = getWindow(params->window);
    slide->flags   = 1;
    slide->window  = params->window;
    slide->targetX = params->x;
    slide->targetY = params->y;
    slide->speed   = params->speed;
    slide->stepX   = slide->targetX - window->x;
    if (slide->stepX < 0) {
        slide->stepX = -slide->speed;
    } else if (slide->stepX > 0) {
        slide->stepX = slide->speed;
    } else {
        slide->stepX = 0;
    }
    slide->stepY = slide->targetY - window->y;
    if (slide->stepY < 0) {
        slide->stepY = -slide->speed;
    } else if (slide->stepY > 0) {
        slide->stepY = slide->speed;
    } else {
        slide->stepY = 0;
    }
}

/* Whether the window has no slide going on: 0 while it slides. */
s32 isWindowSlideDone(s32 window) {
    s32 i;
    struct WindowSlide *slide;

    slide = WINDOW_SLIDES;
    for (i = 0; i < 8; i++) {
        if ((slide->flags & 1) && slide->window == window) {
            return 0;
        }
        slide++;
    }
    return 1;
}

/* Ends the slide of window, freeing its slot if it has one. */
void endWindowSlide(s32 window) {
    s32 i;
    struct WindowSlide *slide;

    slide = WINDOW_SLIDES;
    for (i = 0; i < 8; i++) {
        if ((slide->flags & 1) && slide->window == window) {
            memset(slide, -1, sizeof(struct WindowSlide));
            slide->flags = 0;
        }
        slide++;
    }
}

/* Moves a window a step along its slide; returns 1 once both axes arrived. */
u8 stepWindowSlide(s32 window, s16 targetX, s16 targetY, s16 stepX, s16 stepY) {
    struct Window *win;
    s16 x;
    s16 y;
    u8 flags = 0;

    win = getWindow(window);
    if (win == NULL) {
        return 1;
    }
    /* match depends on loading win->y before the x steps and adding stepY
     * afterwards: the original schedules the y load before the x branch. */
    y = win->y;
    x = win->x + stepX;
    if (stepX < 0) {
        if (x <= targetX) {
            x = targetX;
            flags |= 1;
        }
    } else if (stepX > 0) {
        if (x >= targetX) {
            x = targetX;
            flags |= 1;
        }
    } else {
        flags |= 1;
    }
    y += stepY;
    if (stepY < 0) {
        if (y <= targetY) {
            y = targetY;
            flags |= 2;
        }
    } else if (stepY > 0) {
        if (y >= targetY) {
            y = targetY;
            flags |= 2;
        }
    } else {
        flags |= 2;
    }
    setWindowRedrawRect(window, x, y);
    return flags == 3;
}

/* Moves every sliding window a step and ends the slides that arrived. */
void tickWindowSlides(void) {
    s32 i;
    struct WindowSlide *slide;

    slide = WINDOW_SLIDES;
    for (i = 0; i < 8; i++) {
        if (slide->flags & 1) {
            if (stepWindowSlide(slide->window, slide->targetX, slide->targetY, slide->stepX, slide->stepY) == 1) {
                endWindowSlide(slide->window);
            }
        }
        slide++;
    }
}

/* Starts closing a window, in one of 8 slots; does nothing when every slot
 * is busy. */
void startWindowClose(const struct WindowCloseParams *params) {
    s32 i;
    struct WindowCloseAnim *anim;

    anim = WINDOW_CLOSES;
    for (i = 0; i < 8; i++) {
        if (anim->flags == 0) {
            break;
        }
        anim++;
    }
    if (i == 8) {
        return;
    }
    anim        = &WINDOW_CLOSES[i];
    anim->state = 0;
    anim->flags = 1;
    anim->flags |= params->flags;
    anim->window = params->window;
    anim->width  = 100;
    anim->height = 100;
    anim->step   = -15;
}

/* Whether the window has no close animation going on: 0 while it closes. */
s32 isWindowCloseDone(s32 window) {
    s32 i;
    struct WindowCloseAnim *anim;

    anim = WINDOW_CLOSES;
    for (i = 0; i < 8; i++) {
        if ((anim->flags & 1) && anim->window == window) {
            return 0;
        }
        anim++;
    }
    return 1;
}

/* Runs a frame of a window's close animation: shrinks its map vertically,
 * then horizontally, and frees it when it is done. */
s32 tickWindowClose(struct WindowCloseAnim *anim) {
    struct Window *window;
    struct GfxSlot *slot;
    s16 size;

    window = getWindow(anim->window);
    slot   = getGfxSlot(window->gfxSlot);
    if (slot->unk28 == NULL) {
        return 1;
    }
    size = 0;
    if (slot->unk28->unk0 > 0x100) {
        size += 1;
    }
    if (slot->unk28->unk2 > 0x100) {
        size += 2;
    }
    copyBgTilesRectFromParams(window->unk2A, window->unk2C, window->width, window->height, slot->unk28->unk0 >> 3,
                              slot->unk28->data, window->unk20, size, (u16) ((s16) slot->unk6 | (slot->palette << 12)));
    switch (anim->state) {
        case 0:
            if (anim->flags & 2) {
                fillWindowMap24(anim->window, 0, 0, window->width, window->height, 0);
            }
            anim->state++;
            /* fall through */
        case 1:
            anim->height += anim->step;
            if (anim->height <= 10) {
                anim->height = 10;
                anim->state++;
            }
            shrinkWindowMapVertical(window->unk20, 0, anim->height, window->width, window->height);
            redrawWindow(anim->window);
            break;
        case 2:
            anim->width += anim->step;
            if (anim->width <= 0) {
                anim->width = 0;
                anim->state++;
            }
            shrinkWindowMapVertical(window->unk20, 0, anim->height, window->width, window->height);
            shrinkWindowMapHorizontal(window->unk20, 0, anim->width, window->width, window->height);
            redrawWindow(anim->window);
            break;
        case 3:
            if (anim->flags & 4) {
                anim->flags &= ~4;
                if (anim->window != 0xFF) {
                    closeWindow(anim->window);
                    anim->window = 0xFF;
                }
            }
            memset(anim, -1, sizeof(struct WindowCloseAnim));
            anim->flags = 0;
            return 1;
    }
    return 0;
}

/* Runs a frame of every window's close animation. */
void tickWindowCloses(void) {
    s32 i;
    struct WindowCloseAnim *anim;

    anim = WINDOW_CLOSES;
    for (i = 0; i < 8; i++) {
        if (anim->flags & 1) {
            tickWindowClose(anim);
        }
        anim++;
    }
}

/* Shrinks a window's tile map horizontally toward its middle by percent,
 * filling the outer columns with color. */
void shrinkWindowMapHorizontal(u16 *map, u16 color, s16 percent, s16 width, s16 height) {
    u16 top;
    u16 bottom;
    u16 mid;
    s32 i;
    s32 j;
    s16 size;
    /* match depends on the declaration order: size after i and j gives the
     * original's registers. */

    if (width % 2) {
        mid    = width / 2;
        bottom = width / 2;
        top    = width / 2;
    } else {
        top = width / 2 - 1;
        mid = width / 2;
        /* match depends on top + 1: the even branch computes bottom from the
         * masked top. */
        bottom = top + 1;
    }
    if (percent > 100) {
        percent = 100;
    }
    if (percent < 0) {
        percent = 0;
    }
    size = percent * width / 100 / 2;
    /* match depends on writing the offset inline in the index: mwcc hoists
     * width / 2 - size into the loop preheader after its guard. */
    for (i = 0; i < size; i++) {
        for (j = 0; j < height; j++) {
            map[j * width + top - i]    = map[j * width + top - i - (width / 2 - size)];
            map[j * width + bottom + i] = map[j * width + bottom + i + (width / 2 - size)];
        }
    }
    for (i = size; i < mid; i++) {
        for (j = 0; j < height; j++) {
            map[j * width + top - i]    = color;
            map[j * width + bottom + i] = color;
        }
    }
    if (mid - size <= 0) {
        return;
    }
    for (j = 0; j < height; j++) {
        map[j * width]             = color;
        map[j * width + width - 1] = color;
    }
}

/* Shrinks a window's tile map vertically toward its middle by percent,
 * filling the outer rows with color. */
void shrinkWindowMapVertical(u16 *map, u16 color, s16 percent, s16 width, s16 height) {
    u16 top;
    u16 bottom;
    u16 mid;
    s16 size;
    s32 i;
    s32 j;

    if (height % 2) {
        mid    = height / 2;
        bottom = height / 2;
        top    = height / 2;
    } else {
        top = height / 2 - 1;
        mid = height / 2;
        /* match depends on top + 1: the even branch computes bottom from the
         * masked top. */
        bottom = top + 1;
    }
    if (percent > 100) {
        percent = 100;
    }
    if (percent < 0) {
        percent = 0;
    }
    size = percent * height / 100 / 2;
    if (size <= 0) {
        size = 1;
    }
    /* match depends on writing the offset inline in the index: mwcc hoists
     * height / 2 - size into the loop preheader after its guard. */
    for (i = 0; i < size; i++) {
        for (j = 0; j < width; j++) {
            map[(top - i) * width + j]    = map[(top - i - (height / 2 - size)) * width + j];
            map[(bottom + i) * width + j] = map[(bottom + i + (height / 2 - size)) * width + j];
        }
    }
    for (i = size; i < mid; i++) {
        for (j = 0; j < width; j++) {
            map[(top - i) * width + j]    = color;
            map[(bottom + i) * width + j] = color;
        }
    }
    if (mid - size <= 0) {
        return;
    }
    for (j = 0; j < width; j++) {
        map[j]                        = color;
        map[(height - 1) * width + j] = color;
    }
}

/* Loads the window frame (file 0x60) into the given graphics slot for the
 * main screen's windows, unloading the one loaded before. */
s32 loadMainWindowFrameInSlot(s8 slot, s32 value) {
    void *files;

    files = getBgGraphicsFiles(0x60);
    if (MAIN_WINDOW_FRAME_SLOT != -1) {
        unloadMainWindowFrame();
    }
    MAIN_WINDOW_FRAME_SLOT = slot;
    return loadMainGfxFileOnCurrentBg(files, slot, -1, value);
}

/* Loads the window frame (file 0x60) into the given graphics slot for the
 * sub screen's windows, unloading the one loaded before. */
s32 loadSubWindowFrameInSlot(s8 slot, s32 value) {
    void *files;

    files = getBgGraphicsFiles(0x60);
    if (SUB_WINDOW_FRAME_SLOT != -1) {
        unloadSubWindowFrame();
    }
    SUB_WINDOW_FRAME_SLOT = slot;
    return loadSubGfxFileOnCurrentBg(files, slot, -1, value);
}

/* Unloads the main screen's window frame. */
void unloadMainWindowFrame(void) {
    if (MAIN_WINDOW_FRAME_SLOT == -1) {
        return;
    }
    releaseFontSlot(MAIN_WINDOW_FRAME_SLOT);
    MAIN_WINDOW_FRAME_SLOT = -1;
}

/* Unloads the sub screen's window frame. */
void unloadSubWindowFrame(void) {
    if (SUB_WINDOW_FRAME_SLOT == -1) {
        return;
    }
    releaseFontSlot(SUB_WINDOW_FRAME_SLOT);
    SUB_WINDOW_FRAME_SLOT = -1;
}

/* Creates a menu window from one of data_02116800's layouts, on the screen
 * flags picks; returns its index or 0xFF when that screen's frame is not
 * loaded. */
u8 createMenuWindow(s32 kind, u16 flags, s16 x, s16 y) {
    struct WindowParams params;
    s32 base;

    if (flags & 1) {
        if (SUB_WINDOW_FRAME_SLOT == -1) {
            return 0xFF;
        }
    } else {
        if (MAIN_WINDOW_FRAME_SLOT == -1) {
            return 0xFF;
        }
    }
    params.flags    = flags;
    params.x        = x;
    params.y        = y;
    params.gfxSlot  = (flags & 1) ? SUB_WINDOW_FRAME_SLOT : MAIN_WINDOW_FRAME_SLOT;
    base            = kind * 4;
    params.unk8     = data_02116800[base];
    params.unkA     = data_02116800[base + 1];
    params.width    = data_02116800[base + 2];
    params.height   = data_02116800[base + 3];
    params.unk10    = 0;
    params.unk12    = 0;
    params.unk14    = 0xFFFF;
    params.unk16    = 0xFFFF;
    params.unk18    = 0xFFFF;
    params.callback = NULL;
    return createWindow(&params);
}
