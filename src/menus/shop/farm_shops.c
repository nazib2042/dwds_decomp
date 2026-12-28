#include "menus/shop/farm_shops.h"
#define queueSlotSprite queueSlotSprite_s16
#include "battle/sprite_slots.h"
#undef queueSlotSprite
#include "battle/exp_level_up.h"
#include "battle/unit_panels.h"
#include "engine/bg/bg_layers.h"
#include "engine/data.h"
#include "engine/digimon/game_data.h"
#include "engine/digimon/species_flags.h"
#include "engine/libs.h"
#include "engine/palette/palette_buffers.h"
#include "engine/palette/palette_fade.h"
#include "engine/save/game_state.h"
#include "engine/script/interpreter.h"
#include "engine/system/display.h"
#include "engine/system/system.h"
#include "engine/text/font.h"
#include "engine/text/text_args.h"
#include "engine/text/text_banks.h"
#include "engine/text/window_text.h"
#include "engine/ui/digimon_list.h"
#include "engine/window/message_box.h"
#include "engine/window/window.h"
#include "engine/window/window_draw.h"
#include "farm/data.h"
#include "farm/farm_groups.h"
#include "farm/farm_queries.h"
#include "farm/farm_screen.h"
#include "farm/farms.h"
#include "farm/goods_panel.h"
#include "farm/goods_placing.h"
#include "field/actors/actor_create.h"
#include "field/actors/actor_tasks.h"
#include "items/inventory.h"
#include "items/inventory_queries.h"
#include "menus/experience/experience_screen.h"
#include "menus/farm_stats/stats_open.h"
#include "menus/shop/item_equipment_shop.h"
#include "menus/shop/shop.h"
#include "menus/shop/shop_ui.h"
#include "menus/widgets/item_displays.h"
#include "menus/widgets/menu_displays.h"
#include "menus/widgets/window_anim.h"
#include "nitro/pad.h"
#include "title/title_menu.h"

/* The shops' background and sprite tables, and the scratch buffers the farm
 * goods shop shows temporary farm goods and farms from, are in the ARM9
 * program's data and BSS. */
struct ShopSpriteEntry {
    /* 0x00 */ s32 handle;
    /* 0x04 */ u16 spriteId;
    /* 0x06 */ s16 x;
    /* 0x08 */ s16 y;
    /* 0x0A */ u16 palette;
    /* 0x0C */ u16 unk12;
    /* 0x0E */ u16 animation;
    /* 0x10 */ u16 priority;
    /* 0x12 */ u16 show;
};

extern u16 data_02138338[4];
extern u16 data_02138360[10];
extern struct ShopBgParams data_02138374[1];
extern struct ShopBgParams data_021383b0[1];
extern u16 data_021383d8[12];
extern struct TouchRect data_02138408[4];
extern u16 data_02138428[16];
extern u16 data_02138448[18];
extern u16 data_0213851c[24];
extern u8 data_021385f4[6][12];
extern struct ShopSpriteEntry data_0213863c[5];
extern s32 data_021387cc[9][5];
extern s32 data_02138880[9][5];
extern s32 data_02138934[9][5];
extern struct ShopSpriteEntry data_021389e8[12];
extern struct FarmGoods data_021f5cdc;
extern struct Farm data_021f5d8c;

/* match depends on u16 sprite ids and palettes: the callers widen them from
 * the tables' u16 fields, as sprite_slots.h's s16 declaration would
 * sign-extend them instead. */
s32 queueSlotSprite(u16 spriteId, s16 x, s16 y, u16 palette, u16 unk12, s32 handle);

/* The item shop's list state: A picks the entry under the cursor and opens
 * the quantity screen, B goes back to the menu, and moving the cursor redraws
 * the list and its item record. */
void tickItemShopList(struct Shop *shop) {
    u16 text[3];
    s32 action;
    u8 entryIndex;
    u32 money;
    struct ShopEntry *entry;
    u8 cursor;

    cursor     = shop->cursor;
    action     = 0;
    entryIndex = cursor + shop->scroll;
    money      = addMoney(0);
    if (isShopBackPressed() == 1) {
        action = 2;
    } else if (handleShopListInput(shop) == 1) {
        action = 1;
    }
    entry = &SHOP_LIST[(u8) (shop->cursor + shop->scroll)];
    if (action == 1) {
        if (shop->choice == 0) {
            if (getStockRoom(entry->id) != 0) {
                if (entry->price <= money) {
                    shop->unk2B = 1;
                    shop->unk2C = SHOP_STOCK_MAX - getStockCount(entry->id);
                    if ((u32) (money / entry->price) < shop->unk2C) {
                        shop->unk2C = money / entry->price;
                    }
                    clearTextArgs();
                    setTextArg(0, getItemName((s16) entry->id));
                    formatNumber(shop->unk2B, 2, text, 0);
                    text[2] = TEXT_END;
                    setTextArg(1, text);
                    openFarmMessageNoCursor(0xd3, 0xc, 5, 0x200);
                    drawShopLabelWindow(0x22);
                    shop->state = 4;
                    shop->step  = 0;
                } else {
                    openFarmMessage(0xd9, 0, -1, 0xc, 5, 2);
                    shop->state = 5;
                    shop->step  = 0;
                }
            } else {
                openFarmMessage(0xd7, 0, -1, 0xc, 5, 2);
                shop->state = 5;
                shop->step  = 0;
            }
            restoreSubPalette((u8) (cursor + SHOP_ROW_COLORS), 1);
            stopSubPaletteEffects(shop->cursorFlash);
        } else if (shop->choice == 1) {
            shop->unk2B = 1;
            shop->unk2C = ((u8 *) entry)[3];
            clearTextArgs();
            setTextArg(0, getItemName((s16) entry->id));
            formatNumber(shop->unk2B, 2, text, 0);
            text[2] = TEXT_END;
            setTextArg(1, text);
            openFarmMessageNoCursor(0xd5, 0xc, 5, 0x200);
            drawShopLabelWindow(0x24);
            restoreSubPalette((u8) (cursor + SHOP_ROW_COLORS), 1);
            stopSubPaletteEffects(shop->cursorFlash);
            shop->state = 4;
            shop->step  = 0;
        }
        playSound(1);
        return;
    }
    if (action == 2) {
        playSound(3);
        clearShopListRows(shop);
        clearItemStockCount(shop);
        restoreSubPalette((u8) (cursor + SHOP_ROW_COLORS), 1);
        stopSubPaletteEffects(shop->cursorFlash);
        hideSlotSprite(0x82);
        hideSlotSprite(0x83);
        hideSlotSprite(0x84);
        drawShopLabelWindow(0x1D);
        closeItemShopRecord(shop);
        showSlotSprite(0x81);
        shop->state = 2;
        return;
    }
    if (entryIndex == shop->cursor + shop->scroll) {
        return;
    }
    playSound(0);
    drawShopListRows(0, shop);
    restoreSubPalette((u8) (cursor + SHOP_ROW_COLORS), 1);
    stopSubPaletteEffects(shop->cursorFlash);
    shop->cursorFlash = startSubPaletteBlink((u8) (shop->cursor + SHOP_ROW_COLORS), 1, 0x7FFF, 0x4B, 0, 1, 10000);
    if (shop->scroll != 0) {
        showSlotSprite(0x82);
    } else {
        hideSlotSprite(0x82);
    }
    if (shop->scroll < shop->count - 6) {
        showSlotSprite(0x83);
    } else {
        hideSlotSprite(0x83);
    }
    setItemRecordDisplayItem(0, entry->id);
    drawItemStockCount(shop, entry->id);
    return;
}

/* The item shop's quantity screen (state 4): picks how many of the item to buy
 * or sell, then shows the result. */
