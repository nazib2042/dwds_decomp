#define DIGIMON_LIST_SOURCE
#include "engine/ui/digimon_list.h"
#include "engine/bg/bg_layers.h"
#include "engine/data.h"
#include "engine/digimon/digimon_records.h"
#include "engine/digimon/game_data.h"
#include "engine/input/touch.h"
#include "engine/palette/palette_buffers.h"
#include "engine/palette/palette_fade.h"
#include "engine/sprite/sprite.h"
#include "engine/sprite/sprite_create.h"
#include "engine/sprite/sprite_draw.h"
#include "engine/system/display.h"
#include "engine/system/display_modes.h"
#include "engine/system/system.h"
#include "engine/text/font.h"
#include "engine/text/print_text.h"
#include "engine/text/text_banks.h"
#include "engine/text/window_text.h"
#include "engine/ui/buttons.h"
#include "engine/ui/gauge.h"
#include "engine/window/message_box.h"
#include "engine/window/popup.h"
#include "engine/window/window.h"
#include "engine/window/window_draw.h"
#include "farm/data.h"
#include "farm/farm_groups.h"
#include "farm/farm_queries.h"
#include "farm/farm_task.h"
#include "farm/farms.h"
#include "farm/goods_panel.h"
#include "farm/panel_digimon.h"
#include "farm/stats_window.h"
#include "nitro/gx.h"
#include "nitro/pad.h"

/* The shared headers do not declare these yet. */
extern u16 BIT_MASKS[];
s32 getDigimonFarmValue(s32 id);

/* Exact source prototypes for the window-image helpers; text_object.h is not
 * included here and its setWindowImageUnk8 declaration takes an s16 value, while
 * its callers pass the zero-extended u16. */
void setWindowImageUnk8(void *picture, u16 value);
void drawWindowPictureBg3(void *picture, s16 x, s16 y, u32 index);

/* An entry of the temporary sort buffers sortDigimonListByKey and sortDigimonListByText:
 * an id and the key or text it sorts by. */
struct SortEntry {
    /* 0x00 */ u16 id;
    /* 0x04 */ union {
        u32 key;
        u16 *text;
    } value;
};

/* Sets a bit of the bit array. */
void setBit(s32 index, u16 *bits) {
    bits[index / 16] |= BIT_MASKS[index % 16];
}

/* Clears a bit of the bit array. */
void clearBit(s32 index, u16 *bits) {
    /* match depends on the u32 complement: ~ uses mvn of the mask instead of
     * eor with -1. */
    bits[index / 16] &= BIT_MASKS[index % 16] ^ 0xFFFFFFFF;
}

/* Returns whether a bit of the bit array is set. */
s32 testBit(s32 index, u16 *bits) {
    return (bits[index / 16] & BIT_MASKS[index % 16]) != 0;
}

/* Sets up the curve through the three points of points in frames frames and
 * steps its first frame. */
void initCurve(s32 frames, s16 *points, struct Curve *curve) {
    s16 x0;
    s16 y0;
    s16 x2;
    s16 y2;
    s32 sx0;
    s32 sy0;
    s32 sx1;
    s32 sy1;
    s32 sx2;
    s32 sy2;

    /* match depends on the shifted locals and the order the points are
     * loaded and the fields set: they give the original's register and stack
     * allocation. */
    y2            = points[5];
    x0            = points[0];
    y0            = points[1];
    x2            = points[4];
    sx0           = x0 << 12;
    sy0           = y0 << 12;
    sx1           = points[2] << 12;
    sy1           = points[3] << 12;
    sx2           = x2 << 12;
    sy2           = y2 << 12;
    curve->x      = points[0];
    curve->y      = points[1];
    curve->endX   = points[4];
    curve->endY   = points[5];
    curve->startX = sx0;
    curve->accelX = ((sx0) -sx1 - sx1 + (sx2)) / (frames * frames);
    curve->velX   = (sx1 - sx0) / (frames / 2) - curve->accelX;
    curve->startY = sy0;
    curve->accelY = ((sy0) -sy1 - sy1 + (sy2)) / (frames * frames);
    curve->velY   = (sy1 - sy0) / (frames / 2) - curve->accelY;
    curve->frame  = 0;
    curve->frames = frames;
    stepCurve(curve);
}

/* Moves one frame along the curve; once there, puts it at the end and returns
 * FALSE. */
BOOL stepCurve(struct Curve *curve) {
    if (curve->frame >= curve->frames) {
        curve->x = curve->endX;
        curve->y = curve->endY;
        return FALSE;
    }
    curve->velX += curve->accelX;
    curve->x = (curve->velX * curve->frame + curve->startX) / 4096;
    curve->velY += curve->accelY;
    curve->y = (curve->velY * curve->frame + curve->startY) / 4096;
    curve->frame++;
    return TRUE;
}

/* Sorts the entries by their text, ascending for order 0 and descending for
 * order 1. */
void sortDigimonListByText(void *entries, s32 count, s32 order) {
    struct SortEntry *entry = entries;
    struct SortEntry temp;
    s32 j;
    s32 i;

    switch (order) {
        case 0:
            for (i = 0; i < count - 1; i++) {
                for (j = count - 1; j > i; j--) {
                    if (digimonListTextAfter(entry[j - 1].value.text, entry[j].value.text)) {
                        temp         = entry[j];
                        entry[j]     = entry[j - 1];
                        entry[j - 1] = temp;
                    }
                }
            }
            break;
        case 1:
            for (i = 0; i < count - 1; i++) {
                for (j = count - 1; j > i; j--) {
                    if (!digimonListTextAfter(entry[j - 1].value.text, entry[j].value.text)) {
                        temp         = entry[j];
                        entry[j]     = entry[j - 1];
                        entry[j - 1] = temp;
                    }
                }
            }
            break;
    }
}

/* Whether the 0xFFFF-ended text a sorts after b. */
BOOL digimonListTextAfter(u16 *a, u16 *b) {
    s32 i;
    BOOL result;

    i      = 0;
    result = FALSE;
    for (; a[i] != 0xFFFF; i++) {
        if (a[i] > b[i] || b[i] == 0xFFFF) {
            result = TRUE;
            break;
        }
        if (a[i] < b[i]) {
            break;
        }
    }
    return result;
}

/* Sorts the entries by their keys, ascending for order 0 and descending for
 * order 1. */
void sortDigimonListByKey(void *entries, s32 count, s32 order) {
    struct SortEntry *entry = entries;
    struct SortEntry temp;
    s32 j;
    s32 i;

    switch (order) {
        case 0:
            for (i = 0; i < count - 1; i++) {
                for (j = count - 1; j > i; j--) {
                    if (entry[j - 1].value.key > entry[j].value.key) {
                        temp         = entry[j];
                        entry[j]     = entry[j - 1];
                        entry[j - 1] = temp;
                    }
                }
            }
            break;
        case 1:
            for (i = 0; i < count - 1; i++) {
                for (j = count - 1; j > i; j--) {
                    if (entry[j - 1].value.key < entry[j].value.key) {
                        temp         = entry[j];
                        entry[j]     = entry[j - 1];
                        entry[j - 1] = temp;
                    }
                }
            }
            break;
    }
}

/* Whether the touch screen was tapped on the sprite, of the engine that draws
 * the touch screen: the sub one when the main one is on top. */
BOOL isSpriteTapped(s32 sprite) {
    enum GXDispSelect mode = GX_GetDispSelect();
    s16 x;
    s16 y;

    if (getTouchTap() == 0) {
        return FALSE;
    }
    x = getTouchX();
    y = getTouchY();
    if (mode == GX_DISP_SELECT_MAIN_SUB) {
        return isPointOnSubSprite(sprite, x, y);
    }
    return isPointOnMainSprite(sprite, x, y);
}

