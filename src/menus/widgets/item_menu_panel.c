#include "menus/widgets/item_menu_panel.h"
#include "engine/data.h"
#include "engine/digimon/species_flags.h"
#include "engine/libs.h"
#include "engine/sprite/sprite.h"
#include "engine/sprite/sprite_create.h"
#include "engine/sprite/sprite_draw.h"
#include "engine/system/display.h"
#include "engine/text/print_text.h"
#include "engine/text/text_args.h"
#include "engine/text/text_object.h"
#include "engine/text/window_text.h"
#include "engine/window/window.h"
#include "engine/window/window_draw.h"
#include "menus/widgets/item_displays.h"
#include "menus/widgets/text_list.h"

/* Redraws the key item display: places its sprites, then, when it changed,
 * redraws its list or its image. */
void redrawKeyItemDisplay(void) {
    /* match depends on the declaration order: count and window before the
     * display give the original's registers. */
    s32 count;
    struct Window *window;
    struct KeyItemDisplayView *display = (struct KeyItemDisplayView *) &KEY_ITEM_DISPLAY[0];
    struct Sprite *sprite;
    struct WindowImage *image;
    u16 *text;
    s32 width;
    s32 i;

    if (!(display->flags & PANEL_IN_USE)) {
        return;
    }
    /* match depends on initializing count to 6 before the test: it gives the
     * original's conditional move. */
    count = 6;
    if (display->count < count) {
        count = display->count;
    }
    if (display->window == 0xFF) {
        if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
            for (i = 0; i < count; i++) {
                sprite = getSubSprite(display->sprites[i]);
                if (sprite != NULL) {
                    sprite->x = (display->x + 2) * TILE_SIZE;
                    sprite->y = (display->y + 1 + i * 2) * TILE_SIZE;
                }
            }
        } else {
            for (i = 0; i < count; i++) {
                sprite = getMainSprite(display->sprites[i]);
                if (sprite != NULL) {
                    sprite->x = (display->x + 2) * TILE_SIZE;
                    sprite->y = (display->y + 1 + i * 2) * TILE_SIZE;
                }
            }
        }
    } else {
        window = getWindow(display->window);
        if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
            for (i = 0; i < count; i++) {
                sprite = getSubSprite(display->sprites[i]);
                if (sprite != NULL) {
                    sprite->x = (window->x + (display->x + 2)) * TILE_SIZE;
                    sprite->y = (window->y + (display->y + 1 + i * 2)) * TILE_SIZE;
                }
            }
        } else {
            for (i = 0; i < count; i++) {
                sprite = getMainSprite(display->sprites[i]);
                if (sprite != NULL) {
                    sprite->x = (window->x + (display->x + 2)) * TILE_SIZE;
                    sprite->y = (window->y + (display->y + 1 + i * 2)) * TILE_SIZE;
                }
            }
        }
    }
    if (!(display->flags & PANEL_CHANGED)) {
        return;
    }
    display->flags &= ~PANEL_CHANGED;
    fillWindowMap24(display->window, 0, 0, window->width, window->height, 0);
    if (count > 0) {
        setTextListPos(display->textList, display->unk52);
        redrawTextList(display->textList);
        return;
    }
    setTextFlag80();
    if (display->image.width != 0 && display->image.height != 0) {
        freeWindowImage(&display->image);
        memset(&display->image, 0, sizeof(struct WindowImage));
    }
    text          = getMenuHelpText(0x16);
    width         = findTextTerminator(text);
    image         = &display->image;
    image->bg     = display->imageBg;
    image->tiles  = display->imageTiles + 1;
    image->file   = 2;
    image->width  = width;
    image->height = 2;
    image->pixels = allocVramTransferData(width * 0x40);
    image->map    = allocVramTransferData(width * 4);
    image->flags  = display->screenFlags;
    initTextCanvas(image);
    printTextToCanvas(image, text, 0, 0x270F);
    drawWindowPictureBg2(image, (s16) ((window->width - width) / 2), 5, display->window);
    clearTextFlag80();
}