void tickItemShopQuantity(struct Shop *shop) {
    u16 text[11];
    u8 oldQuantity;
    s32 message;
    struct ShopEntry *entry;

    entry = &SHOP_LIST[(u8) (shop->cursor + shop->scroll)];
    switch (shop->step) {
        case 0:
            if (isMessageWindowFlag200Set() == 0) {
                shop->step++;
            }
            return;
        case 1:
            showSlotSprite(0x8B);
            clearTextArgs();
            setTextArg(0, getItemName((s16) entry->id));
            formatNumber(shop->unk2B, 2, text, 0);
            text[2] = TEXT_END;
            setTextArg(1, text);
            formatNumber(shop->unk2B * entry->price, 6, text + 3, 0);
            text[9]  = 0x34;
            text[10] = TEXT_END;
            if (shop->choice == 0) {
                message = 0xd3;
            } else if (shop->choice == 1) {
                message = 0xd5;
            }
            printMessageWindowTexts(getFarmText((s16) message), text + 3);
            shop->step++;
            return;
        case 2:
            switch (getMessageWindowResult()) {
                case 0:
                    if (shop->choice == 0) {
                        addItem(entry->id, (s16) shop->unk2B);
                        addMoney(-shop->unk2B * entry->price);
                        message = 0xd4;
                    } else if (shop->choice == 1) {
                        addItem(entry->id, (s16) -shop->unk2B);
                        addMoney(shop->unk2B * entry->price);
                        message = 0xd6;
                    }
                    playSound(0xA);
                    drawShopMoney(shop);
                    clearTextArgs();
                    setTextArg(0, getItemName((s16) entry->id));
                    formatNumber(shop->unk2B, 2, text, 0);
                    text[2] = TEXT_END;
                    setTextArg(1, text);
                    showFarmMessageWindowText((s16) message, -1, 2);
                    hideSlotSprite(0x8B);
                    hideSlotSprite(0x8C);
                    shop->state = 5;
                    shop->step  = 0;
                    return;
                case 1:
                case 0x270F:
                    playSound(3);
                    closeMessageWindow();
                    hideSlotSprite(0x8B);
                    hideSlotSprite(0x8C);
                    if (shop->choice == 0) {
                        drawShopLabelWindow(0x21);
                    } else if (shop->choice == 1) {
                        drawShopLabelWindow(0x23);
                    }
                    shop->state = 3;
                    return;
            }
            if (isShopBackPressed() == 1) {
                closeMessageWindow();
                shop->cursorFlash = startSubPaletteBlink((u8) (shop->cursor + SHOP_ROW_COLORS), 1, 0x7FFF, 0x4B, 0, 1, 10000);
                hideSlotSprite(0x8B);
                hideSlotSprite(0x8C);
                if (shop->choice == 0) {
                    drawShopLabelWindow(0x21);
                } else if (shop->choice == 1) {
                    drawShopLabelWindow(0x23);
                }
                shop->state = 3;
                return;
            }
            oldQuantity = shop->unk2B;
            if ((getPadRepeat() & PAD_KEY_LEFT) != 0 || isSpriteRepeatTapped(0xB) == 1) {
                shop->unk2B++;
                if (shop->unk2C <= shop->unk2B) {
                    shop->unk2B = shop->unk2C;
                }
            }
            if ((getPadRepeat() & PAD_KEY_RIGHT) != 0 || isSpriteRepeatTapped(0xC) == 1) {
                if (shop->unk2B > 1) {
                    shop->unk2B--;
                }
            }
            if ((getPadRepeat() & PAD_KEY_UP) != 0) {
                shop->unk2B += 10;
                if (shop->unk2C <= shop->unk2B) {
                    shop->unk2B = shop->unk2C;
                }
            }
            if ((getPadRepeat() & PAD_KEY_DOWN) != 0) {
                if (shop->unk2B >= 10) {
                    shop->unk2B -= 10;
                } else {
                    shop->unk2B = 1;
                }
            }
            if (shop->unk2B == oldQuantity) {
                return;
            }
            playSound(0xD);
            clearTextArgs();
            setTextArg(0, getItemName((s16) entry->id));
            formatNumber(shop->unk2B, 2, text, 0);
            text[2] = TEXT_END;
            setTextArg(1, text);
            formatNumber(shop->unk2B * entry->price, 6, text + 3, 0);
            text[9]  = 0x34;
            text[10] = TEXT_END;
            if (shop->choice == 0) {
                message = 0xd3;
            } else if (shop->choice == 1) {
                message = 0xd5;
            }
            printMessageWindowTexts(getFarmText((s16) message), text + 3);
            if (shop->unk2B > 1) {
                showSlotSprite(0x8C);
            } else {
                hideSlotSprite(0x8C);
            }
            if (shop->unk2B < shop->unk2C) {
                showSlotSprite(0x8B);
            } else {
                hideSlotSprite(0x8B);
            }
            return;
    }
}

/* The item shop's last list state: waits for the result message, then redraws
 * the buy list or the sell list; when nothing is left to sell, goes back to
 * the menu. */
void tickItemShopResult(struct Shop *shop) {
    switch (shop->step) {
        case 0: {
            union Fixed16 dx;
            union Fixed16 dy;

            dx.value      = 0;
            dx.part.whole = -8;
            dy.value      = 0;
            moveSlotSprite(0, 0x80, dx, dy, 4, 0);
            shop->step++;
            shop->timer = 4;
            return;
        }
        case 1: {
            union Fixed16 dy;
            union Fixed16 dx;

            if (shop->timer > 0) {
                shop->timer--;
                return;
            }
            if (getMessageWindowResult() != 0) {
                return;
            }
            closeMessageWindow();
            shop->timer = 0x1E;
            shop->step++;
            dy.value      = 0;
            dx.value      = 0;
            dx.part.whole = 8;
            moveSlotSprite(0, 0x80, dx, dy, 4, 0);
            return;
        }
        case 2:
            if (shop->timer > 0) {
                shop->timer--;
                return;
            }
            if (shop->choice == 0) {
                drawShopListRows(0, shop);
                shop->cursorFlash = startSubPaletteBlink((u8) (shop->cursor + SHOP_ROW_COLORS), 1, 0x7FFF, 0x4B, 0, 1, 10000);
                drawShopLabelWindow(0x21);
                drawItemStockCount(shop, SHOP_LIST[(u8) (shop->cursor + shop->scroll)].id);
                shop->state = 3;
                return;
            }
            if (shop->choice == 1) {
                shop->count = (u8) fillItemShopSellList();
                if (shop->count != 0) {
                    shop->cursor = 0;
                    shop->scroll = 0;
                    drawShopListRows(0, shop);
                    shop->cursorFlash =
                        startSubPaletteBlink((u8) (shop->cursor + SHOP_ROW_COLORS), 1, 0x7FFF, 0x4B, 0, 1, 10000);
                    hideSlotSprite(0x82);
                    if (shop->count > 6) {
                        showSlotSprite(0x83);
                        placeShopScrollThumb(shop);
                    } else {
                        hideSlotSprite(0x83);
                        hideSlotSprite(0x84);
                    }
                    drawShopLabelWindow(0x23);
                    setItemRecordDisplayItem(0, SHOP_LIST[shop->cursor].id);
                    drawItemStockCount(shop, SHOP_LIST[shop->cursor].id);
                    shop->state = 3;
                } else {
                    clearShopListRows(shop);
                    clearItemStockCount(shop);
                    hideSlotSprite(0x82);
                    hideSlotSprite(0x83);
                    hideSlotSprite(0x84);
                    drawShopLabelWindow(0x1D);
                    closeItemShopRecord(shop);
                    showSlotSprite(0x81);
                    shop->state = 2;
                }
            }
            return;
    }
}

/* The item shop's last state: fades out over SHOP_FADE_FRAMES, then takes the
 * shop down and ends its task. */
void closeItemShop(struct Shop *shop) {
    s32 i;
    struct ShopBg *bg;

    switch (shop->step) {
        case 0:
            shop->timer = SHOP_FADE_FRAMES;
            fadeOutMainPalette(0, 0x100, 0, 0, SHOP_FADE_FRAMES / shop->timer);
            fadeOutMainPalette(0x900, 0x100, 0, 0, SHOP_FADE_FRAMES / shop->timer);
            fadeOutMainPalette(0xA00, 0x800, 0, 0, SHOP_FADE_FRAMES / shop->timer);
            shop->step++;
            break;
        case 1:
            shop->timer--;
            if (shop->timer > 0) {
                break;
            }
            deleteMainActors();
            endMainActorTask();
            unloadMainWindowFrame();
            closeWindow(shop->unk25);
            releaseMenuDisplays();
            releaseGfxSlot(shop->unk22);
            closeWindow(shop->window);
            if (data_021f5d08.chars != 0xFFFF) {
                freeShopBg(&data_021f5d08);
            }
            bg = &SHOP_BGS[SHOP_BG_COUNT - 1];
            for (i = SHOP_BG_COUNT - 1; i >= 0; i--) {
                if (bg->chars != 0xFFFF) {
                    freeShopBg(bg);
                }
                bg--;
            }
            for (i = 0xFF; i >= 0; i--) {
                releaseSlotSprite(i);
            }
            releaseMainGfxSlotsWithFile(2);
            releaseSubGfxSlotsWithFile(2);
            setShopClosed(1);
            endTask(getCurrentTask());
            shop->state = 7;
            break;
    }
}

/* Fills the item shops' catalogs from their id lists (data_0213857c and
 * data_021384c0) with each item's price. */
void loadItemCatalogs(void) {
    struct ShopEntry *entry = ITEM_CATALOG;
    struct ShopItem *item;
    u32 i;

    for (i = 0; i < SHOP_ITEM_COUNT; i++, entry++) {
        item         = (struct ShopItem *) getConsumableItemData(data_0213857c[i]);
        entry->id    = data_0213857c[i];
        entry->unk2  = item->unk4;
        entry->price = item->price;
    }
    for (i = 0; i < SHOP_ITEM_COUNT_2; i++, entry++) {
        item         = (struct ShopItem *) getConsumableItemData(data_021384c0[i]);
        entry->id    = data_021384c0[i];
        entry->unk2  = item->unk4;
        entry->price = item->price;
    }
}

/* Puts the item shop's catalog, the first or the second (loadItemCatalogs), in
 * the shop's list and returns its count. */
s32 fillItemShopList(void) {
    s32 i;
    struct ShopEntryBytes *dst, *src;
    s32 count;

    dst = (struct ShopEntryBytes *) SHOP_LIST;
    if (getShopListKind() == 0) {
        src   = (struct ShopEntryBytes *) ITEM_CATALOG;
        count = SHOP_ITEM_COUNT;
    } else {
        src   = (struct ShopEntryBytes *) ITEM_CATALOG_2;
        count = SHOP_ITEM_COUNT_2;
    }
    for (i = 0; i < count; i++) {
        *dst = *src;
        dst++;
        src++;
    }
    return count;
}

/* Lists the consumable items that are in stock, at half their price, in the
 * shop's list and returns their count. */
