#include "menus/field_menu/panel.h"
#include "engine/data.h"
#include "engine/digimon/species_flags.h"
#include "engine/libs.h"
#include "engine/sprite/sprite.h"
#include "engine/sprite/sprite_create.h"
#include "engine/sprite/sprite_draw.h"
#include "engine/system/display.h"
#include "engine/text/print_text.h"
#include "engine/text/text_banks.h"
#include "engine/text/text_object.h"
#include "engine/text/window_text.h"
#include "engine/ui/gauge.h"
#include "engine/window/window.h"
#include "engine/window/window_draw.h"
#include "menus/field_menu/party_panel.h"
#include "types.h"

/* Redraws the party panels: places their sprites, then, for each changed
 * panel, redraws its numbers, icon, name, HP and MP images. */
void redrawPartyPanels(void) {
    struct Window *window;
    struct WindowImage *image;
    struct PartyPanelView *panel;
    struct Sprite *sprite;
    u16 *buffer;
    u8 *name;
    s32 i;

    for (i = 0; i < PANEL_COUNT; i++) {
        panel = (struct PartyPanelView *) &PARTY_PANELS[i];
        if (!(panel->flags & PANEL_IN_USE)) {
            continue;
        }
        if (panel->digimon == NULL) {
            if (panel->screenFlags & PANEL_ON_SUB_SCREEN) {
                addSubSpriteFlags(panel->sprite, 0x10);
                addSubSpriteFlags(panel->sprite1, 0x10);
                addSubSpriteFlags(panel->sprite2, 0x10);
            } else {
                addMainSpriteFlags(panel->sprite, 0x10);
                addMainSpriteFlags(panel->sprite1, 0x10);
                addMainSpriteFlags(panel->sprite2, 0x10);
            }
        } else if (panel->screenFlags & PANEL_ON_SUB_SCREEN) {
            clearSubSpriteFlags(panel->sprite, 0x10);
            clearSubSpriteFlags(panel->sprite1, 0x10);
            clearSubSpriteFlags(panel->sprite2, 0x10);
        } else {
            clearMainSpriteFlags(panel->sprite, 0x10);
            clearMainSpriteFlags(panel->sprite1, 0x10);
            clearMainSpriteFlags(panel->sprite2, 0x10);
        }
        window = getWindow(panel->window);
        if (panel->screenFlags & PANEL_ON_SUB_SCREEN) {
            sprite = getSubSprite(panel->sprite);
        } else {
            sprite = getMainSprite(panel->sprite);
        }
        if (sprite != NULL) {
            sprite->x = (window->x + (panel->x + 4)) * TILE_SIZE;
            sprite->y = (window->y + (panel->y - 1)) * TILE_SIZE;
        }
        if (panel->screenFlags & PANEL_ON_SUB_SCREEN) {
            sprite = getSubSprite(panel->sprite1);
        } else {
            sprite = getMainSprite(panel->sprite1);
        }
        if (sprite != NULL) {
            sprite->x = (window->x + (panel->x + 0xD)) * TILE_SIZE;
            sprite->y = (window->y + (panel->y + 2)) * TILE_SIZE;
        }
        if (panel->screenFlags & PANEL_ON_SUB_SCREEN) {
            sprite = getSubSprite(panel->sprite2);
        } else {
            sprite = getMainSprite(panel->sprite2);
        }
        if (sprite != NULL) {
            sprite->x = (window->x + panel->x) * TILE_SIZE;
            sprite->y = (window->y + panel->y) * TILE_SIZE;
        }
        if (!(panel->flags & PANEL_CHANGED)) {
            continue;
        }
        panel->flags &= ~PANEL_CHANGED;
        fillWindowMap24(panel->window, panel->x, panel->y, PARTY_PANEL_WIDTH, PARTY_PANEL_HEIGHT, 0);
        if (panel->digimon == NULL) {
            redrawWindow(panel->window);
            return;
        }
        if (panel->screenFlags & PANEL_ON_SUB_SCREEN) {
            setSubDigimonIconAnim(panel->digimon->unk1A, (u16) panel->sprite1);
        } else {
            setMainDigimonIconAnim(panel->digimon->unk1A, (u16) panel->sprite1);
        }
        drawNumberInWindow(&panel->numbers[0], (s16) (panel->x + 6), (s16) (panel->y + 2), panel->window);
        drawNumberInWindow(&panel->numbers[1], (s16) (panel->x + 0xD), (s16) (panel->y + 2), panel->window);
        if (panel->images[1].width != 0 && panel->images[1].height != 0) {
            freeWindowImage(&panel->images[1]);
            memset(&panel->images[1], 0, sizeof(struct WindowImage));
        }
        buffer = (u16 *) allocVramTransferData(6);
        formatNumber(panel->digimon->level, 2, buffer, 0);
        image         = &panel->images[1];
        image->bg     = panel->bg;
        image->tiles  = panel->tiles + 1;
        image->file   = 5;
        image->width  = 3;
        image->height = 1;
        image->pixels = allocVramTransferData(0x60);
        image->map    = allocVramTransferData(6);
        image->flags  = panel->screenFlags;
        initTextCanvas(image);
        printTextToCanvas(image, buffer, 0, 0x270F);
        drawWindowPictureBg2(image, (s16) (panel->x + 0x10), (s16) (panel->y + 1), panel->window);
        if (panel->images[1].width != 0 && panel->images[1].height != 0) {
            freeWindowImage(image);
            memset(image, 0, sizeof(struct WindowImage));
        }
        name          = panel->digimon->name;
        image         = &panel->images[1];
        image->bg     = panel->bg;
        image->tiles  = panel->tiles + 4;
        image->file   = 1;
        image->width  = 8;
        image->height = 2;
        image->pixels = allocVramTransferData(0x200);
        image->map    = allocVramTransferData(0x20);
        image->flags  = panel->screenFlags;
        initTextCanvas(image);
        printTextToCanvas(image, name, 0, 0x270F);
        drawWindowPictureBg2(image, (s16) (panel->x + 4), panel->y, panel->window);
        if (panel->images[2].width != 0 && panel->images[2].height != 0) {
            freeWindowImage(&panel->images[2]);
            memset(&panel->images[2], 0, sizeof(struct WindowImage));
        }
        buffer = (u16 *) allocVramTransferData(0xE);
        formatNumber(panel->digimon->hp, 4, buffer, 0);
        buffer[4] = 0xB;
        formatNumber(panel->digimon->maxHp, 4, buffer + 5, 0);
        image         = &panel->images[2];
        image->bg     = panel->bg;
        image->tiles  = panel->tiles + 0x14;
        image->file   = 4;
        image->width  = 7;
        image->height = 1;
        image->pixels = allocVramTransferData(0xE0);
        image->map    = allocVramTransferData(0xE);
        image->flags  = panel->screenFlags;
        initTextCanvas(image);
        printTextToCanvas(image, buffer, 0, 0x270F);
        drawWindowPictureBg2(image, (s16) (panel->x + 4), (s16) (panel->y + 3), panel->window);
        if (panel->images[3].width != 0 && panel->images[3].height != 0) {
            freeWindowImage(&panel->images[3]);
            memset(&panel->images[3], 0, sizeof(struct WindowImage));
        }
        buffer = (u16 *) allocVramTransferData(0xE);
        formatNumber(panel->digimon->mp, 4, buffer, 0);
        buffer[4] = 0xB;
        formatNumber(panel->digimon->maxMp, 4, buffer + 5, 0);
        image         = &panel->images[3];
        image->bg     = panel->bg;
        image->tiles  = panel->tiles + 0x1F;
        image->file   = 4;
        image->width  = 7;
        image->height = 1;
        image->pixels = allocVramTransferData(0xE0);
        image->map    = allocVramTransferData(0xE);
        image->flags  = panel->screenFlags;
        initTextCanvas(image);
        printTextToCanvas(image, buffer, 0, 0x270F);
        drawWindowPictureBg2(image, (s16) (panel->x + 0xB), (s16) (panel->y + 3), panel->window);
    }
}