/* Whether the touch screen was tapped inside the rectangle. */
BOOL isRectTapped(s16 x, s16 y, s16 width, s16 height) {
    s16 touchX;
    s16 touchY;

    if (getTouchTap() == 0) {
        return FALSE;
    }
    touchX = getTouchX();
    touchY = getTouchY();
    if (touchX >= x && touchX < x + width && touchY >= y && touchY < y + height) {
        return TRUE;
    }
    return FALSE;
}

/* Tests a tap on the window, but drops the result. */
void testDigimonListWindowTap(u32 index) {
    struct Window *window = getWindow(index);

    isRectTapped(window->x * 8, window->y * 8, window->width * 8, window->height * 8);
}

/* isSpriteTapped for the touch screen's fastRepeat. */
BOOL isSpriteFastRepeatTapped(s32 sprite) {
    enum GXDispSelect mode = GX_GetDispSelect();
    s16 x;
    s16 y;

    if (getTouchFastRepeat() == 0) {
        return FALSE;
    }
    x = getTouchX();
    y = getTouchY();
    if (mode == GX_DISP_SELECT_MAIN_SUB) {
        return isPointOnSubSprite(sprite, x, y);
    }
    return isPointOnMainSprite(sprite, x, y);
}

/* isSpriteTapped for the touch screen's repeat. */
BOOL isSpriteRepeatTapped(s32 sprite) {
    enum GXDispSelect mode = GX_GetDispSelect();
    s16 x;
    s16 y;

    if (getTouchRepeat() == 0) {
        return FALSE;
    }
    x = getTouchX();
    y = getTouchY();
    if (mode == GX_DISP_SELECT_MAIN_SUB) {
        return isPointOnSubSprite(sprite, x, y);
    }
    return isPointOnMainSprite(sprite, x, y);
}

/* Whether the point is on the main screen sprite. */
BOOL isPointOnMainSprite(s32 sprite, s32 x, s32 y) {
    return isPointOnSprite(getMainSprite(sprite), x, y);
}

/* Whether the point is on the sub screen sprite. */
BOOL isPointOnSubSprite(s32 sprite, s32 x, s32 y) {
    return isPointOnSprite(getSubSprite(sprite), x, y);
}

/* Whether the point is on one of the OAM entries of the sprite's cell. */
BOOL isPointOnSprite(struct Sprite *sprite, s32 px, s32 py) {
    struct CellOamAttr *oam;
    struct CellData *cell;
    u16 attr0;
    s32 x;
    s32 y;
    s32 left;
    s32 top;
    u16 attr1;
    s32 shape;
    s32 size;
    u16 width;
    u16 height;
    s32 i;

    if (sprite == NULL) {
        return FALSE;
    }
    cell = sprite->cellAnim->cell;
    for (i = 0; i < cell->numOAMAttrs; i++) {
        oam   = &cell->oamAttrs[i];
        attr0 = oam->attr0;
        attr1 = oam->attr1;
        y     = attr0 & 0xFF;
        if (y & 0xFF80) {
            y |= ~0x7F;
        }
        top = y + sprite->y;
        x   = attr1 & 0x1FF;
        if (x & 0xFF00) {
            x |= ~0xFF;
        }
        left   = x + sprite->x;
        shape  = attr0 >> 14;
        size   = attr1 >> 14;
        width  = data_021271f4[shape][size];
        height = data_0212720c[shape][size];
        if (px >= left && py >= top && px < left + width && py < top + height) {
            break;
        }
    }
    return i != cell->numOAMAttrs;
}

/* Opens the Digimon list task, or resumes it when it is already open. */
void openDigimonList(u16 sort, s16 page, s16 scroll, s16 cursor, s8 palette, s8 unk3D, u16 flags) {
    struct DigimonList *list;

    if (getUiFlag(2) != 0) {
        list        = findTask(DIGIMON_LIST_TASK_ID);
        list->state = 300;
    } else {
        list                 = createTask(tickDigimonList, 0x119);
        DIGIMON_LIST_TASK_ID = getTaskId(list);
        list->state          = 0;
        list->wait           = 0;
        list->cursorBlink[0] = -1;
        list->cursorBlink[1] = -1;
        list->sort           = sort;
        list->scroll         = scroll;
        list->page           = page;
        list->cursor         = cursor;
        list->palette        = palette;
        list->unk53          = unk3D;
        list->flags          = flags;
        if (page == -1) {
            list->page = countFarms() + 1;
        }
        list->ids   = heapAlloc(0xA0, 4);
        list->count = getDigimonListIds(page, list->ids);
        sortDigimonList((u8) list->sort, list);
        setUiFlag(2);
    }
    list->chosen = 0;
    list->result = MENU_RESULT_CHOOSING;
}

/* The Digimon list's task: opens its windows and sprites, takes the player's
 * input on the buttons and draws the list. */
