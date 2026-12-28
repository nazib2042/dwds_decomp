#include "farm/item_info.h"
#include "engine/digimon/game_data.h"
#include "engine/system/system.h"
#include "engine/text/font.h"
#include "engine/text/text_banks.h"
#include "engine/text/window_text.h"
#include "engine/ui/buttons.h"
#include "engine/ui/digimon_list.h"
#include "engine/window/window.h"
#include "farm/data.h"
#include "farm/farm_groups.h"
#include "farm/farms.h"
#include "farm/goods_list.h"
#include "farm/results.h"

/* Opens the window that describes an item. */
void openItemInfo(s32 item, s8 palette, s16 unk2A) {
    struct ItemInfo *info;

    info                = createTask(&tickItemInfoTask, 0x10C);
    data_ov005_022a1d18 = getTaskId(info);
    info->state         = 0;
    info->wait          = 0;
    info->item          = item;
    info->palette       = palette;
    info->unk2A         = unk2A;
}

/* The task that describes an item under the item list's cursor: sets up its
 * graphics, window and texts, and closes on state 10000. */
void tickItemInfoTask(void) {
    struct ItemInfo *info;
    struct WindowParams params;

    info = (struct ItemInfo *) getCurrentTask();
    if (info->wait > 0) {
        info->wait--;
        return;
    }
    switch (info->state) {
        case 0:
            loadMainFontEntry(2, -1, 0xF);
            info->gfxSlot = loadMainFontFileSlot(0x57, -1, info->palette);
            info->state++;
            return;
        case 1:
            params.flags    = 0;
            params.x        = 5;
            params.y        = 3;
            params.gfxSlot  = info->gfxSlot;
            params.unk8     = 0;
            params.unkA     = 0;
            params.width    = 0x15;
            params.height   = 0x10;
            params.unk10    = 0;
            params.unk12    = 0;
            params.unk14    = params.width * params.height;
            params.unk16    = 0xFFFF;
            params.unk18    = 0xFFFF;
            params.callback = NULL;
            info->window    = createWindow(&params);
            drawItemDescription(info->window, (s16) info->item);
            info->state = 0x12C;
            return;
        case 0x12C:
            return;
        case 10000:
            closeItemInfo();
            return;
    }
}

/* Draws the window that describes an item: its name, its description and its
 * effect's chance, or "None" when it has none. */
void drawItemDescription(u8 window, s16 item) {
    struct FarmGoodsData *data;
    void *text;
    u16 buffer[16];

    if (item == -1) {
        setWindowRedrawRect(window, 5, 0x1B);
        return;
    }
    setWindowRedrawRect(window, 5, 3);
    data = getFarmGoodsData((u16) item);
    drawWindowText(window, 5, 1, 9, 2, getFarmGoodsName(item), 0, 2, 0x84);
    drawWindowText(window, 2, 4, 0x11, 8, getFarmGoodsHelp(item), 0x12, 2, 0);
    if (data->effects[0].chance == 0) {
        text = getFarmText(0x24);
    } else {
        formatNumber(data->effects[0].chance, 3, buffer, 2);
        text = buffer;
    }
    drawWindowText(window, 0xE, 0xD, 4, 2, text, 0x9A, 2, 2);
}

/* Counts the items given to the digimon of the farm owner, filling entries
 * with their indexes of getDigimonItem. */
s16 collectFarmItemEntries(s32 owner, s8 *entries) {
    struct DigimonItem *item;
    s32 i;
    s32 count;

    getFarmById(owner);
    for (i = 0; i < 8; i++) {
        entries[i] = -1;
    }
    count = 0;
    for (i = 0; i < 8; i++) {
        item = getDigimonItem(i);
        if (item != NULL && item->owner == owner && getDigimon(item->digimon) != NULL) {
            entries[count] = i;
            count++;
        }
    }
    return count;
}

/* Turns the item's window to another item. */
void updateItemDescription(s32 item) {
    struct ItemInfo *info;

    info       = findTask(data_ov005_022a1d18);
    info->item = item;
    drawItemDescription(info->window, info->item);
    freeTextBank();
}