s32 fillItemShopSellList(void) {
    u16 list[ITEM_ID_WEAPONS];
    s32 i;
    s32 count;
    struct ItemSlot *slot;
    struct ShopItem *item;
    struct ShopEntry *entry;

    count = listShopConsumableItemIds(list, ITEM_STOCK);
    entry = SHOP_LIST;
    for (i = 0; i < count; i++) {
        slot              = getItemSlot(list[i]);
        entry->id         = slot->item;
        entry->unk8       = slot->id;
        ((u8 *) entry)[3] = (u8) slot->count;
        item              = (struct ShopItem *) getConsumableItemData(entry->id);
        entry->price      = item->price / 2;
        entry++;
    }
    return count;
}

/* How many of an item the stock holds, 0 for none. */
u8 getStockCount(u32 item) {
    if (hasItem(item) != 1) {
        return 0;
    }
    return ((struct ShopStock *) adjustItemStock(item, 0))->count;
}

/* How many more of an item the stock takes. */
u8 getStockRoom(u32 item) {
    u8 count;

    count = getStockCount(item);
    if (count != 0) {
        return SHOP_STOCK_MAX - count;
    }
    return SHOP_STOCK_MAX;
}

/* Shows openItemRecordDisplay's display of an item in window unk25. */
void showItemShopRecord(u16 item, struct Shop *shop) {
    struct Params02050ffc params;

    params.item   = item;
    params.window = shop->unk25;
    params.x      = 1;
    params.y      = 7;
    params.unk6   = 3;
    params.unk8   = 1;
    params.unkC   = 2;
    params.unkE   = 1;
    params.unk10  = 3;
    params.unk12  = 0;
    params.unk14  = SHOP_BGS[1].chars + 0x50;
    params.unk16  = 2;
    params.unk18  = 0;
    openItemRecordDisplay(0, &params);
}

/* Takes down showItemShopRecord's display and clears its window. */
void closeItemShopRecord(struct Shop *shop) {
    freeItemRecordDisplaySprites(0);
    closeItemRecordDisplay(0);
    freeTextBank();
    fillWindowMap24(shop->unk25, 0, 0, 0xD, 0x10, 0);
    clearMainBgRect(0, 0x12, 7, 0xD, 0x10, 0);
}

/* Writes label 0x1B and how many of an item the stock holds in the shop's
 * window. */
void drawItemStockCount(struct Shop *shop, u32 item) {
    u16 text[16];
    s32 count;

    drawWindowTextBg2(shop->window, 6, 0x11, 6, 2, getSystemText(0x1B), 0x11C, 0xB, 3, 2, 0);
    count   = getStockCount(item);
    text[0] = TEXT_UNKE9;
    text[1] = 0x81;
    formatNumber(count, 2, &text[2], 0);
    text[4] = TEXT_UNKE9;
    text[5] = TEXT_END;
    drawWindowTextBg2(shop->window, 0x10, 0x11, 3, 2, text, 0x128, 0xB, 3, 2, 2);
}

/* Clears what drawItemStockCount wrote. */
void clearItemStockCount(struct Shop *shop) {
    fillWindowMap24(shop->window, 6, 0x11, 0xD, 2, 0xFFFF);
}

/* The farm upgrade shop (mode 4): runs its state. */
void runFarmUpgradeShop(struct Shop *shop) {
    switch (shop->state) {
        case 0:
            initFarmUpgradeShop(shop);
            break;
        case 1:
            fadeInFarmUpgradeShop(shop);
            break;
        case 2:
            tickFarmUpgradeShopMenu(shop);
            break;
        case 3:
            tickFarmUpgradeShopFarmList(shop);
            break;
        case 4:
            tickFarmUpgradeShopList(shop);
            break;
        case 5:
            tickFarmUpgradeShopConfirm(shop);
            break;
        case 6:
            tickFarmUpgradeShopResult(shop);
            break;
        case 7:
            closeFarmUpgradeShop(shop);
            break;
    }
}

/* The farm upgrade shop (state 0): loads its background, sprites, window and
 * status panel, then opens its menu. */
void initFarmUpgradeShop(struct Shop *shop) {
    s32 i;
    struct ShopBg *bg;
    struct ShopBgParams *params;
    struct ShopBg *loadBg;
    struct ShopSpriteEntry *sprite;
    struct WindowParams window;
    u8 flags;
    s32 j;
    u32 palette;

    setMainBgOffset(0, 0, 0);
    setMainBgOffset(1, 0, 0);
    setMainBgOffset(2, 0, 0);
    setMainBgOffset(3, 0, 0);
    setSubBgOffset(1, 0, 0);
    /* match depends on initializing i outside the for header and caching the
     * entry index in a local; both give the original's register order. */
    palette = 0x80;
    i       = 0;
    bg      = &data_021f5d08;
    params  = data_02138374;
    for (; i < sizeof(data_02138374) / sizeof(data_02138374[0]); i++, bg++, params++) {
        flags     = 1;
        bg->chars = 0xFFFF;
        loadBg    = bg;
        for (j = 0; j < i; j++) {
            s32 index = (&data_021f5d08)[j].index;
            if (index == params->index) {
                loadBg = &(&data_021f5d08)[j];
                flags |= 2;
                palette = loadBg->unk2[0] << 4;
                break;
            }
        }
        loadBg->unk2[0] = palette >> 4;
        palette         = loadShopBackground(flags, palette, loadBg, params);
    }
    sprite = data_0213863c;
    for (i = 0; i < sizeof(data_0213863c) / sizeof(data_0213863c[0]); i++, sprite++) {
        queueSlotSprite(sprite->spriteId, sprite->x, sprite->y, sprite->palette, sprite->unk12, sprite->handle);
        if (sprite->animation != 0) {
            setSlotSpriteAnimation(sprite->handle, sprite->animation);
        }
        if (sprite->priority != 0) {
            setSlotSpritePriority(sprite->handle, sprite->priority);
        }
        if (sprite->show == 1) {
            showSlotSprite(sprite->handle);
        }
    }
    setMainWindowBackgrounds(0, 1);
    setSubWindowBackgrounds(0, 1);
    shop->unk22  = loadSubFontFileSlot(0x6B, -1, 0xA);
    window.flags = 1;
    window.x     = 9;
    window.y     = 4;
    /* shop->unk22 is s8 in the shared struct, but this state reads it as u8. */
    window.gfxSlot  = ((u8 *) shop)[0x22];
    window.unk8     = 0;
    window.unkA     = 0;
    window.width    = 0x18;
    window.height   = 0x13;
    window.unk10    = 0;
    window.unk12    = 0;
    window.unk14    = 0xFFFF;
    window.unk16    = 0x13C;
    window.unk18    = 0xFFFF;
    window.callback = NULL;
    shop->window    = createWindow(&window);
    loadFarmMapBackground();
    shop->unk25 = loadMainFontFileSlot(0x3A, -1, 0);
    openFarmStatusById(0, shop->unk25);
    drawShopMoney(shop);
    drawFarmFoodCount(shop);
    shop->state = 1;
    shop->step  = 0;
}

/* The farm upgrade shop's fade in, then its menu (state 2). */
void fadeInFarmUpgradeShop(struct Shop *shop) {
    switch (shop->step) {
        case 0:
            shop->timer = SHOP_FADE_FRAMES;
            showMainLayers(0x1F);
            fadeInMainPalette(0, 0x100, 0, 0, SHOP_FADE_FRAMES / shop->timer);
            fadeInMainPalette(0x900, 0x100, 0, 0, SHOP_FADE_FRAMES / shop->timer);
            fadeInMainPalette(0xA00, 0x800, 0, 0, SHOP_FADE_FRAMES / shop->timer);
            shop->step++;
            return;
        case 1:
            shop->timer--;
            if (shop->timer <= 0) {
                shop->choice = 0;
                shop->state  = 2;
            }
            return;
    }
}

/* The farm upgrade shop's menu (state 2): picks upgrading a farm, buying farm
 * goods or a farm, or selling a farm, and opens the chosen list. */
