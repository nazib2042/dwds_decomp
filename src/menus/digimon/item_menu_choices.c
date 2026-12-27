#include "menus/digimon/item_menu_choices.h"
#include "engine/bg/bg_layers.h"
#include "engine/data.h"
#include "engine/gfx/gfx_files.h"
#include "engine/input/touch.h"
#include "engine/libs.h"
#include "engine/palette/palette_buffers.h"
#include "engine/palette/palette_fade.h"
#include "engine/sprite/sprite.h"
#include "engine/system/display.h"
#include "engine/system/system.h"
#include "engine/text/font.h"
#include "engine/ui/buttons.h"
#include "menus/digimon/data.h"
#include "menus/digimon/item_menu_open.h"
#include "menus/shop/shop.h"
#include "menus/widgets/item_displays.h"
#include "nitro/g2.h"
#include "nitro/g2d.h"
#include "nitro/mi.h"
#include "nitro/mmap.h"
#include "nitro/pad.h"

/* Loads the item menu's backgrounds: copies their characters and screens to
 * VRAM, loads their palettes and starts the palette effects. */
void func_ov006_0227fe1c(struct ItemMenu *menu) {
    struct VramCopy copy     = {0};
    struct ScreenCopy screen = {0};
    struct CharacterData *chars;
    struct NNSG2dPaletteData *palette;
    struct ScreenData *screenData;
    s32 size;

    chars     = menu->graphics->bg[0].chars;
    copy.src  = chars->data;
    copy.dest = (void *) func_020db54c();
    copy.size = chars->size;
    queueVramTransfer(&copy);
    palette = menu->graphics->bg[0].palette;
    size    = getPaletteSize((s32) menu->graphics->bg[0].paletteFile, palette);
    loadSubPalette(0, (u16) (size >> 1), (s32) palette->pRawData);
    menu->subPaletteEffect = func_02083e78(2, 0xE, 6, 1, 10000);
    screenData             = menu->graphics->bg[0].screen;
    screen.bg              = 0;
    screen.unk2            = 0;
    screen.unk4            = 0;
    screen.x               = 0;
    screen.y               = 0;
    screen.srcX            = 0;
    screen.srcY            = 0;
    screen.width           = 0x20;
    screen.height          = 0x20;
    screen.src             = screenData->data;
    screen.srcWidth        = 0x20;
    screen.srcHeight       = 0x20;
    copySubBgScreenAndFlush((u8 *) &screen);

    chars     = menu->graphics->bg[1].chars;
    copy.src  = chars->data;
    copy.dest = (void *) func_020db3f8();
    copy.size = chars->size;
    queueVramTransfer(&copy);
    palette = menu->graphics->bg[1].palette;
    size    = getPaletteSize((s32) menu->graphics->bg[1].paletteFile, palette);
    loadMainPalette(0, (u16) (size >> 1), (s32) palette->pRawData);
    menu->mainPaletteEffect = func_02083ea8(2, 0xE, 6, 1, 10000);
    screenData              = menu->graphics->bg[1].screen;
    screen.bg               = 3;
    screen.unk2             = 0;
    screen.unk4             = 0;
    screen.x                = 0;
    screen.y                = 0;
    screen.srcX             = 0;
    screen.srcY             = 0;
    screen.width            = 0x20;
    screen.height           = 0x20;
    screen.src              = screenData->data;
    screen.srcWidth         = 0x20;
    screen.srcHeight        = 0x20;
    copyMainBgScreenAndFlush((u8 *) &screen);

    chars     = menu->graphics->bg[2].chars;
    copy.src  = chars->data;
    copy.dest = (void *) (func_020db4a0() + 0x7000);
    copy.size = chars->size;
    queueVramTransfer(&copy);
    palette = menu->graphics->bg[2].palette;
    size    = getPaletteSize((s32) menu->graphics->bg[2].paletteFile, palette);
    /* match depends on the equal-arm ternary: it emits no extra instructions,
     * but puts the main background-offset setup in the ROM's order. */
    loadMainPalette(0x50, (u16) (menu ? (size >> 1) : (size >> 1)), (s32) palette->pRawData);
    screenData       = menu->graphics->bg[2].screen;
    screen.bg        = 2;
    screen.unk2      = 0x380;
    screen.unk4      = 5;
    screen.x         = 0;
    screen.y         = 0;
    screen.srcX      = 0;
    screen.srcY      = 0;
    screen.width     = 0x20;
    screen.height    = 0x20;
    screen.src       = screenData->data;
    screen.srcWidth  = 0x20;
    screen.srcHeight = 0x20;
    copyMainBgScreenAndFlush((u8 *) &screen);

    setMainBgOffset(0, 0, 0);
    setMainBgOffset(1, 0, 0);
    setMainBgOffset(2, 0, 0);
    setMainBgOffset(3, 0, 0);
    setSubBgOffset(0, 0, 0);
    setSubBgOffset(1, 0, 0);
    setSubBgOffset(2, 0, 0);
    setSubBgOffset(3, 0, 0);
}