void tickDigimonList(void) {
    struct DigimonList *list;
    struct Window *window;
    struct Window *window2;
    struct WindowParams params;
    s32 i;
    u16 text[0x12];
    u16 priority;

    list = (struct DigimonList *) getCurrentTask();
    if (list->wait > 0) {
        list->wait--;
        return;
    }
    switch (list->state) {
        case 0:
            for (i = 0; i < 4; i++) {
                if (SAVE->farmOrder[i] == -1) {
                    break;
                }
                list->tabPages[i + 1] = i;
            }
            list->tabPages[i + 1] = -2;
            list->tabPages[0]     = -1;
            list->tabCount        = i + 2;
            list->gfxSlot         = loadSubFontFileSlot(0x55, -1, list->palette);

            params.flags = 3;
            params.x     = 1;
            if ((list->flags & 0x10) == 0) {
                params.y = 5;
            } else {
                params.y = 4;
            }
            params.gfxSlot  = list->gfxSlot;
            params.unk8     = 0;
            params.unkA     = 0;
            params.width    = 0x1F;
            params.height   = 0xE;
            params.unk10    = 0;
            params.unk12    = 0;
            params.unk14    = 0xFFFF;
            params.unk16    = 0x110;
            params.unk18    = 6;
            params.callback = NULL;
            list->window    = createWindow(&params);
            window          = getWindow(list->window);

            params.flags = 3;
            params.x     = 0;
            if ((list->flags & 0x10) == 0) {
                params.y = 0;
            } else {
                params.y = 0x1E;
            }
            params.gfxSlot  = list->gfxSlot;
            params.unk8     = 0;
            params.unkA     = 0x16;
            params.width    = 0x20;
            params.height   = 4;
            params.unk10    = 0;
            params.unk12    = 0;
            params.unk14    = 0xFFFF;
            params.unk16    = 0x12;
            params.unk18    = 0xFFFF;
            params.callback = NULL;
            list->unk4D     = createWindow(&params);
            window2         = getWindow(list->unk4D);
            list->unk54     = window2->unk3;
            priority        = list->unk54;

            if ((list->flags & 0x10) == 0) {
                if (list->flags & 0x1) {
                    window->sprites[0] = createLoopingMainSprite(0x1F7, 0x10, 0xA8, (u16) (list->unk53 + 1), 0, 1, 0, 0);
                } else {
                    window->sprites[0] = createLoopingMainSprite(0x1D0, 0, 0xC0, (u16) (list->unk53 + 1), 0, 1, 0, 1);
                }
            }
            if ((list->flags & 0x20) == 0) {
                window->sprites[1] =
                    createLoopingMainSprite(0x1E8, (s16) (window->x * 8), (s16) ((window->y + window->height) * 8),
                                            (u16) list->unk53, 0, (s16) (priority << 6), priority, list->sort);
            }
            window->sprites[2] =
                createLoopingMainSprite(0x3A1, 0x3E7, 0x3E7, (u16) (list->unk53 + 4), 0, (s16) (priority << 6), priority, 0);
            list->scrollBarY = window->y * 8;
            list->unk84      = (window->x + window->width - 3) * 8;
            window->sprites[3] =
                createLoopingMainSprite(0x1DB, (s16) ((window->x + 0xE) * 8 + 0x100), (s16) ((window->y - 1) * 8 + 4),
                                        (u16) (list->unk53 + 2), 0, (s16) (priority << 6), priority, 0);
            window->sprites[4] =
                createLoopingMainSprite(0x1DB, (s16) ((window->x + 0xE) * 8 + 0x100), (s16) ((window->y + 0xD) * 8 + 4),
                                        (u16) (list->unk53 + 2), 0, (s16) (priority << 6), priority, 1);
            window->sprites[5] =
                createLoopingMainSprite(0x1E7, (s16) ((window->x + 0x11) * 8 + 0x100), (s16) ((window->y * 8) + 4),
                                        (u16) (list->unk53 + 3), 0, (s16) (priority << 6), priority, 0);

            if ((list->flags & 0x10) == 0) {
                window2->sprites[0] =
                    createLoopingMainSprite(0x1E9, (s16) ((window2->x + 0xF) * 8), (s16) ((window2->y + 1) * 8),
                                            (u16) list->unk53, 0, (s16) (priority << 6), priority, 0);
                window2->sprites[1] =
                    createLoopingMainSprite(0x1E9, (s16) ((window2->x + 0x1B) * 8), (s16) ((window2->y + 1) * 8),
                                            (u16) list->unk53, 0, (s16) (priority << 6), priority, 1);
                if (list->page == 0) {
                    list->maxCount = 0x28;
                    window2->sprites[2] =
                        createLoopingMainSprite(0x1EB, (s16) (window2->x * 8), (s16) (window2->y * 8), (u16) (list->unk53 + 5),
                                                0, (s16) (priority << 6), priority, 0);
                } else {
                    list->maxCount = 8;
                    window2->sprites[2] =
                        createLoopingMainSprite(0x1EB, (s16) (window2->x * 8), (s16) (window2->y * 8), (u16) (list->unk53 + 5),
                                                0, (s16) (priority << 6), priority, 0);
                }

                data_ov005_022a1e00.flags  = 3;
                data_ov005_022a1e00.bg     = 4;
                data_ov005_022a1e00.tiles  = window->unkC;
                data_ov005_022a1e00.file   = 4;
                data_ov005_022a1e00.width  = 4;
                data_ov005_022a1e00.height = 1;
                data_ov005_022a1e00.pixels = (void *) -1;
                data_ov005_022a1e00.map    = (void *) -1;
                data_ov005_022a1e00.unk24  = 0x7E;
                data_ov005_022a1e00.unk26  = priority;
                initTextCanvas(&data_ov005_022a1e00);
                formatNumber(list->count, 2, text, 0);
                text[2] = 0xB;
                formatNumber(list->maxCount, 2, text + 3, 0);
                printExpandedText(&data_ov005_022a1e00, text);
                drawTextCanvasSprites(&data_ov005_022a1e00, (s16) ((window->x + window->width - 4) * 8),
                                      (s16) ((window->y + window->height) * 8));
                list->unk8C = 0;
            }

            for (i = 0; i < 6; i++) {
                list->unk66[i] = createSubSprite(0x157, (s16) ((window->x + 0xB) * 8 + 0x100),
                                                 (s16) ((window->y + 3 + i * 2) * 8), (u16) (list->unk53 + 3), 0);
                setSubSpriteBgPriority(list->unk66[i], priority);
                setSubSpriteUnk1D(list->unk66[i], 0x7F);
                list->unk72[i] = createSubSprite(0x1E6, (s16) ((window->x + 0xB) * 8 + 0x100),
                                                 (s16) ((window->y + 3 + i * 2) * 8), (u16) (list->unk53 + 3), 0);
                setSubSpriteBgPriority(list->unk72[i], priority);
                setSubSpriteUnk1D(list->unk72[i], 0x7F);
            }
            sortDigimonList((u8) list->sort, list);
            drawDigimonList(list);
            restoreSubPalette((s16) ((list->palette + 1) * 16), 16);
            restoreSubPalette((s16) ((list->palette + 2) * 16), 16);
            list->state = 200;
            break;
        case 200:
            window = getWindow(list->window);
            getWindow(list->unk4D);
            data_021e5cac = createButtonGroup(1, list->cursor, digimonListButtonCallback);
            for (i = 0; i < 6 && i < list->count; i++) {
                list->rowButtons[i] =
                    addRectButton((s16) (window->x * 8), (s16) ((window->y + i * 2 + 1) * 8), 0xE0, 0x10, 0, data_021e5cac);
            }
            if (list->count != 0) {
                list->cursorBlink[0] =
                    startSubPaletteBlink((s16) (list->cursor + (list->palette + 1) * 16 + 10), 1, 0x7FFF, 0x50, 1, 2, 10000);
                list->cursorBlink[1] =
                    startSubPaletteBlink((s16) (list->cursor + (list->palette + 2) * 16 + 10), 1, 0x7FFF, 0x50, 1, 2, 10000);
            }
            list->unk8C = 1;
            list->state = 300;
            break;
        case 300:
            if (list->result == MENU_RESULT_CANCELLED) {
                playSound(3);
                closeButtonGroup(data_021e5cac);
                data_021e5cac = 0;
                if (list->cursorBlink[0] != -1) {
                    stopSubPaletteEffects(list->cursorBlink[0]);
                    stopSubPaletteEffects(list->cursorBlink[1]);
                    list->cursorBlink[0] = -1;
                    list->cursorBlink[1] = -1;
                }
                list->state = 10000;
            } else if (list->result > MENU_RESULT_CHOOSING) {
                playSound(1);
                pauseButtonGroup(data_021e5cac);
                list->chosen = list->ids[list->result];
                list->state  = 500;
            }
            break;
        case 500:
            break;
        case 10000:
            closeDigimonList();
            break;
    }

    if (list->unk8C == 0) {
        return;
    }
    if (list->flags & 0x10) {
        return;
    }
    window = getWindow(list->window);
    if (window == NULL) {
        return;
    }
    if (list->tabPages[list->page] == -2) {
        repositionTextCanvasSprites(&data_ov005_022a1e00, 0x3E7, 0x3E7);
    } else {
        repositionTextCanvasSprites(&data_ov005_022a1e00, (s16) ((window->x + window->width - 4) * 8),
                                    (s16) ((window->y + window->height) * 8));
    }
}

/* Empty; closeDigimonList calls it as it closes the list. */
void emptyDigimonListCleanup(void) {}

/* Hands the Digimon's id to whichever of UI kinds 0 and 7 is open. */
void submitDigimonListId(s32 id) {
    if (getUiFlag(0) != 0) {
        showDigimonInFarmPanelById(id);
        return;
    }
    if (getUiFlag(7) != 0) {
        showStatsCompare(id);
    }
}

/* The Digimon list's button group callback: sorts and pages the list, moves
 * the cursor and scroll bar, and records the chosen id or a cancel. */