void tickFarmUpgradeShopMenu(struct Shop *shop) {
    s32 action;
    u8 oldChoice;
    u16 touched;

    action    = 0;
    oldChoice = shop->choice;
    if (isShopBackPressed() == 1) {
        action = 2;
    } else {
        touched = getTouchedRects(data_02138408, 4);
        if ((touched >> 8) != 0xFF) {
            shop->choice = (u8) (touched >> 8);
            action       = shop->choice != 3 ? 1 : 2;
        } else if ((u8) touched != 0xFF) {
            shop->choice = (u8) touched;
        } else if ((getPadPressed() & PAD_BUTTON_A) != 0) {
            action = shop->choice != 3 ? 1 : 2;
        } else if ((getPadPressed() & PAD_KEY_UP) != 0) {
            if (shop->choice != 0) {
                shop->choice--;
            }
        } else if ((getPadPressed() & PAD_KEY_DOWN) != 0) {
            if (shop->choice < 3) {
                shop->choice++;
            }
        }
    }
    if (action == 1) {
        playSound(1);
        if (shop->choice == 0) {
            shop->count = (u8) fillFarmShopFarmList(0);
            shop->state = 3;
        } else if (shop->choice == 1) {
            shop->count = (u8) fillFarmUpgradeShopBuyList();
            shop->state = 4;
        } else if (shop->choice == 2) {
            shop->count = (u8) fillFarmShopFarmList(1);
            shop->state = 4;
        }
        shop->cursor = 0;
        shop->scroll = 0;
        drawFarmUpgradeShopList(shop);
        shop->cursorFlash = startSubPaletteBlink((u8) (shop->cursor + SHOP_ROW_COLORS), 1, 0x7FFF, 0x4B, 0, 1, 10000);
        if (shop->count > 6) {
            showSlotSprite(0x83);
            showSlotSprite(0x84);
        }
        hideSlotSprite(0x81);
        if (shop->choice == 1) {
            if (FARM_UPGRADES[shop->cursor].unk0 <= 8) {
                makeTempFarm((s8) FARM_UPGRADES[shop->cursor].unk0, &data_021f5d8c);
                copyText((u16 *) getSystemText((s16) (FARM_UPGRADES[shop->cursor].unk0 + 0x25)), (u16 *) data_021f5d8c.name);
                drawFarmStatus(-2);
            } else {
                drawFarmStatus(0);
            }
        } else {
            getFarmSlotAt((s8) shop->cursor);
            drawFarmStatusBySlot();
        }
        return;
    }
    if (action == 2) {
        playSound(3);
        shop->state = 7;
        shop->step  = 0;
        return;
    }
    if (shop->choice == oldChoice) {
        return;
    }
    playSound(0);
    setSlotSpritePosition(0x81, 0x18, (s16) (shop->choice * 16 + 0x28));
}

/* The farm upgrade shop's list of farms: A picks the one under the cursor and
 * shows its upgrades (state 4), B goes back to the menu (state 2), and moving
 * the cursor shows the farm it is on. */
void tickFarmUpgradeShopFarmList(struct Shop *shop) {
    s32 action;
    u8 cursor;
    u8 oldEntry;
    u8 newEntry;

    cursor   = shop->cursor;
    action   = 0;
    oldEntry = cursor + shop->scroll;
    if (isShopBackPressed() == 1) {
        action = 2;
    } else if (handleShopListInput(shop) == 1) {
        action = 1;
    }
    newEntry = shop->cursor + shop->scroll;
    if (action == 1) {
        playSound(1);
        shop->unk2A  = shop->cursor;
        shop->cursor = 0;
        restoreSubPalette((u8) (cursor + SHOP_ROW_COLORS), 1);
        stopSubPaletteEffects(shop->cursorFlash);
        shop->cursorFlash = startSubPaletteBlink((u8) (shop->cursor + SHOP_ROW_COLORS), 1, 0x7FFF, 0x4B, 0, 1, 10000);
        shop->count       = fillFarmUpgrades(shop->unk2A);
        drawFarmUpgradeShopList(shop);
        shop->state = 4;
        return;
    }
    if (action == 2) {
        playSound(3);
        clearFarmUpgradeShopList(shop);
        restoreSubPalette((u8) (cursor + SHOP_ROW_COLORS), 1);
        stopSubPaletteEffects(shop->cursorFlash);
        drawFarmStatus(0);
        showSlotSprite(0x81);
        shop->state = 2;
        return;
    }
    if (newEntry == oldEntry) {
        return;
    }
    playSound(0);
    restoreSubPalette((u8) (cursor + SHOP_ROW_COLORS), 1);
    stopSubPaletteEffects(shop->cursorFlash);
    shop->cursorFlash = startSubPaletteBlink((u8) (shop->cursor + SHOP_ROW_COLORS), 1, 0x7FFF, 0x4B, 0, 1, 10000);
    getFarmSlotAt(newEntry);
    drawFarmStatusBySlot();
}

/* The farm upgrade shop's list state: A confirms the entry under the cursor
 * (state 5 or an error message in state 6), B goes back to the menu (state 2),
 * and moving the cursor redraws the list and its info panel. */
void tickFarmUpgradeShopList(struct Shop *shop) {
    u16 text[8];
    s32 action;
    u8 oldIndex;
    u8 entryIndex;
    u32 money;
    struct ShopUpgrade *entry;
    struct Farm *farm;
    u8 cursor;

    cursor   = shop->cursor;
    action   = 0;
    oldIndex = cursor + shop->scroll;
    money    = addMoney(0);
    if (isShopBackPressed() == 1) {
        action = 2;
    } else if (handleShopListInput(shop) == 1) {
        action = 1;
    }
    entryIndex = (u8) (shop->cursor + shop->scroll);
    entry      = &FARM_UPGRADES[entryIndex];
    /* match depends on the branch order and operand orientation of the three
     * choice cases below, which lay out the original's blocks and compares. */
    if (action == 1) {
        if (shop->choice == 0) {
            if (entry->price > 0) {
                if ((u32) entry->price <= money) {
                    farm = (struct Farm *) getFarmInOrder(shop->unk2A);
                    clearTextArgs();
                    setTextArg(0, farm->name);
                    formatNumber(entry->price, 6, text, 0);
                    text[6] = 0x34;
                    text[7] = TEXT_END;
                    setTextArg(1, text);
                    openFarmMessage((u16) (0xDA + shop->cursor * 2), 1, -1, 0xC, 5, 0);
                    shop->state = 5;
                } else {
                    openFarmMessage(0xD9, 0, -1, 0xC, 5, 2);
                    shop->state = 6;
                    shop->step  = 0;
                }
            } else {
                playSound(3);
            }
        } else if (shop->choice == 1) {
            if (money < (u32) entry->price) {
                openFarmMessage(0xD9, 0, -1, 0xC, 5, 2);
                shop->state = 6;
                shop->step  = 0;
            } else if (entry->unk0 <= 8 && countFarms() >= 4) {
                openFarmMessage(0xD8, 0, -1, 0xC, 5, 2);
                shop->state = 6;
                shop->step  = 0;
            } else {
                clearTextArgs();
                setTextArg(0, getSystemText((s16) (entry->unk0 + 0x25)));
                formatNumber(entry->price, 6, text, 0);
                text[6] = 0x34;
                text[7] = TEXT_END;
                setTextArg(1, text);
                openFarmMessage(0xCF, 1, -1, 0xC, 5, 0);
                shop->state = 5;
            }
        } else if (shop->choice == 2) {
            if (entry->price > 0) {
                if (isSaveDigimonInGroup(getFarmIdAt((s8) (entry->unk0 - 0xF))) == 0) {
                    farm = (struct Farm *) getFarmInOrder(entry->unk0 - 0xF);
                    clearTextArgs();
                    setTextArg(0, farm->name);
                    formatNumber(entry->price, 6, text, 0);
                    text[6] = 0x34;
                    text[7] = TEXT_END;
                    setTextArg(1, text);
                    openFarmMessage(0xD1, 1, -1, 0xC, 5, 0);
                    shop->state = 5;
                } else {
                    openFarmMessage(0xE0, 0, -1, 0xC, 5, 2);
                    shop->state = 6;
                    shop->step  = 0;
                }
            } else {
                playSound(3);
            }
        }
        if (shop->state != 4) {
            restoreSubPalette((u8) (cursor + SHOP_ROW_COLORS), 1);
            stopSubPaletteEffects(shop->cursorFlash);
            playSound(1);
        }
        return;
    }
    if (action == 2) {
        playSound(3);
        clearFarmUpgradeShopList(shop);
        restoreSubPalette((u8) (cursor + SHOP_ROW_COLORS), 1);
        stopSubPaletteEffects(shop->cursorFlash);
        hideSlotSprite(0x82);
        hideSlotSprite(0x83);
        hideSlotSprite(0x84);
        showSlotSprite(0x81);
        drawFarmStatus(0);
        shop->state = 2;
        return;
    }
    if (oldIndex == shop->cursor + shop->scroll) {
        return;
    }
    playSound(0);
    drawFarmUpgradeShopList(shop);
    restoreSubPalette((u8) (cursor + SHOP_ROW_COLORS), 1);
    stopSubPaletteEffects(shop->cursorFlash);
    shop->cursorFlash = startSubPaletteBlink((u8) (shop->cursor + SHOP_ROW_COLORS), 1, 0x7FFF, 0x4B, 0, 1, 10000);
    if (shop->scroll != 0) {
        showSlotSprite(0x82);
    } else {
        hideSlotSprite(0x82);
    }
    if (shop->scroll < shop->count - 6) {
        showSlotSprite(0x83);
    } else {
        hideSlotSprite(0x83);
    }
    if (shop->choice == 0) {
        return;
    }
    if (shop->choice == 1) {
        if (entry->unk0 <= 8) {
            makeTempFarm((s8) entry->unk0, &data_021f5d8c);
            copyText((u16 *) getSystemText((s16) (entry->unk0 + 0x25)), (u16 *) data_021f5d8c.name);
            drawFarmStatus(-2);
        } else {
            drawFarmStatus(0);
        }
        return;
    }
    getFarmSlotAt((s8) entryIndex);
    drawFarmStatusBySlot();
}

/* The farm upgrade shop's confirmation state: on yes applies the chosen farm
 * upgrade, farm or food purchase, or farm sale, then shows its result message;
 * on no goes back to the list. */