/* Clears the VRAM of both screens' backgrounds and sprites, their OAM and
 * their blending: the same as func_ov006_0227c088. */
void func_ov006_0227fd6c(void) {
    MI_CpuClearFast((void *) HW_BG_VRAM, HW_BG_VRAM_SIZE);
    MI_CpuClearFast((void *) HW_OBJ_VRAM, HW_OBJ_VRAM_SIZE);
    MI_CpuClearFast((void *) HW_OAM, HW_OAM_SIZE);
    func_020da564();
    func_020da550();
    func_020da52c();
    func_020da508();
    G2_BlendNone();
    MI_CpuClearFast((void *) HW_DB_BG_VRAM, HW_DB_BG_VRAM_SIZE);
    MI_CpuClearFast((void *) HW_DB_OBJ_VRAM, HW_DB_OBJ_VRAM_SIZE);
    MI_CpuClearFast((void *) HW_DB_OAM, HW_OAM_SIZE);
    func_020da4b8();
    func_020da4a4();
    func_020da47c();
    func_020da454();
    G2S_BlendNone();
}

/* Loads the fonts the item menu writes with on both screens: font_dg, font00,
 * font_s and font_s2 (1, 2, 4 and 5 of data_02127184). */
void loadItemMenuFonts(void) {
    func_020a9c40(1, 3, 0xF);
    func_020a9c40(2, 5, 0xF);
    func_020a9c40(4, 0xA, 0x10);
    func_020a9c40(5, 0xB, 0x10);
    func_020a9ae0(1, 2, 0xF);
    func_020a9ae0(2, 4, 0xF);
    func_020a9ae0(4, 6, 0xF);
    func_020a9ae0(5, 8, 0xF);
}

/* Unloads the fonts of loadItemMenuFonts. */
void unloadItemMenuFonts(void) {
    func_020a98a8(1);
    func_020a98a8(2);
    func_020a98a8(4);
    func_020a98a8(5);
    func_020a9844(1);
    func_020a9844(2);
    func_020a9844(4);
    func_020a9844(5);
}

/* Opens the item record display of the first list's cursor item in window 1. */
void func_ov006_0227fc08(struct ItemMenu *menu) {
    struct Params02050ffc params;

    params.window = menu->windows[1];
    params.x      = 1;
    params.y      = 7;
    params.unk6   = 3;
    params.unk8   = 1;
    params.item   = menu->list0Items[menu->list0->scroll + menu->list0->cursor];
    params.unkE   = 0;
    params.unk10  = 1;
    params.unkC   = 2;
    params.unk12  = 2;
    params.unk14  = 0x51;
    params.unk16  = 2;
    params.unk18  = 1;
    func_02050ffc(0, &params);
}

/* Closes the display that func_ov006_0227fc08 opens. */
void func_ov006_0227fbe8(void) {
    freeItemRecordDisplaySprites(0);
    closeItemRecordDisplay(0);
}

/* Opens the bag display in window 2 and remembers its list and the first
 * list's cursor item. */
void func_ov006_0227fb2c(struct ItemMenu *menu) {
    struct {
        u8 window;
        s16 x;
        s16 y;
        s16 unk6;
        s16 unk8;
        s16 unkA;
        s16 unkC;
        s16 unkE;
        s16 unk10;
        s16 unk12;
        s16 unk14;
        s16 unk16;
        s16 unk18;
        s16 unk1A;
        s16 unk1C;
        s16 unk1E;
    } params;

    params.window = menu->windows[2];
    params.x      = 0;
    params.y      = 0;
    params.unk6   = 2;
    params.unk8   = 3;
    params.unkA   = 4;
    params.unkC   = 5;
    params.unkE   = 6;
    params.unk10  = 7;
    params.unk12  = 8;
    params.unk14  = 9;
    params.unk16  = 2;
    params.unk18  = 1;
    params.unk1A  = 2;
    params.unk1C  = 0;
    params.unk1E  = menu->list0->scroll;
    func_020503d0(0, &params);
    menu->list0Items = (s16 *) func_020501f4(0);
    menu->itemId     = menu->list0Items[menu->list0->scroll + menu->list0->cursor];
}

