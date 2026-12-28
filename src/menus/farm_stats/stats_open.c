#include "menus/farm_stats/stats_open.h"
#include "battle/characters/chr.h"
#include "battle/characters/chr_system.h"
#include "battle/sprite_slots.h"
#include "engine/bg/bg_layers.h"
#include "engine/data.h"
#include "engine/libs.h"
#include "engine/save/game_state.h"
#include "engine/sprite/sprite_create.h"
#include "engine/system/display_modes.h"
#include "engine/system/system.h"
#include "engine/text/text_banks.h"
#include "engine/text/text_object.h"
#include "engine/text/window_text.h"
#include "engine/window/window.h"
#include "farm/farms.h"
#include "menus/experience/experience_screen.h"
#include "menus/farm_stats/sections.h"
#include "menus/farm_stats/stats_screen.h"
#include "menus/shop/farm_shops.h"
#include "menus/shop/shop.h"
#include "menus/widgets/menu_displays.h"
#include "menus/widgets/status_window.h"
#include "menus/widgets/window_anim.h"
#include "title/title_menu.h"

/* Draws the farm goods shop's list rows: each entry's name and price (coloured
 * as unavailable when it cannot be bought or sold) and its icon sprite. */
/* match depends on the induction updates' order and on incrementing row in
 * the exit path: they give the original's row and stack slots; entry is
 * declared last to take the original's register. */
void drawFarmGoodsShopList(struct Shop *shop) {
    u16 text[20];
    s32 row;
    s32 disabled;
    u32 money;
    s32 tiles;
    s32 y;
    s32 tiles2;
    s32 handle;
    s32 owned;
    u8 len;
    s32 i;
    struct ShopEntry *entry;

    entry  = &SHOP_LIST[shop->scroll];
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
        if (shop->choice == 0) {
            if (countPlayerGoods() >= 50 || money < entry->price) {
                disabled = 1;
            }
        } else if (shop->choice == 1 && (entry->unkC != 0 || entry->price <= 0)) {
            disabled = 1;
        }
        if (disabled == 1) {
            text[0] = 0xFFE6;
            len++;
        }
        copyText((u16 *) getFarmGoodsName((s16) entry->id), &text[len]);
        while (text[len] != TEXT_END) {
            len++;
        }
        if (disabled == 1) {
            text[len] = 0xFFE6;
            len++;
            text[len] = TEXT_END;
        }
        drawWindowTextBg3(shop->window, 3, (s16) y, 10, 2, text, (u16) tiles, 0xB, (u8) (row + 0xA), 2, 0);
        len = 0;
        if (disabled == 0) {
            text[len++] = TEXT_UNKE9;
        } else if (disabled == 1) {
            /* match depends on testing disabled == 1 instead of using else. */
            text[len++] = 0xFFE6;
        }
        if (entry->price > 0) {
            formatNumber(entry->price, 6, &text[len], 0);
            len += 6;
        } else {
            for (i = len; i < len + 6; i++) {
                text[i] = 0x18;
            }
            /* match depends on adding i: the original advances len by len + 6 here. */
            len += i;
        }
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
        showSlotSprite(handle);
        owned = 0;
        if (shop->choice == 0) {
            for (i = 0; i < 50; i++) {
                struct FarmGoods *goods;

                goods = getFarmGoodsAt((s8) i);
                if (goods != NULL && entry->id <= goods->dataIndex && goods->dataIndex <= entry->id + 2 && goods->unk8 != 0) {
                    owned = 1;
                    break;
                }
            }
        } else if (shop->choice == 1) {
            if (entry->unkC != 0) {
                owned = 1;
            }
        }
        if (owned == 1) {
            setSlotSpriteAnimation(handle, 1);
        } else {
            setSlotSpriteAnimation(handle, 0);
        }
        if (shop->count <= shop->scroll + row + 1) {
            row++;
            break;
        }
        tiles += 0x14;
        y += 2;
        tiles2 += 0xE;
        entry++;
        row++;
    }
    text[0] = TEXT_END;
    for (; row < 6; row++) {
        drawWindowTextBg3(shop->window, 3, (s16) (row * 2 + 1), 10, 2, text, (u16) (row * 0x14), 0xB, (u8) (row + 0xA), 2, 0);
        drawWindowTextBg3(shop->window, 0xD, (s16) (row * 2 + 1), 7, 2, text, (u16) (row * 0xE + 0x78), 0xB, (u8) (row + 0xA),
                          2, 2);
        hideSlotSprite(row + 0x85);
    }
}

/* Writes label 0x1B and how many of the farm goods the player owns in the
 * shop's window. */