void tickFarmUpgradeShopConfirm(struct Shop *shop) {
    u16 text[8];
    u8 entryIndex;
    s32 message;
    struct ShopUpgrade *entry;
    struct Farm *farm;
    s32 i;
    s32 choice;

    if (isShopBackPressed() != 1) {
        choice = getMessageWindowResult();
        if (choice != 0) {
            if (choice != 1 && choice != 0x270F) {
                return;
            }
        } else {
            entryIndex = (u8) (shop->cursor + shop->scroll);
            entry      = &FARM_UPGRADES[entryIndex];
            farm       = (struct Farm *) getFarmInOrder(shop->unk2A);
            clearTextArgs();
            if (shop->choice == 0) {
                if (shop->cursor == 0) {
                    raiseFarmLevelAt((s8) shop->unk2A, FARM_LEVEL_CAPACITY);
                    raiseFarmLevelAt((s8) shop->unk2A, FARM_LEVEL_GOODS);
                    raiseFarmLevelAt((s8) shop->unk2A, FARM_LEVEL_LAYOUT);
                    message = 0xDB;
                } else if (shop->cursor == 1) {
                    raiseFarmLevelAt((s8) shop->unk2A, FARM_LEVEL_EXP);
                    message = 0xDD;
                } else if (shop->cursor == 2) {
                    raiseFarmLevelAt((s8) shop->unk2A, FARM_LEVEL_FOOD);
                    message = 0xDF;
                }
                addMoney(-entry->price);
                setTextArg(0, farm->name);
                getFarmSlotAt((s8) shop->unk2A);
                drawFarmStatusBySlot();
            } else if (shop->choice == 1) {
                if (entry->unk0 <= 8) {
                    createFarm((s8) entry->unk0);
                    shop->unk1C |= 1;
                } else if (entry->unk0 == 9) {
                    addFood(10);
                } else if (entry->unk0 == 10) {
                    addFood(100);
                } else if (entry->unk0 == 11) {
                    addFood(1000);
                }
                addMoney(-entry->price);
                setTextArg(0, getSystemText((s16) (entry->unk0 + 0x25)));
                formatNumber(entry->price, 6, text, 0);
                text[6] = 0x34;
                text[7] = TEXT_END;
                setTextArg(1, text);
                message = 0xD0;
            } else if (shop->choice == 2) {
                farm = (struct Farm *) getFarmInOrder(entryIndex);
                for (i = 0; i < 8; i++) {
                    if (farm->digimon[0] == 0) {
                        break;
                    }
                    removeFarmDigimon(farm->digimon[0]);
                }
                for (i = 0; i < 8; i++) {
                    if (farm->goods[0] == 0) {
                        break;
                    }
                    removeFarmGoodsFromFarm(farm->goods[0]);
                }
                deleteFarm(getFarmSlotAt((s8) entryIndex));
                addMoney(entry->price);
                setTextArg(0, farm->name);
                formatNumber(entry->price, 6, text, 0);
                text[6] = 0x34;
                text[7] = TEXT_END;
                setTextArg(1, text);
                message = 0xD2;
            }
            showFarmMessageWindowText((s16) message, -1, 2);
            playSound(0xA);
            drawShopMoney(shop);
            shop->state = 6;
            shop->step  = 0;
            return;
        }
    }
    playSound(3);
    closeMessageWindow();
    shop->cursorFlash = startSubPaletteBlink((u8) (shop->cursor + SHOP_ROW_COLORS), 1, 0x7FFF, 0x4B, 0, 1, 10000);
    shop->state       = 4;
}

/* The farm upgrade shop's list refresh and result state: waits for the
 * result message, then redraws the farm upgrade contract list, or closes the
 * shop when a farm was just created. */
void tickFarmUpgradeShopResult(struct Shop *shop) {
    switch (shop->step) {
        case 0: {
            union Fixed16 dx;
            union Fixed16 dy;

            dx.value      = 0;
            dx.part.whole = -8;
            dy.value      = 0;
            moveSlotSprite(0, 0x80, dx, dy, 4, 0);
            shop->step++;
            shop->timer = 4;
            return;
        }
        case 1: {
            union Fixed16 dy;
            union Fixed16 dx;

            if (shop->timer > 0) {
                shop->timer--;
                return;
            }
            if (getMessageWindowResult() != 0) {
                return;
            }
            closeMessageWindow();
            shop->timer = 0x1E;
            shop->step++;
            dy.value      = 0;
            dx.value      = 0;
            dx.part.whole = 8;
            moveSlotSprite(0, 0x80, dx, dy, 4, 0);
            return;
        }
        case 2:
            if (shop->timer > 0) {
                shop->timer--;
                return;
            }
            if (shop->choice == 0) {
                shop->count = fillFarmUpgrades(shop->unk2A);
            } else if (shop->choice == 1) {
                if (shop->unk1C & 1) {
                    shop->state = 7;
                    shop->step  = 0;
                    return;
                }
                drawFarmFoodCount(shop);
            } else if (shop->choice == 2) {
                shop->count  = (u8) fillFarmShopFarmList(1);
                shop->cursor = 0;
            }
            drawFarmUpgradeShopList(shop);
            shop->cursorFlash = startSubPaletteBlink((u8) (shop->cursor + SHOP_ROW_COLORS), 1, 0x7FFF, 0x4B, 0, 1, 10000);
            if (shop->scroll != 0) {
                showSlotSprite(0x82);
            } else {
                hideSlotSprite(0x82);
            }
            if (shop->scroll < shop->count - 6) {
                showSlotSprite(0x83);
            } else {
                hideSlotSprite(0x83);
            }
            if (shop->count > 6) {
                placeShopScrollThumb(shop);
            }
            if (shop->choice == 2) {
                getFarmSlotAt((s8) shop->cursor);
                drawFarmStatusBySlot();
            }
            shop->state = 4;
            return;
    }
}

/* The farm upgrade shop's last state: fades out, takes the shop down and ends
 * its task. */
void closeFarmUpgradeShop(struct Shop *shop) {
    s32 i;
    struct ShopBg *bg;

    switch (shop->step) {
        case 0:
            shop->timer = SHOP_FADE_FRAMES;
            fadeOutMainPalette(0, 0x100, 0, 0, SHOP_FADE_FRAMES / shop->timer);
            fadeOutMainPalette(0x900, 0x100, 0, 0, SHOP_FADE_FRAMES / shop->timer);
            fadeOutMainPalette(0xA00, 0x800, 0, 0, SHOP_FADE_FRAMES / shop->timer);
            shop->step++;
            break;
        case 1:
            shop->timer--;
            if (shop->timer > 0) {
                break;
            }
            freeFarmMapBackground();
            closeFarmStatusWindow();
            releaseGfxSlot((s8) shop->unk25);
            releaseGfxSlot(shop->unk22);
            closeWindow(shop->window);
            if (data_021f5d08.chars != 0xFFFF) {
                freeShopBg(&data_021f5d08);
            }
            bg = &SHOP_BGS[SHOP_BG_COUNT - 1];
            for (i = SHOP_BG_COUNT - 1; i >= 0; i--) {
                if (bg->chars != 0xFFFF) {
                    freeShopBg(bg);
                }
                bg--;
            }
            for (i = 0xFF; i >= 0; i--) {
                releaseSlotSprite(i);
            }
            releaseMainGfxSlotsWithFile(2);
            releaseSubGfxSlotsWithFile(2);
            setShopClosed(1);
            if (!(shop->unk1C & 1)) {
                setScriptGlobal(0xFFFF8025, -1);
            }
            endTask(getCurrentTask());
            shop->state = 8;
            break;
    }
}

/* Draws the farm upgrade shop's list of upgrades or farms in its two columns,
 * with the prices and the unavailable entries marked, and clears the rows
 * past the end of the list. */
void drawFarmUpgradeShopList(struct Shop *shop) {
    u16 text[21];
    s32 row;
    s32 disabled;
    u32 money;
    s32 tiles;
    s32 y;
    s32 tiles2;
    u8 len;
    s32 i;
    struct ShopUpgrade *upgrade;

    upgrade = &FARM_UPGRADES[shop->scroll];
    money   = addMoney(0);
    row     = 0;
    y       = 1;
    tiles   = 0;
    tiles2  = 0x84;
    while (row < 6) {
        for (i = 0; i < 21; i++) {
            text[i] = 0;
        }
        len      = 0;
        disabled = 0;
        if (shop->choice == 0) {
            if (upgrade->price < 0 || money < (u32) upgrade->price) {
                disabled = 1;
            }
        } else if (shop->choice == 1) {
            if (money < (u32) upgrade->price || (upgrade->unk0 <= 8 && countFarms() >= 4)) {
                disabled = 1;
            }
        } else if (shop->choice == 2) {
            if (upgrade->price < 0) {
                disabled = 1;
            }
        }
        if (disabled == 1) {
            text[0] = 0xFFE6;
            len++;
        }
        if (upgrade->unk0 <= 0xE) {
            copyText((u16 *) getSystemText(upgrade->unk0 + 0x25), &text[len]);
        } else {
            copyText(((struct Farm *) getFarmInOrder(upgrade->unk0 - 0xF))->name, &text[len]);
        }
        while (text[len] != TEXT_END) {
            len++;
        }
        if (disabled == 1) {
            text[len] = 0xFFE6;
            len++;
            text[len] = TEXT_END;
        }
        drawWindowTextBg3(shop->window, 2, (s16) y, 0xB, 2, text, (u16) tiles, 0xB, (u8) (row + 0xA), 2, 0);
        if (upgrade->price != 0) {
            len = 0;
            if (disabled == 0) {
                text[len++] = TEXT_UNKE9;
            } else if (disabled == 1) {
                text[len++] = 0xFFE6;
            }
            if (upgrade->price > 0) {
                formatNumber(upgrade->price, 6, &text[len], 0);
            } else {
                for (i = len; i < len + 6; i++) {
                    text[i] = 0x18;
                }
            }
            len += 6;
            if (disabled == 0) {
                text[len++] = TEXT_UNKE9;
            }
            text[len++] = 0x34;
            if (disabled == 1) {
                text[len++] = 0xFFE6;
            }
            text[len] = TEXT_END;
            drawWindowTextBg3(shop->window, 0xD, (s16) y, 7, 2, text, (u16) tiles2, 0xB, (u8) (row + 0xA), 2, 2);
        }
        if (shop->count <= shop->scroll + row + 1) {
            row++;
            break;
        }
        tiles += 0x16;
        y += 2;
        tiles2 += 0xE;
        upgrade++;
        row++;
    }
    text[0] = TEXT_END;
    for (; row < 6; row++) {
        drawWindowTextBg3(shop->window, 2, (s16) (row * 2 + 1), 0xB, 2, text, (u16) (row * 0x16), 0xB, (u8) (row + 0xA), 2, 0);
        drawWindowTextBg3(shop->window, 0xD, (s16) (row * 2 + 1), 7, 2, text, (u16) (row * 0xE + 0x84), 0xB, (u8) (row + 0xA),
                          2, 2);
    }
}