/* Opens a panel from params, making its sprite and number. */
/* match depends on index being s32: it gives the original's mla addressing
 * the panel. */
void openPanel(s32 index, struct Params02048eb4 *params) {
    struct PanelView *panel = (struct PanelView *) &PANELS[index];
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
    panel->numberPalette = params->unkE;
    panel->priority      = params->unk10;
    panel->bg            = params->unk12;
    panel->tiles         = params->unk14;
    panel->screenFlags   = params->screenFlags;
    panel->unk1C         = 0x29;
    memset(&panel->images[0], 0, sizeof(struct WindowImage));
    memset(&panel->images[1], 0, sizeof(struct WindowImage));
    window = getWindow(panel->window);
    if (panel->screenFlags & PANEL_ON_SUB_SCREEN) {
        panel->sprite = createSubSprite(0x3C9, (s16) ((window->x + panel->x) * 8), (s16) ((window->y + (panel->y + 1)) * 8),
                                        panel->palette, 0);
        setSubSpriteAnim(panel->sprite, 2, -1);
        setSubSpriteBgPriority(panel->sprite, panel->priority);
        addSubSpriteFlags(panel->sprite, 0x10);
    } else {
        panel->sprite = createMainSprite(0x3C9, (s16) ((window->x + panel->x) * 8), (s16) ((window->y + (panel->y + 1)) * 8),
                                         panel->palette, 0);
        setMainSpriteAnim(panel->sprite, 2, -1);
        setMainSpriteBgPriority(panel->sprite, panel->priority);
        addMainSpriteFlags(panel->sprite, 0x10);
    }
    number          = &panel->number;
    number->unk00   = 0;
    number->unk01   = (u8) panel->bg;
    number->unk02   = panel->tiles + 0x14;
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
}

