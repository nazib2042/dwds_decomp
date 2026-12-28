#include "farm/open_results.h"
#include "engine/bg/bg_layers.h"
#include "engine/data.h"
#include "engine/input/touch.h"
#include "engine/palette/palette_buffers.h"
#include "engine/palette/palette_fade.h"
#include "engine/sprite/sprite.h"
#include "engine/system/system.h"
#include "engine/text/font.h"
#include "engine/text/text_banks.h"
#include "engine/ui/buttons.h"
#include "engine/ui/digimon_list.h"
#include "engine/window/window.h"
#include "engine/window/window_draw.h"
#include "farm/data.h"
#include "farm/farm_groups.h"
#include "farm/farm_queries.h"
#include "farm/farms.h"
#include "farm/goods_list.h"
#include "farm/goods_panel.h"
#include "farm/results.h"

/* The goods list's buttons' callback: moves its cursor and scroll bar by the
 * pad, the arrow sprites and the touch screen, and redraws the list and the
 * goods panel when either changes. */
void onResultsGoodsListButton(s16 touched, s16 cursor, struct ButtonGroup *group) {
    struct FarmGoodsList *list;
    struct Window *window;
    u16 keys;
    s16 oldScroll;
    s16 oldCursor;
    s32 touchX;
    s32 touchY;

    list      = findTask(DIGIMON_LIST_TASK_ID);
    window    = getWindow(list->window);
    keys      = getPadRepeat();
    oldScroll = list->scroll;
    oldCursor = list->cursor;
    if (getTouchHeld() != 0) {
        touchX = getTouchX();
        touchY = getTouchY() - 8;
        if (touchX > 0xE7 && touchX < 0xF7 && touchY > window->y * 8 && touchY < window->y * 8 + 0x60) {
            if (list->count > 6) {
                setSubSpritePos(window->sprites[0], 0xE7, (u16) touchY);
                list->scroll = (list->count - 6) * ((touchY - window->y * 8 + 1) * 100 / 0x60) / 100;
            } else {
                setSubSpritePos(window->sprites[0], 0x3E7, 0x3E7);
            }
        } else {
            list->cursor = cursor - 2;
        }
    } else {
        if (keys & 0x40) {
            if (list->cursor == 0 && list->scroll > 0) {
                list->scroll--;
            } else if (list->cursor > 0) {
                list->cursor--;
            }
        } else if (keys & 0x80) {
            if (list->cursor == 5 && list->scroll < list->unk3C - 6) {
                list->scroll++;
            } else if (list->cursor < 5 && list->cursor + list->scroll < list->unk3C - 1) {
                list->cursor++;
            }
        } else if (keys & 0x20) {
            list->scroll -= 5;
            if (list->scroll < 0) {
                list->cursor = 0;
                list->scroll = 0;
            }
        } else if (keys & 0x10) {
            list->scroll += 5;
            if (list->unk3C <= 6) {
                list->cursor = list->unk3C - 1;
                list->scroll = 0;
            } else if (list->scroll > list->unk3C - 6) {
                list->cursor = 5;
                list->scroll = list->unk3C - 6;
            }
        }
        if (list->unk3C > 6) {
            setSubSpritePos(window->sprites[0], 0xE7, (u16) (list->scroll * 0x60 / (list->unk3C - 6) + window->y * 8));
        } else {
            setSubSpritePos(window->sprites[0], 0x3E7, 0x3E7);
        }
    }
    if (oldScroll != list->scroll || oldCursor != list->cursor) {
        playSound(0);
        if (oldCursor != list->cursor) {
            if (list->cursorEffect != -1) {
                restoreSubPalette((s16) ((list->palette + 1) * 16), 16);
                stopSubPaletteEffects(list->cursorEffect);
            }
            list->cursorEffect =
                startSubPaletteBlink((s16) (list->cursor + ((list->palette + 1) * 16 + 10)), 1, 0x7FFF, 0x50, 1, 2, 10000);
        }
        drawGoodsListRows(list->window, 0, list->scroll, list->unk3C, list->entries, list->unk64, 1, (u16) (list->palette + 1),
                          (u16) list->unk33);
        setGoodsPanelGoods(getFarmGoodsIdAt(list->entries[list->scroll + list->cursor]));
    }
    if (list->scroll > 0) {
        setSubSpritePos(window->sprites[2], (u16) ((window->x + 0xE) * 8), (u16) ((window->y - 1) * 8 + 4));
    } else {
        setSubSpritePos(window->sprites[2], 0x3E7, 0x3E7);
    }
    if (list->scroll < list->unk3C - 6) {
        setSubSpritePos(window->sprites[3], (u16) ((window->x + 0xE) * 8), (u16) ((window->y + 0xD) * 8));
    } else {
        setSubSpritePos(window->sprites[3], 0x3E7, 0x3E7);
    }
}

