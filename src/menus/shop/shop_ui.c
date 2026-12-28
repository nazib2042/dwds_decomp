#include "menus/shop/shop_ui.h"
#include "battle/sprite_slots.h"
#include "battle/unit_panels.h"
#include "engine/bg/bg_affine.h"
#include "engine/bg/bg_layers.h"
#include "engine/data.h"
#include "engine/gfx/gfx_files.h"
#include "engine/libs.h"
#include "engine/palette/palette_fade.h"
#include "engine/save/game_state.h"
#include "engine/system/display.h"
#include "engine/system/system.h"
#include "engine/text/text_banks.h"
#include "engine/text/window_text.h"
#include "items/inventory.h"
#include "items/inventory_queries.h"
#include "menus/shop/farm_shops.h"
#include "menus/shop/shop.h"
#include "nitro/g2d.h"

/* Loads a shop background from params, copies its rectangle on the screen
 * (or only copies with bit 1 of flags set), and returns the next palette
 * position. Bit 0 picks the sub screen. */
s32 loadShopBackground(u32 flags, u32 palette, struct ShopBg *bg, struct ShopBgParams *params) {
    struct ScreenCopy copy;
    const char **files;
    s32 count;

    if (!(flags & 2)) {
        files                    = getBgGraphicsFiles(params->index);
        bg->graphics.paletteFile = loadPaletteFile(&bg->graphics.palette, files[0]);
        bg->graphics.charFile    = loadCharFile(&bg->graphics.chars, files[1]);
        bg->graphics.screenFile  = loadScreenFile(&bg->graphics.screen, files[2]);
        bg->bg                   = params->bg;
        bg->index                = params->index;
        if (flags & 1) {
            bg->chars = loadSubBgChars(bg->bg, -1, bg->graphics.chars);
        } else {
            bg->chars = loadMainBgChars(bg->bg, -1, bg->graphics.chars);
        }
        count = getPaletteSize((s32) bg->graphics.paletteFile, bg->graphics.palette) >> 1;
        if (flags & 1) {
            loadSubPalette((u16) palette, (u16) count, (s32) bg->graphics.palette->pRawData);
        } else {
            loadMainPalette((u16) palette, (u16) count, (s32) bg->graphics.palette->pRawData);
        }
    }
    copy.bg   = bg->bg;
    copy.unk2 = bg->chars;
    copy.unk4 = palette >> 4;
    copy.x    = params->x;
    copy.y    = params->y;
    copy.srcX = params->srcX;
    copy.srcY = params->srcY;
    if (params->width == -1) {
        copy.width = bg->graphics.screen->width / 8;
    } else {
        copy.width = params->width;
    }
    if (params->height == -1) {
        copy.height = bg->graphics.screen->height / 8;
    } else {
        copy.height = params->height;
    }
    copy.src       = bg->graphics.screen->data;
    copy.srcWidth  = bg->graphics.screen->width / 8;
    copy.srcHeight = bg->graphics.screen->height / 8;
    if (flags & 1) {
        copySubBgScreenAndFlush((u8 *) &copy);
    } else {
        copyMainBgScreenAndFlush((u8 *) &copy);
    }
    if (!(flags & 2)) {
        palette += count;
    }
    bg->unk0 = 1;
    return palette;
}

/* Frees a background of the shop: its characters, its files, and what it put
 * on the screen. */
void freeShopBg(struct ShopBg *bg) {
    void *file;

    popSubVramToMark(bg->bg, bg->chars);
    file = bg->graphics.paletteFile;
    heapFree(file);
    file = bg->graphics.charFile;
    heapFree(file);
    file = bg->graphics.screenFile;
    heapFree(file);
    clearSubBgRect(bg->bg, 0, 0, 0x20, 0x18, 0);
}

/* Draws the shop's list rows: each entry's name and price (coloured as
 * unavailable when it cannot be bought or sold) and its icon sprite. */
/* match depends on the induction updates' order and on incrementing row in
 * the exit path: they give the original's row and stack slots. */