void digimonListButtonCallback(s16 touched, s16 cursor, struct ButtonGroup *group) {
    struct DigimonList *list;
    struct Window *window;
    struct Window *window2;
    u16 pressed;
    u16 repeat;
    u16 flags;
    s32 oldCursor;
    s32 oldPage;
    s32 oldScroll;
    s32 oldSort;
    s32 tabPage;
    s32 i;
    s32 touchX;
    s32 touchY;
    s32 x;

    list      = findTask(DIGIMON_LIST_TASK_ID);
    window    = getWindow(list->window);
    window2   = getWindow(list->unk4D);
    pressed   = getPadPressed();
    repeat    = getPadRepeat();
    oldScroll = list->scroll;
    flags     = list->flags;
    oldCursor = list->cursor;
    oldSort   = (s16) list->sort;
    oldPage   = list->page;
    if ((flags & 0x80) == 0 && ((pressed & PAD_BUTTON_B) || isSpriteTapped(window->sprites[0]))) {
        playSound(3);
        list->result = MENU_RESULT_CANCELLED;
        list->chosen = 0;
    } else if ((flags & 0x20) == 0 && ((pressed & PAD_BUTTON_X) || isSpriteTapped(window->sprites[1]))) {
        nextDigimonListSort(list);
        sortDigimonList((u8) list->sort, list);
    } else if ((flags & 0x10) == 0 && ((pressed & 0x200) || isSpriteTapped(window2->sprites[0]))) {
        list->page--;
        if (list->page < 0) {
            list->page = list->tabCount - 1;
        }
        tabPage = list->tabPages[list->page];
        switch (tabPage) {
            case -1:
                list->count    = getDigimonListIds(0, list->ids);
                list->maxCount = 0x28;
                break;
            case -2:
                list->count    = getDigimonListIds(-1, list->ids);
                list->maxCount = 0x28;
                break;
            default:
                list->count    = getDigimonListIds(tabPage + 1, list->ids);
                list->maxCount = getFarmDigimonCapacity(getFarmIdAt((s8) tabPage));
                break;
        }
        setSubSpriteAnim(window2->sprites[2], 0, -1);
        list->scroll     = 0;
        list->cursor     = 0;
        list->scrollBarY = window->y * 8;
        for (i = 0; i < 6 && i < list->count; i++) {
            enableButton(list->rowButtons[i], data_021e5cac);
        }
        for (; i < 6; i++) {
            disableButton(list->rowButtons[i], data_021e5cac);
        }
        setButtonGroupCursor(0, data_021e5cac);
        sortDigimonList((u8) list->sort, list);
    } else if ((flags & 0x10) == 0 && ((pressed & 0x100) || isSpriteTapped(window2->sprites[1]))) {
        list->page++;
        if (list->page > list->tabCount - 1) {
            list->page = 0;
        }
        tabPage = list->tabPages[list->page];
        switch (tabPage) {
            case -1:
                list->count    = getDigimonListIds(0, list->ids);
                list->maxCount = 0x28;
                break;
            case -2:
                list->count    = getDigimonListIds(-1, list->ids);
                list->maxCount = 0x28;
                break;
            default:
                list->count    = getDigimonListIds(tabPage + 1, list->ids);
                list->maxCount = getFarmDigimonCapacity(getFarmIdAt((s8) tabPage));
                break;
        }
        setSubSpriteAnim(window2->sprites[2], 0, -1);
        list->scroll     = 0;
        list->cursor     = 0;
        list->scrollBarY = window->y * 8;
        for (i = 0; i < 6 && i < list->count; i++) {
            enableButton(list->rowButtons[i], data_021e5cac);
        }
        for (; i < 6; i++) {
            disableButton(list->rowButtons[i], data_021e5cac);
        }
        setButtonGroupCursor(0, data_021e5cac);
        sortDigimonList((u8) list->sort, list);
    } else if (repeat & PAD_KEY_UP) {
        list->cursor--;
        if (list->cursor < 0) {
            list->cursor = 0;
            list->scroll--;
            if (list->scroll < 0) {
                list->scroll = 0;
            }
        }
    } else if (repeat & PAD_KEY_DOWN) {
        list->cursor++;
        if (list->count <= 6) {
            if (list->cursor >= list->count) {
                list->cursor = list->count - 1;
            }
        } else if (list->cursor > 5) {
            list->cursor = 5;
            list->scroll++;
            if (list->scroll > list->count - 6) {
                list->scroll = list->count - 6;
            }
        }
    } else if (repeat & PAD_KEY_LEFT) {
        list->scroll -= 5;
        if (list->scroll < 0) {
            list->cursor = 0;
            list->scroll = 0;
        }
    } else if (repeat & PAD_KEY_RIGHT) {
        list->scroll += 5;
        if (list->count <= 6) {
            list->cursor = list->count - 1;
            list->scroll = 0;
        } else if (list->scroll > list->count - 6) {
            list->cursor = 5;
            list->scroll = list->count - 6;
        }
    } else if (isSpriteFastRepeatTapped(window->sprites[3])) {
        list->scroll--;
        if (list->scroll < 0) {
            list->scroll = 0;
        }
    } else if (isSpriteFastRepeatTapped(window->sprites[4])) {
        list->scroll++;
        if (list->count <= 6) {
            list->cursor = list->count - 1;
        } else if (list->cursor > list->count - 6) {
            list->cursor = 5;
            list->scroll = list->count - 6;
        }
    } else if (list->count != 0 && (flags & 0x40) == 0 &&
               ((pressed & PAD_BUTTON_A) || takeButtonGroupTap(data_021e5cac) == 1)) {
        playSound(1);
        list->result = list->scroll + list->cursor;
        list->chosen = list->ids[list->result];
    } else if (getTouchHeld() != 0) {
        touchX = list->unk84 + (getTouchX() - list->unk84) / 2;
        touchY = list->scrollBarY + (getTouchY() - 8 - list->scrollBarY) / 2;
        if (touchX > (window->x + window->width - 3) * 8 && touchX < (window->x + window->width) * 8 &&
            touchY > window->y * 8 && touchY < window->y * 8 + 0x60) {
            if (list->count > 6) {
                list->scrollBarY = touchY;
                list->unk84      = touchX;
                list->scroll     = (list->count - 6) * ((touchY - window->y * 8 + 1) * 100 / 96) / 100;
            }
        } else {
            list->cursor = cursor;
        }
    }

    if (list->cursor < 0) {
        list->cursor = 0;
    }
    if ((list->flags & 0x2000) != 0 || oldPage != list->page || oldScroll != list->scroll || oldCursor != list->cursor ||
        oldSort != list->sort) {
        if (oldSort != list->sort) {
            playSound(0xE);
        } else if (oldPage != list->page) {
            playSound(0xD);
        } else if (oldCursor != list->cursor || oldScroll != list->scroll) {
            playSound(0);
        }
        if (oldCursor != list->cursor || oldPage != list->page) {
            blinkDigimonListCursor(list);
        }
        drawDigimonList(list);
        submitDigimonListId(list->ids[list->scroll + list->cursor]);
        list->flags &= ~0x2000;
    }

    if (list->scrollBarY < window->y * 8) {
        list->scrollBarY = window->y * 8;
    }
    if (list->scrollBarY > window->y * 8 + 0x60) {
        list->scrollBarY = window->y * 8 + 0x60;
    }
    if (list->count <= 6) {
        x = 0x3E7;
    } else {
        x = (window->x + window->width - 3) * 8 - 1;
    }
    setSubSpritePos(window->sprites[2], (u16) x, (u16) (list->scroll * 0x60 / (list->count - 6) + window->y * 8));
    if (list->scroll > 0) {
        setSubSpritePos(window->sprites[3], (u16) ((window->x + 0xE) * 8), (u16) ((window->y - 1) * 8 + 4));
    } else {
        setSubSpritePos(window->sprites[3], (u16) ((window->x + 0xE) * 8 + 0x100), (u16) ((window->y - 1) * 8 + 4));
    }
    if (list->scroll < list->count - 6) {
        setSubSpritePos(window->sprites[4], (u16) ((window->x + 0xE) * 8), (u16) ((window->y + 0xD) * 8));
    } else {
        setSubSpritePos(window->sprites[4], (u16) ((window->x + 0xE) * 8 + 0x100), (u16) ((window->y + 0xD) * 8));
    }
}

/* Makes the colors of the cursor's row blink in both palettes after the
 * list's, stopping the old blink first. */
