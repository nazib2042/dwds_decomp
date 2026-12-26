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
#include "engine/digimon/species_flags.h"
#include "engine/sprite/sprite_draw.h"
#include "engine/ui/gauge.h"
#include "m2c_macros.h"

/* What func_ov006_02290eac sets a status panel up from. */
struct DigivolvePanelParams {
    /* 0x00 */ u8 window;
    /* 0x02 */ s16 x;
    /* 0x04 */ s16 y;
    /* 0x08 */ struct Digimon *digimon;
    /* 0x0C */ u16 modes[5]; /* how each of the five stats compares */
    /* 0x16 */ u16 unk16;
    /* 0x18 */ u16 unk18;
    /* 0x1A */ s16 bg;
    /* 0x1C */ s16 tile;
    /* 0x1E */ u16 textFlags;
};

/* Updates the digivolution screen's two stat views: places their sprites and
 * redraws the labels and numbers of the views marked changed. */
void func_ov006_02291090(void) {
    struct DigivolveStatView *view;
    struct Window *window;
    struct Sprite *sprite;
    struct TextWindow *text;
    u16 *buffer;
    u8 *name;
    s32 i;

    if (DIGIVOLVE_SCREEN == NULL) {
        return;
    }
    for (i = 0; i < 2; i++) {
        view = &DIGIVOLVE_SCREEN->work->views[i];
        if (!(view->flags & 1)) {
            continue;
        }
        if (view->digimon == NULL) {
            if (view->screenFlags & PANEL_ON_SUB_SCREEN) {
                addSubSpriteFlags(view->sprite, SPRITE_HIDDEN);
                addSubSpriteFlags(view->sprite2, SPRITE_HIDDEN);
            } else {
                addMainSpriteFlags(view->sprite, SPRITE_HIDDEN);
                addMainSpriteFlags(view->sprite2, SPRITE_HIDDEN);
            }
        } else if (view->screenFlags & PANEL_ON_SUB_SCREEN) {
            clearSubSpriteFlags(view->sprite, SPRITE_HIDDEN);
            clearSubSpriteFlags(view->sprite2, SPRITE_HIDDEN);
        } else {
            clearMainSpriteFlags(view->sprite, SPRITE_HIDDEN);
            clearMainSpriteFlags(view->sprite2, SPRITE_HIDDEN);
        }
        if (view->window == 0xFF) {
            if (view->screenFlags & PANEL_ON_SUB_SCREEN) {
                sprite = getSubSprite(view->sprite);
            } else {
                sprite = getMainSprite(view->sprite);
            }
            if (sprite != NULL) {
                sprite->x = view->x * TILE_SIZE;
                sprite->y = (view->y - 1) * TILE_SIZE;
            }
            if (view->screenFlags & PANEL_ON_SUB_SCREEN) {
                sprite = getSubSprite(view->sprite2);
            } else {
                sprite = getMainSprite(view->sprite2);
            }
            if (sprite != NULL) {
                sprite->x = (view->x + 9) * TILE_SIZE;
                sprite->y = (view->y + 2) * TILE_SIZE;
            }
        } else {
            window = getWindow(view->window);
            if (view->screenFlags & PANEL_ON_SUB_SCREEN) {
                sprite = getSubSprite(view->sprite);
            } else {
                sprite = getMainSprite(view->sprite);
            }
            if (sprite != NULL) {
                sprite->x = (window->x + view->x) * TILE_SIZE;
                sprite->y = (window->y + (view->y - 1)) * TILE_SIZE;
            }
            if (view->screenFlags & PANEL_ON_SUB_SCREEN) {
                sprite = getSubSprite(view->sprite2);
            } else {
                sprite = getMainSprite(view->sprite2);
            }
            if (sprite != NULL) {
                sprite->x = (window->x + (view->x + 9)) * TILE_SIZE;
                sprite->y = (window->y + (view->y + 2)) * TILE_SIZE;
            }
        }
        if (!(view->flags & 2)) {
            continue;
        }
        view->flags &= ~2;
        func_020a8a98(view->window, view->x, view->y, 0xD, 4, 0);
        if (view->digimon == NULL) {
            redrawWindow(view->window);
            return;
        }
        if (view->screenFlags & PANEL_ON_SUB_SCREEN) {
            func_020a0b90(view->digimon->unk1A, (u16) view->sprite2);
        } else {
            func_020a0bc8(view->digimon->unk1A, (u16) view->sprite2);
        }
        func_020a4bf4(&view->numbers[0], (s16) (view->x + 2), (s16) (view->y + 2), view->window);
        func_020a4bf4(&view->numbers[1], (s16) (view->x + 9), (s16) (view->y + 2), view->window);
        if (view->texts[1].width != 0 && view->texts[1].height != 0) {
            freeWindowImage(&view->texts[1]);
            func_02030f18(&view->texts[1], 0, sizeof(struct TextWindow));
        }
        buffer = (u16 *) allocVramTransferData(6);
        formatNumber(view->digimon->level, 2, buffer, 0);
        text          = &view->texts[1];
        text->unk4    = (u16) view->unk1E;
        text->unkA    = (u16) (view->unk20 + 1);
        text->font    = 5;
        text->width   = 3;
        text->height  = 1;
        text->unk1C   = allocVramTransferData(0x60);
        text->unk20   = allocVramTransferData(6);
        text->flags   = view->screenFlags;
        func_020a6b10(text);
        func_020a5338(text, buffer, 0, 0x270F);
        func_020a5bbc(text, (s16) (view->x + 0xC), (s16) (view->y + 1), view->window);
        if (view->texts[1].width != 0 && view->texts[1].height != 0) {
            freeWindowImage(&view->texts[1]);
            func_02030f18(&view->texts[1], 0, sizeof(struct TextWindow));
        }
        name          = view->digimon->name;
        text          = &view->texts[1];
        text->unk4    = (u16) view->unk1E;
        text->unkA    = (u16) (view->unk20 + 4);
        text->font    = 1;
        text->width   = 8;
        text->height  = 2;
        text->unk1C   = allocVramTransferData(0x200);
        text->unk20   = allocVramTransferData(0x20);
        text->flags   = view->screenFlags;
        func_020a6b10(text);
        func_020a5338(text, name, 0, 0x270F);
        func_020a5bbc(text, view->x, view->y, view->window);
        if (view->texts[2].width != 0 && view->texts[2].height != 0) {
            freeWindowImage(&view->texts[2]);
            func_02030f18(&view->texts[2], 0, sizeof(struct TextWindow));
        }
        buffer = (u16 *) allocVramTransferData(0xE);
        formatNumber(view->digimon->hp, 4, buffer, 0);
        buffer[4] = 0xB;
        formatNumber(view->digimon->maxHp, 4, buffer + 5, 0);
        text          = &view->texts[2];
        text->unk4    = (u16) view->unk1E;
        text->unkA    = (u16) (view->unk20 + 0x14);
        text->font    = 4;
        text->width   = 7;
        text->height  = 1;
        text->unk1C   = allocVramTransferData(0xE0);
        text->unk20   = allocVramTransferData(0xE);
        text->flags   = view->screenFlags;
        func_020a6b10(text);
        func_020a5338(text, buffer, 0, 0x270F);
        func_020a5bbc(text, view->x, (s16) (view->y + 3), view->window);
        if (view->texts[3].width != 0 && view->texts[3].height != 0) {
            freeWindowImage(&view->texts[3]);
            func_02030f18(&view->texts[3], 0, sizeof(struct TextWindow));
        }
        buffer = (u16 *) allocVramTransferData(0xE);
        formatNumber(view->digimon->mp, 4, buffer, 0);
        buffer[4] = 0xB;
        formatNumber(view->digimon->maxMp, 4, buffer + 5, 0);
        text          = &view->texts[3];
        text->unk4    = (u16) view->unk1E;
        text->unkA    = (u16) (view->unk20 + 0x1F);
        text->font    = 4;
        text->width   = 7;
        text->height  = 1;
        text->unk1C   = allocVramTransferData(0xE0);
        text->unk20   = allocVramTransferData(0xE);
        text->flags   = view->screenFlags;
        func_020a6b10(text);
        func_020a5338(text, buffer, 0, 0x270F);
        func_020a5bbc(text, (s16) (view->x + 7), (s16) (view->y + 3), view->window);
    }
}

