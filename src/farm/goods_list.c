#include "farm/goods_list.h"
#include "engine/bg/bg_layers.h"
#include "engine/input/touch.h"
#include "engine/palette/palette_buffers.h"
#include "engine/palette/palette_fade.h"
#include "engine/sprite/sprite.h"
#include "engine/system/system.h"
#include "engine/text/font.h"
#include "engine/text/text_banks.h"
#include "engine/text/window_text.h"
#include "engine/ui/buttons.h"
#include "engine/ui/digimon_list.h"
#include "engine/window/window.h"
#include "engine/window/window_draw.h"
#include "farm/data.h"
#include "farm/farm_groups.h"
#include "farm/item_info.h"

/* The item list's buttons' callback: moves its cursor and scroll bar by the
 * pad, the arrow sprites and the touch screen, and redraws the list and the
 * item's description when either changes. */
void onItemListButton(s32 touched, s32 cursor, struct ButtonGroup *group) {
    u16 keys;
    struct ItemList *list;
    struct Window *window;
    s16 changed;
    s16 oldCursor;
    s16 oldScroll;
    s32 touchX;
    s32 touchY;
    struct DigimonItem *entry;

    getPadPressed();
    keys      = getPadRepeat();
    list      = findTask(data_ov005_022a1d30);
    window    = getWindow(list->window);
    oldScroll = list->scroll;
    oldCursor = list->cursor;
    changed   = 0;
    if (keys & 0x40) {
        if (oldCursor == 0 && oldScroll > 0) {
            changed--;
        } else if (oldCursor > 0) {
            list->cursor--;
        }
    } else if (keys & 0x80) {
        if (oldCursor == 5 && oldScroll < list->count - 6) {
            changed++;
        } else if (oldCursor < 5 && oldCursor + oldScroll < list->count - 1) {
            list->cursor++;
        }
    } else if (keys & 0x10) {
        changed = 5;
        if (oldScroll + changed > list->count - 6) {
            changed = list->count - 6 - oldScroll;
        }
    } else if (keys & 0x20) {
        changed = -5;
        if (oldScroll + changed < 0) {
            changed = -oldScroll;
        }
    } else if (isSpriteFastRepeatTapped(window->sprites[1]) != 0) {
        if (list->scroll > 0) {
            changed = -1;
        }
    } else if (isSpriteFastRepeatTapped(window->sprites[2]) != 0) {
        if (list->scroll + 6 < list->count) {
            changed = 1;
        }
    } else if (getTouchHeld() != 0) {
        touchX = getTouchX();
        touchY = getTouchY() - 8;
        if (touchX > (window->x + window->width - 3) * 8 && touchX < (window->x + window->width - 3) * 8 + 0x10 &&
            touchY > window->y * 8 && touchY < window->y * 8 + 0x60) {
            if (list->count > 6) {
                list->thumbY = touchY;
                list->scroll = (list->count - 6) * ((touchY - window->y * 8 + 1) * 100 / 0x60) / 100;
            }
        } else {
            list->cursor = cursor;
        }
    }
    if (changed != 0) {
        if (list->scroll + changed < 0) {
            changed = 0;
        }
        if (list->scroll + list->cursor + changed >= list->count) {
            changed = 0;
        }
        list->scroll += changed;
        list->thumbY = list->scroll * 0x60 / (list->count - 6) + window->y * 8;
    }
    if (oldScroll != list->scroll || oldCursor != list->cursor) {
        if (oldCursor != list->cursor) {
            setItemListCursorEffect(list);
        }
        drawItemList(list);
        entry = getDigimonItem(list->entries[list->scroll + list->cursor]);
        if (entry != NULL) {
            updateItemDescription(entry->item);
            playSound(0);
        }
    }
    if (list->thumbY < window->y * 8) {
        list->thumbY = window->y * 8;
    }
    if (list->thumbY > window->y * 8 + 0x60) {
        list->thumbY = window->y * 8 + 0x60;
    }
    setSubSpritePos(window->sprites[0], list->count > 6 ? (window->x + window->width - 2) * 8 - 1 : 0x3E7, list->thumbY);
    if (list->scroll > 0) {
        setSubSpritePos(window->sprites[1], (window->x + 0xE) * 8, (window->y - 1) * 8 + 4);
    } else {
        setSubSpritePos(window->sprites[1], (window->x + 0xE) * 8 + 0x100, (window->y - 1) * 8 + 4);
    }
    if (list->scroll < list->count - 6) {
        setSubSpritePos(window->sprites[2], (window->x + 0xE) * 8, (window->y + 0xD) * 8);
    } else {
        setSubSpritePos(window->sprites[2], (window->x + 0xE) * 8 + 0x100, (window->y + 0xD) * 8);
    }
}