void blinkDigimonListCursor(struct DigimonList *list) {
    if (list->cursorBlink[0] != -1) {
        restoreSubPalette((s16) ((list->palette + 1) * 16), 16);
        restoreSubPalette((s16) ((list->palette + 2) * 16), 16);
        stopSubPaletteEffects(list->cursorBlink[0]);
        stopSubPaletteEffects(list->cursorBlink[1]);
        list->cursorBlink[0] = -1;
        list->cursorBlink[1] = -1;
    }
    if (list->count == 0) {
        return;
    }
    list->cursorBlink[0] =
        startSubPaletteBlink((s16) (list->cursor + (list->palette + 1) * 16 + 10), 1, 0x7FFF, 0x50, 1, 2, 10000);
    list->cursorBlink[1] =
        startSubPaletteBlink((s16) (list->cursor + (list->palette + 2) * 16 + 10), 1, 0x7FFF, 0x50, 1, 2, 10000);
}

/* Goes on to the next of the 4 orders. */
void nextDigimonListSort(struct DigimonList *list) {
    if (list == NULL) {
        return;
    }
    list->sort++;
    if (list->sort > 3) {
        list->sort = 0;
    }
}

/* Draws the six rows of the list in its windows: each Digimon's name, level
 * and, on the free Digimon page, where it is, or on the other pages the farm's
 * value, then the count of ids and the scroll bar. */
void drawDigimonList(struct DigimonList *list) {
    struct Window *window;
    struct WindowImage image;
    struct Digimon *digimon;
    struct Rect rect;
    u16 text[0x12];
    u16 *location;
    u16 status;
    s32 tabPage;
    s32 i;
    s32 j;
    s16 anim;
    s32 farmId;
    s32 farmValue;
    s32 x;
    s32 y;

    window = getWindow(list->window);
    getWindow(list->unk4D);
    tabPage     = list->tabPages[list->page];
    rect.x      = 0;
    rect.y      = 0;
    rect.width  = 0x1F;
    rect.height = 0xE;
    drawWindowFrame20(list->window, (s8) list->gfxSlot, rect, 0, 0);
    for (i = 0; i < 6; i++) {
        setSubSpritePos(list->unk72[i], (u16) ((window->x + 0xB) * 8 + 0x100), (u16) ((window->y + 3 + i * 2) * 8));
        setSubSpritePos(list->unk66[i], (u16) ((window->x + 0xB) * 8 + 0x100), (u16) ((window->y + 3 + i * 2) * 8));
    }
    for (i = 0; i < 6 && i < list->count; i++) {
        digimon      = getDigimon(list->ids[list->scroll + i]);
        image.flags  = 1;
        image.bg     = window->unk3;
        image.tiles  = window->unkA + i * 0x2C;
        image.file   = 1;
        image.width  = 8;
        image.height = 2;
        image.pixels = (void *) -1;
        image.map    = (void *) -1;
        initTextCanvas(&image);
        setWindowImageUnk6(&image, (u16) (list->palette + 1));
        setWindowImageUnk8(&image, i + 0xA);
        clearTextCanvas(&image);
        printExpandedText(&image, digimon->name);
        drawWindowPictureBg3(&image, 2, 1 + i * 2, list->window);

        status = getDigimonStatusBits(digimon);
        if (status & 2) {
            anim = 0xF;
        } else if (status & 4) {
            anim = 0xE;
        } else if (status & 8) {
            anim = 0x10;
        } else {
            anim = digimon->unk1A;
        }
        setSubSpriteAnim(list->unk66[i], anim, -1);
        setSubSpritePos(list->unk66[i], (u16) ((window->x + 0xB) * 8), (u16) ((window->y + 3 + i * 2) * 8));
        if (anim < 0xE) {
            setSubSpritePos(list->unk72[i], (u16) ((window->x + 0xB) * 8), (u16) ((window->y + 3 + i * 2) * 8));
            if (list->unk72[i] == 0xFFFF) {
                list->unk72[i] =
                    createLoopingMainSprite(0x1E6, (s16) ((window->x + 0xB) * 8), (s16) ((window->y + 3 + i * 2) * 8),
                                            (u16) (list->unk53 + 3), 0, 0x7F, 1, 0);
            }
            setWindowImageFile(&image, 5);
            image.tiles  = window->unkA + i * 0x2C + 0x14;
            image.width  = 2;
            image.height = 1;
            image.pixels = allocVramTransferData(image.width * image.height * 0x20);
            image.map    = allocVramTransferData(image.width * image.height * 2);
            setWindowImageUnk6(&image, (u16) (list->palette + 1));
            setWindowImageUnk8(&image, i + 0xA);
            clearTextCanvas(&image);
            formatNumber(digimon->level, 2, text, 0);
            printExpandedText(&image, text);
            drawWindowPictureBg3(&image, 0xE, 2 + i * 2, list->window);
        }

        if (tabPage < 0) {
            location = NULL;
            for (j = 0; j < 10; j++) {
                if (SAVE->party[j] == digimon->id) {
                    location = getFarmText(0x25);
                    break;
                }
            }
            if (location == NULL) {
                farmId = getDigimonFarmId(digimon->id);
                if (farmId != 0) {
                    location = ((struct Farm *) getFarmById(farmId))->name;
                }
            }
            if (location == NULL) {
                location = getFarmText(0x26);
            }
            setWindowImageFile(&image, 2);
            image.flags |= 0x8;
            image.tiles  = window->unkA + i * 0x2C + 0x18;
            image.width  = 9;
            image.height = 2;
            image.pixels = allocVramTransferData(image.width * image.height * 0x20);
            image.map    = allocVramTransferData(image.width * image.height * 2);
            setWindowImageUnk6(&image, (u16) (list->palette + 2));
            setWindowImageUnk8(&image, i + 0xA);
            clearTextCanvas(&image);
            printExpandedText(&image, location);
            drawWindowPictureBg3(&image, 0x12, 1 + i * 2, list->window);
        } else {
            if (getDigimonFarmId(digimon->id) == 0) {
                farmValue = 0;
            } else {
                farmValue = getDigimonFarmValue(digimon->id);
            }
            setWindowImageFile(&image, 2);
            if (farmValue > 100) {
                image.flags |= 0x4008;
            } else if (farmValue < 100) {
                image.flags |= 0x8008;
            } else {
                image.flags |= 0x8;
            }
            image.tiles  = window->unkA + i * 0x2C + 0x18;
            image.width  = 4;
            image.height = 2;
            image.pixels = allocVramTransferData(image.width * image.height * 0x20);
            image.map    = allocVramTransferData(image.width * image.height * 2);
            setWindowImageUnk6(&image, (u16) (list->palette + 2));
            setWindowImageUnk8(&image, i + 0xA);
            clearTextCanvas(&image);
            formatNumber(farmValue, 3, text, 0);
            copyText(getFarmText(0x1E), text + 3);
            printExpandedText(&image, text);
            drawWindowPictureBg3(&image, 0x14, 1 + i * 2, list->window);
        }
        freeWindowImage(&image);
    }
    if (list->count == 0) {
        redrawWindow(list->window);
    }
    if (list->flags & 0x10) {
        return;
    }
    switch (tabPage) {
        case -1:
            drawWindowTextBg3(list->unk4D, 0x12, 1, 9, 2, getFarmText(0x27), 0, (u8) list->palette, 3, 2, 4);
            setSubSpritePos(window->sprites[5], 0x3E7, 0x3E7);
            x = (s16) ((window->x + window->width - 4) * 8);
            y = (s16) ((window->y + window->height) * 8);
            break;
        case -2:
            drawWindowTextBg3(list->unk4D, 0x12, 1, 9, 2, getFarmText(0x26), 0, (u8) list->palette, 3, 2, 4);
            setSubSpritePos(window->sprites[5], 0x3E7, 0x3E7);
            x = 0x3E7;
            y = 0x3E7;
            break;
        default:
            drawWindowTextBg3(list->unk4D, 0x12, 1, 9, 2, getFarmName(tabPage), 0, (u8) list->palette, 3, 2, 4);
            setSubSpritePos(window->sprites[5], (u16) ((window->x + 0x11) * 8), (u16) ((window->y + 1) * 8));
            x = (s16) ((window->x + window->width - 4) * 8);
            y = (s16) ((window->y + window->height) * 8);
            break;
    }
    setSubSpriteAnim(window->sprites[1], list->sort, -1);
    data_ov005_022a1e00.pixels = allocVramTransferData(data_ov005_022a1e00.width * data_ov005_022a1e00.height * 0x20);
    data_ov005_022a1e00.map    = allocVramTransferData(data_ov005_022a1e00.width * data_ov005_022a1e00.height * 2);
    clearTextCanvas(&data_ov005_022a1e00);
    formatNumber(list->count, 2, text, 0);
    text[2] = 0xB;
    formatNumber(list->maxCount, 2, text + 3, 0);
    printExpandedText(&data_ov005_022a1e00, text);
    drawTextCanvasSprites(&data_ov005_022a1e00, x, y);
}