void drawShopListRows(u8 kind, struct Shop *shop) {
    u16 text[20];
    s32 row;
    struct ShopEntry *entry;
    s32 disabled;
    u8 mode;
    u32 money;
    s32 tiles;
    s32 y;
    s32 tiles2;
    s32 handle;
    u8 len;
    s32 i;

    entry  = &SHOP_LIST[shop->scroll];
    mode   = getShopMode();
    money  = addMoney(0);
    row    = 0;
    y      = 1;
    tiles  = 0;
    tiles2 = 0x78;
    while (row < 6) {
        for (i = 0; i < 20; i++) {
            text[i] = 0;
        }
        len      = 0;
        disabled = 0;
        if (mode <= SHOP_EQUIPMENT_2) {
            if (shop->choice == 0) {
                if (!canAddItem(entry->id, 1) || money < entry->price) {
                    disabled = 1;
                }
            } else if (shop->choice == 1 && (entry->unkC != 0 || entry->price <= 0)) {
                disabled = 1;
            }
        } else if (mode == SHOP_ITEMS || mode == SHOP_ITEMS_2) {
            if (shop->choice == 0 && (getStockRoom(entry->id) == 0 || money < entry->price)) {
                disabled = 1;
            }
        }
        if (disabled == 1) {
            text[0] = 0xFFE6;
            len++;
        }
        copyText(getItemName((s16) entry->id), &text[len]);
        while (text[len] != TEXT_END) {
            len++;
        }
        if (disabled == 1) {
            text[len]     = 0xFFE6;
            text[len + 1] = TEXT_END;
        }
        drawWindowTextBg3(shop->window, 3, (s16) y, 10, 2, text, (u16) tiles, 0xB, (u8) (row + 0xA), 2, 0);
        len = 0;
        if (disabled == 0) {
            text[len++] = TEXT_UNKE9;
        } else {
            text[len++] = 0xFFE6;
        }
        if (entry->price > 0) {
            formatNumber(entry->price, 6, &text[len], 0);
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
        handle = row + 0x85;
        setSlotSpriteAnimation(handle, kind);
        showSlotSprite(handle);
        if (mode <= SHOP_EQUIPMENT_2) {
            if (shop->choice == 0) {
                for (i = 0; i < 6; i++) {
                    if (data_021f5cf0[i] != 0 && getEquippedItem(data_021f5cf0[i], kind) == entry->id) {
                        break;
                    }
                }
                if (i < 6) {
                    setSlotSpriteAnimation(handle, 4);
                } else {
                    setSlotSpriteAnimation(handle, kind);
                }
            } else if (shop->choice == 1) {
                for (i = 0; i < 6; i++) {
                    if (data_021f5cf0[i] != 0 && entry->unkC == data_021f5cf0[i]) {
                        break;
                    }
                }
                if (i < 6) {
                    setSlotSpriteAnimation(handle, 4);
                } else {
                    setSlotSpriteAnimation(handle, kind);
                }
            }
        }
        if (shop->count <= shop->scroll + row + 1) {
            row++;
            break;
        }
        tiles += 0x14;
        y += 2;
        tiles2 += 0x10;
        entry++;
        row++;
    }
    text[0] = TEXT_END;
    for (; row < 6; row++) {
        drawWindowTextBg3(shop->window, 3, (s16) (row * 2 + 1), 10, 2, text, (u16) (row * 0x14), 0xB, (u8) (row + 0xA), 2, 2);
        drawWindowTextBg3(shop->window, 0xD, (s16) (row * 2 + 1), 7, 2, text, (u16) (row * 0x10 + 0x78), 0xB, (u8) (row + 0xA),
                          2, 2);
        hideSlotSprite(row + 0x85);
    }
}

/* Clears the shop's list: draws six blank name and price rows and hides
 * their icon sprites. */
void clearShopListRows(struct Shop *shop) {
    u16 text;
    s32 i;
    s32 tiles;
    s32 y;
    s32 tiles2;

    text   = TEXT_END;
    i      = 0;
    tiles  = 0;
    y      = 1;
    tiles2 = 0x78;
    for (; i < 6; i++) {
        drawWindowTextBg3(shop->window, 3, (s16) y, 10, 2, &text, (u16) tiles, 0xB, (u8) (i + 0xA), 2, 2);
        drawWindowTextBg3(shop->window, 0xD, (s16) y, 7, 2, &text, (u16) tiles2, 0xB, (u8) (i + 0xA), 2, 2);
        hideSlotSprite(i + 0x85);
        tiles += 0x14;
        y += 2;
        tiles2 += 0x10;
    }
}