/* Shows one of the digivolution screen's status panels from params. */
void func_ov006_02290eac(s32 index, struct DigivolvePanelParams *params) {
    struct DigivolvePanel *panel;
    struct Window *window;

    if (DIGIVOLVE_SCREEN == NULL) {
        return;
    }
    panel = &DIGIVOLVE_SCREEN->work->panels[index];
    if (panel->flags & 1) {
        return;
    }
    panel->window                 = params->window;
    panel->flags                  = 3;
    panel->x                      = params->x;
    panel->y                      = params->y;
    panel->digimon                = params->digimon;
    panel->modes[0]               = params->modes[0];
    panel->modes[1]               = params->modes[1];
    panel->modes[2]               = params->modes[2];
    panel->modes[3]               = params->modes[3];
    panel->modes[4]               = params->modes[4];
    ((u16 *) &panel->unk1C)[0]    = params->unk16;
    ((u16 *) &panel->unk1C)[1]    = params->unk18;
    panel->bg                     = params->bg;
    panel->tile                   = params->tile;
    panel->textFlags              = params->textFlags;
    *(s16 *) panel->unk26         = 0x29;
    func_02030f18(&panel->texts[0], 0, sizeof(struct TextWindow));
    func_02030f18(&panel->texts[1], 0, sizeof(struct TextWindow));
    func_02030f18(&panel->texts[2], 0, sizeof(struct TextWindow));
    func_02030f18(&panel->texts[3], 0, sizeof(struct TextWindow));
    func_02030f18(&panel->texts[4], 0, sizeof(struct TextWindow));
    window = getWindow(panel->window);
    if (panel->textFlags & 1) {
        panel->sprite = createSubSprite(0x3C0, (s16) ((window->x + panel->x) * 8), (s16) ((window->y + panel->y) * 8),
                                       ((u16 *) &panel->unk1C)[0], 0);
        setSubSpriteBgPriority(panel->sprite, ((u16 *) &panel->unk1C)[1]);
        addSubSpriteFlags(panel->sprite, 0x10);
        return;
    }
    panel->sprite = createMainSprite(0x3C0, (s16) ((window->x + panel->x) * 8), (s16) ((window->y + panel->y) * 8),
                                     ((u16 *) &panel->unk1C)[0], 0);
    setMainSpriteBgPriority(panel->sprite, ((u16 *) &panel->unk1C)[1]);
    addMainSpriteFlags(panel->sprite, 0x10);
}