/* The ids of the page, in order: the free Digimon (-1), all (0) or a group
 * (1 to 4); returns how many. */
s32 getDigimonListIds(s16 page, s32 *ids) {
    struct Digimon *digimon;
    struct Farm *farm;
    s32 count;
    s32 i;

    count = 0;
    for (i = 0; i < 40; i++) {
        ids[i] = 0;
    }
    switch (page) {
        case -1:
            for (i = 0; i < 40; i++) {
                digimon = getDigimonAt(i);
                if (digimon->id != 0 && getDigimonPartySlot(digimon->id) == -1 && findFarmOfDigimonAt(i) == NULL) {
                    ids[count++] = digimon->id;
                }
            }
            break;
        case 0:
            for (i = 0; i < 40; i++) {
                digimon = getDigimonAt(i);
                if (digimon->id != 0) {
                    ids[count++] = digimon->id;
                }
            }
            break;
        case 1:
        case 2:
        case 3:
        case 4:
            farm = (struct Farm *) getFarmInOrder(page - 1);
            if (farm != NULL) {
                for (i = 0; i < 8 && farm->digimon[i] != 0; i++) {
                    ids[count++] = farm->digimon[i];
                }
            }
            break;
    }
    return count;
}

/* Makes a sprite of the sub screen that plays anim for ever. */
u32 createLoopingSubSprite(s32 kind, s32 x, s32 y, s32 unk3, u16 unk4, s16 unk1D, u16 unk1C, s16 anim) {
    u32 sprite;

    if (unk1D < 0) {
        unk1D = 0;
    }
    sprite = createMainSprite(kind, x, y, unk3, unk4);
    setMainSpriteBgPriority(sprite, unk1C);
    setMainSpriteUnk1D(sprite, (u16) unk1D);
    setMainSpriteAnim(sprite, anim, -1);
    return sprite;
}

/* createLoopingSubSprite for the main screen. */
s32 createLoopingMainSprite(s32 kind, s32 x, s32 y, s32 unk3, u16 unk4, s16 unk1D, u16 unk1C, s16 anim) {
    s32 sprite;

    if (unk1D < 0) {
        unk1D = 0;
    }
    sprite = createSubSprite(kind, x, y, unk3, unk4);
    setSubSpriteBgPriority(sprite, unk1C);
    setSubSpriteUnk1D(sprite, (u16) unk1D);
    setSubSpriteAnim(sprite, anim, -1);
    return sprite;
}

/* Sorts the list's ids by the order sort: 0 by where the Digimon is, 1 by
 * level, 2 by its type and 3 by name, each breaking ties with the others. */
void sortDigimonList(s32 sort, struct DigimonList *list) {
    u16 *text;
    struct SortEntry *a;
    struct SortEntry *b;
    struct Digimon *digimon;
    u16 *name;
    s32 i;
    s32 *ids;
    s32 k;

    text = (u16 *) allocVramTransferData(0x500);
    a    = (struct SortEntry *) allocVramTransferData(0x140);
    b    = (struct SortEntry *) allocVramTransferData(0x140);
    ids  = allocVramTransferData(0xA0);
    memcpy(ids, list->ids, 0xA0);
    switch (sort) {
        case 0:
            for (i = 0; i < list->count; i++) {
                a[i].id         = i;
                a[i].value.text = &text[i * 0x10];
                digimon         = getDigimon(ids[i]);
                name            = (u16 *) digimon->name;
                for (k = 0; name[k] != 0xFFFF; k++) {
                    text[i * 0x10 + k] = data_ov005_022951bc[name[k]];
                }
                text[i * 0x10 + k] = 0xFFFF;
            }
            sortDigimonListByText(a, list->count, 0);
            for (i = 0; i < list->count; i++) {
                b[i].id        = a[i].id;
                b[i].value.key = ((struct Digimon *) getDigimon(ids[b[i].id]))->level;
            }
            sortDigimonListByKey(b, list->count, 1);
            for (i = 0; i < list->count; i++) {
                b[i].value.key = getDigimonSortPlace(ids[b[i].id]);
            }
            sortDigimonListByKey(b, list->count, 0);
            for (i = 0; i < list->count; i++) {
                list->ids[i] = ids[b[i].id];
            }
            break;
        case 1:
            for (i = 0; i < list->count; i++) {
                a[i].id         = i;
                a[i].value.text = &text[i * 0x10];
                digimon         = getDigimon(ids[i]);
                name            = (u16 *) digimon->name;
                for (k = 0; name[k] != 0xFFFF; k++) {
                    text[i * 0x10 + k] = data_ov005_022951bc[name[k]];
                }
                text[i * 0x10 + k] = 0xFFFF;
            }
            sortDigimonListByText(a, list->count, 0);
            for (i = 0; i < list->count; i++) {
                b[i].id        = a[i].id;
                b[i].value.key = getDigimonSortPlace(ids[b[i].id]);
            }
            sortDigimonListByKey(b, list->count, 0);
            for (i = 0; i < list->count; i++) {
                b[i].value.key = ((struct Digimon *) getDigimon(ids[b[i].id]))->level;
            }
            sortDigimonListByKey(b, list->count, 1);
            for (i = 0; i < list->count; i++) {
                list->ids[i] = ids[b[i].id];
            }
            break;
        case 2:
            for (i = 0; i < list->count; i++) {
                a[i].id         = i;
                a[i].value.text = &text[i * 0x10];
                digimon         = getDigimon(ids[i]);
                name            = (u16 *) digimon->name;
                for (k = 0; name[k] != 0xFFFF; k++) {
                    text[i * 0x10 + k] = data_ov005_022951bc[name[k]];
                }
                text[i * 0x10 + k] = 0xFFFF;
            }
            sortDigimonListByText(a, list->count, 0);
            for (i = 0; i < list->count; i++) {
                b[i].id        = a[i].id;
                b[i].value.key = getDigimonSortPlace(ids[b[i].id]);
            }
            sortDigimonListByKey(b, list->count, 0);
            for (i = 0; i < list->count; i++) {
                b[i].value.key = ((struct Digimon *) getDigimon(ids[b[i].id]))->level;
            }
            sortDigimonListByKey(b, list->count, 1);
            for (i = 0; i < list->count; i++) {
                b[i].value.key = ((struct Digimon *) getDigimon(ids[b[i].id]))->unk1A;
            }
            sortDigimonListByKey(b, list->count, 0);
            for (i = 0; i < list->count; i++) {
                list->ids[i] = ids[b[i].id];
            }
            break;
        case 3:
            for (i = 0; i < list->count; i++) {
                b[i].id        = i;
                b[i].value.key = ((struct Digimon *) getDigimon(ids[b[i].id]))->level;
            }
            sortDigimonListByKey(b, list->count, 1);
            for (i = 0; i < list->count; i++) {
                b[i].value.key = getDigimonSortPlace(ids[b[i].id]);
            }
            sortDigimonListByKey(b, list->count, 0);
            for (i = 0; i < list->count; i++) {
                a[i].id         = b[i].id;
                digimon         = getDigimon(ids[a[i].id]);
                a[i].value.text = &text[i * 0x10];
                name            = (u16 *) digimon->name;
                for (k = 0; name[k] != 0xFFFF; k++) {
                    text[i * 0x10 + k] = data_ov005_022951bc[name[k]];
                }
                text[i * 0x10 + k] = 0xFFFF;
            }
            sortDigimonListByText(a, list->count, 0);
            for (i = 0; i < list->count; i++) {
                list->ids[i] = ids[a[i].id];
            }
            break;
    }
}