/* Draws the item list's window: each row's item icon, its number and the
 * name of the digimon it is given to, and moves its row sprites. */
void drawItemList(struct ItemList *list) {
    struct Window *window;
    struct DigimonItem *entry;
    s32 i;

    window = getWindow(list->window);
    for (i = 0; i < 6; i++) {
        setSubSpritePos(window->sprites[i + 3], window->x * 8 + 0x58, (window->y + i * 2) * 8 + 0x108);
    }
    fillWindowMap24(list->window, -1, -1, -1, -1, 0xFFFF);
    for (i = 0; i < 6 && list->scroll + i < list->count; i++) {
        entry = getDigimonItem(list->entries[list->scroll + i]);
        drawWindowText(list->window, 2, i * 2 + 1, 8, 2, getFarmGoodsName(entry->item), i * 16, 2, 0);
        drawWindowText(list->window, 0x12, i * 2 + 1, 8, 2, getDigimonName(entry->digimon), 0x60 + i * 16, 1, 0);
        setSubSpritePos(window->sprites[i + 3], window->x * 8 + 0x58, (window->y + i * 2) * 8 + 8);
        setSubSpriteAnim(window->sprites[i + 3], data_ov005_022a1ba0[entry->kind], -1);
    }
    redrawWindow(list->window);
}

/* Moves the color cycling to the cursor's row: each row is drawn in a color of
 * its own, the 10th of the palette after the list's. */
void setItemListCursorEffect(struct ItemList *list) {
    if (list->cursorEffect != -1) {
        restoreSubPalette((s16) ((list->palette + 1) * 16), 16);
        stopSubPaletteEffects(list->cursorEffect);
        list->cursorEffect = -1;
    }
    if (list->count == 0) {
        return;
    }
    list->cursorEffect =
        startSubPaletteBlink((s16) (list->cursor + ((list->palette + 1) * 16 + 10)), 1, 0x7FFF, 0x50, 1, 2, 10000);
}

/* Shows the items of another farm, from the given entry and row on. */
void showItemList(s32 owner, s16 scroll, s16 cursor) {
    struct ItemList *list;
    s32 i;
    struct Window *window;
    struct DigimonItem *entry;

    list         = findTask(data_ov005_022a1d30);
    window       = getWindow(list->window);
    list->owner  = owner;
    list->scroll = scroll;
    list->cursor = cursor;
    list->count  = collectFarmItemEntries(owner, list->entries);
    entry        = getDigimonItem(list->entries[scroll + cursor]);
    updateItemDescription(entry == NULL ? -1 : entry->item);
    drawItemList(list);
    setItemListCursorEffect(list);
    removeGroupButton(-1, list->inputTask);
    for (i = 0; i < 6 && i < list->count; i++) {
        list->rowButtons[i] =
            addRectButton((s16) (window->x * 8), (s16) ((window->y + i * 2 + 1) * 8), 0xE0, 0x10, 0, list->inputTask);
    }
}

/* Closes the item list. */
void closeFarmItemList(void) {
    struct ItemList *list;

    list = findTask(data_ov005_022a1d30);
    stopSubPaletteEffects(list->cursorEffect);
    closeButtonGroup(list->inputTask);
    closeWindow(list->window);
    releaseSubGfxSlotsWithFile(2);
    releaseSubGfxSlotsWithFile(1);
    releaseGfxSlot(list->gfxSlot);
    endTask(list);
    freeTextBank();
    data_ov005_022a1d30 = 0;
}
