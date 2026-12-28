#include "menus/shop/item_equipment_shop.h"
#include "battle/exp_level_up.h"
#define queueSlotSprite queueSlotSprite_s16
#include "battle/sprite_slots.h"
#undef queueSlotSprite
#include "battle/unit_panels.h"
#include "engine/bg/bg_layers.h"
#include "engine/data.h"
#include "engine/digimon/digimon_records.h"
#include "engine/digimon/game_data.h"
#include "engine/digimon/species_flags.h"
#include "engine/input/touch.h"
#include "engine/libs.h"
#include "engine/palette/palette_buffers.h"
#include "engine/palette/palette_fade.h"
#include "engine/save/game_state.h"
#include "engine/system/display.h"
#include "engine/system/display_modes.h"
#include "engine/system/system.h"
#include "engine/text/font.h"
#include "engine/text/print_text.h"
#include "engine/text/text_args.h"
#include "engine/text/text_banks.h"
#include "engine/text/text_object.h"
#include "engine/text/window_text.h"
#include "engine/ui/digimon_list.h"
#include "engine/window/message_box.h"
#include "engine/window/window.h"
#include "engine/window/window_draw.h"
#include "field/actors/actor_commands.h"
#include "field/actors/actor_create.h"
#include "field/actors/actor_facing.h"
#include "field/actors/actor_files.h"
#include "field/actors/actor_tasks.h"
#include "items/inventory.h"
#include "items/inventory_queries.h"
#include "menus/experience/experience_screen.h"
#include "menus/shop/farm_shops.h"
#include "menus/shop/shop.h"
#include "menus/shop/shop_ui.h"
#include "menus/widgets/item_displays.h"
#include "menus/widgets/menu_displays.h"
#include "menus/widgets/window_anim.h"
#include "nitro/pad.h"
#include "title/title_menu.h"