/* Clears a panel's area of its window, frees its images and empties it. */
void closePanel(s16 index) {
    struct Panel *panel = &PANELS[index];

    if (!(panel->flags & PANEL_IN_USE)) {
        return;
    }
    fillWindowMap24(panel->window, panel->x, panel->y, PANEL_WIDTH, PANEL_HEIGHT, 0);
    redrawWindow(panel->window);
    if (panel->images[0].width != 0 && panel->images[0].height != 0) {
        freeWindowImage(&panel->images[0]);
        memset(&panel->images[0], 0, sizeof(struct WindowImage));
    }
    if (panel->images[1].width != 0 && panel->images[1].height != 0) {
        freeWindowImage(&panel->images[1]);
        memset(&panel->images[1], 0, sizeof(struct WindowImage));
    }
    memset(panel, 0, sizeof(struct Panel));
}

/* Frees a panel's sprite. */
void freePanelSprite(s16 index) {
    struct Panel *panel;

    panel = &PANELS[index];
    if (!(panel->flags & PANEL_IN_USE)) {
        return;
    }
    if (panel->screenFlags & PANEL_ON_SUB_SCREEN) {
        freeSubSprite(panel->sprite);
    } else {
        freeMainSprite(panel->sprite);
    }
}

/* Redraws the panels: places their sprites, then, for each changed panel,
 * redraws its number, level and name. */
/* match depends on the declaration order (window, image, panel, sprite,
 * buffer, name, i) and on assigning name before the second image: they give
 * the original's registers. */
void redrawPanels(void) {
    struct Window *window;
    struct WindowImage *image;
    struct PanelView *panel;
    struct Sprite *sprite;
    u16 *buffer;
    u8 *name;
    s32 i;

    for (i = 0; i < PANEL_COUNT; i++) {
        panel = (struct PanelView *) &PANELS[i];
        if (!(panel->flags & PANEL_IN_USE)) {
            continue;
        }
        if (panel->digimon == NULL) {
            if (panel->screenFlags & PANEL_ON_SUB_SCREEN) {
                addSubSpriteFlags(panel->sprite, 0x10);
            } else {
                addMainSpriteFlags(panel->sprite, 0x10);
            }
        } else if (panel->screenFlags & PANEL_ON_SUB_SCREEN) {
            clearSubSpriteFlags(panel->sprite, 0x10);
        } else {
            clearMainSpriteFlags(panel->sprite, 0x10);
        }
        if (panel->window == 0xFF) {
            if (panel->screenFlags & PANEL_ON_SUB_SCREEN) {
                sprite = getSubSprite(panel->sprite);
            } else {
                sprite = getMainSprite(panel->sprite);
            }
            if (sprite != NULL) {
                sprite->x = panel->x * TILE_SIZE;
                sprite->y = (panel->y - 1) * TILE_SIZE;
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
                sprite->y = (window->y + (panel->y - 1)) * TILE_SIZE;
            }
        }
        if (!(panel->flags & PANEL_CHANGED)) {
            continue;
        }
        panel->flags &= ~PANEL_CHANGED;
        fillWindowMap24(panel->window, panel->x, panel->y, PANEL_WIDTH, PANEL_HEIGHT, 0);
        if (panel->digimon == NULL) {
            redrawWindow(panel->window);
            return;
        }
        drawNumberInWindow(&panel->number, (s16) (panel->x + 2), (s16) (panel->y + 2), panel->window);
        if (panel->images[1].width != 0 && panel->images[1].height != 0) {
            freeWindowImage(&panel->images[1]);
            memset(&panel->images[1], 0, sizeof(struct WindowImage));
        }
        buffer = (u16 *) allocVramTransferData(6);
        formatNumber(panel->digimon->level, 2, buffer, 0);
        image         = &panel->images[1];
        image->bg     = panel->bg;
        image->tiles  = panel->tiles + 1;
        image->file   = 5;
        image->width  = 3;
        image->height = 1;
        image->pixels = allocVramTransferData(0x60);
        image->map    = allocVramTransferData(6);
        image->flags  = panel->screenFlags;
        initTextCanvas(image);
        printTextToCanvas(image, buffer, 0, 0x270F);
        drawWindowPictureBg2(image, (s16) (panel->x + 8), (s16) (panel->y + 2), panel->window);
        if (panel->images[1].width != 0 && panel->images[1].height != 0) {
            freeWindowImage(image);
            memset(image, 0, sizeof(struct WindowImage));
        }
        name          = panel->digimon->name;
        image         = &panel->images[1];
        image->bg     = panel->bg;
        image->tiles  = panel->tiles + 4;
        image->file   = 1;
        image->width  = 8;
        image->height = 2;
        image->pixels = allocVramTransferData(0x200);
        image->map    = allocVramTransferData(0x20);
        image->flags  = panel->screenFlags;
        initTextCanvas(image);
        printTextToCanvas(image, name, 0, 0x270F);
        drawWindowPictureBg2(image, panel->x, panel->y, panel->window);
    }
}