/* Shows the goods of the farm with the id owner in the results screen's goods
 * list, from the given entry and row on: closes its buttons and cursor
 * effect, redraws its window and rows, and makes its buttons again. */
void showResultsGoodsList(s32 owner, s16 scroll, s16 cursor) {
    struct FarmGoodsList *list;
    struct Window *window;
    struct Rect rect;
    s32 i;

    list   = findTask(DIGIMON_LIST_TASK_ID);
    window = getWindow(list->window);
    if (list->inputTask != 0) {
        closeButtonGroup(list->inputTask);
        restoreSubPalette((s16) ((list->palette + 1) * 16), 16);
        stopSubPaletteEffects(list->cursorEffect);
        list->inputTask    = 0;
        list->cursorEffect = -1;
    }
    rect.x      = 0;
    rect.y      = 0;
    rect.width  = 0x1F;
    rect.height = 0xE;
    drawWindowFrame20(list->window, (s8) list->gfxSlot, rect, 0, 0);
    list->owner  = owner;
    list->scroll = scroll;
    list->cursor = cursor;
    list->count  = countFarmGoods(owner);
    list->unk3C  = getFarmGoodsCapacity(owner);
    for (i = 0; i < 0x12; i++) {
        freeSubSpriteSlot(&list->unk64[i]);
    }
    collectFarmGoodsEntries(owner, list->entries);
    sortGoodsEntries(0, list->count, list->entries);
    if (list->unk3C != 0) {
        list->inputTask = createButtonGroup(1, (s16) (list->cursor + 2), onResultsGoodsListButton);
        addSpriteButton(window->sprites[2], 8, list->inputTask);
        addSpriteButton(window->sprites[3], 8, list->inputTask);
        for (i = 0; i < 6 && i < list->count; i++) {
            addRectButton((s16) (window->x * 8), (s16) ((window->y + 1 + i * 2) * 8), 0xE0, 0x10, 0, list->inputTask);
        }
        list->cursorEffect =
            startSubPaletteBlink((s16) (list->cursor + ((list->palette + 1) * 16 + 10)), 1, 0x7FFF, 0x50, 1, 2, 10000);
    }
    drawGoodsListRows(list->window, 0, list->scroll, list->unk3C, list->entries, list->unk64, 1, (u16) (list->palette + 1),
                      (u16) list->unk33);
}

/* Closes the results screen's goods list: frees its buttons, cursor effect,
 * sprites, window and graphics slot, and ends its task. */
void closeResultsGoodsList(void) {
    struct FarmGoodsList *list;
    s32 i;

    list = findTask(DIGIMON_LIST_TASK_ID);
    if (list == NULL) {
        return;
    }
    if (list->inputTask != 0) {
        closeButtonGroup(list->inputTask);
        stopSubPaletteEffects(list->cursorEffect);
    }
    for (i = 0; i < 0x12; i++) {
        freeSubSpriteSlot(&list->unk64[i]);
    }
    closeWindowAndClear(&list->window);
    releaseGfxSlot((s8) list->gfxSlot);
    releaseSubGfxSlotsWithFile(1);
    releaseSubGfxSlotsWithFile(2);
    endTaskById(DIGIMON_LIST_TASK_ID);
    freeTextBank();
    DIGIMON_LIST_TASK_ID = 0;
}

/* Fills entries with the indexes of the goods of the farm with the id owner
 * and returns how many there are; the rest are -1. */
s16 collectFarmGoodsEntries(s32 owner, s8 *entries) {
    struct Farm *farm;
    s32 i;
    s32 count;

    farm  = getFarmById(owner);
    count = 0;
    for (i = 0; i < FARM_SLOT_COUNT && farm->goods[i] != 0; i++) {
        entries[count] = findFarmGoodsIndex(farm->goods[i]);
        count++;
    }
    for (; i < FARM_SLOT_COUNT; i++) {
        entries[i] = -1;
    }
    return count;
}

/* The id of the goods under the cursor of the farm's goods list, 0 if
 * none. */
s32 getResultsGoodsSelection(void) {
    struct FarmGoodsList *list;
    s8 index;

    list = findTask(DIGIMON_LIST_TASK_ID);
    if (list == NULL) {
        return 0;
    }
    index = list->entries[list->scroll + list->cursor];
    if (index == -1) {
        return 0;
    }
    return getFarmGoodsIdAt(index);
}

/* Opens the results of the farm day. */
void openResults(void) {
    struct ResultsScreen *screen;

    screen              = createTask(&tickResultsScreenTask, 0x108);
    RESULTS_TASK_ID     = getTaskId(screen);
    screen->state       = 0;
    screen->wait        = 0;
    data_ov005_022a1d18 = 0;
    data_ov005_022a1d30 = 0;
}