/* One of the shop screens' sprite setups, queued by queueSlotSprite. */
struct ShopSpriteConfig {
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

/* The shop screens' data, not declared in the shared headers yet. */
extern struct ShopSpriteConfig data_0213839c[1];
extern struct ShopSpriteConfig data_021386a0[7];
extern struct ShopSpriteConfig data_02138ad8[12];
extern struct ShopSpriteConfig data_02138bc8[13];
extern struct ShopBgParams data_02138388[1];
extern struct ShopBgParams data_021383c4[1];
extern struct ShopBgParams data_0213846c[2];
extern struct ShopBgParams data_0213872c[8];
extern struct TouchRect data_02138408[];
extern struct TouchRect data_021384ec[];
extern u16 data_02138328[];
extern u16 data_02138330[];
extern u16 data_02138340[];
extern u16 data_02138350[];
extern u16 data_02138494[];
extern u16 data_021385b0[];
extern s16 data_021383f0[][2];
extern s16 listAccessorySlots(struct EquipSlot **list, struct EquipSlot *slots);
extern s16 listArmorSlots(struct EquipSlot **list, struct EquipSlot *slots);
extern s16 listWeaponSlots(struct EquipSlot **list, struct EquipSlot *slots);

/* match depends on u16 sprite ids and palettes: sprite_slots.h's s16
 * declaration would sign-extend them instead. */
s32 queueSlotSprite(u16 spriteId, s16 x, s16 y, u16 palette, u16 unk12, s32 handle);

/* Moves the list's cursor and scroll with the pad or the touch screen, and
 * returns 1 when A or a tapped row picks one. */
s32 handleShopListInput(struct Shop *shop) {
    u16 touched;
    u16 y;
    u16 x;
    s32 row;
    u16 scroll;

    if (shop->count == 0) {
        return 0;
    }
    if (getPadPressed() & PAD_BUTTON_A) {
        return 1;
    }
    if (getPadRepeat() & PAD_KEY_UP) {
        if (shop->cursor == 0) {
            if (shop->scroll != 0) {
                shop->scroll--;
            }
        } else {
            shop->cursor--;
        }
    }
    if (getPadRepeat() & PAD_KEY_DOWN) {
        if (shop->cursor + shop->scroll < shop->count - 1) {
            if (shop->cursor < 5) {
                shop->cursor++;
            } else {
                shop->scroll++;
            }
        }
    }
    if (getPadRepeat() & PAD_KEY_LEFT) {
        if (shop->scroll != 0) {
            if (shop->scroll < 6) {
                shop->scroll = 0;
            } else {
                shop->scroll -= 5;
            }
        }
    }
    if (getPadRepeat() & PAD_KEY_RIGHT) {
        if (shop->scroll + 5 < shop->count) {
            if (shop->count - 6 <= shop->scroll + 5) {
                shop->scroll = shop->count - 6;
            } else {
                shop->scroll += 5;
            }
        }
    }
    if ((getPadHeld() & 0xF0) == 0) {
        touched = getTouchedRects(data_021384ec, 6);
        row     = touched >> 8;
        if (row != NO_RECT) {
            if (row + shop->scroll < shop->count) {
                shop->cursor = row;
                return 1;
            }
        } else {
            row = touched & 0xFF;
            if (row != NO_RECT) {
                if (row + shop->scroll < shop->count) {
                    shop->cursor = row;
                }
            } else if (shop->count > 6 && getTouchHeld() != 0) {
                x = getTouchX();
                y = getTouchY();
                if (x >= 0xF0 && x <= 0xFF && y >= 0x28 && y <= 0x88) {
                    if (y <= 0x30) {
                        scroll = 0;
                    } else if (y >= 0x80) {
                        scroll = (u16) (shop->count - 6);
                    } else {
                        scroll = (u16) ((u16) (y - 0x30) * 100 / 80);
                        scroll = (u16) (scroll * (u16) (shop->count - 6) / 100);
                    }
                    shop->scroll = scroll;
                }
            }
        }
    }
    placeShopScrollThumb(shop);
    return 0;
}

/* Puts the scroll thumb (sprite 0x84) at the height of the list's scroll. */
void placeShopScrollThumb(struct Shop *shop) {
    u16 scroll;

    /* _s32_div_f ignores its third argument; passing shop->count keeps the
     * count in r2 until the call (match depends on this form). */
    scroll = _s32_div_f(100 * shop->scroll, (u16) (shop->count - 6), shop->count);
    scroll = scroll * 0x58 / 100;
    setSlotSpritePosition(0x84, 0xF0, (s16) (scroll + 0x25));
}

/* Whether the player backs out: B, or a touch of the back button (sprite 0). */
s32 isShopBackPressed(void) {
    if ((getPadPressed() & PAD_BUTTON_B) || (isSpriteTapped(0) == 1)) {
        return 1;
    }
    return 0;
}

/* Writes the player's money in the shop's window. */
void drawShopMoney(struct Shop *shop) {
    u16 text[18];
    s32 money;

    drawWindowTextBg3(shop->window, 6, 0xF, 6, 2, getSystemText(0x1A), 0xFC, 0xB, 3, 2, 0);
    text[0] = TEXT_UNKE9;
    money   = addMoney(0);
    formatNumber(money, 6, &text[1], 0);
    text[7] = TEXT_UNKE9;
    text[8] = 0x34;
    text[9] = TEXT_END;
    drawWindowTextBg3(shop->window, 0xC, 0xF, 7, 2, text, 0x108, 0xB, 3, 2, 2);
}

/* Draws label index (getSystemText) in a window of its own on background 2. */
void drawShopLabelWindow(s32 index) {
    struct TextWindow window;

    window.unk4   = 0;
    window.unk6   = 0xF;
    window.unkA   = 0xFFFF;
    window.font   = 2;
    window.width  = 0x14;
    window.height = 4;
    window.unk1C  = (void *) -1;
    window.unk20  = (void *) -1;
    window.flags  = 0x80;
    initTextCanvas(&window);
    printTextToCanvas(&window, getSystemText(index), 0, 9999);
    drawWindowImage(0xB, 2, &window);
    freeWindowImage(&window);
}

/* The equipment shop (modes 0 and 1): runs its state. */
void runEquipmentShop(struct Shop *shop) {
    switch (shop->state) {
        case 0:
            initEquipmentShop(shop);
            break;
        case 1:
            fadeInEquipmentShop(shop);
            break;
        case 2:
            tickEquipmentShopMenu(shop);
            break;
        case 3:
            tickEquipmentShopList(shop);
            break;
        case 4:
            tickEquipmentShopConfirm(shop);
            break;
        case 5:
            tickEquipmentShopResult(shop);
            break;
        case 6:
            closeEquipmentShop(shop);
            break;
    }
}

/* The equipment shop's first state: loads its backgrounds, sprites and
 * windows, puts the Digimon in the shop, and goes to its fade in (state 1). */
void initEquipmentShop(struct Shop *shop) {
    struct Digimon *digimon;
    struct WindowParams window;
    struct ShopBg *loadBg;
    u32 palette;
    u16 kind;
    s32 i;
    struct ShopSpriteConfig *sprite;
    struct Actor *actor;
    struct ShopBg *bg;
    s32 j;
    u8 count;
    struct ShopBgParams *params;
    struct ShopBg *bg2;
    struct ShopBgParams *params2;
    s32 index;
    s32 value;

    setMainBgOffset(0, 0, 0);
    setMainBgOffset(1, 0, 0);
    setMainBgOffset(2, 0, 0);
    setMainBgOffset(3, 0, 0);
    setMainBgPriorities(0, 1, 2, 3);

    palette = 0;
    i       = 0;
    bg      = SHOP_BGS;
    params  = data_0213872c;
    for (; i < sizeof(SHOP_BGS) / sizeof(SHOP_BGS[0]); i++, bg++, params++) {
        u8 flags = 0;

        bg->chars = 0xFFFF;
        loadBg    = bg;
        for (j = 0; j < i; j++) {
            index = params->index;
            value = SHOP_BGS[j].index;
            if (value == index) {
                loadBg = &SHOP_BGS[j];
                flags |= 2;
                palette = loadBg->unk2[0] << 4;
                break;
            }
        }
        loadBg->unk2[0] = palette >> 4;
        palette         = loadShopBackground(flags, palette, loadBg, params);
    }
    setSubBgOffset(1, 0, 0);

    palette = 0x80;
    bg2     = &data_021f5d08;
    params2 = data_02138388;
    for (i = 0; i < sizeof(data_021f5d08) / sizeof(struct ShopBg); i++, bg2++, params2++) {
        u8 flags = 1;

        bg2->chars = 0xFFFF;
        loadBg     = bg2;
        for (j = 0; j < i; j++) {
            index = params2->index;
            value = ((struct ShopBg *) &data_021f5d08)[j].index;
            if (value == index) {
                loadBg = &((struct ShopBg *) &data_021f5d08)[j];
                flags |= 2;
                palette = loadBg->unk2[0] << 4;
                break;
            }
        }
        loadBg->unk2[0] = palette >> 4;
        palette         = loadShopBackground(flags, palette, loadBg, params2);
    }

    sprite = data_021386a0;
    for (i = 0; i < sizeof(data_021386a0) / sizeof(data_021386a0[0]); i++, sprite++) {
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
    sprite = data_02138ad8;
    for (i = 0; i < sizeof(data_02138ad8) / sizeof(data_02138ad8[0]); i++, sprite++) {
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
    shop->unk22 = loadSubFontFileSlot(0x68, -1, 0xA);

    window.flags    = 1;
    window.x        = 9;
    window.y        = 4;
    window.gfxSlot  = *(u8 *) &shop->unk22;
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

    startMenuDisplaysTask();
    loadMainWindowFrameInSlot(3, 2);
    shop->unk25 = createMenuWindow(3, 0, 0x11, 7);
    for (i = 0; i < SHOP_DIGIMON_COUNT; i++) {
        data_021f5cf0[i] = 0;
    }
    startMainActorTask();
    count = 0;
    for (i = 0; i < 10; i++) {
        s32 id = getPartyDigimonId(i);
        if (id != 0) {
            data_021f5cf0[count] = id;
            digimon              = getDigimon(id);
            kind                 = (u16) getSpeciesKey(digimon->species);
            shop->actors[count] =
                createMainActorInFreeSlot(kind, data_021383f0[count][0], data_021383f0[count][1], (u16) (count + 2));
            actor                 = getMainActor(shop->actors[count]);
            actor->unk80          = 1;
            actor->extra.priority = 2;
            count++;
        }
    }
    drawShopLabelWindow(0x1D);
    drawShopMoney(shop);
    buildEquipmentShopLists();
    shop->unk2E = 0;
    shop->state = 1;
    shop->step  = 0;
}

/* The equipment shop's fade in, then its menu (state 2). */
void fadeInEquipmentShop(struct Shop *shop) {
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

/* The equipment shop's menu (state 2): buy, sell or leave; A or a tap picks
 * the choice under the cursor or on the shop's menu. */
void tickEquipmentShopMenu(struct Shop *shop) {
    s32 action;
    u16 touched;
    u8 choice;

    choice = shop->choice;
    action = 0;
    if (isShopBackPressed() == 1) {
        action = 2;
    } else {
        touched = getTouchedRects(data_02138408, 3);
        if ((touched >> 8) != NO_RECT) {
            shop->choice = (u8) (touched >> 8);
            if (shop->choice != 2) {
                action = 1;
            } else {
                action = 2;
            }
        } else if ((touched & 0xFF) != NO_RECT) {
            touched      = touched & 0xFF;
            shop->choice = (u8) touched;
        }
        if (getPadPressed() & PAD_BUTTON_A) {
            if (shop->choice != 2) {
                action = 1;
            } else {
                action = 2;
            }
        } else if (getPadPressed() & PAD_KEY_UP) {
            if (shop->choice != 0) {
                shop->choice--;
            }
        } else if (getPadPressed() & PAD_KEY_DOWN) {
            if (shop->choice < 2) {
                shop->choice++;
            }
        }
    }
    if (action == 1) {
        playSound(1);
        hideSlotSprite(0x81);
        if (shop->choice == 0) {
            drawShopLabelWindow(0x1F);
        } else if (shop->choice == 1) {
            drawShopLabelWindow(0x20);
        }
        shop->cursor = 0;
        refreshEquipmentShopList(shop);
        setSlotSpriteAnimation(0x8B, (u16) (shop->unk27 + 3));
        shop->state = 3;
        return;
    }
    if (action == 2) {
        playSound(3);
        shop->state = 6;
        shop->step  = 0;
        return;
    }
    if (shop->choice == choice) {
        return;
    }
    playSound(0);
    setSlotSpritePosition(0x81, 0x18, (s16) ((shop->choice << 4) + 0x28));
}

/* The equipment shop's list (state 3): picks the entry under the cursor to buy
 * or sell, switches the equipment kind with L and R, and redraws the list when
 * the cursor moves. */
void tickEquipmentShopList(struct Shop *shop) {
    u16 text[8];
    s32 action;
    u8 entryIndex;
    u32 money;
    struct ShopEntry *entry;
    u8 cursor;
    s32 i;

    cursor     = shop->cursor;
    action     = 0;
    entryIndex = (u8) (cursor + shop->scroll);
    money      = addMoney(0);
    if (isShopBackPressed() == 1) {
        action = 2;
    } else if (handleShopListInput(shop) == 1) {
        action = 1;
    } else if (getPadPressed() & 0x200) {
        if (shop->unk27 != 0) {
            shop->unk27--;
            action = 3;
        }
    } else if (getPadPressed() & 0x100) {
        if (shop->unk27 < 2) {
            shop->unk27++;
            action = 3;
        }
    }
    entry = &SHOP_LIST[(u8) (shop->cursor + shop->scroll)];
    if (action == 1) {
        if (shop->choice == 0) {
            if (canAddItem(entry->id, 1) == 1) {
                if (entry->price <= money) {
                    clearTextArgs();
                    setTextArg(0, getItemName((s16) entry->id));
                    formatNumber(entry->price, 6, text, 0);
                    text[6] = 0x34;
                    text[7] = TEXT_END;
                    setTextArg(1, text);
                    openFarmMessage(0xCF, 1, -1, 0xC, 6, 0);
                    shop->state = 4;
                } else {
                    openFarmMessage(0xD9, 0, -1, 0xC, 6, 2);
                    shop->state = 5;
                    shop->step  = 0;
                }
            } else {
                openFarmMessage(0xD7, 0, -1, 0xC, 6, 2);
                shop->state = 5;
                shop->step  = 0;
            }
            restoreSubPalette((u8) (cursor + SHOP_ROW_COLORS), 1);
            stopSubPaletteEffects(shop->cursorFlash);
            playSound(1);
            return;
        } else if (shop->choice == 1) {
            if (entry->unkC == 0 && entry->price > 0) {
                clearTextArgs();
                setTextArg(0, getItemName((s16) entry->id));
                formatNumber(entry->price, 6, text, 0);
                text[6] = 0x34;
                text[7] = TEXT_END;
                setTextArg(1, text);
                openFarmMessage(0xD1, 1, -1, 0xC, 6, 0);
                restoreSubPalette((u8) (cursor + SHOP_ROW_COLORS), 1);
                stopSubPaletteEffects(shop->cursorFlash);
                playSound(1);
                shop->state = 4;
                return;
            }
            playSound(3);
            return;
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
        drawShopLabelWindow(0x1D);
        if (shop->choice == 0) {
            clearEquipmentStockCount(shop);
        }
        for (i = 0; i < SHOP_DIGIMON_COUNT; i++) {
            hideSlotSprite(i + 2);
        }
        setShopDigimonAnimation(7, shop);
        closeShopEquipmentDisplay(shop);
        setSlotSpriteAnimation(0x8B, 6);
        showSlotSprite(0x81);
        shop->state = 2;
        return;
    }
    if (action == 3) {
        restoreSubPalette((u8) (shop->cursor + SHOP_ROW_COLORS), 1);
        stopSubPaletteEffects(shop->cursorFlash);
        hideSlotSprite(0x82);
        refreshEquipmentShopList(shop);
        return;
    }
    if (entryIndex == shop->cursor + shop->scroll) {
        return;
    }
    playSound(0);
    drawShopListRows(shop->unk27, shop);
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
        drawEquipmentStockCount(entry->id, shop);
    }
    showEquippedDigimon(shop);
    showWhoCanEquip(entry->id, shop);
    setEquipmentDisplayItem(0, entry->id);
}

/* The equipment shop's confirmation (state 4): buys or sells the entry under
 * the cursor on yes, and goes back to the list on no. */
void tickEquipmentShopConfirm(struct Shop *shop) {
    struct ShopEntry *entry;
    s32 answer;
    s32 message;

    if (isShopBackPressed() != 1) {
        answer = getMessageWindowResult();
        if (answer != 0) {
            if (answer != 1 && answer != 0x270F) {
                return;
            }
        } else {
            entry = &SHOP_LIST[(u8) (shop->cursor + shop->scroll)];
            if (shop->choice == 0) {
                addItem(entry->id, 1);
                addMoney(-entry->price);
                message = 0xD0;
            } else if (shop->choice == 1) {
                if (shop->unk27 == 0) {
                    removeWeapon(entry->unk8);
                } else if (shop->unk27 == 1) {
                    removeArmor(entry->unk8);
                } else if (shop->unk27 == 2) {
                    removeAccessory(entry->unk8);
                }
                addMoney(entry->price);
                message = 0xD2;
            }
            playSound(0xA);
            drawShopMoney(shop);
            clearTextArgs();
            setTextArg(0, getItemName((s16) entry->id));
            showFarmMessageWindowText((s16) message, -1, 2);
            shop->state = 5;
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
    shop->state = 3;
}

/* The equipment shop's result message (state 5): waits for it to close, then
 * redraws the buy list or the sell list; when nothing is left to sell, clears
 * the shop's list. */
void tickEquipmentShopResult(struct Shop *shop) {
    s32 i;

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
                drawShopListRows(shop->unk27, shop);
                shop->cursorFlash = startSubPaletteBlink((u8) (shop->cursor + SHOP_ROW_COLORS), 1, 0x7FFF, 0x4B, 0, 1, 10000);
                shop->state       = 3;
                drawEquipmentStockCount(SHOP_LIST[shop->cursor + shop->scroll].id, shop);
                return;
            }
            if (shop->choice == 1) {
                if (shop->unk27 == 0) {
                    shop->count = (u8) fillWeaponShopSellList();
                } else if (shop->unk27 == 1) {
                    shop->count = (u8) fillArmorShopSellList();
                } else if (shop->unk27 == 2) {
                    shop->count = (u8) fillAccessoryShopSellList();
                }
                if (shop->count != 0) {
                    shop->cursor = 0;
                    shop->scroll = 0;
                    drawShopListRows(shop->unk27, shop);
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
                    showEquippedDigimon(shop);
                    showWhoCanEquip(SHOP_LIST[shop->cursor].id, shop);
                    setEquipmentDisplayItem(0, SHOP_LIST[shop->cursor].id);
                } else {
                    clearShopListRows(shop);
                    hideSlotSprite(0x82);
                    hideSlotSprite(0x83);
                    hideSlotSprite(0x84);
                    for (i = 0; i < SHOP_DIGIMON_COUNT; i++) {
                        hideSlotSprite(i + 2);
                    }
                    setShopDigimonAnimation(7, shop);
                    closeShopEquipmentDisplay(shop);
                }
                shop->state = 3;
            }
            return;
    }
}

/* The equipment shop's last state: fades out, takes the shop down and ends its
 * task. */
void closeEquipmentShop(struct Shop *shop) {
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

/* Fills the first equipment shop's table (data_021f7128) with the equipment
 * whose kind and slot fit, 0x32 to 0xBA. */
void fillFirstEquipmentShopTable(void) {
    struct ShopEntry *entry;
    u8 *data;
    u8 counts[8];
    s32 i;
    s32 j;

    for (j = 0; j <= 7; j++) {
        counts[j] = 0;
    }
    for (i = 0; i < 0x89; i++) {
        data = getEquipmentData((u16) (i + 0x32));
        if (data[3] > 7) {
            continue;
        }
        if (*(s16 *) (data + 4) > 7 && (*(s16 *) (data + 4) < 0x17 || *(s16 *) (data + 4) > 0x18)) {
            continue;
        }
        entry        = (struct ShopEntry *) &data_021f7128[data[3]][counts[data[3]]][0];
        entry->id    = (u16) (i + 0x32);
        entry->unk2  = *(s16 *) (data + 4);
        entry->price = *(u16 *) (data + 6);
        counts[data[3]]++;
    }
}

/* Appends a quarter of the second equipment shop's table (data_021f6c28),
 * 0xBB to 0x162, with the equipment whose kind and slot fit. */
void appendSecondEquipmentShopTable(s32 value) {
    struct ShopEntry *entry;
    u8 *data;
    s32 from;
    s32 to;
    s32 i;

    from = value * 0x28;
    if ((u32) value < 3) {
        to = (value + 1) * 0x28;
    } else {
        to = 0xA8;
    }
    for (i = from; i < to; i++) {
        data = getEquipmentData((u16) (i + 0xBB));
        if (data[3] > 7) {
            continue;
        }
        if (*(s16 *) (data + 4) > 7 && (*(s16 *) (data + 4) < 0x17 || *(s16 *) (data + 4) > 0x18)) {
            continue;
        }
        entry        = (struct ShopEntry *) &data_021f6c28[data[3]][data_021f5cd4[data[3]]][0];
        entry->id    = (u16) (i + 0xBB);
        entry->unk2  = *(s16 *) (data + 4);
        entry->price = *(u16 *) (data + 6);
        data_021f5cd4[data[3]]++;
    }
}

/* Fills the two equipment shops' lists with their fixed ids and each one's
 * record. */
void fillEquipmentShopFixedLists(void) {
    struct ShopEntry *entry;
    u8 *data;
    u32 i;

    entry = data_021f68c8;
    for (i = 0; i < SHOP_EQUIPMENT_LIST_C; i++, entry++) {
        data         = getEquipmentData(data_02138494[i]);
        entry->id    = data_02138494[i];
        entry->unk2  = *(s16 *) (data + 4);
        entry->price = *(u16 *) (data + 6);
    }
    for (i = 0; i < SHOP_EQUIPMENT_LIST_D; i++, entry++) {
        data         = getEquipmentData(data_021385b0[i]);
        entry->id    = data_021385b0[i];
        entry->unk2  = *(s16 *) (data + 4);
        entry->price = *(u16 *) (data + 6);
    }
}

/* Generates the two equipment shops' four lists of random slot picks from
 * their tables, for the first 19 and second 23 ids. */
void generateEquipmentShopLists(void) {
    u32 mode;
    s32 slot;
    u8 index;
    u16 range;
    struct ShopEntry *entry;
    s16 rolls[2];
    s16 temp;
    u16 ids[23];
    u16 random;
    u32 i;
    struct ShopEntry *table4;
    struct ShopEntry *table3;
    struct ShopEntry *table2;
    struct ShopEntry *table1;
    s32 row4;
    s32 row3;
    s32 row2;
    s32 row1;
    s32 j1;
    s32 j2;
    s32 j3;
    s32 j4;
    s32 slotScan;

    /* Each pass keeps its own table, row and j locals, and the first pass's
     * scan loop its own index: the compiler gives each live range its own
     * stack slot and registers (match depends on separate locals). */
    mode  = getSaveUnk3E34();
    index = 0;
    for (i = 0; i < 3; i++) {
        ids[index++] = data_02138328[i];
    }
    if (mode == 0) {
        range = 0x6E;
    } else if (mode == 1) {
        range = 0x96;
    } else if (mode == 2) {
        range = 0xB4;
    } else if (mode == 3) {
        range = 0xC8;
    } else if (mode == 4) {
        range = 0xD7;
    } else if (mode == 5) {
        range = 0xD7;
    }
    table1 = (struct ShopEntry *) data_021f7128;
    for (row1 = 0; row1 <= 7; table1 += 10, row1++) {
        rolls[0] = rolls[1] = -1;
        for (slot = 0; slot < 2; slot++) {
            do {
                random = (u16) (getRandom(range) & 0xFFFF);
                if (random <= 0x3B) {
                    rolls[slot] = 0;
                } else if (random <= 0x6D) {
                    rolls[slot] = 1;
                } else if (random <= 0x95) {
                    rolls[slot] = 2;
                } else if (random <= 0xB3) {
                    rolls[slot] = 3;
                } else if (random <= 0xC7) {
                    rolls[slot] = 0x17;
                } else if (random <= 0xD6) {
                    rolls[slot] = 4;
                }
            } while (rolls[0] == rolls[1]);
        }
        if (rolls[1] < rolls[0]) {
            temp     = rolls[0];
            rolls[0] = rolls[1];
            rolls[1] = temp;
        }
        entry = table1;
        for (j1 = 0; j1 < 10; entry++, j1++) {
            for (slotScan = 0; slotScan < 2; slotScan++) {
                if (entry->unk2 == rolls[slotScan]) {
                    *(ids + index + row1 * 2 + slotScan) = entry->id;
                    break;
                }
            }
        }
    }
    setShopTable1Ids(0, ids);
    if (mode >= 2) {
        index = 0;
        for (i = 0; i < 3; i++) {
            ids[index++] = data_02138330[i];
        }
        if (mode == 2) {
            range = 0x6E;
        } else if (mode == 3) {
            range = 0x96;
        } else if (mode == 4) {
            range = 0xC8;
        } else if (mode == 5) {
            range = 0xD7;
        }
        table2 = (struct ShopEntry *) data_021f7128;
        for (row2 = 0; row2 <= 7; table2 += 10, row2++) {
            rolls[0] = rolls[1] = -1;
            for (slot = 0; slot < 2; slot++) {
                do {
                    random = (u16) (getRandom(range) & 0xFFFF);
                    if (random <= 0x3B) {
                        rolls[slot] = 0x17;
                    } else if (random <= 0x6D) {
                        rolls[slot] = 4;
                    } else if (random <= 0x95) {
                        rolls[slot] = 0x18;
                    } else if (random <= 0xB3) {
                        rolls[slot] = 5;
                    } else if (random <= 0xC7) {
                        rolls[slot] = 6;
                    } else if (random <= 0xD6) {
                        rolls[slot] = 7;
                    }
                } while (rolls[0] == rolls[1]);
            }
            if (rolls[1] < rolls[0]) {
                temp     = rolls[0];
                rolls[0] = rolls[1];
                rolls[1] = temp;
            }
            entry = table2;
            for (j2 = 0; j2 < 10; entry++, j2++) {
                for (slot = 0; slot < 2; slot++) {
                    if (entry->unk2 == rolls[slot]) {
                        *(ids + index + row2 * 2 + slot) = entry->id;
                        break;
                    }
                }
            }
        }
        setShopTable1Ids(1, ids);
    }
    index = 0;
    for (i = 0; i < 7; i++) {
        ids[index++] = data_02138350[i];
    }
    if (mode == 0) {
        range = 0x6E;
    } else if (mode == 1) {
        range = 0x96;
    } else if (mode == 2) {
        range = 0xB4;
    } else if (mode == 3) {
        range = 0xC8;
    } else if (mode == 4) {
        range = 0xD7;
    } else if (mode == 5) {
        range = 0xD7;
    }
    table3 = (struct ShopEntry *) data_021f6c28;
    for (row3 = 0; row3 <= 7; table3 += 10, row3++) {
        rolls[0] = rolls[1] = -1;
        for (slot = 0; slot < 2; slot++) {
            do {
                random = (u16) (getRandom(range) & 0xFFFF);
                if (random <= 0x3B) {
                    rolls[slot] = 0;
                } else if (random <= 0x6D) {
                    rolls[slot] = 1;
                } else if (random <= 0x95) {
                    rolls[slot] = 2;
                } else if (random <= 0xB3) {
                    rolls[slot] = 3;
                } else if (random <= 0xC7) {
                    rolls[slot] = 0x17;
                } else if (random <= 0xD6) {
                    rolls[slot] = 4;
                }
            } while (rolls[0] == rolls[1]);
        }
        if (rolls[1] < rolls[0]) {
            temp     = rolls[0];
            rolls[0] = rolls[1];
            rolls[1] = temp;
        }
        entry = table3;
        for (j3 = 0; j3 < 10; entry++, j3++) {
            for (slot = 0; slot < 2; slot++) {
                if (entry->unk2 == rolls[slot]) {
                    *(ids + index + row3 * 2 + slot) = entry->id;
                    break;
                }
            }
        }
    }
    setShopTable2Ids(0, ids);
    if (mode < 2) {
        return;
    }
    index = 0;
    for (i = 0; i < 7; i++) {
        ids[index++] = data_02138340[i];
    }
    if (mode == 2) {
        range = 0x6E;
    } else if (mode == 3) {
        range = 0x96;
    } else if (mode == 4) {
        range = 0xC8;
    } else if (mode == 5) {
        range = 0xD7;
    }
    table4 = (struct ShopEntry *) data_021f6c28;
    for (row4 = 0; row4 <= 7; table4 += 10, row4++) {
        rolls[0] = rolls[1] = -1;
        for (slot = 0; slot < 2; slot++) {
            do {
                random = (u16) (getRandom(range) & 0xFFFF);
                if (random <= 0x3B) {
                    rolls[slot] = 0x17;
                } else if (random <= 0x6D) {
                    rolls[slot] = 4;
                } else if (random <= 0x95) {
                    rolls[slot] = 0x18;
                } else if (random <= 0xB3) {
                    rolls[slot] = 5;
                } else if (random <= 0xC7) {
                    rolls[slot] = 6;
                } else if (random <= 0xD6) {
                    rolls[slot] = 7;
                }
            } while (rolls[0] == rolls[1]);
        }
        if (rolls[1] < rolls[0]) {
            temp     = rolls[0];
            rolls[0] = rolls[1];
            rolls[1] = temp;
        }
        entry = table4;
        for (j4 = 0; j4 < 10; entry++, j4++) {
            for (slot = 0; slot < 2; slot++) {
                if (entry->unk2 == rolls[slot]) {
                    *(ids + index + row4 * 2 + slot) = entry->id;
                    break;
                }
            }
        }
    }
    setShopTable2Ids(1, ids);
}

/* Fills the two equipment shops' lists from the tables fillFirstEquipmentShopTable and
 * appendSecondEquipmentShopTable filled, with the ids of the lists getShopTable1Ids and
 * getShopTable2Ids hold. */
void buildEquipmentShopLists(void) {
    s32 j;
    s32 k;
    struct ShopEntry *row;
    struct ShopEntry *row2;
    u16 *ids;
    struct ShopEntry *entry;
    struct ShopEntry *p;
    struct ShopEntry *p2;
    u8 *data;
    s32 i;
    s32 found;

    ids   = getShopTable1Ids(getShopListKind());
    entry = data_021f6018;
    getShopListKind();
    for (i = 0; i < 3; i++, ids++, entry++) {
        data         = getEquipmentData(*ids);
        entry->id    = *ids;
        entry->price = *(u16 *) (data + 6);
    }
    for (; i < 0x13; i++, ids++, entry++) {
        found = 0;
        for (j = 0, row = (struct ShopEntry *) data_021f7128; j < 8; j++, row += 10) {
            for (k = 0, p = row; k < 10; k++, p++) {
                if (p->id == *ids) {
                    *(struct ShopEntryBytes *) entry = *(struct ShopEntryBytes *) p;
                    found                            = 1;
                    break;
                }
            }
            if (found == 1) {
                break;
            }
        }
    }
    ids   = getShopTable2Ids(getShopListKind());
    entry = data_021f6148;
    getShopListKind();
    for (i = 0; i < 7; i++, ids++, entry++) {
        data         = getEquipmentData(*ids);
        entry->id    = *ids;
        entry->price = *(u16 *) (data + 6);
    }
    getShopListKind();
    for (; i < 0x17; i++, ids++, entry++) {
        found = 0;
        for (j = 0, row2 = (struct ShopEntry *) data_021f6c28; j < 8; j++, row2 += 10) {
            for (k = 0, p2 = row2; k < 10; k++, p2++) {
                if (p2->id == *ids) {
                    *(struct ShopEntryBytes *) entry = *(struct ShopEntryBytes *) p2;
                    found                            = 1;
                    break;
                }
            }
            if (found == 1) {
                break;
            }
        }
    }
}

/* Puts the equipment list data_021f6018 (buildEquipmentShopLists) in the shop's list and
 * returns its count. */
s32 fillEquipmentShopListA(void) {
    s32 i;
    struct ShopEntryBytes *dst = (struct ShopEntryBytes *) SHOP_LIST;
    struct ShopEntryBytes *src = (struct ShopEntryBytes *) data_021f6018;

    for (i = 0; i < SHOP_EQUIPMENT_LIST_A; i++, dst++, src++) {
        *dst = *src;
    }
    return SHOP_EQUIPMENT_LIST_A;
}

/* Puts the equipment list data_021f6148 (buildEquipmentShopLists) in the shop's list and
 * returns its count. */
s32 fillEquipmentShopListB(void) {
    struct ShopEntryBytes *dst = (struct ShopEntryBytes *) SHOP_LIST;
    struct ShopEntryBytes *src = (struct ShopEntryBytes *) data_021f6148;
    s32 i;

    getShopListKind();
    for (i = 0; i < SHOP_EQUIPMENT_LIST_B; i++, dst++, src++) {
        *dst = *src;
    }
    return SHOP_EQUIPMENT_LIST_B;
}

/* Puts the first or the second equipment shop's list in the shop's list and
 * returns its count. */
s32 fillEquipmentShopList(void) {
    s32 i;
    struct ShopEntryBytes *dst = (struct ShopEntryBytes *) SHOP_LIST;
    struct ShopEntryBytes *src;
    s32 count;

    if (getShopListKind() == 0) {
        src   = (struct ShopEntryBytes *) data_021f68c8;
        count = SHOP_EQUIPMENT_LIST_C;
    } else {
        src   = (struct ShopEntryBytes *) data_021f6a18;
        count = SHOP_EQUIPMENT_LIST_D;
    }
    for (i = 0; i < count; i++, dst++, src++) {
        *dst = *src;
    }
    return count;
}

/* Puts the player's weapons in the shop's list at half their price and
 * returns their count. */
s16 fillWeaponShopSellList(void) {
    struct EquipSlot *list[EQUIP_STOCK_SIZE];
    struct EquipSlot *slot;
    s32 i;
    s16 count;
    struct ShopEntry *entry;
    u32 price;

    count = listWeaponSlots(list, WEAPON_STOCK);
    entry = SHOP_LIST;
    for (i = 0; i < count; i++, entry++) {
        slot        = list[i];
        entry->id   = slot->item;
        entry->unk8 = slot->id;
        entry->unkC = slot->owner;
        price       = *(u16 *) (getEquipmentData(entry->id) + 6);
        if (price != 0) {
            entry->price = price >> 1;
        } else {
            entry->price = price;
        }
    }
    return count;
}

/* Puts the player's armor in the shop's list at half its price and returns
 * their count. */
s16 fillArmorShopSellList(void) {
    struct EquipSlot *list[EQUIP_STOCK_SIZE];
    struct EquipSlot *slot;
    s32 i;
    s16 count;
    struct ShopEntry *entry;
    u32 price;

    count = listArmorSlots(list, ARMOR_STOCK);
    entry = SHOP_LIST;
    for (i = 0; i < count; i++, entry++) {
        slot        = list[i];
        entry->id   = slot->item;
        entry->unk8 = slot->id;
        entry->unkC = slot->owner;
        price       = *(u16 *) (getEquipmentData(entry->id) + 6);
        if (price != 0) {
            entry->price = price >> 1;
        } else {
            entry->price = price;
        }
    }
    return count;
}

/* Puts the player's accessories in the shop's list at half their price and
 * returns their count. */
s16 fillAccessoryShopSellList(void) {
    struct EquipSlot *list[EQUIP_STOCK_SIZE];
    struct EquipSlot *slot;
    s32 i;
    s16 count;
    struct ShopEntry *entry;
    u32 price;

    count = listAccessorySlots(list, ACCESSORY_STOCK);
    entry = SHOP_LIST;
    for (i = 0; i < count; i++, entry++) {
        slot        = list[i];
        entry->id   = slot->item;
        entry->unk8 = slot->id;
        entry->unkC = slot->owner;
        price       = *(u16 *) (getEquipmentData(entry->id) + 6);
        if (price != 0) {
            entry->price = price >> 1;
        } else {
            entry->price = price;
        }
    }
    return count;
}

/* Refreshes the equipment shop's list for the chosen kind and side; when the
 * list is empty, clears the rows and the Digimon shown. */
void refreshEquipmentShopList(struct Shop *shop) {
    s32 i;

    setSlotSpriteAnimation(0x8B, (u16) (shop->unk27 + 3));
    playSound(0xD);
    if (shop->choice == 0) {
        if (shop->unk27 == 0) {
            shop->count = (u8) fillEquipmentShopListA();
        } else if (shop->unk27 == 1) {
            shop->count = (u8) fillEquipmentShopListB();
        } else if (shop->unk27 == 2) {
            shop->count = (u8) fillEquipmentShopList();
        }
    } else if (shop->choice == 1) {
        if (shop->unk27 == 0) {
            shop->count = (u8) fillWeaponShopSellList();
        } else if (shop->unk27 == 1) {
            shop->count = (u8) fillArmorShopSellList();
        } else if (shop->unk27 == 2) {
            shop->count = (u8) fillAccessoryShopSellList();
        }
    }
    if (shop->count != 0) {
        shop->cursor = 0;
        shop->scroll = 0;
        drawShopListRows(shop->unk27, shop);
        shop->cursorFlash = startSubPaletteBlink((u8) (shop->cursor + SHOP_ROW_COLORS), 1, 0x7FFF, 0x4B, 0, 1, 10000);
        if (shop->count > 6) {
            showSlotSprite(0x83);
            showSlotSprite(0x84);
        } else {
            hideSlotSprite(0x83);
            hideSlotSprite(0x84);
        }
        if (shop->choice == 0) {
            drawEquipmentStockCount(SHOP_LIST[shop->cursor].id, shop);
        }
        showEquippedDigimon(shop);
        showWhoCanEquip(SHOP_LIST[shop->cursor].id, shop);
        if (shop->unk2E == 0) {
            showShopEquipmentDisplay(SHOP_LIST[shop->cursor].id, shop);
            return;
        }
        setEquipmentDisplayItem(0, SHOP_LIST[shop->cursor].id);
        return;
    }
    clearShopListRows(shop);
    hideSlotSprite(0x82);
    hideSlotSprite(0x83);
    hideSlotSprite(0x84);
    if (shop->choice == 0) {
        clearEquipmentStockCount(shop);
    }
    for (i = 0; i < SHOP_DIGIMON_COUNT; i++) {
        hideSlotSprite(i + 2);
    }
    setShopDigimonAnimation(7, shop);
    closeShopEquipmentDisplay(shop);
}

/* Shows which of the Digimon in the shop have the entry under the cursor
 * equipped, or are its owner when selling. */
void showEquippedDigimon(struct Shop *shop) {
    struct ShopEntry *entry;
    s32 id;
    s32 i;

    entry = &SHOP_LIST[shop->cursor + shop->scroll];
    if (shop->choice == 0) {
        for (i = 0; i < SHOP_DIGIMON_COUNT; i++) {
            if (data_021f5cf0[i] == 0 || entry->id != getEquippedItem(data_021f5cf0[i], shop->unk27)) {
                hideSlotSprite(i + 2);
            } else {
                showSlotSprite(i + 2);
            }
        }
    } else if (shop->choice == 1) {
        for (i = 0; i < SHOP_DIGIMON_COUNT; i++) {
            id = data_021f5cf0[i];
            if (id != 0 && id == entry->unkC) {
                showSlotSprite(i + 2);
            } else {
                hideSlotSprite(i + 2);
            }
        }
    }
}

/* Has each Digimon shown in the shop take a pose for a piece of equipment:
 * SHOP_CAN_EQUIP_ANIMATION when its level and kind let it equip it, else
 * ACTOR_ANIM_DOWN. */
void showWhoCanEquip(s32 item, struct Shop *shop) {
    struct Digimon *digimon;
    s32 i;
    u8 count;
    struct Actor *actor;
    u8 *equipment;

    equipment = getEquipmentData(item);
    count     = 0;
    for (i = 0; i < SHOP_DIGIMON_COUNT; i++) {
        if (data_021f5cf0[i] != 0) {
            digimon = getDigimon(data_021f5cf0[i]);
            actor   = getMainActor(shop->actors[count]);
            if (equipment[EQUIPMENT_LEVEL] <= digimon->level &&
                (equipment[EQUIPMENT_KIND] == EQUIPMENT_ANY_KIND || equipment[EQUIPMENT_KIND] == digimon->unk1A)) {
                if (actor->animation != SHOP_CAN_EQUIP_ANIMATION) {
                    fixMainActorFacing(shop->actors[count]);
                    setActorAnimation(actor, SHOP_CAN_EQUIP_ANIMATION);
                }
            } else if (actor->animation != ACTOR_ANIM_DOWN) {
                fixMainActorFacing(shop->actors[count]);
                setActorAnimation(actor, ACTOR_ANIM_DOWN);
            }
            count++;
        }
    }
}

/* How many of a piece of equipment the third equipment stock holds. */
u8 countWeaponStockItems(s32 item) {
    s32 i;
    u8 count;
    struct EquipSlot *slot;

    count = 0;
    slot  = WEAPON_STOCK;
    for (i = 0; i < EQUIP_STOCK_SIZE; i++, slot++) {
        if (slot->id != 0 && slot->id != -1 && slot->item == item) {
            count++;
        }
    }
    return count;
}

/* How many of a piece of equipment the second equipment stock holds. */
u8 countArmorStockItems(s32 item) {
    s32 i;
    u8 count;
    struct EquipSlot *slot;

    count = 0;
    slot  = ARMOR_STOCK;
    for (i = 0; i < EQUIP_STOCK_SIZE; i++, slot++) {
        if (slot->id != 0 && slot->id != -1 && slot->item == item) {
            count++;
        }
    }
    return count;
}

/* How many of a piece of equipment the first equipment stock holds. */
u8 countAccessoryStockItems(s32 item) {
    s32 i;
    u8 count;
    struct EquipSlot *slot;

    count = 0;
    slot  = ACCESSORY_STOCK;
    for (i = 0; i < EQUIP_STOCK_SIZE; i++, slot++) {
        if (slot->id != 0 && slot->id != -1 && slot->item == item) {
            count++;
        }
    }
    return count;
}

/* Has each Digimon shown in the shop take an animation. */
void setShopDigimonAnimation(s16 animation, struct Shop *shop) {
    s32 i;
    u8 count;
    struct Actor *actor;

    count = 0;
    for (i = 0; i < SHOP_DIGIMON_COUNT; i++) {
        if (data_021f5cf0[i] != 0) {
            actor = getMainActor(shop->actors[count]);
            if (actor->animation != animation) {
                fixMainActorFacing(shop->actors[count]);
                setActorAnimation(actor, animation);
            }
            count++;
        }
    }
}

/* Shows openEquipmentDisplay's display of a piece of equipment in window unk25. */
void showShopEquipmentDisplay(u16 item, struct Shop *shop) {
    struct Params02052c00 params;

    params.item   = item;
    params.window = shop->unk25;
    params.x      = 0;
    params.y      = 0;
    params.unk8   = 2;
    params.unkA   = 3;
    params.unkC   = 0;
    params.unkE   = SHOP_BGS[1].chars + 0x50;
    params.unk10  = 2;
    params.unk12  = 0;
    openEquipmentDisplay(0, &params);
    shop->unk2E = 1;
}

/* Takes down showShopEquipmentDisplay's display and clears its window. */
void closeShopEquipmentDisplay(struct Shop *shop) {
    freeEquipmentDisplaySprites(0);
    closeEquipmentDisplay(0);
    freeTextBank();
    fillWindowMap24(shop->unk25, 0, 0, 0xD, 0x10, 0);
    clearMainBgRect(0, 0x12, 7, 0xD, 0x10, 0);
    shop->unk2E = 0;
}

/* Writes label 0x1B and how many of a piece of equipment the shop's stock
 * holds in the shop's window. */
void drawEquipmentStockCount(u16 item, struct Shop *shop) {
    u16 text[16];
    s32 count;
    s32 i;

    for (i = 0; i < 16; i++) {
        text[i] = 0;
    }
    if (shop->unk27 == 0) {
        count = countWeaponStockItems(item);
    } else if (shop->unk27 == 1) {
        count = countArmorStockItems(item);
    } else if (shop->unk27 == 2) {
        count = countAccessoryStockItems(item);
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
void clearEquipmentStockCount(struct Shop *shop) {
    clearItemStockCount(shop);
}

/* The item shop (modes 2 and 3): runs its state. */
void runItemShop(struct Shop *shop) {
    switch (shop->state) {
        case 0:
            initItemShop(shop);
            break;
        case 1:
            fadeInItemShop(shop);
            break;
        case 2:
            tickItemShopMenu(shop);
            break;
        case 3:
            tickItemShopList(shop);
            break;
        case 4:
            tickItemShopQuantity(shop);
            break;
        case 5:
            tickItemShopResult(shop);
            break;
        case 6:
            closeItemShop(shop);
            break;
    }
}

/* The item shop's first state: fills its catalogs once, then loads its
 * backgrounds, sprites and windows and goes to its fade in (state 1). */
void initItemShop(struct Shop *shop) {
    struct WindowParams window;
    struct ShopBg *loadBg;
    u32 palette;
    s32 i;
    struct ShopSpriteConfig *sprite;
    struct ShopBg *bg;
    s32 j;
    struct ShopBgParams *params;
    struct ShopBg *bg2;
    struct ShopBgParams *params2;
    s32 index;
    s32 value;

    switch (shop->step) {
        case 0:
            loadItemCatalogs();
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

    palette = 0;
    bg      = SHOP_BGS;
    params  = data_0213846c;
    for (i = 0; i < sizeof(data_0213846c) / sizeof(data_0213846c[0]); i++, bg++, params++) {
        u8 flags = 0;

        bg->chars = 0xFFFF;
        loadBg    = bg;
        for (j = 0; j < i; j++) {
            index = params->index;
            value = SHOP_BGS[j].index;
            if (value == index) {
                loadBg = &SHOP_BGS[j];
                flags |= 2;
                palette = loadBg->unk2[0] << 4;
                break;
            }
        }
        loadBg->unk2[0] = palette >> 4;
        palette         = loadShopBackground(flags, palette, loadBg, params);
    }
    setSubBgOffset(1, 0, 0);

    palette = 0x80;
    bg2     = &data_021f5d08;
    params2 = data_021383c4;
    for (i = 0; i < sizeof(data_021f5d08) / sizeof(struct ShopBg); i++, bg2++, params2++) {
        u8 flags = 1;

        bg2->chars = 0xFFFF;
        loadBg     = bg2;
        for (j = 0; j < i; j++) {
            index = params2->index;
            value = ((struct ShopBg *) &data_021f5d08)[j].index;
            if (value == index) {
                loadBg = &((struct ShopBg *) &data_021f5d08)[j];
                flags |= 2;
                palette = loadBg->unk2[0] << 4;
                break;
            }
        }
        loadBg->unk2[0] = palette >> 4;
        palette         = loadShopBackground(flags, palette, loadBg, params2);
    }

    sprite = data_0213839c;
    for (i = 0; i < sizeof(data_0213839c) / sizeof(data_0213839c[0]); i++, sprite++) {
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
    sprite = data_02138bc8;
    for (i = 0; i < sizeof(data_02138bc8) / sizeof(data_02138bc8[0]); i++, sprite++) {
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
    shop->unk22 = loadSubFontFileSlot(0x68, -1, 0xA);

    window.flags    = 1;
    window.x        = 9;
    window.y        = 4;
    window.gfxSlot  = *(u8 *) &shop->unk22;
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

    startMenuDisplaysTask();
    loadMainWindowFrameInSlot(1, 2);
    shop->unk25 = createMenuWindow(1, 0, 0x11, 7);
    drawShopLabelWindow(0x1D);
    drawShopMoney(shop);
    hideMainLayers(0x1F);
    shop->state = 1;
    shop->step  = 0;
}

/* The item shop's fade in, then its menu (state 2). */
void fadeInItemShop(struct Shop *shop) {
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

/* The item shop's menu (state 2): buy, sell or leave; A or a tap picks the
 * choice under the cursor or on the shop's menu. */
void tickItemShopMenu(struct Shop *shop) {
    s32 action;
    u16 touched;
    u8 choice;

    choice = shop->choice;
    action = 0;
    if (isShopBackPressed() == 1) {
        action = 2;
    } else {
        touched = getTouchedRects(data_02138408, 3);
        if ((touched >> 8) != NO_RECT) {
            shop->choice = (u8) (touched >> 8);
            if (shop->choice != 2) {
                action = 1;
            } else {
                action = 2;
            }
        } else if ((touched & 0xFF) != NO_RECT) {
            touched      = touched & 0xFF;
            shop->choice = (u8) touched;
        }
        if (getPadPressed() & PAD_BUTTON_A) {
            if (shop->choice != 2) {
                action = 1;
            } else {
                action = 2;
            }
        } else if (getPadPressed() & PAD_KEY_UP) {
            if (shop->choice != 0) {
                shop->choice--;
            }
        } else if (getPadPressed() & PAD_KEY_DOWN) {
            if (shop->choice < 2) {
                shop->choice++;
            }
        }
    }
    if (action == 1) {
        if (shop->choice == 0) {
            shop->count = (u8) fillItemShopList();
        } else if (shop->choice == 1) {
            shop->count = (u8) fillItemShopSellList();
        }
        if (shop->count != 0) {
            shop->cursor = 0;
            shop->scroll = 0;
            drawShopListRows(0, shop);
            shop->cursorFlash = startSubPaletteBlink((u8) (shop->cursor + SHOP_ROW_COLORS), 1, 0x7FFF, 0x4B, 0, 1, 10000);
            if (shop->count > 6) {
                showSlotSprite(0x83);
                showSlotSprite(0x84);
            }
            hideSlotSprite(0x81);
            if (shop->choice == 0) {
                drawShopLabelWindow(0x21);
            } else if (shop->choice == 1) {
                drawShopLabelWindow(0x23);
            }
            showItemShopRecord(SHOP_LIST[shop->cursor].id, shop);
            drawItemStockCount(shop, SHOP_LIST[shop->cursor].id);
            playSound(1);
            shop->state = 3;
        } else {
            playSound(3);
        }
        return;
    }
    if (action == 2) {
        playSound(3);
        shop->state = 6;
        shop->step  = 0;
        return;
    }
    if (shop->choice == choice) {
        return;
    }
    playSound(0);
    setSlotSpritePosition(0x81, 0x18, (s16) ((shop->choice << 4) + 0x28));
}
