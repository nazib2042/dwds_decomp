#include "menus/digimon/learn_trait_menu_open.h"
#include "battle/characters/chr.h"
#include "battle/characters/chr_system.h"
#include "engine/bg/bg_affine.h"
#include "engine/data.h"
#include "engine/libs.h"
#include "engine/sprite/sprite.h"
#include "engine/sprite/sprite_create.h"
#include "engine/system/display.h"
#include "engine/system/display_modes.h"
#include "engine/system/system.h"
#include "engine/text/font.h"
#include "engine/text/print_text.h"
#include "engine/text/text_banks.h"
#include "engine/text/text_object.h"
#include "engine/text/window_text.h"
#include "engine/ui/buttons.h"
#include "engine/window/window.h"
#include "engine/window/window_draw.h"
#include "menus/digimon/data.h"
#include "menus/digimon/learn_trait_menu.h"
#include "menus/widgets/menu_displays.h"

/* Draws the two stat panels of the digivolution screen: each panel's sprite on
 * its window and, when the panel is marked for redrawing, its Digimon's five
 * stats as text windows. */
void func_ov006_022905dc(void) {
    struct DigivolvePanel *panel;
    struct Window *window;
    struct Sprite *sprite;
    struct TextWindow *text;
    u16 *buffer;
    s32 i;

    if (DIGIVOLVE_SCREEN == NULL) {
        return;
    }
    for (i = 0; i < 2; i++) {
        panel = &DIGIVOLVE_SCREEN->work->panels[i];
        if ((panel->flags & 1) == 0) {
            continue;
        }
        if (panel->digimon == NULL) {
            if ((panel->textFlags & 1) != 0) {
                addSubSpriteFlags(panel->sprite, 0x10);
            } else {
                addMainSpriteFlags(panel->sprite, 0x10);
            }
        } else if ((panel->textFlags & 1) != 0) {
            clearSubSpriteFlags(panel->sprite, 0x10);
        } else {
            clearMainSpriteFlags(panel->sprite, 0x10);
        }
        if (panel->window == 0xFF) {
            if ((panel->textFlags & 1) != 0) {
                sprite = getSubSprite(panel->sprite);
            } else {
                sprite = getMainSprite(panel->sprite);
            }
            if (sprite != NULL) {
                sprite->x = panel->x * 8;
                sprite->y = panel->y * 8;
            }
        } else {
            window = getWindow(panel->window);
            if ((panel->textFlags & 1) != 0) {
                sprite = getSubSprite(panel->sprite);
            } else {
                sprite = getMainSprite(panel->sprite);
            }
            if (sprite != NULL) {
                sprite->x = (window->x + panel->x) * 8;
                sprite->y = (window->y + panel->y) * 8;
            }
        }
        if ((panel->flags & 2) == 0) {
            continue;
        }
        panel->flags &= ~2;
        func_020a8a98(panel->window, panel->x, panel->y, 9, 10, 0);
        if (panel->digimon == NULL) {
            redrawWindow(panel->window);
            return;
        }
        func_ov006_02290354(panel->modes[0]);
        if (panel->texts[0].width != 0 && panel->texts[0].height != 0) {
            freeWindowImage(&panel->texts[0]);
            func_02030f18(&panel->texts[0], 0, sizeof(struct TextWindow));
        }
        buffer = (u16 *) allocVramTransferData(8);
        formatNumber(panel->digimon->unk48, 3, buffer, 0);
        text         = &panel->texts[0];
        text->unk4   = panel->bg;
        text->unkA   = panel->tile + 1;
        text->font   = 2;
        text->width  = 3;
        text->height = 2;
        text->unk1C  = allocVramTransferData(0xC0);
        text->unk20  = allocVramTransferData(0xC);
        text->flags  = panel->textFlags;
        func_020a6b10(text);
        func_020a5338(text, buffer, 0, 9999);
        func_020a5bbc(text, (s16) (panel->x + 5), panel->y, panel->window);
        func_ov006_02290300(panel->modes[0]);
        func_ov006_02290354(panel->modes[1]);
        if (panel->texts[1].width != 0 && panel->texts[1].height != 0) {
            freeWindowImage(&panel->texts[1]);
            func_02030f18(&panel->texts[1], 0, sizeof(struct TextWindow));
        }
        buffer = (u16 *) allocVramTransferData(8);
        formatNumber(panel->digimon->unk4A, 3, buffer, 0);
        text         = &panel->texts[1];
        text->unk4   = panel->bg;
        text->unkA   = panel->tile + 7;
        text->font   = 2;
        text->width  = 3;
        text->height = 2;
        text->unk1C  = allocVramTransferData(0xC0);
        text->unk20  = allocVramTransferData(0xC);
        text->flags  = panel->textFlags;
        func_020a6b10(text);
        func_020a5338(text, buffer, 0, 9999);
        func_020a5bbc(text, (s16) (panel->x + 5), (s16) (panel->y + 2), panel->window);
        func_ov006_02290300(panel->modes[1]);
        func_ov006_02290354(panel->modes[2]);
        if (panel->texts[2].width != 0 && panel->texts[2].height != 0) {
            freeWindowImage(&panel->texts[2]);
            func_02030f18(&panel->texts[2], 0, sizeof(struct TextWindow));
        }
        buffer = (u16 *) allocVramTransferData(8);
        formatNumber(panel->digimon->unk4C, 3, buffer, 0);
        text         = &panel->texts[2];
        text->unk4   = panel->bg;
        text->unkA   = panel->tile + 13;
        text->font   = 2;
        text->width  = 3;
        text->height = 2;
        text->unk1C  = allocVramTransferData(0xC0);
        text->unk20  = allocVramTransferData(0xC);
        text->flags  = panel->textFlags;
        func_020a6b10(text);
        func_020a5338(text, buffer, 0, 9999);
        func_020a5bbc(text, (s16) (panel->x + 5), (s16) (panel->y + 4), panel->window);
        func_ov006_02290300(panel->modes[2]);
        func_ov006_02290354(panel->modes[3]);
        if (panel->texts[3].width != 0 && panel->texts[3].height != 0) {
            freeWindowImage(&panel->texts[3]);
            func_02030f18(&panel->texts[3], 0, sizeof(struct TextWindow));
        }
        buffer = (u16 *) allocVramTransferData(8);
        formatNumber(panel->digimon->unk4E, 3, buffer, 0);
        text         = &panel->texts[3];
        text->unk4   = panel->bg;
        text->unkA   = panel->tile + 19;
        text->font   = 2;
        text->width  = 3;
        text->height = 2;
        text->unk1C  = allocVramTransferData(0xC0);
        text->unk20  = allocVramTransferData(0xC);
        text->flags  = panel->textFlags;
        func_020a6b10(text);
        func_020a5338(text, buffer, 0, 9999);
        func_020a5bbc(text, (s16) (panel->x + 5), (s16) (panel->y + 6), panel->window);
        func_ov006_02290300(panel->modes[3]);
        func_ov006_02290354(panel->modes[4]);
        if (panel->texts[4].width != 0 && panel->texts[4].height != 0) {
            freeWindowImage(&panel->texts[4]);
            func_02030f18(&panel->texts[4], 0, sizeof(struct TextWindow));
        }
        buffer = (u16 *) allocVramTransferData(8);
        formatNumber(panel->digimon->maxLevel, 3, buffer, 0);
        text         = &panel->texts[4];
        text->unk4   = panel->bg;
        text->unkA   = panel->tile + 25;
        text->font   = 2;
        text->width  = 3;
        text->height = 2;
        text->unk1C  = allocVramTransferData(0xC0);
        text->unk20  = allocVramTransferData(0xC);
        text->flags  = panel->textFlags;
        func_020a6b10(text);
        func_020a5338(text, buffer, 0, 9999);
        func_020a5bbc(text, (s16) (panel->x + 5), (s16) (panel->y + 8), panel->window);
        func_ov006_02290300(panel->modes[4]);
    }
}