/* Clears the farm upgrade shop's list rows in both columns. */
void clearFarmUpgradeShopList(struct Shop *shop) {
    u16 text[1];
    s32 i;
    s32 tiles;
    s32 y;
    s32 tiles2;

    text[0] = TEXT_END;
    i       = 0;
    tiles   = 0;
    y       = 1;
    tiles2  = 0x84;
    for (; i < 6; i++) {
        drawWindowTextBg3(shop->window, 2, (s16) y, 0xB, 2, text, (u16) tiles, 0xB, (u8) (i + 0xA), 2, 0);
        drawWindowTextBg3(shop->window, 0xD, (s16) y, 7, 2, text, (u16) tiles2, 0xB, (u8) (i + 0xA), 2, 2);
        tiles += 0x16;
        y += 2;
        tiles2 += 0xE;
    }
}

/* The farm upgrade shop's farm list: fills it with the farms the save has, at
 * the price each is worth (getFarmShopPrice its kind, plus the cost of its
 * upgrades), or 0 for upgrading a farm when mode is 0. */
u8 fillFarmShopFarmList(s32 mode) {
    s32 i;
    u8 count;
    struct ShopUpgrade *upgrade;
    struct Farm *farm;

    upgrade = FARM_UPGRADES;
    count   = (u8) countFarms();
    for (i = 0; i < count; i++) {
        upgrade->unk0 = (u8) (i + 15);
        /* match depends on testing the positive case first, which gives the
         * original's constant register assignment. */
        if (mode == 0) {
            upgrade->price = 0;
        } else if (i > 0) {
            farm           = (struct Farm *) getFarmInOrder(i);
            upgrade->price = getFarmShopPrice((u8) farm->kind);
            upgrade->price += getFarmUpgradeCost(i, 0, 1);
            upgrade->price += getFarmUpgradeCost(i, 1, 1);
            upgrade->price += getFarmUpgradeCost(i, 2, 1);
            upgrade->price /= 2;
        } else {
            upgrade->price = -1;
        }
        upgrade++;
    }
    return count;
}

/* An entry of data_0213854c. */
s32 getFarmShopPrice(s32 index) {
    return data_0213854c[index];
}

/* The cost of an upgrade of a farm (0 Increase Size, 1 Increase EXP, 2
 * Increase Food) at its current level, or the sum of the costs of all its
 * levels when sum is set. */
s32 getFarmUpgradeCost(u8 farm, s32 upgrade, s32 sum) {
    struct Farm *group;
    s32 *costs;
    u8 level;
    u8 max;
    s32 total;
    s32 i;
    s8 place;

    group = (struct Farm *) getFarmInOrder(farm);
    if (upgrade == 0) {
        costs   = data_021387cc[group->kind];
        upgrade = FARM_LEVEL_CAPACITY;
    } else if (upgrade == 1) {
        costs   = data_02138880[group->kind];
        upgrade = FARM_LEVEL_EXP;
    } else if (upgrade == 2) {
        costs   = data_02138934[group->kind];
        upgrade = FARM_LEVEL_FOOD;
    }
    place = (s8) farm;
    level = getFarmLevelAt(place, upgrade);
    max   = countFarmLevelValuesAt(place, upgrade);
    if (sum == 0) {
        if (level < max) {
            return costs[level];
        }
        return -1;
    }
    total = 0;
    for (i = 0; i < level; i++) {
        total += costs[i];
    }
    return total;
}

/* Fills the three upgrades of a farm with their prices (getFarmUpgradeCost) and
 * returns their count. */
u8 fillFarmUpgrades(u8 farm) {
    u8 i;
    struct ShopUpgrade *upgrade;

    upgrade = FARM_UPGRADES;
    for (i = 0; i <= SHOP_UPGRADE_COUNT - 1; i++) {
        upgrade->unk0  = i + 12;
        upgrade->price = getFarmUpgradeCost(farm, i, 0);
        upgrade++;
    }
    return i;
}

/* Fills the farm upgrade shop's list with the farm goods and farms the save's
 * progress allows (data_021385f4's row of getSaveUnk3E34), at their prices
 * (getFarmShopPrice), and returns their count. */
u8 fillFarmUpgradeShopBuyList(void) {
    s32 i;
    u8 count;
    struct ShopUpgrade *upgrade;
    u8 *row;

    row     = data_021385f4[getSaveUnk3E34()];
    upgrade = FARM_UPGRADES;
    count   = 0;
    for (i = 0; i <= 11; i++) {
        if (*row == 0xFF) {
            break;
        }
        upgrade->unk0  = *row;
        upgrade->price = getFarmShopPrice(upgrade->unk0);
        upgrade++;
        count++;
        row++;
    }
    return count;
}

/* Writes label 0x1C and the food the player has in the shop's window. */
void drawFarmFoodCount(struct Shop *shop) {
    u16 text[18];
    s32 food;

    drawWindowTextBg2(shop->window, 6, 0x11, 6, 2, getSystemText(0x1C), 0x11C, 0xB, 3, 2, 0);
    food    = addFood(0);
    text[0] = TEXT_UNKE9;
    formatNumber(food, 6, &text[1], 0);
    text[7] = TEXT_UNKE9;
    text[8] = 0x35;
    text[9] = TEXT_END;
    drawWindowTextBg2(shop->window, 0xC, 0x11, 7, 2, text, 0x128, 0xB, 3, 2, 2);
}

/* The farm goods shop (mode 5): runs its state. */
void runFarmGoodsShop(struct Shop *shop) {
    switch (shop->state) {
        case 0:
            initFarmGoodsShop(shop);
            break;
        case 1:
            fadeInFarmGoodsShop(shop);
            break;
        case 2:
            tickFarmGoodsShopMenu(shop);
            break;
        case 4:
            tickFarmGoodsShopList(shop);
            break;
        case 5:
            tickFarmGoodsShopConfirm(shop);
            break;
        case 6:
            tickFarmGoodsShopResult(shop);
            break;
        case 7:
            closeFarmGoodsShop(shop);
            break;
    }
}

/* The farm goods shop (states 0 and 1): loads the goods, then its background,
 * sprites, window and goods panel, and opens its menu. */
void initFarmGoodsShop(struct Shop *shop) {
    s32 i;
    struct ShopBg *bg;
    struct ShopBgParams *params;
    struct ShopBg *loadBg;
    struct ShopSpriteEntry *sprite;
    struct WindowParams window;
    u8 flags;
    s32 j;
    u32 palette;

    switch (shop->step) {
        case 0:
            loadFarmGoods();
            shop->step++;
            return;
        case 1:
            break;
        default:
            return;
    }
    setMainBgOffset(0, 0, 0);
    setMainBgOffset(1, 0, 0);
    setMainBgOffset(2, 0, 0);
    setMainBgOffset(3, 0, 0);
    setSubBgOffset(1, 0, 0);
    /* match depends on initializing i outside the for header and caching the
     * entry index in a local; both give the original's register order. */
    palette = 0x80;
    i       = 0;
    bg      = &data_021f5d08;
    params  = data_021383b0;
    for (; i < sizeof(data_021383b0) / sizeof(data_021383b0[0]); i++, bg++, params++) {
        flags     = 1;
        bg->chars = 0xFFFF;
        loadBg    = bg;
        for (j = 0; j < i; j++) {
            s32 index = (&data_021f5d08)[j].index;
            if (index == params->index) {
                loadBg = &(&data_021f5d08)[j];
                flags |= 2;
                palette = loadBg->unk2[0] << 4;
                break;
            }
        }
        loadBg->unk2[0] = palette >> 4;
        palette         = loadShopBackground(flags, palette, loadBg, params);
    }
    sprite = data_021389e8;
    for (i = 0; i < sizeof(data_021389e8) / sizeof(data_021389e8[0]); i++, sprite++) {
        queueSlotSprite(sprite->spriteId, sprite->x, sprite->y, sprite->palette, sprite->unk12, sprite->handle);
        if (sprite->animation != 0) {
            setSlotSpriteAnimation(sprite->handle, sprite->animation);
        }
        if (sprite->priority != 0) {
            setSlotSpritePriority(sprite->handle, sprite->priority);
        }
        if (sprite->show == 1) {
            showSlotSprite(sprite->handle);
        }
    }
    setMainWindowBackgrounds(0, 1);
    setSubWindowBackgrounds(0, 1);
    shop->unk22  = loadSubFontFileSlot(0x6B, -1, 0xA);
    window.flags = 1;
    window.x     = 9;
    window.y     = 4;
    /* shop->unk22 is s8 in the shared struct, but this state reads it as u8. */
    window.gfxSlot  = ((u8 *) shop)[0x22];
    window.unk8     = 0;
    window.unkA     = 0;
    window.width    = 0x18;
    window.height   = 0x13;
    window.unk10    = 0;
    window.unk12    = 0;
    window.unk14    = 0xFFFF;
    window.unk16    = 0x13C;
    window.unk18    = 0xFFFF;
    window.callback = NULL;
    shop->window    = createWindow(&window);
    drawShopMoney(shop);
    startMainActorTask();
    loadFarmMapBackground();
    openGoodsPanel(0, 0, 0);
    shop->state = 1;
    shop->step  = 0;
}

