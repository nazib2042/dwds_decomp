#include "menus/widgets/icon_display.h"
#include "engine/data.h"
#include "engine/digimon/species_flags.h"
#include "engine/libs.h"
#include "engine/sprite/sprite.h"
#include "engine/sprite/sprite_create.h"
#include "engine/system/display.h"
#include "engine/text/print_text.h"
#include "engine/text/text_banks.h"
#include "engine/text/text_object.h"
#include "engine/text/window_text.h"
#include "engine/ui/gauge.h"
#include "engine/window/window.h"
#include "engine/window/window_draw.h"
#include "menus/widgets/item_menu_panel.h"
#include "menus/widgets/text_list.h"
#include "types.h"

/* Redraws the item menu's panels: places their sprites, then, for each
 * changed panel, redraws its numbers, name, HP and MP images. */
void redrawItemMenuPanels(void) {
    struct Window *window;
    struct WindowImage *image;
    struct ItemMenuPanelView *panel;
    struct Sprite *sprite;
    u16 *buffer;
    u8 *name;
    s32 i;

    for (i = 0; i < PANEL_COUNT; i++) {
        panel = (struct ItemMenuPanelView *) &ITEM_MENU_PANELS[i];
        if (!(panel->flags & PANEL_IN_USE)) {
            continue;
        }
        if (panel->digimon == NULL) {
            if (panel->screenFlags & PANEL_ON_SUB_SCREEN) {
                addSubSpriteFlags(panel->sprite, 0x10);
                addSubSpriteFlags(panel->sprite2, 0x10);
            } else {
                addMainSpriteFlags(panel->sprite, 0x10);
                addMainSpriteFlags(panel->sprite2, 0x10);
            }
        } else if (panel->screenFlags & PANEL_ON_SUB_SCREEN) {
            clearSubSpriteFlags(panel->sprite, 0x10);
            clearSubSpriteFlags(panel->sprite2, 0x10);
        } else {
            clearMainSpriteFlags(panel->sprite, 0x10);
            clearMainSpriteFlags(panel->sprite2, 0x10);
        }
        if (panel->window == 0xFF) {
            if (panel->screenFlags & PANEL_ON_SUB_SCREEN) {
                sprite = getSubSprite(panel->sprite);
            } else {
                sprite = getMainSprite(panel->sprite);
            }
            if (sprite != NULL) {
                sprite->x = panel->x * TILE_SIZE;
                sprite->y = (panel->y + 1) * TILE_SIZE;
            }
            if (panel->screenFlags & PANEL_ON_SUB_SCREEN) {
                sprite = getSubSprite(panel->sprite2);
            } else {
                sprite = getMainSprite(panel->sprite2);
            }
            if (sprite != NULL) {
                sprite->x = panel->x * TILE_SIZE;
                sprite->y = (panel->y + 6) * TILE_SIZE;
            }
        } else {
            window = getWindow(panel->window);
            if (panel->screenFlags & PANEL_ON_SUB_SCREEN) {
                sprite = getSubSprite(panel->sprite);
            } else {
                sprite = getMainSprite(panel->sprite);
            }
            if (sprite != NULL) {
                sprite->x = (window->x + panel->x) * TILE_SIZE;
                sprite->y = (window->y + (panel->y + 1)) * TILE_SIZE;
            }
            if (panel->screenFlags & PANEL_ON_SUB_SCREEN) {
                sprite = getSubSprite(panel->sprite2);
            } else {
                sprite = getMainSprite(panel->sprite2);
            }
            if (sprite != NULL) {
                sprite->x = (window->x + panel->x) * TILE_SIZE;
                sprite->y = (window->y + (panel->y + 6)) * TILE_SIZE;
            }
        }
        if (!(panel->flags & PANEL_CHANGED)) {
            continue;
        }
        panel->flags &= ~PANEL_CHANGED;
        fillWindowMap24(panel->window, panel->x, 0, 8, window->height, 0);
        if (panel->digimon == NULL) {
            redrawWindow(panel->window);
            return;
        }
        if (panel->screenFlags & PANEL_ON_SUB_SCREEN) {
            setSubDigimonIconAnim(panel->digimon->unk1A, (u16) panel->sprite2);
        } else {
            setMainDigimonIconAnim(panel->digimon->unk1A, (u16) panel->sprite2);
        }
        drawNumberInWindow(&panel->numbers[0], (s16) (panel->x + 4), (s16) (panel->y + 3), panel->window);
        drawNumberInWindow(&panel->numbers[1], (s16) (panel->x + 4), (s16) (panel->y + 5), panel->window);
        if (panel->images[0].width != 0 && panel->images[0].height != 0) {
            freeWindowImage(&panel->images[0]);
            memset(&panel->images[0], 0, sizeof(struct WindowImage));
        }
        name          = panel->digimon->name;
        image         = &panel->images[0];
        image->bg     = panel->numberX;
        image->tiles  = panel->numberY + 1;
        image->file   = 1;
        image->width  = 8;
        image->height = 2;
        image->pixels = allocVramTransferData(0x200);
        image->map    = allocVramTransferData(0x20);
        image->flags  = panel->screenFlags;
        initTextCanvas(image);
        printTextToCanvas(image, name, 0, 0x270F);
        drawWindowPictureBg2(image, panel->x, panel->y, panel->window);
        if (panel->images[1].width != 0 && panel->images[1].height != 0) {
            freeWindowImage(&panel->images[1]);
            memset(&panel->images[1], 0, sizeof(struct WindowImage));
        }
        buffer = (u16 *) allocVramTransferData(0x14);
        formatNumber(panel->digimon->hp, 4, buffer, 0);
        buffer[4] = 0xB;
        formatNumber(panel->digimon->maxHp, 4, buffer + 5, 0);
        image         = &panel->images[1];
        image->bg     = panel->numberX;
        image->tiles  = panel->numberY + 0x11;
        image->file   = 4;
        image->width  = 7;
        image->height = 1;
        image->pixels = allocVramTransferData(0xE0);
        image->map    = allocVramTransferData(0xE);
        image->flags  = panel->screenFlags;
        initTextCanvas(image);
        printTextToCanvas(image, buffer, 0, 0x270F);
        drawWindowPictureBg2(image, (s16) (panel->x + 2), (s16) (panel->y + 4), panel->window);
        if (panel->images[2].width != 0 && panel->images[2].height != 0) {
            freeWindowImage(&panel->images[2]);
            memset(&panel->images[2], 0, sizeof(struct WindowImage));
        }
        buffer = (u16 *) allocVramTransferData(0x14);
        formatNumber(panel->digimon->mp, 4, buffer, 0);
        buffer[4] = 0xB;
        formatNumber(panel->digimon->maxMp, 4, buffer + 5, 0);
        image         = &panel->images[2];
        image->bg     = panel->numberX;
        image->tiles  = panel->numberY + 0x18;
        image->file   = 4;
        image->width  = 7;
        image->height = 1;
        image->pixels = allocVramTransferData(0xE0);
        image->map    = allocVramTransferData(0xE);
        image->flags  = panel->screenFlags;
        initTextCanvas(image);
        printTextToCanvas(image, buffer, 0, 0x270F);
        drawWindowPictureBg2(image, (s16) (panel->x + 2), (s16) (panel->y + 6), panel->window);
    }
}