/* Opens an item panel from params, making its sprites, numbers and images. */
void openItemMenuPanel(s16 index, struct Params0204e910 *params) {
    struct ItemMenuPanelView *panel = (struct ItemMenuPanelView *) &ITEM_MENU_PANELS[index];
    struct NumberSprite *number;
    struct Window *window;

    if (panel->flags & PANEL_IN_USE) {
        return;
    }
    panel->window        = params->window;
    panel->flags         = PANEL_IN_USE | PANEL_CHANGED;
    panel->x             = params->x;
    panel->y             = params->y;
    panel->digimon       = params->digimon;
    panel->palette       = params->unkC;
    panel->iconPalette   = params->unkE;
    panel->numberPalette = params->unk10;
    panel->numberX       = params->unk12;
    panel->numberY       = params->unk14;
    panel->screenFlags   = params->screenFlags;
    panel->unk22         = 0x26;
    memset(&panel->images[0], 0, sizeof(struct WindowImage));
    memset(&panel->images[1], 0, sizeof(struct WindowImage));
    memset(&panel->images[2], 0, sizeof(struct WindowImage));
    if (panel->window != 0xFF) {
        window = getWindow(panel->window);
        if (panel->screenFlags & PANEL_ON_SUB_SCREEN) {
            panel->sprite = createSubSprite(0x3DD, (s16) ((window->x + panel->x) * 8),
                                            (s16) ((window->y + (panel->y + 1)) * 8), panel->palette, 0);
            setSubSpriteBgPriority(panel->sprite, 2);
            addSubSpriteFlags(panel->sprite, 0x10);
            panel->sprite2 = createSubDigimonIconSprite(0, (s16) ((window->x + panel->x) * 8),
                                                        (s16) ((window->y + (panel->y + 6)) * 8), panel->iconPalette, 0xFFFF);
            addSubSpriteFlags(panel->sprite2, 0x10);
        } else {
            panel->sprite = createMainSprite(0x3DD, (s16) ((window->x + panel->x) * 8),
                                             (s16) ((window->y + (panel->y + 1)) * 8), panel->palette, 0);
            setMainSpriteBgPriority(panel->sprite, 2);
            addMainSpriteFlags(panel->sprite, 0x10);
            panel->sprite2 = createMainDigimonIconSprite(0, (s16) ((window->x + panel->x) * 8),
                                                         (s16) ((window->y + (panel->y + 6)) * 8), panel->iconPalette, 0xFFFF);
            addMainSpriteFlags(panel->sprite2, 0x10);
        }
    } else if (panel->screenFlags & PANEL_ON_SUB_SCREEN) {
        panel->sprite = createSubSprite(0x3DD, (s16) (panel->x * 8), (s16) ((panel->y + 1) * 8), panel->palette, 0);
        setSubSpriteBgPriority(panel->sprite, 2);
        addSubSpriteFlags(panel->sprite, 0x10);
        panel->sprite2 =
            createSubDigimonIconSprite(0, (s16) (panel->x * 8), (s16) ((panel->y + 6) * 8), panel->iconPalette, 0xFFFF);
        addSubSpriteFlags(panel->sprite2, 0x10);
    } else {
        panel->sprite = createMainSprite(0x3DD, (s16) (panel->x * 8), (s16) ((panel->y + 1) * 8), panel->palette, 0);
        setMainSpriteBgPriority(panel->sprite, 2);
        addMainSpriteFlags(panel->sprite, 0x10);
        panel->sprite2 =
            createMainDigimonIconSprite(0, (s16) (panel->x * 8), (s16) ((panel->y + 6) * 8), panel->iconPalette, 0xFFFF);
        addMainSpriteFlags(panel->sprite2, 0x10);
    }
    number          = &panel->numbers[0];
    number->unk00   = 0;
    number->unk01   = (u8) panel->numberX;
    number->unk02   = panel->numberY + 0x1F;
    number->palette = (u8) panel->numberPalette;
    number->unk05   = 0;
    number->digits  = 4;
    number->value   = panel->digimon != NULL ? panel->digimon->hp : 0;
    number->unk0C   = 0;
    number->unk10   = panel->digimon != NULL ? panel->digimon->maxHp : 0;
    if (panel->screenFlags & PANEL_ON_SUB_SCREEN) {
        initNumberSpriteAlt(number);
    } else {
        initNumberSprite(number);
    }
    number          = &panel->numbers[1];
    number->unk00   = 1;
    number->unk01   = (u8) panel->numberX;
    number->unk02   = panel->numberY + 0x23;
    number->palette = (u8) panel->numberPalette;
    number->unk05   = 0;
    number->digits  = 4;
    number->value   = panel->digimon != NULL ? panel->digimon->mp : 0;
    number->unk0C   = 0;
    number->unk10   = panel->digimon != NULL ? panel->digimon->maxMp : 0;
    if (panel->screenFlags & PANEL_ON_SUB_SCREEN) {
        initNumberSpriteAlt(number);
    } else {
        initNumberSprite(number);
    }
}