/* Marks both screens' m_win00 window frames as not loaded. */
void func_ov006_022905bc(void) {
    MAIN_WINDOW_FRAME00_SLOT = -1;
    SUB_WINDOW_FRAME00_SLOT  = -1;
}

/* Loads the window frame of /dat/bg/m_win00 (entry 6 of data_0213537c) into
 * the given graphics slot of the main screen, unloading the one loaded
 * before, as main's loadMainWindowFrameInSlot loads m_win (entry 0x60). */
s32 loadMainWindowFrame00InSlot(s8 slot, s32 palette) {
    s32 *files = func_0204871c(6);

    if (MAIN_WINDOW_FRAME00_SLOT != -1) {
        unloadMainWindowFrame00();
    }
    MAIN_WINDOW_FRAME00_SLOT = slot;
    return func_020aa2c0(files, slot, -1, palette);
}

/* The same for the sub screen, as main's loadSubWindowFrameInSlot. */
s32 loadSubWindowFrame00InSlot(s8 slot, s32 palette) {
    s32 *files = func_0204871c(6);

    if (SUB_WINDOW_FRAME00_SLOT != -1) {
        unloadSubWindowFrame00();
    }
    SUB_WINDOW_FRAME00_SLOT = slot;
    return func_020aa29c(files, slot, -1, palette);
}

/* Unloads the main screen's m_win00 window frame, if one is loaded. */
void unloadMainWindowFrame00(void) {
    if (MAIN_WINDOW_FRAME00_SLOT == -1) {
        return;
    }
    func_020a9610(MAIN_WINDOW_FRAME00_SLOT);
    MAIN_WINDOW_FRAME00_SLOT = -1;
}

/* Unloads the sub screen's m_win00 window frame, if one is loaded. */
void unloadSubWindowFrame00(void) {
    if (SUB_WINDOW_FRAME00_SLOT == -1) {
        return;
    }
    func_020a9610(SUB_WINDOW_FRAME00_SLOT);
    SUB_WINDOW_FRAME00_SLOT = -1;
}