/* Opens the icon display with text, an optional count image (count -1 for
 * none) and, when spriteKind is not 0xFFFF, its sprite. */
/* match depends on shownText being a local read before the image fields and
 * on checking ICON_DISPLAY.flags while marking the display in use through
 * display->flags: they give the original's reloads and registers. */
void openIconDisplay(u8 window, s16 bg, s16 y, u16 screenFlags, s16 tiles, u16 spriteKind, u16 palette, u16 *text, s16 count) {
    struct IconDisplayView *display = (struct IconDisplayView *) &ICON_DISPLAY;
    struct WindowImage *image;
    struct Window *win;
    u16 *buffer;
    u16 *shownText;
    s32 width;

    if (ICON_DISPLAY.flags & PANEL_IN_USE) {
        return;
    }
    if (text == NULL) {
        return;
    }
    display->flags |= PANEL_IN_USE;
    width = 0;
    if (count != -1) {
        buffer    = (u16 *) allocVramTransferData(8);
        buffer[0] = 0x67;
        formatNumber(count, 3, buffer + 1, 0);
        width = findTextTerminator(buffer);
    }
    display->window      = window;
    display->y           = y;
    win                  = getWindow(window);
    display->x           = (win->width - (width + 0xf)) / 2;
    display->bg          = bg;
    display->tiles       = tiles;
    display->screenFlags = screenFlags;
    display->unk16       = (s16) ((width + 0xb) * 2);
    display->sprite      = -1;
    display->palette     = palette;
    if (spriteKind != 0xFFFF) {
        if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
            display->sprite = createSubSprite(spriteKind, (s16) ((win->x + (display->x - 2)) * 8),
                                              (s16) ((win->y + display->y) * 8), display->palette, 0);
        } else {
            display->sprite = createMainSprite(spriteKind, (s16) ((win->x + (display->x - 2)) * 8),
                                               (s16) ((win->y + display->y) * 8), display->palette, 0);
        }
    }
    display->text  = text;
    display->count = count;
    memset(&display->images[0], 0, sizeof(struct WindowImage));
    memset(&display->images[1], 0, sizeof(struct WindowImage));
    setTextFlag80();
    if (display->images[0].width != 0 && display->images[0].height != 0) {
        freeWindowImage(&display->images[0]);
        memset(&display->images[0], 0, sizeof(struct WindowImage));
    }
    image         = &display->images[0];
    shownText     = display->text;
    image->bg     = display->bg;
    image->tiles  = display->tiles + 1;
    image->file   = 2;
    image->width  = 0xB;
    image->height = 2;
    image->pixels = allocVramTransferData(0x2C0);
    image->map    = allocVramTransferData(0x2C);
    image->flags  = display->screenFlags;
    initTextCanvas(image);
    printTextToCanvas(image, shownText, 0, 0x270F);
    drawWindowPictureBg2(image, display->x, display->y, display->window);
    if (count != -1) {
        if (display->images[1].width != 0 && display->images[1].height != 0) {
            freeWindowImage(&display->images[1]);
            memset(&display->images[1], 0, sizeof(struct WindowImage));
        }
        image         = &display->images[1];
        image->bg     = display->bg;
        image->tiles  = display->tiles + 0x17;
        image->file   = 2;
        image->width  = width;
        image->height = 2;
        image->pixels = allocVramTransferData(width * 0x40);
        image->map    = allocVramTransferData(width * 4);
        image->flags  = display->screenFlags | 2;
        initTextCanvas(image);
        printTextToCanvas(image, buffer, 0, 0x270F);
        drawWindowPictureBg2(image, (s16) (display->x + 0xF), display->y, display->window);
    }
    clearTextFlag80();
}