/* Redraws the window of one of the digivolution screen's status panels. */
void func_ov006_02290d38(s16 index) {
    struct DigivolvePanel *panel;

    if (DIGIVOLVE_SCREEN == NULL) {
        return;
    }
    panel = &DIGIVOLVE_SCREEN->work->panels[index];
    if (!(panel->flags & 1)) {
        return;
    }
    func_020a8a98(panel->window, panel->x, panel->y, 9, 0xA, 0);
    redrawWindow(panel->window);
    if (panel->texts[0].width != 0 && panel->texts[0].height != 0) {
        freeWindowImage(&panel->texts[0]);
        func_02030f18(&panel->texts[0], 0, sizeof(struct TextWindow));
    }
    if (panel->texts[1].width != 0 && panel->texts[1].height != 0) {
        freeWindowImage(&panel->texts[1]);
        func_02030f18(&panel->texts[1], 0, sizeof(struct TextWindow));
    }
    if (panel->texts[2].width != 0 && panel->texts[2].height != 0) {
        freeWindowImage(&panel->texts[2]);
        func_02030f18(&panel->texts[2], 0, sizeof(struct TextWindow));
    }
    if (panel->texts[3].width != 0 && panel->texts[3].height != 0) {
        freeWindowImage(&panel->texts[3]);
        func_02030f18(&panel->texts[3], 0, sizeof(struct TextWindow));
    }
    if (panel->texts[4].width != 0 && panel->texts[4].height != 0) {
        freeWindowImage(&panel->texts[4]);
        func_02030f18(&panel->texts[4], 0, sizeof(struct TextWindow));
    }
    func_02030f18(panel, 0, sizeof(struct DigivolvePanel));
}

/* Frees the sprite of one of the digivolution screen's two status panels. */
void func_ov006_02290ccc(s16 index) {
    struct DigivolvePanel *panel;

    if (DIGIVOLVE_SCREEN == NULL) {
        return;
    }
    panel = &DIGIVOLVE_SCREEN->work->panels[index];
    if (!(panel->flags & 1)) {
        return;
    }
    if (panel->textFlags & 1) {
        freeSubSprite(panel->sprite);
    } else {
        freeMainSprite(panel->sprite);
    }
}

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