/* Closes the list: frees its buttons, sprites, windows, image, ids and texts,
 * and ends its task. */
void closeDigimonList(void) {
    struct DigimonList *list;
    s32 i;

    if (getUiFlag(2) == 0) {
        return;
    }
    list = findTask(DIGIMON_LIST_TASK_ID);
    if (data_021e5cac != 0) {
        closeButtonGroup(data_021e5cac);
        data_021e5cac = 0;
    }
    if (list->cursorBlink[0] != -1) {
        stopSubPaletteEffects(list->cursorBlink[0]);
        stopSubPaletteEffects(list->cursorBlink[1]);
        list->cursorBlink[0] = -1;
        list->cursorBlink[1] = -1;
    }
    for (i = 0; i < 6; i++) {
        freeSubSpriteHandle(&list->unk66[i]);
        freeSubSpriteHandle(&list->unk72[i]);
    }
    if ((list->flags & 0x10) == 0) {
        freeWindowImage(&data_ov005_022a1e00);
    }
    closeWindowAndClear(&list->window);
    closeWindowAndClear(&list->unk4D);
    emptyDigimonListCleanup();
    releaseFontSlot((s8) list->gfxSlot);
    heapFree(list->ids);
    freeTextBank();
    endTask(list);
    DIGIMON_LIST_TASK_ID = 0;
    clearUiFlag(2);
}

/* The row of the cursor, or -1. */
s16 getDigimonListCursor(void) {
    struct DigimonList *list;

    if (getUiFlag(2) == 0) {
        return -1;
    }
    list = findTask(DIGIMON_LIST_TASK_ID);
    if (list == NULL || list->count == 0) {
        return -1;
    }
    return list->cursor;
}

/* The index of ids in the list's first row, or -1. */
s16 getDigimonListScroll(void) {
    struct DigimonList *list;

    if (getUiFlag(2) == 0) {
        return -1;
    }
    list = findTask(DIGIMON_LIST_TASK_ID);
    if (list == NULL || list->count == 0) {
        return -1;
    }
    return list->scroll;
}

/* The id of the Digimon under the cursor, or 0 when there is none. */
s32 getCursorDigimonId(void) {
    struct DigimonList *list;

    if (getUiFlag(2) == 0) {
        return 0;
    }
    list = findTask(DIGIMON_LIST_TASK_ID);
    if (list == NULL || list->count == 0) {
        return 0;
    }
    return list->ids[list->scroll + list->cursor];
}

/* The id of the Digimon chosen, 0 for none, or -1 when cancelled. */
s32 getChosenDigimon(void) {
    struct DigimonList *list;

    if (getUiFlag(2) == 0) {
        return -1;
    }
    list = findTask(DIGIMON_LIST_TASK_ID);
    if (list->result == MENU_RESULT_CANCELLED) {
        return -1;
    }
    return list->chosen;
}

/* The list's order, or -1. */
s16 getDigimonListSort(void) {
    if (getUiFlag(2) == 0) {
        return -1;
    }
    return ((struct DigimonList *) findTask(DIGIMON_LIST_TASK_ID))->sort;
}

/* The list's tabPages entry for its page, plus one, or -1 when no list is
 * open. */
s16 getDigimonListTabPage(void) {
    struct DigimonList *list;

    if (getUiFlag(2) == 0) {
        return -1;
    }
    list = findTask(DIGIMON_LIST_TASK_ID);
    return list->tabPages[list->page] + 1;
}

/* Shows another page of the list from its top, switching off the buttons of
 * the rows left empty. */
void setDigimonListPage(s16 page) {
    struct DigimonList *list;
    struct Window *window;
    s32 i;

    if (getUiFlag(2) == 0) {
        return;
    }
    list       = findTask(DIGIMON_LIST_TASK_ID);
    window     = getWindow(list->window);
    list->page = page;
    if (list->page == 0) {
        list->maxCount = 40;
    } else {
        list->maxCount = 8;
    }
    list->count      = getDigimonListIds(list->page, list->ids);
    list->scroll     = 0;
    list->cursor     = 0;
    list->scrollBarY = window->y * 8;
    list->flags |= 0x2000;
    for (i = 0; i < 6 && i < list->count; i++) {
        enableButton(list->rowButtons[i], data_021e5cac);
    }
    for (; i < 6; i++) {
        disableButton(list->rowButtons[i], data_021e5cac);
    }
    refreshDigimonList();
}

/* Lets the list be used again, to choose anew. */
void restartDigimonList(void) {
    struct DigimonList *list;

    if (getUiFlag(2) == 0) {
        return;
    }
    list = findTask(DIGIMON_LIST_TASK_ID);
    resumeButtonGroup(data_021e5cac);
    list->state  = 300;
    list->chosen = 0;
    list->result = MENU_RESULT_CHOOSING;
}

/* Shows the current page of the list from its top and redraws it. */
void refreshDigimonList(void) {
    struct DigimonList *list;

    if (getUiFlag(2) == 0) {
        return;
    }
    list         = findTask(DIGIMON_LIST_TASK_ID);
    list->scroll = 0;
    list->cursor = 0;
    list->count  = getDigimonListIds(list->page, list->ids);
    sortDigimonList((u8) list->sort, list);
    drawDigimonList(list);
    blinkDigimonListCursor(list);
    submitDigimonListId(list->ids[list->scroll + list->cursor]);
}

/* Resumes the list at the tab's page, from its top. */
void resumeDigimonListPage(void) {
    struct DigimonList *list;
    struct Window *window;
    s32 page;

    if (getUiFlag(2) == 0) {
        return;
    }
    list         = findTask(DIGIMON_LIST_TASK_ID);
    window       = getWindow(list->window);
    list->scroll = 0;
    list->cursor = 0;
    list->chosen = 0;
    list->result = MENU_RESULT_CHOOSING;
    page         = list->tabPages[list->page];
    switch (page) {
        case -1:
            list->count = getDigimonListIds(0, list->ids);
            break;
        case -2:
            list->count = getDigimonListIds(-1, list->ids);
            break;
        default:
            list->count = getDigimonListIds(page + 1, list->ids);
            break;
    }
    list->scrollBarY = list->scroll * 0x60 / (list->count - 6) + window->y * 8;
    sortDigimonList((u8) list->sort, list);
    drawDigimonList(list);
    blinkDigimonListCursor(list);
    submitDigimonListId(list->ids[list->scroll + list->cursor]);
    resumeButtonGroup(data_021e5cac);
    list->state = 300;
}

/* Opens the menu task for MENU_LAYOUTS[layout]. */
void startMenuTask(u8 unk5A, u8 unk5B, s32 layout, s32 cursor, s8 palette, s8 unk3D, u16 flags) {
    struct Menu *menu;

    if (getUiFlag(3) != 0) {
        return;
    }
    menu          = createTask(tickMenu, 0x10A);
    menu->state   = 0;
    menu->wait    = 0;
    menu->unk20   = 0xFFFF;
    menu->unk24   = 0xFFFF;
    menu->layout  = layout;
    menu->cursor  = cursor;
    menu->palette = palette;
    menu->unk3D   = unk3D;
    menu->flags   = flags;
    menu->result  = MENU_RESULT_CHOOSING;
    menu->unk5A   = unk5A;
    menu->unk5B   = unk5B;
    MENU_TASK_ID  = getTaskId(menu);
    setUiFlag(3);
}