/* Makes one of the digivolution screen's windows from data_ov006_0229f288's
 * entry index, on the sub screen when flags has bit 0 set, at (x, y); returns
 * the window, or 0xFF when the screen's m_win00 frame is not loaded. */
u8 func_ov006_022903a8(s32 index, s32 flags, s16 x, s16 y) {
    struct WindowParams params;

    if ((flags & 1) != 0) {
        if (SUB_WINDOW_FRAME00_SLOT == -1) {
            return 0xFF;
        }
    } else if (MAIN_WINDOW_FRAME00_SLOT == -1) {
        return 0xFF;
    }
    params.flags    = (u16) flags;
    params.x        = x;
    params.y        = y;
    params.gfxSlot  = (flags & 1) != 0 ? SUB_WINDOW_FRAME00_SLOT : MAIN_WINDOW_FRAME00_SLOT;
    params.unk8     = data_ov006_0229f288[index * 4 + 0];
    params.unkA     = data_ov006_0229f288[index * 4 + 1];
    params.width    = data_ov006_0229f288[index * 4 + 2];
    params.height   = data_ov006_0229f288[index * 4 + 3];
    params.unk10    = 0;
    params.unk12    = 0;
    params.unk14    = 0xFFFF;
    params.unk16    = 0xFFFF;
    params.unk18    = 0xFFFF;
    params.callback = NULL;
    return func_020a91c4(&params);
}

/* Sets the text drawing flag of a mode in data_021e33cc: 0x80 for 0 and any
 * other, 0x20 for 1, 0x400 for 2. func_ov006_02290300 clears it. */
void func_ov006_02290354(s32 mode) {
    switch (mode) {
        case 0:
            func_020a5848();
            break;
        case 1:
            func_020a58a8();
            break;
        case 2:
            func_020a5818();
            break;
        default:
            func_020a5848();
            break;
    }
}

/* Clears the flag func_ov006_02290354 sets for the mode. */
void func_ov006_02290300(s32 mode) {
    switch (mode) {
        case 0:
            func_020a5830();
            break;
        case 1:
            func_020a5890();
            break;
        case 2:
            func_020a5800();
            break;
        default:
            func_020a5830();
            break;
    }
}

/* Opens the menu where the Digimon learns trait id in place of one of the
 * four of its unk22, or gives it up. */
void openLearnTraitMenu(struct Digimon *digimon, s16 id) {
    struct LearnTraitMenu *menu;

    func_020a3454(9);
    initSubBattleChrs(0x200);
    menu             = createTask(tickLearnTraitMenu, 0x11A);
    LEARN_TRAIT_MENU = menu;
    menu->task.onEnd = onLearnTraitMenuEnd;
    menu->digimon    = digimon;
    menu->id         = id;
    menu->state      = 0;

    menu->graphics = heapAlloc(sizeof(struct LearnTraitGraphics), 4);
    func_02030f18(menu->graphics, 0, sizeof(struct LearnTraitGraphics));
    menu->list = heapAlloc(sizeof(struct ScrollList), 4);
    CLEAR(menu->list, sizeof(struct ScrollList));

    menu->windows[0] = 0xFF;
    menu->windows[1] = 0xFF;
    menu->windows[2] = 0xFF;
    menu->windows[3] = 0xFF;
    menu->windows[4] = 0xFF;
    menu->windows[5] = 0xFF;
    menu->unk40      = 0;
    loadLearnTraitMenuBgs(menu);
    loadLearnTraitMenuFonts();
}

/* The trait learning menu's onEnd: closeLearnTraitMenu frees it instead. */
void onLearnTraitMenuEnd(void) {}

/* Closes the trait learning menu, once its task is done. */
void closeLearnTraitMenu(struct LearnTraitMenu *menu) {
    closeBackButton();
    func_ov006_0228eb90(menu);
    func_ov006_0228ea88(menu);
    removeAllSubBattleChrs();
    endBattleChrs();
    freeMainSprites();
    freeSubSprites();
    if (menu->windows[0] != 0xFF) {
        closeWindow(menu->windows[0]);
        menu->windows[0] = 0xFF;
    }
    if (menu->windows[1] != 0xFF) {
        closeWindow(menu->windows[1]);
        menu->windows[1] = 0xFF;
    }
    if (menu->windows[3] != 0xFF) {
        closeWindow(menu->windows[3]);
        menu->windows[3] = 0xFF;
    }
    if (menu->windows[4] != 0xFF) {
        closeWindow(menu->windows[4]);
        menu->windows[4] = 0xFF;
    }
    if (menu->windows[5] != 0xFF) {
        closeWindow(menu->windows[5]);
        menu->windows[5] = 0xFF;
    }
    freeLearnTraitMenuBgs(menu);
    unloadLearnTraitMenuFonts();
    heapFree(menu->graphics);
    heapFree(menu->list);
    func_ov006_0228eda0();
    freeTextBank();
}

/* Whether the trait learning menu has closed. */
u8 isLearnTraitMenuClosed(void) {
    return LEARN_TRAIT_MENU == NULL;
}