/* Frees an item panel's images and empties it. */
void closeItemMenuPanel(s16 index) {
    struct ItemMenuPanel *panel = &ITEM_MENU_PANELS[index];

    if (!(panel->flags & PANEL_IN_USE)) {
        return;
    }
    if (panel->images[0].width != 0 && panel->images[0].height != 0) {
        freeWindowImage(&panel->images[0]);
        memset(&panel->images[0], 0, sizeof(struct WindowImage));
    }
    if (panel->images[1].width != 0 && panel->images[1].height != 0) {
        freeWindowImage(&panel->images[1]);
        memset(&panel->images[1], 0, sizeof(struct WindowImage));
    }
    if (panel->images[2].width != 0 && panel->images[2].height != 0) {
        freeWindowImage(&panel->images[2]);
        memset(&panel->images[2], 0, sizeof(struct WindowImage));
    }
    memset(panel, 0, sizeof(struct ItemMenuPanel));
}

/* Frees an item panel's sprites. */
void freeItemMenuPanelSprites(s16 index) {
    struct ItemMenuPanel *panel = &ITEM_MENU_PANELS[index];

    if (!(panel->flags & PANEL_IN_USE)) {
        return;
    }
    if (panel->screenFlags & PANEL_ON_SUB_SCREEN) {
        freeSubSprite(panel->sprite);
        freeSubSprite(panel->sprite2);
    } else {
        freeMainSprite(panel->sprite);
        freeMainSprite(panel->sprite2);
    }
}

/* Updates an item panel's Digimon and its HP and MP number sprites. */
void updateItemMenuPanel(s16 index, struct Digimon *digimon) {
    struct ItemMenuPanelView *panel = (struct ItemMenuPanelView *) &ITEM_MENU_PANELS[index];
    struct NumberSprite *number;

    if (!(panel->flags & PANEL_IN_USE)) {
        return;
    }
    panel->flags |= PANEL_CHANGED;
    panel->digimon  = digimon;
    number          = &panel->numbers[0];
    number->unk00   = 0;
    number->unk01   = (u8) panel->numberX;
    number->unk02   = panel->numberY + 0x1F;
    number->palette = (u8) panel->numberPalette;
    number->unk05   = 0;
    number->digits  = 4;
    number->value   = panel->digimon != NULL ? panel->digimon->hp : 0;
    number->unk0C   = 0;
    number->unk10   = panel->digimon != NULL ? panel->digimon->maxHp : 0;
    number          = &panel->numbers[1];
    number->unk00   = 1;
    number->unk01   = (u8) panel->numberX;
    number->unk02   = panel->numberY + 0x23;
    number->palette = (u8) panel->numberPalette;
    number->unk05   = 0;
    number->digits  = 4;
    number->value   = panel->digimon != NULL ? panel->digimon->mp : 0;
    number->unk0C   = 0;
    number->unk10   = panel->digimon != NULL ? panel->digimon->maxMp : 0;
}