void drawFarmGoodsOwnedCount(u16 dataIndex, struct Shop *shop) {
    u16 text[16];
    s32 count;
    s32 i;
    struct FarmGoods *goods;

    for (i = 0; i < 16; i++) {
        text[i] = 0;
    }
    count = 0;
    for (i = 0; i < 50; i++) {
        goods = getFarmGoodsAt((s8) i);
        if (goods != NULL && goods->id != 0 && dataIndex <= goods->dataIndex && goods->dataIndex <= dataIndex + 2) {
            count++;
        }
    }
    drawWindowTextBg2(shop->window, 6, 0x11, 6, 2, getSystemText(0x1B), 0x11C, 0xB, 3, 2, 0);
    text[0] = TEXT_UNKE9;
    text[1] = 0x81;
    formatNumber(count, 2, &text[2], 0);
    text[4] = TEXT_UNKE9;
    text[5] = TEXT_END;
    drawWindowTextBg2(shop->window, 0x10, 0x11, 3, 2, text, 0x128, 0xB, 3, 2, 2);
}

/* Clears what drawItemStockCount wrote. */
void clearFarmGoodsOwnedCount(struct Shop *shop) {
    clearItemStockCount(shop);
}

/* Clears the View Stats screen: its two window images, displays, sprites,
 * backgrounds, windows and text bank. */
void freeStatsScreenResources(struct StatsScreen *screen) {
    hideStatsDigimonDetail();
    closeStatsStatusWindow2();
    if (((struct WindowImage *) screen->buffer)->width != 0 && ((struct WindowImage *) screen->buffer)->height != 0) {
        freeWindowImage(screen->buffer);
        memset(screen->buffer, 0, sizeof(struct WindowImage));
    }
    if (((struct WindowImage *) screen->buffer)[1].width != 0 && ((struct WindowImage *) screen->buffer)[1].height != 0) {
        freeWindowImage(&((struct WindowImage *) screen->buffer)[1]);
        memset(&((struct WindowImage *) screen->buffer)[1], 0, sizeof(struct WindowImage));
    }
    freeStatsScreenFonts();
    closeSectionMenu(screen);
    freeMainSprites();
    freeSubSprites();
    removeAllMainBattleChrs();
    removeAllSubBattleChrs();
    endBattleChrs();
    freeStatsScreenBgs(screen);
    clearStatsScreens();
    /* match depends on the ten window checks being written out separately in
     * this order: a loop gives different code. */
    if (screen->windows[0] != 0xFF) {
        closeWindow(screen->windows[0]);
        screen->windows[0] = 0xFF;
    }
    if (screen->windows[1] != 0xFF) {
        closeWindow(screen->windows[1]);
        screen->windows[1] = 0xFF;
    }
    if (screen->windows[2] != 0xFF) {
        closeWindow(screen->windows[2]);
        screen->windows[2] = 0xFF;
    }
    if (screen->windows[3] != 0xFF) {
        closeWindow(screen->windows[3]);
        screen->windows[3] = 0xFF;
    }
    if (screen->windows[4] != 0xFF) {
        closeWindow(screen->windows[4]);
        screen->windows[4] = 0xFF;
    }
    if (screen->windows[5] != 0xFF) {
        closeWindow(screen->windows[5]);
        screen->windows[5] = 0xFF;
    }
    if (screen->windows[6] != 0xFF) {
        closeWindow(screen->windows[6]);
        screen->windows[6] = 0xFF;
    }
    if (screen->windows[7] != 0xFF) {
        closeWindow(screen->windows[7]);
        screen->windows[7] = 0xFF;
    }
    if (screen->windows[8] != 0xFF) {
        closeWindow(screen->windows[8]);
        screen->windows[8] = 0xFF;
    }
    if (screen->windows[9] != 0xFF) {
        closeWindow(screen->windows[9]);
        screen->windows[9] = 0xFF;
    }
    unloadMainWindowFrame();
    unloadSubWindowFrame();
    freeTextBank();
}

/* Opens the View Stats screen for a Digimon and sets up its task, fields,
 * backgrounds, windows, sprites and VRAM. */