/* Opens the menu of MENU_LAYOUTS[index]. */
void openMenu(s32 index, s32 cursor, s8 palette, s8 unk3D, u16 flags) {
    struct MenuLayout *layout = &MENU_LAYOUTS[index];

    startMenuTask(layout->unk4, layout->unk5, index, cursor, palette, unk3D, flags);
}

/* The menu's task: opens its window, then creates its cursor sprite and
 * buttons once the window has scrolled in, and stops on the result. */
void tickMenu(void) {
    struct Menu *menu;
    struct Window *window;
    struct WindowParams params;
    s32 palette;
    s32 i;
    struct MenuLayout *layout;

    menu   = (struct Menu *) getCurrentTask();
    layout = &MENU_LAYOUTS[menu->layout];
    if (menu->wait > 0) {
        menu->wait--;
        return;
    }
    switch (menu->state) {
        case 0:
            if (menu->flags & 8) {
                palette = (s8) -menu->palette;
            } else {
                palette = menu->palette;
            }
            menu->gfxSlot = loadSubFontFileBgA(0x54, -1, palette);
            loadSubFontEntry(2, -1, 0xF);
            params.flags    = 0xD;
            params.x        = menu->unk5A;
            params.y        = menu->unk5B + 0x14;
            params.gfxSlot  = menu->gfxSlot;
            params.unk8     = layout->x;
            params.unkA     = layout->y;
            params.width    = layout->width;
            params.height   = layout->height;
            params.unk10    = 0;
            params.unk12    = 0;
            params.unk14    = params.width * params.height;
            params.unk16    = 0xFFFF;
            params.unk18    = 0xFFFF;
            params.callback = NULL;
            menu->window    = createWindow(&params);
            window          = getWindow(menu->window);
            drawWindowTextBg2(menu->window, 2, 1, (s16) (window->width - 3), (s16) (window->height - 2),
                              getFarmText(layout->text), 0, (u8) menu->palette, 3, 2, 0);
            setWindowRedrawRectWithSize(menu->window, menu->unk5A, menu->unk5B, 0, 2);
            menu->state = 200;
            break;
        case 200:
            if (hasWindowFlag200(menu->window) != 0) {
                break;
            }
            window = getWindow(menu->window);
            window->sprites[0] =
                createLoopingMainSprite(0x1E5, (s16) ((window->x + 2) * 8), (s16) ((window->y + 1 + menu->cursor * 2) * 8),
                                        (u16) menu->unk3D, 0, 0, 0, 0);
            menu->count   = layout->count;
            menu->buttons = createButtonGroup(0x14, menu->cursor, updateMenuChoice);
            for (i = 0; i < menu->count; i++) {
                menu->unk40[i] = addRectButton((s16) (window->x * 8), (s16) ((window->y + i * 2 + 1) * 8),
                                               (s16) (layout->width * 8), 0x10, 0, menu->buttons);
            }
            menu->result = MENU_RESULT_CHOOSING;
            menu->state  = 300;
            break;
        case 300:
            if (menu->result <= MENU_RESULT_CHOOSING) {
                break;
            }
            if (menu->result == MENU_RESULT_CANCELLED) {
                playSound(3);
            } else {
                playSound(1);
            }
            menu->state = 500;
            break;
        case 500:
            break;
        case 10000:
            closeMenu();
            break;
    }
}

/* The menu's button group callback: a choice made with A or a tap, the last
 * one or B to cancel, and the cursor sprite put on the cursor's row. */
void updateMenuChoice(s16 touched, s16 cursor, struct ButtonGroup *group) {
    u16 pressed;
    struct Menu *menu;
    struct Window *window;
    s32 choice;

    pressed = getPadPressed();
    menu    = findTask(MENU_TASK_ID);
    if (menu == NULL) {
        return;
    }
    window = getWindow(menu->window);
    choice = getChosenButton(group->task.id);
    if (choice >= 0) {
        if (choice == menu->count - 1) {
            playSound(3);
            menu->result = MENU_RESULT_CANCELLED;
        } else {
            playSound(1);
            menu->result = choice;
        }
    } else if (pressed & PAD_BUTTON_B) {
        playSound(3);
        menu->result = MENU_RESULT_CANCELLED;
    }
    menu->cursor = cursor;
    setSubSpritePos(window->sprites[0], (window->x + 2) * 8, (window->y + 1 + menu->cursor * 2) * 8);
}

/* The choice made in the menu, or a MenuResult; closed counts as cancelled. */
s16 getMenuResult(void) {
    if (getUiFlag(3) == 0) {
        return MENU_RESULT_CANCELLED;
    }
    return ((struct Menu *) findTask(MENU_TASK_ID))->result;
}

/* Shows the choices of MENU_LAYOUTS[index] in the open menu, with the
 * cursor on the given one, unless it is -1. */
void setMenuChoices(s32 index, s32 cursor) {
    struct Menu *menu;
    struct Window *window;
    struct MenuLayout *layout;
    s32 last;

    if (getUiFlag(3) == 0) {
        return;
    }
    menu         = findTask(MENU_TASK_ID);
    window       = getWindow(menu->window);
    menu->result = MENU_RESULT_CHOOSING;
    layout       = &MENU_LAYOUTS[index];
    menu->count  = layout->count;
    if (cursor > -1) {
        menu->cursor = cursor;
    }
    last = menu->count - 1;
    if (cursor > last) {
        menu->cursor = last;
    }
    drawWindowTextBg2(menu->window, 2, 1, (s16) (window->width - 3), (s16) (window->height - 2), getFarmText(layout->text), 0,
                      (u8) menu->palette, 3, 2, 0);
}

/* Closes the menu. */
void closeMenu(void) {
    struct Menu *menu;

    if (getUiFlag(3) == 0) {
        return;
    }
    menu = findTask(MENU_TASK_ID);
    closeButtonGroup(menu->buttons);
    closeWindowAndClear(&menu->window);
    releaseFontSlot((s8) menu->gfxSlot);
    releaseSubGfxSlotsWithFile(2);
    endTask(menu);
    clearUiFlag(3);
}

/* openFarmMessage with no cursor, and flag 0x100. */
void openFarmMessageNoCursor(u16 textId, s8 palette, s8 unk3D, u16 flags) {
    openFarmMessage(textId, 0, 0, palette, unk3D, (u16) (flags | 0x100));
}

/* Opens the message window with the farm text and the given style. */
void openFarmMessage(u16 textId, s16 cursor, s32 unused, s8 palette, s8 unk3D, u16 flags) {
    openMessage(getFarmText((s16) textId), cursor, palette, unk3D, flags);
}

/* Opens a message window with the text, or shows it in the one open. */
void openMessage(void *text, s16 cursor, s8 palette, s8 unk3D, u16 flags) {
    struct Menu *menu;

    if (getUiFlag(1) != 0) {
        showMessageWindowText(text, cursor, flags);
        return;
    }
    menu          = createTask(runMessageWindowTask, 0x10A);
    menu->state   = 0;
    menu->wait    = 0;
    menu->unk20   = 0xFFFF;
    menu->unk24   = 0xFFFF;
    menu->text    = text;
    menu->cursor  = cursor;
    menu->palette = palette;
    menu->unk3D   = unk3D;
    menu->flags   = flags;
    menu->result  = MENU_RESULT_CHOOSING;
    menu->buttons = 0xFFFF;
    MENU_TASK_ID  = getTaskId(menu);
    setUiFlag(1);
}