/* Closes the displays that func_ov006_0227fb2c opens. */
void func_ov006_0227fb0c(void) {
    freeBagDisplaySprites(0);
    closeBagDisplay(0);
}

/* Opens the item name display of the second list's cursor item in window 1. */
void func_ov006_0227fa90(struct ItemMenu *menu) {
    struct {
        u8 window;
        s16 x;
        s16 y;
        s16 item;
        s16 unk8;
        s16 unkA;
        s16 unkC;
        s16 unkE;
        s16 unk10;
    } params;

    params.window = menu->windows[1];
    params.x      = 0;
    params.y      = 0;
    params.item   = menu->list1Items[menu->list1->scroll + menu->list1->cursor] + 0x1AD;
    params.unk8   = 0;
    params.unkA   = 2;
    params.unkC   = 0x51;
    params.unkE   = 2;
    params.unk10  = 1;
    func_0204f9d8(0, &params);
}

/* Closes the display that func_ov006_0227fa90 opens. */
void func_ov006_0227fa70(void) {
    freeItemNameDisplaySprite(0);
    closeItemNameDisplay(0);
}

/* Opens the key item display in window 2 and remembers its list and the
 * first list's cursor item as the key item. */
void func_ov006_0227f9d8(struct ItemMenu *menu) {
    struct {
        u8 window;
        s16 x;
        s16 y;
        s16 unk6;
        s16 unk8;
        s16 unkA;
        s16 unkC;
        s16 unkE;
        s16 unk10;
        s16 unk12;
    } params;

    params.window = menu->windows[2];
    params.x      = 0;
    params.y      = 0;
    params.unk6   = 2;
    params.unk8   = 3;
    params.unkA   = 2;
    params.unkC   = 1;
    params.unkE   = 2;
    params.unk10  = 0;
    params.unk12  = menu->list1->scroll;
    func_0204f200(0, &params);
    menu->list1Items = (s16 *) getKeyItemDisplayList(0);
    menu->unk9A      = menu->list1Items[menu->list0->scroll + menu->list0->cursor] + 0x1AD;
}

/* Closes the displays that func_ov006_0227f9d8 opens. */
void func_ov006_0227f9b8(void) {
    freeKeyItemDisplaySprites(0);
    closeKeyItemDisplay(0);
}

/* Makes the touch buttons of the two choices and shows the cursor on the one
 * chosen. */
void func_ov006_0227f904(struct ItemMenu *menu) {
    s32 i;

    menu->choiceButtons = createButtonGroup(0x30, menu->choice, func_ov006_0227f7e4);
    for (i = 0; i < 2; i++) {
        addRectButton(data_ov006_0229ef88[i * 4], data_ov006_0229ef88[i * 4 + 1], data_ov006_0229ef88[i * 4 + 2],
                      data_ov006_0229ef88[i * 4 + 3], 0, menu->choiceButtons);
    }
    setMainSpriteAnim(menu->choiceSprite, menu->choice + 1, -1);
}

/* Removes the touch buttons of the two choices. */
void func_ov006_0227f8dc(struct ItemMenu *menu) {
    if (menu->choiceButtons != -1) {
        closeButtonGroup(menu->choiceButtons);
        menu->choiceButtons = -1;
    }
}

/* The two choices' callback: a touch moves the cursor, and A or a touch
 * released on a button goes on to the list of the choice, the menu's state
 * 0x3F2 for the first and 0x7DA for the second. */
void func_ov006_0227f7e4(s16 button, s16 cursor, struct ButtonGroup *group) {
    s32 changed;
    struct ItemMenu *menu = ITEM_MENU;
    s32 id                = getTaskId(group);

    changed = FALSE;
    getTouchX();
    getTouchY();
    switch (button) {
        case 0:
            if (menu->choice != button) {
                menu->prevChoice = menu->choice;
                menu->choice     = button;
                changed          = TRUE;
            }
            break;
        case 1:
            if (menu->choice != button) {
                menu->prevChoice = menu->choice;
                menu->choice     = button;
                changed          = TRUE;
            }
            break;
    }
    if ((getPadPressed() & PAD_BUTTON_A) || takeButtonGroupTap(id) != 0) {
        playSound(1);
        switch (menu->choice) {
            case 0:
                changed     = TRUE;
                menu->state = 0x3F2;
                break;
            case 1:
                changed     = TRUE;
                menu->state = 0x7DA;
                break;
        }
    }
    if (changed == TRUE) {
        setMainSpriteAnim(menu->choiceSprite, menu->choice + 1, -1);
    }
}