/* The farm goods shop's fade in, then its menu (state 2). */
void fadeInFarmGoodsShop(struct Shop *shop) {
    switch (shop->step) {
        case 0:
            shop->timer = SHOP_FADE_FRAMES;
            showMainLayers(0x1F);
            fadeInMainPalette(0, 0x100, 0, 0, SHOP_FADE_FRAMES / shop->timer);
            fadeInMainPalette(0x900, 0x100, 0, 0, SHOP_FADE_FRAMES / shop->timer);
            fadeInMainPalette(0xA00, 0x800, 0, 0, SHOP_FADE_FRAMES / shop->timer);
            shop->step++;
            return;
        case 1:
            shop->timer--;
            if (shop->timer <= 0) {
                shop->choice = 0;
                shop->state  = 2;
            }
            return;
    }
}

/* The farm goods shop's menu (state 2): picks buying, selling or going back. */
void tickFarmGoodsShopMenu(struct Shop *shop) {
    s32 action;
    u8 oldChoice;
    u16 touched;

    action    = 0;
    oldChoice = shop->choice;
    if (isShopBackPressed() == 1) {
        action = 2;
    } else {
        touched = getTouchedRects(data_02138408, 3);
        if ((touched >> 8) != 0xFF) {
            shop->choice = (u8) (touched >> 8);
            action       = shop->choice != 2 ? 1 : 2;
        } else {
            touched = (u8) touched;
            if (touched != 0xFF) {
                shop->choice = (u8) touched;
            }
        }
        if ((getPadPressed() & PAD_BUTTON_A) != 0) {
            action = shop->choice != 2 ? 1 : 2;
        } else if ((getPadPressed() & PAD_KEY_UP) != 0) {
            if (shop->choice != 0) {
                shop->choice--;
            }
        } else if ((getPadPressed() & PAD_KEY_DOWN) != 0) {
            if (shop->choice < 2) {
                shop->choice++;
            }
        }
    }
    if (action == 1) {
        if (shop->choice == 0) {
            shop->count = (u8) fillFarmGoodsBuyList();
        } else if (shop->choice == 1) {
            shop->count = (u8) fillFarmGoodsSellList();
        }
        if (shop->count != 0) {
            shop->cursor = 0;
            shop->scroll = 0;
            drawFarmGoodsShopList(shop);
            shop->cursorFlash = startSubPaletteBlink((u8) (shop->cursor + SHOP_ROW_COLORS), 1, 0x7FFF, 0x4B, 0, 1, 10000);
            if (shop->count > 6) {
                showSlotSprite(0x83);
                showSlotSprite(0x84);
            }
            hideSlotSprite(0x81);
            showSlotSprite(0x8B);
            if (shop->choice == 0) {
                drawFarmGoodsOwnedCount(SHOP_LIST[shop->cursor].id, shop);
            }
            if (shop->choice == 0) {
                makeTempFarmGoods((s16) SHOP_LIST[shop->cursor].id, &data_021f5cdc);
                setGoodsPanelGoods(-2);
            } else if (shop->choice == 1) {
                setGoodsPanelGoods(SHOP_LIST[shop->cursor].unk8);
            }
            playSound(1);
            shop->state = 4;
        } else {
            playSound(3);
        }
        return;
    }
    if (action == 2) {
        playSound(3);
        shop->state = 7;
        shop->step  = 0;
        return;
    }
    if (shop->choice == oldChoice) {
        return;
    }
    playSound(0);
    setSlotSpritePosition(0x81, 0x18, (s16) (shop->choice * 16 + 0x28));
}

/* The farm goods shop's list state: A confirms the good under the cursor,
 * buying or selling it (state 5), B goes back to the menu (state 2), and
 * moving the cursor redraws the list and its goods panel. */
void tickFarmGoodsShopList(struct Shop *shop) {
    u16 text[8];
    s32 action;
    u8 entryIndex;
    u32 money;
    struct ShopEntry *entry;
    u8 cursor;

    cursor     = shop->cursor;
    action     = 0;
    entryIndex = cursor + shop->scroll;
    money      = addMoney(0);
    if (isShopBackPressed() == 1) {
        action = 2;
    } else if (handleShopListInput(shop) == 1) {
        action = 1;
    } else if ((getPadPressed() & 0x4) != 0 || isSpriteTapped(0xB) == 1) {
        toggleGoodsPanelText();
    }
    entry = &SHOP_LIST[(u8) (shop->cursor + shop->scroll)];
    if (action == 1) {
        if (shop->choice == 0) {
            if (countPlayerGoods() < 50) {
                if (entry->price <= money) {
                    clearTextArgs();
                    setTextArg(0, getFarmGoodsName((s16) entry->id));
                    formatNumber(entry->price, 6, text, 0);
                    text[6] = 0x34;
                    text[7] = TEXT_END;
                    setTextArg(1, text);
                    openFarmMessage(0xCF, 1, -1, 0xC, 6, 0);
                    shop->state = 5;
                } else {
                    openFarmMessage(0xD9, 0, -1, 0xC, 6, 2);
                    shop->state = 6;
                    shop->step  = 0;
                }
            } else {
                openFarmMessage(0xD7, 0, -1, 0xC, 6, 2);
                shop->state = 6;
                shop->step  = 0;
            }
            playSound(1);
            restoreSubPalette((u8) (cursor + SHOP_ROW_COLORS), 1);
            stopSubPaletteEffects(shop->cursorFlash);
            return;
        }
        if (shop->choice == 1) {
            if (entry->unkC == 0 && entry->price > 0) {
                clearTextArgs();
                setTextArg(0, getFarmGoodsName((s16) entry->id));
                formatNumber(entry->price, 6, text, 0);
                text[6] = 0x34;
                text[7] = TEXT_END;
                setTextArg(1, text);
                openFarmMessage(0xD1, 1, -1, 0xC, 6, 0);
                restoreSubPalette((u8) (cursor + SHOP_ROW_COLORS), 1);
                stopSubPaletteEffects(shop->cursorFlash);
                playSound(1);
                shop->state = 5;
                return;
            }
            playSound(3);
        }
        return;
    }
    if (action == 2) {
        playSound(3);
        clearShopListRows(shop);
        restoreSubPalette((u8) (cursor + SHOP_ROW_COLORS), 1);
        stopSubPaletteEffects(shop->cursorFlash);
        hideSlotSprite(0x82);
        hideSlotSprite(0x83);
        hideSlotSprite(0x84);
        hideSlotSprite(0x8B);
        showSlotSprite(0x81);
        if (shop->choice == 0) {
            clearFarmGoodsOwnedCount(shop);
        }
        setGoodsPanelGoods(0);
        shop->state = 2;
        return;
    }
    if (entryIndex == shop->cursor + shop->scroll) {
        return;
    }
    playSound(0);
    drawFarmGoodsShopList(shop);
    restoreSubPalette((u8) (cursor + SHOP_ROW_COLORS), 1);
    stopSubPaletteEffects(shop->cursorFlash);
    shop->cursorFlash = startSubPaletteBlink((u8) (shop->cursor + SHOP_ROW_COLORS), 1, 0x7FFF, 0x4B, 0, 1, 10000);
    if (shop->scroll != 0) {
        showSlotSprite(0x82);
    } else {
        hideSlotSprite(0x82);
    }
    if (shop->scroll < shop->count - 6) {
        showSlotSprite(0x83);
    } else {
        hideSlotSprite(0x83);
    }
    if (shop->choice == 0) {
        drawFarmGoodsOwnedCount(entry->id, shop);
    }
    if (shop->choice == 0) {
        makeTempFarmGoods((s16) entry->id, &data_021f5cdc);
        setGoodsPanelGoods(-2);
    } else if (shop->choice == 1) {
        setGoodsPanelGoods(entry->unk8);
    }
}

/* The farm goods shop's confirmation state: on yes buys or sells the good under
 * the cursor and opens the result message; on no goes back to the list. */