/* Closes the item's window. */
void closeItemInfo(void) {
    struct ItemInfo *info;

    info = findTask(data_ov005_022a1d18);
    closeWindow(info->window);
    releaseGfxSlot(info->gfxSlot);
    endTaskById(data_ov005_022a1d18);
    data_ov005_022a1d18 = 0;
}

/* Opens the list of the items given to the digimon of the farm with the id
 * owner, from the given entry and row on. */
void openItemList(s32 owner, s16 scroll, s16 cursor, s8 palette, s8 unk2D, u16 unk2E) {
    struct ItemList *list;

    list                = createTask(&tickItemListTask, 0x10D);
    data_ov005_022a1d30 = getTaskId(list);
    list->state         = 0;
    list->wait          = 0;
    list->owner         = owner;
    list->scroll        = scroll;
    list->cursor        = cursor;
    list->palette       = palette;
    list->unk2D         = unk2D;
    list->unk2E         = unk2E;
    list->count         = collectFarmItemEntries(owner, list->entries);
}

/* The task of the item list: opens its window and sprites, draws its rows and
 * makes its buttons, and closes on state 10000. */
void tickItemListTask(void) {
    struct ItemList *list;
    struct Window *window;
    struct WindowParams params;
    s32 i;

    list = (struct ItemList *) getCurrentTask();
    if (list->wait > 0) {
        list->wait--;
        return;
    }
    switch (list->state) {
        case 0:
            loadSubFontEntry(2, -1, 0xF);
            loadSubFontEntry(1, -1, 0xF);
            list->gfxSlot = loadSubFontFileSlot(0x53, -1, list->palette);
            list->state++;
            return;
        case 1:
            params.flags       = 1;
            params.x           = 1;
            params.y           = 4;
            params.gfxSlot     = list->gfxSlot;
            params.unk8        = 0;
            params.unkA        = 0;
            params.width       = 0x1E;
            params.height      = 0xE;
            params.unk10       = 0;
            params.unk12       = 0;
            params.unk14       = params.width * params.height;
            params.unk16       = 0xFFFF;
            params.unk18       = 0xFFFF;
            params.callback    = NULL;
            list->window       = createWindow(&params);
            list->cursorEffect = -1;
            list->inputTask    = -1;
            list->state        = 0xC8;
            /* fall through */
        case 0xC8:
            window             = getWindow(list->window);
            window->sprites[0] = createLoopingMainSprite(0x3A1, 0x3E7, 0x3E7, (u16) list->unk2D, 0, 0x40, 1, 0);
            list->thumbY       = window->y * 8;
            window->sprites[1] =
                createLoopingMainSprite(0x1DB, (s16) ((window->x + 0xE) * 8 + 0x100), (s16) ((window->y - 1) * 8 + 4),
                                        (u16) (list->unk2D + 2), 0, 0x40, 1, 0);
            window->sprites[2] =
                createLoopingMainSprite(0x1DB, (s16) ((window->x + 0xE) * 8 + 0x100), (s16) ((window->y + 0xD) * 8 + 4),
                                        (u16) (list->unk2D + 2), 0, 0x40, 1, 1);
            for (i = 0; i < 6; i++) {
                window->sprites[i + 3] =
                    createLoopingMainSprite(0x1F3, (s16) (window->x * 8 + 0x58), (s16) ((window->y + i * 2) * 8 + 0x108),
                                            (u16) (list->unk2D + 1), 0, 0x40, 1, 0);
            }
            drawItemList(list);
            setItemListCursorEffect(list);
            list->inputTask = createButtonGroup(1, list->cursor, onItemListButton);
            for (i = 0; i < 6 && i < list->count; i++) {
                list->rowButtons[i] =
                    addRectButton((s16) (window->x * 8), (s16) ((window->y + i * 2 + 1) * 8), 0xE0, 0x10, 0, list->inputTask);
            }
            list->state = 0x12C;
            return;
        case 0x12C:
            return;
        case 10000:
            closeFarmItemList();
            return;
    }
}