void openStatsScreen(struct Digimon *digimon) {
    struct StatsScreen *screen;

    setupDisplayModeScreens(9);
    initSubBattleChrs(0x100);
    screen               = createTask(runStatsScreen, 0x11A);
    STATS_SCREEN_TASK_ID = getTaskId(screen);
    STATS_SCREEN         = screen;
    screen->task.onEnd   = endStatsScreen;
    screen->buffer       = heapAlloc(0x50, 4);
    memset(screen->buffer, 0, 0x50);
    screen->state      = 0;
    screen->flags      = 0;
    screen->digimon    = digimon;
    screen->windows[0] = 0xFF;
    screen->windows[2] = 0xFF;
    screen->windows[1] = 0xFF;
    screen->windows[3] = 0xFF;
    screen->windows[5] = 0xFF;
    screen->windows[4] = 0xFF;
    screen->windows[6] = 0xFF;
    screen->windows[7] = 0xFF;
    screen->windows[8] = 0xFF;
    screen->windows[9] = 0xFF;
    screen->buttons    = -1;
    screen->unk4C      = 0;
    loadStatsScreenBgs();
    uploadStatsScreenBackgrounds(screen);
    setMainWindowBackgrounds(2, 1);
    setSubWindowBackgrounds(2, 1);
    loadStatsScreenFonts();
    startMenuDisplaysTask();
    loadMainWindowFrameInSlot(1, 2);
    loadSubWindowFrameInSlot(0, 2);
    screen->windows[0] = createMenuWindow(0xA, 1, 0, 0);
    screen->unk24      = createSubSprite(0x3A9, 0, 0, 0xF, 0);
    screen->unk20      = createMainSprite(0x1F7, 0x10, 0xA8, 0xF, 0);
    screen->unk28      = createMainSprite(0x222, 0xA4, 0xB0, 0xF, 0);
    /* match depends on the argument 0 to getStatusWindowTileCount: its prototype takes none. */
    screen->unk58 = allocSubVram(2, 0x50);
    screen->unk5A = allocMainVram(2, 0x30);
    screen->unk5C = allocSubVram(2, ((s32(*)(s32)) getStatusWindowTileCount)(0));
    screen->unk5E = allocSubVram(2, ((s32(*)(s32)) getStatusWindowTileCount)(0));
    screen->unk60 = allocMainVram(2, ((s32(*)(s32)) getStatusWindowTileCount)(0));
    screen->unk62 = allocMainVram(2, 0xAF);
    screen->unk64 = allocMainVram(2, 0x12);
}

/* Sets the View Stats screen up again after another screen: its fields,
 * backgrounds, windows, sprites and VRAM. */
void reopenStatsScreen(void) {
    struct StatsScreen *screen;

    setupDisplayModeScreens(9);
    initSubBattleChrs(0x100);
    screen             = findTask(STATS_SCREEN_TASK_ID);
    screen->state      = 0;
    screen->flags      = 0;
    screen->windows[0] = 0xFF;
    screen->windows[2] = 0xFF;
    screen->windows[1] = 0xFF;
    screen->windows[3] = 0xFF;
    screen->windows[5] = 0xFF;
    screen->windows[4] = 0xFF;
    screen->windows[6] = 0xFF;
    screen->windows[7] = 0xFF;
    screen->windows[8] = 0xFF;
    screen->windows[9] = 0xFF;
    screen->buttons    = -1;
    screen->unk4C      = 0;
    loadStatsScreenBgs();
    uploadStatsScreenBackgrounds(screen);
    setMainWindowBackgrounds(2, 1);
    setSubWindowBackgrounds(2, 1);
    loadStatsScreenFonts();
    loadMainWindowFrameInSlot(1, 2);
    loadSubWindowFrameInSlot(0, 2);
    screen->windows[0] = createMenuWindow(0xA, 1, 0, 0);
    screen->unk24      = createSubSprite(0x3A9, 0, 0, 0xF, 0);
    screen->unk20      = createMainSprite(0x1F7, 0x10, 0xA8, 0xF, 0);
    screen->unk28      = createMainSprite(0x222, 0xA4, 0xB0, 0xF, 0);
    /* match depends on the argument 0 to getStatusWindowTileCount: its prototype takes none. */
    screen->unk58 = allocSubVram(2, 0x50);
    screen->unk5A = allocMainVram(2, 0x30);
    screen->unk5C = allocSubVram(2, ((s32(*)(s32)) getStatusWindowTileCount)(0));
    screen->unk5E = allocSubVram(2, ((s32(*)(s32)) getStatusWindowTileCount)(0));
    screen->unk60 = allocMainVram(2, ((s32(*)(s32)) getStatusWindowTileCount)(0));
    screen->unk62 = allocMainVram(2, 0xAF);
    screen->unk64 = allocMainVram(2, 0x12);
}

/* The end of the View Stats screen's task: frees its buffer, forgets the
 * screen and tears down the display task (startMenuDisplaysTask) and the windows. */
void endStatsScreen(void) {
    void *buffer;

    buffer = ((struct StatsScreen *) getCurrentTask())->buffer;
    heapFree(buffer);
    STATS_SCREEN_TASK_ID = -1;
    STATS_SCREEN         = NULL;
    releaseMenuDisplays();
    unloadMainWindowFrame();
    unloadSubWindowFrame();
}

/* Whether the View Stats screen is closed. */
u8 isStatsScreenClosed(void) {
    u8 closed;

    if (STATS_SCREEN == NULL) {
        closed = 1;
    } else {
        closed = 0;
    }
    return closed;
}