/* Sets up the icon display's text and optional count, centers it in its
 * window and draws its images. */
/* match depends on reading display->text into shownText before the image
 * fields are filled. */
void setIconDisplayText(u16 *text, s16 count) {
    struct IconDisplayView *display = (struct IconDisplayView *) &ICON_DISPLAY;
    struct WindowImage *image;
    struct Window *window;
    u16 *buffer;
    u16 *shownText;
    s32 width;

    if (!(display->flags & PANEL_IN_USE)) {
        return;
    }
    if (text != NULL) {
        display->text = text;
    }
    width          = 0;
    display->count = 0;
    if (count != -1) {
        buffer    = (u16 *) allocVramTransferData(8);
        buffer[0] = 0x67;
        formatNumber(count, 3, buffer + 1, 0);
        width          = findTextTerminator(buffer);
        display->count = count;
    }
    window     = getWindow(display->window);
    display->x = (window->width - (width + 0xF)) / 2;
    setTextFlag80();
    if (display->images[0].width != 0 && display->images[0].height != 0) {
        freeWindowImage(&display->images[0]);
        memset(&display->images[0], 0, sizeof(struct WindowImage));
    }
    image         = &display->images[0];
    shownText     = display->text;
    image->bg     = display->bg;
    image->tiles  = display->tiles + 1;
    image->file   = 2;
    image->width  = 0xB;
    image->height = 2;
    image->pixels = allocVramTransferData(0x2C0);
    image->map    = allocVramTransferData(0x2C);
    image->flags  = display->screenFlags;
    initTextCanvas(image);
    printTextToCanvas(image, shownText, 0, 0x270F);
    drawWindowPictureBg2(image, display->x, display->y, display->window);
    if (count != -1) {
        if (display->images[1].width != 0 && display->images[1].height != 0) {
            freeWindowImage(&display->images[1]);
            memset(&display->images[1], 0, sizeof(struct WindowImage));
        }
        image         = &display->images[1];
        image->bg     = display->bg;
        image->tiles  = display->tiles + 0x17;
        image->file   = 2;
        image->width  = width;
        image->height = 2;
        image->pixels = allocVramTransferData(width * 0x40);
        image->map    = allocVramTransferData(width * 4);
        image->flags  = display->screenFlags | 2;
        initTextCanvas(image);
        printTextToCanvas(image, buffer, 0, 0x270F);
        drawWindowPictureBg2(image, (s16) (display->x + 0xF), display->y, display->window);
    }
    clearTextFlag80();
}

/* Places the icon display's sprite at its place in its window, a tile to the
 * left of it. */
void placeIconDisplaySprite(void) {
    struct IconDisplay *display = &ICON_DISPLAY;
    struct Window *window;
    struct Sprite *sprite;

    if (!(display->flags & PANEL_IN_USE)) {
        return;
    }
    window = getWindow(display->window);
    if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
        sprite = getSubSprite(display->sprite);
    } else {
        sprite = getMainSprite(display->sprite);
    }
    if (sprite == NULL) {
        return;
    }
    sprite->x = (window->x + (display->x - 2)) * TILE_SIZE;
    sprite->y = (window->y + display->y) * TILE_SIZE;
}

/* Frees the icon display's sprite, clears its window and frees its images. */
void closeIconDisplay(void) {
    struct IconDisplay *display = &ICON_DISPLAY;
    struct Window *window;

    if (!(display->flags & PANEL_IN_USE)) {
        return;
    }
    if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
        if (display->sprite != -1) {
            freeSubSprite(display->sprite);
        }
    } else if (display->sprite != -1) {
        freeMainSprite(display->sprite);
    }
    window = getWindow(display->window);
    fillWindowMap24(display->window, 0, 0, window->width, window->height, 0);
    if (display->images[0].width != 0 && display->images[0].height != 0) {
        freeWindowImage(&display->images[0]);
        memset(&display->images[0], 0, sizeof(struct WindowImage));
    }
    if (display->unkE != -1 && display->images[1].width != 0 && display->images[1].height != 0) {
        freeWindowImage(&display->images[1]);
        memset(&display->images[1], 0, sizeof(struct WindowImage));
    }
    memset(display, 0, sizeof(struct IconDisplay));
}