void tickFarmGoodsShopConfirm(struct Shop *shop) {
    struct ShopEntry *entry;
    s32 choice;
    s32 message;

    if (isShopBackPressed() != 1) {
        choice = getMessageWindowResult();
        if (choice != 0) {
            if (choice != 1 && choice != 0x270F) {
                return;
            }
        } else {
            entry = &SHOP_LIST[(u8) (shop->cursor + shop->scroll)];
            if (shop->choice == 0) {
                createFarmGoods((s16) entry->id);
                addMoney(-entry->price);
                message = 0xd0;
            } else if (shop->choice == 1) {
                deleteFarmGoods(entry->unk8);
                addMoney(entry->price);
                message = 0xd2;
            }
            playSound(0xA);
            drawShopMoney(shop);
            clearTextArgs();
            setTextArg(0, getFarmGoodsName((s16) entry->id));
            showFarmMessageWindowText((s16) message, -1, 2);
            shop->state = 6;
            shop->step  = 0;
            return;
        }
    }
    playSound(3);
    closeMessageWindow();
    shop->cursorFlash = startSubPaletteBlink((u8) (shop->cursor + SHOP_ROW_COLORS), 1, 0x7FFF, 0x4B, 0, 1, 10000);
    if (shop->scroll != 0) {
        showSlotSprite(0x82);
    } else {
        hideSlotSprite(0x82);
    }
    if (shop->scroll < shop->count - 6) {
        showSlotSprite(0x83);
    } else {
        hideSlotSprite(0x83);
    }
    shop->state = 4;
}

/* The farm goods shop's list refresh and result state: waits for the result
 * message, then redraws the buy list or rebuilds the sell list after a sale. */
void tickFarmGoodsShopResult(struct Shop *shop) {
    switch (shop->step) {
        case 0: {
            union Fixed16 dx;
            union Fixed16 dy;

            dx.value      = 0;
            dx.part.whole = -8;
            dy.value      = 0;
            moveSlotSprite(0, 0x80, dx, dy, 4, 0);
            shop->step++;
            shop->timer = 4;
            return;
        }
        case 1: {
            union Fixed16 dy;
            union Fixed16 dx;

            if (shop->timer > 0) {
                shop->timer--;
                return;
            }
            if (getMessageWindowResult() != 0) {
                return;
            }
            closeMessageWindow();
            shop->timer = 0x1E;
            shop->step++;
            dy.value      = 0;
            dx.value      = 0;
            dx.part.whole = 8;
            moveSlotSprite(0, 0x80, dx, dy, 4, 0);
            return;
        }
        case 2:
            if (shop->timer > 0) {
                shop->timer--;
                return;
            }
            if (shop->choice == 0) {
                drawFarmGoodsShopList(shop);
                shop->cursorFlash = startSubPaletteBlink((u8) (shop->cursor + SHOP_ROW_COLORS), 1, 0x7FFF, 0x4B, 0, 1, 10000);
                drawFarmGoodsOwnedCount(SHOP_LIST[shop->cursor + shop->scroll].id, shop);
                shop->state = 4;
                return;
            }
            if (shop->choice == 1) {
                shop->count = (u8) fillFarmGoodsSellList();
                if (shop->count != 0) {
                    shop->cursor = 0;
                    shop->scroll = 0;
                    drawFarmGoodsShopList(shop);
                    shop->cursorFlash =
                        startSubPaletteBlink((u8) (shop->cursor + SHOP_ROW_COLORS), 1, 0x7FFF, 0x4B, 0, 1, 10000);
                    hideSlotSprite(0x82);
                    if (shop->count > 6) {
                        showSlotSprite(0x83);
                        placeShopScrollThumb(shop);
                    } else {
                        hideSlotSprite(0x83);
                        hideSlotSprite(0x84);
                    }
                    setGoodsPanelGoods(SHOP_LIST[shop->cursor].unk8);
                    shop->state = 4;
                } else {
                    clearShopListRows(shop);
                    hideSlotSprite(0x82);
                    hideSlotSprite(0x83);
                    hideSlotSprite(0x84);
                    showSlotSprite(0x81);
                    setGoodsPanelGoods(0);
                    shop->state = 2;
                }
                return;
            }
            return;
    }
}

/* The farm goods shop's last state: fades out, takes the shop down and ends
 * its task. */
void closeFarmGoodsShop(struct Shop *shop) {
    s32 i;
    struct ShopBg *bg;

    switch (shop->step) {
        case 0:
            shop->timer = SHOP_FADE_FRAMES;
            fadeOutMainPalette(0, 0x100, 0, 0, SHOP_FADE_FRAMES / shop->timer);
            fadeOutMainPalette(0x900, 0x100, 0, 0, SHOP_FADE_FRAMES / shop->timer);
            fadeOutMainPalette(0xA00, 0x800, 0, 0, SHOP_FADE_FRAMES / shop->timer);
            shop->step++;
            break;
        case 1:
            shop->timer--;
            if (shop->timer > 0) {
                break;
            }
            deleteMainActors();
            endMainActorTask();
            freeFarmMapBackground();
            closeGoodsPanel();
            releaseGfxSlot(shop->unk22);
            closeWindow(shop->window);
            if (data_021f5d08.chars != 0xFFFF) {
                freeShopBg(&data_021f5d08);
            }
            bg = &SHOP_BGS[SHOP_BG_COUNT - 1];
            for (i = SHOP_BG_COUNT - 1; i >= 0; i--) {
                if (bg->chars != 0xFFFF) {
                    freeShopBg(bg);
                }
                bg--;
            }
            for (i = 0xFF; i >= 0; i--) {
                releaseSlotSprite(i);
            }
            releaseMainGfxSlotsWithFile(2);
            releaseSubGfxSlotsWithFile(2);
            setShopClosed(1);
            endTask(getCurrentTask());
            shop->state = 8;
            break;
    }
}

/* Picks 16 distinct farm goods for the shops from the goods available at the
 * save's progress, and hands them to the unit panels' goods list. */
void selectShopFarmGoods(void) {
    /* match depends on the sort's separate inner index declared before the
     * list, keeping it out of the generation loop's j register. */
    s32 k;
    u16 list[16];
    u16 value;
    u8 mode;
    u8 count;
    u8 min;
    s32 total;
    u32 random;
    s32 i;
    s32 j;

    mode  = getSaveUnk3E34();
    total = 16;
    if (mode >= 1) {
        total += 11;
    }
    if (mode >= 2) {
        total += 17;
    }
    if (mode >= 3) {
        total += 9;
    }
    if (mode >= 4) {
        total += 24;
    }
    if (mode >= 5) {
        total += 4;
    }
    for (i = 0; i < 16; i++) {
        list[i] = 0xFFFF;
    }
    count = 0;
    while (count < 16) {
        random = (u16) (s32) getRandom((u16) total);
        /* match depends on pointer arithmetic: the base plus the random index
         * with a folded negative offset, rather than subscripting the difference. */
        if (random < 0x10) {
            value = data_02138428[random];
        } else if (random < 0x1B) {
            value = *(data_021383d8 + random - 0x10);
        } else if (random < 0x2C) {
            value = *(data_02138448 + random - 0x1B);
        } else if (random < 0x35) {
            value = *(data_02138360 + random - 0x2C);
        } else if (random < 0x4D) {
            value = *(data_0213851c + random - 0x35);
        } else {
            value = *(data_02138338 + random - 0x4D);
        }
        for (j = 0; j < count; j++) {
            if (list[j] == value) {
                break;
            }
        }
        if (j == count) {
            list[count] = value;
            count++;
        }
    }
    for (i = 0; i < 15; i++) {
        min = (u8) i;
        for (k = i + 1; k < 16; k++) {
            if (list[k] < list[min]) {
                min = (u8) k;
            }
        }
        if (i != min) {
            value     = list[i];
            list[i]   = list[min];
            list[min] = value;
        }
    }
    setFarmGoodsIds(list);
}

/* Fills the farm goods for sale from the ids getFarmGoodsIds holds, with each
 * one's price. */
void loadFarmGoods(void) {
    s32 i;
    struct ShopEntry *entry;
    u16 *ids;

    entry = FARM_GOODS;
    ids   = getFarmGoodsIds();
    for (i = 0; i < SHOP_FARM_GOODS_COUNT; i++) {
        entry->id    = *ids;
        entry->price = getFarmGoodsData(entry->id)->price;
        entry++;
        ids++;
    }
}

/* Puts the farm goods for sale in the shop's list and returns their count. */
s32 fillFarmGoodsBuyList(void) {
    s32 i;
    struct ShopEntryBytes *dst, *src;

    dst = (struct ShopEntryBytes *) SHOP_LIST;
    src = (struct ShopEntryBytes *) FARM_GOODS;
    for (i = 0; i < SHOP_FARM_GOODS_COUNT; i++) {
        *dst = *src;
        dst++;
        src++;
    }
    return SHOP_FARM_GOODS_COUNT;
}

/* Puts the farm's goods in the shop's list, at their selling prices, and
 * returns their count. */
s16 fillFarmGoodsSellList(void) {
    s32 i;
    s16 count;
    struct ShopEntry *entry;
    struct FarmGoods *goods;

    count = countPlayerGoods();
    entry = SHOP_LIST;
    for (i = 0; i < count; i++) {
        goods        = getFarmGoodsAt((s8) i);
        entry->id    = goods->dataIndex;
        entry->unk8  = goods->id;
        entry->unkC  = goods->unk8;
        entry->price = getFarmGoodsData(entry->id)->sellPrice;
        entry++;
    }
    return count;
}
