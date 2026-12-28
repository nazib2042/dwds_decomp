#include "menus/widgets/digimon_detail_draw.h"
#include "engine/data.h"
#include "engine/digimon/species_flags.h"
#include "engine/libs.h"
#include "engine/sprite/sprite.h"
#include "engine/sprite/sprite_create.h"
#include "engine/sprite/sprite_draw.h"
#include "engine/system/display.h"
#include "engine/text/print_text.h"
#include "engine/text/text_args.h"
#include "engine/text/text_banks.h"
#include "engine/text/text_object.h"
#include "engine/text/window_text.h"
#include "engine/ui/gauge.h"
#include "engine/window/window.h"
#include "engine/window/window_draw.h"
#include "items/equipment.h"
#include "menus/widgets/digimon_detail.h"
#include "menus/widgets/text_list.h"
#include "types.h"

/* The full layout of a details display for this drawing. */
struct DigimonDetailDrawLayout {
    /* 0x000 */ u8 window;
    /* 0x001 */ u8 flags;
    /* 0x002 */ s16 x;
    /* 0x004 */ s16 y;
    /* 0x006 */ u8 unk6[2];
    /* 0x008 */ struct Digimon *digimon;
    /* 0x00C */ s32 sprites[3];
    /* 0x018 */ s32 sprites2[3];
    /* 0x024 */ u16 unk24;
    /* 0x026 */ u16 unk26;
    /* 0x028 */ struct GaugeParams gauge;
    /* 0x03C */ u8 unk3C[0x90];
    /* 0x0CC */ u16 values[5];
    /* 0x0D6 */ s16 unkD6;
    /* 0x0D8 */ s16 unkD8;
    /* 0x0DA */ s16 unkDA;
    /* 0x0DC */ u16 unkDC;
    /* 0x0DE */ u16 screenFlags;
    /* 0x0E0 */ s16 unkE0;
    /* 0x0E4 */ struct WindowImage images[5];
};

/* Redraws the Digimon details displays: places their sprites, then, for each
 * changed display, redraws its gauge, name, stage, trait, nature and stat
 * images. */
/* match depends on the declaration order (i before stage) and on the nested
 * PANEL_CHANGED test: they give the original's stack slots and registers. */
void redrawDigimonDetails(void) {
    struct DigimonDetailDrawLayout *display;
    struct WindowImage *image;
    struct Window *window;
    struct Sprite *sprite;
    u16 *text;
    s32 i;
    s32 stage;
    s32 j;

    for (i = 0; i < DIGIMON_DETAIL_COUNT; i++) {
        display = (struct DigimonDetailDrawLayout *) &DIGIMON_DETAILS[i];
        if (!(display->flags & PANEL_IN_USE)) {
            continue;
        }
        if (display->digimon == NULL) {
            if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
                addSubSpriteFlags(display->sprites[0], 0x10);
                addSubSpriteFlags(display->sprites[1], 0x10);
                addSubSpriteFlags(display->sprites2[0], 0x10);
                addSubSpriteFlags(display->sprites2[1], 0x10);
                addSubSpriteFlags(display->sprites2[2], 0x10);
            } else {
                addMainSpriteFlags(display->sprites[0], 0x10);
                addMainSpriteFlags(display->sprites[1], 0x10);
                addMainSpriteFlags(display->sprites[2], 0x10);
                addMainSpriteFlags(display->sprites2[0], 0x10);
                addMainSpriteFlags(display->sprites2[1], 0x10);
                addMainSpriteFlags(display->sprites2[2], 0x10);
            }
        } else if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
            clearSubSpriteFlags(display->sprites[0], 0x10);
            clearSubSpriteFlags(display->sprites[1], 0x10);
            clearSubSpriteFlags(display->sprites2[0], 0x10);
            clearSubSpriteFlags(display->sprites2[1], 0x10);
            clearSubSpriteFlags(display->sprites2[2], 0x10);
        } else {
            clearMainSpriteFlags(display->sprites[0], 0x10);
            clearMainSpriteFlags(display->sprites[1], 0x10);
            clearMainSpriteFlags(display->sprites2[0], 0x10);
            clearMainSpriteFlags(display->sprites2[1], 0x10);
            clearMainSpriteFlags(display->sprites2[2], 0x10);
        }
        if (display->window == 0xFF) {
            if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
                sprite = getSubSprite(display->sprites[0]);
                if (sprite != NULL) {
                    sprite->x = display->x * TILE_SIZE;
                    sprite->y = display->y * TILE_SIZE;
                }
                sprite = getSubSprite(display->sprites[1]);
                if (sprite != NULL) {
                    sprite->x = display->x * TILE_SIZE;
                    sprite->y = (display->y - 1) * TILE_SIZE - 2;
                }
                placeDigitSprites((s16) ((display->x + 6) * TILE_SIZE + 2), (s16) ((display->y + 0xA) * TILE_SIZE),
                                  display->sprites2[0], display->sprites2[1], display->sprites2[2], 1);
            } else {
                sprite = getMainSprite(display->sprites[0]);
                if (sprite != NULL) {
                    sprite->x = display->x * TILE_SIZE;
                    sprite->y = display->y * TILE_SIZE;
                }
                sprite = getMainSprite(display->sprites[1]);
                if (sprite != NULL) {
                    sprite->x = display->x * TILE_SIZE;
                    sprite->y = (display->y - 1) * TILE_SIZE - 2;
                }
                placeDigitSprites((s16) ((display->x + 6) * TILE_SIZE + 2), (s16) ((display->y + 0xA) * TILE_SIZE),
                                  display->sprites2[0], display->sprites2[1], display->sprites2[2], 0);
            }
        } else {
            window = getWindow(display->window);
            if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
                sprite = getSubSprite(display->sprites[0]);
                if (sprite != NULL) {
                    sprite->x = (window->x + display->x) * TILE_SIZE;
                    sprite->y = (window->y + display->y) * TILE_SIZE;
                }
                sprite = getSubSprite(display->sprites[1]);
                if (sprite != NULL) {
                    sprite->x = (window->x + display->x) * TILE_SIZE;
                    sprite->y = (window->y + (display->y - 1)) * TILE_SIZE - 2;
                }
                placeDigitSprites((s16) ((window->x + (display->x + 6)) * TILE_SIZE),
                                  (s16) ((window->y + (display->y + 0xA)) * TILE_SIZE), display->sprites2[0],
                                  display->sprites2[1], display->sprites2[2], 1);
            } else {
                sprite = getMainSprite(display->sprites[0]);
                if (sprite != NULL) {
                    sprite->x = (window->x + display->x) * TILE_SIZE;
                    sprite->y = (window->y + display->y) * TILE_SIZE;
                }
                sprite = getMainSprite(display->sprites[1]);
                if (sprite != NULL) {
                    sprite->x = (window->x + display->x) * TILE_SIZE;
                    sprite->y = (window->y + (display->y - 1)) * TILE_SIZE - 2;
                }
                placeDigitSprites((s16) ((window->x + (display->x + 6)) * TILE_SIZE),
                                  (s16) ((window->y + (display->y + 0xA)) * TILE_SIZE), display->sprites2[0],
                                  display->sprites2[1], display->sprites2[2], 0);
            }
        }
        if (display->flags & PANEL_CHANGED) {
            display->flags &= ~PANEL_CHANGED;
            fillWindowMap24(display->window, display->x, display->y, 0xE, 0xA, 0);
            if (display->digimon == NULL) {
                redrawWindow(display->window);
                continue;
            }
            if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
                setDigitSpritesValue(display->sprites2[0], display->sprites2[1], display->sprites2[2],
                                     (u16) display->digimon->unk70, 1);
            } else {
                setDigitSpritesValue(display->sprites2[0], display->sprites2[1], display->sprites2[2],
                                     (u16) display->digimon->unk70, 0);
            }
            stage = display->digimon->stage;
            drawNumberInWindow((struct NumberSprite *) &display->gauge, (s16) (display->x + 7), (s16) (display->y + 0xC),
                               display->window);
            setTextKindFlag(display->values[0]);
            if (display->images[0].width != 0 && display->images[0].height != 0) {
                freeWindowImage(&display->images[0]);
                memset(&display->images[0], 0, sizeof(struct WindowImage));
            }
            text          = getTypeName(display->digimon->unk1A);
            image         = &display->images[0];
            image->bg     = display->unkD8;
            image->tiles  = display->unkDA + 1;
            image->file   = display->unkDC;
            image->width  = 8;
            image->height = 2;
            image->pixels = allocVramTransferData(0x200);
            image->map    = allocVramTransferData(0x20);
            image->flags  = display->screenFlags;
            initTextCanvas(image);
            printTextToCanvas(image, text, 0, 0x270F);
            drawWindowPictureBg2(image, (s16) (display->x + 5), display->y, display->window);
            clearTextKindFlag(display->values[0]);
            setTextKindFlag(display->values[1]);
            if (display->images[1].width != 0 && display->images[1].height != 0) {
                freeWindowImage(&display->images[1]);
                memset(&display->images[1], 0, sizeof(struct WindowImage));
            }
            text          = getStageName(stage);
            image         = &display->images[1];
            image->bg     = display->unkD8;
            image->tiles  = display->unkDA + 0x11;
            image->file   = display->unkDC;
            image->width  = 8;
            image->height = 2;
            image->pixels = allocVramTransferData(0x200);
            image->map    = allocVramTransferData(0x20);
            image->flags  = display->screenFlags;
            initTextCanvas(image);
            printTextToCanvas(image, text, 0, 0x270F);
            drawWindowPictureBg2(image, (s16) (display->x + 5), (s16) (display->y + 2), display->window);
            clearTextKindFlag(display->values[1]);
            setTextKindFlag(display->values[2]);
            if (display->images[2].width != 0 && display->images[2].height != 0) {
                freeWindowImage(&display->images[2]);
                memset(&display->images[2], 0, sizeof(struct WindowImage));
            }
            if (display->digimon->unk1D == 0xFF) {
                text = (u16 *) allocVramTransferData(0x10);
                for (j = 0; j < 4; j++) {
                    text[j] = 0x18;
                }
                text[4] = 0xFFFF;
            } else {
                text = getPersonalityName(display->digimon->unk1D);
            }
            findTextTerminator(text);
            image         = &display->images[2];
            image->bg     = display->unkD8;
            image->tiles  = display->unkDA + 0x21;
            image->file   = display->unkDC;
            image->width  = 8;
            image->height = 2;
            image->pixels = allocVramTransferData(0x200);
            image->map    = allocVramTransferData(0x20);
            image->flags  = display->screenFlags;
            initTextCanvas(image);
            printTextToCanvas(image, text, 0, 0x270F);
            drawWindowPictureBg2(image, (s16) (display->x + 5), (s16) (display->y + 4), display->window);
            clearTextKindFlag(display->values[2]);
            setTextKindFlag(display->values[3]);
            if (display->images[3].width != 0 && display->images[3].height != 0) {
                freeWindowImage(&display->images[3]);
                memset(&display->images[3], 0, sizeof(struct WindowImage));
            }
            text = getGrowthName(display->digimon->growth);
            findTextTerminator(text);
            image         = &display->images[3];
            image->bg     = display->unkD8;
            image->tiles  = display->unkDA + 0x31;
            image->file   = display->unkDC;
            image->width  = 8;
            image->height = 2;
            image->pixels = allocVramTransferData(0x200);
            image->map    = allocVramTransferData(0x20);
            image->flags  = display->screenFlags;
            initTextCanvas(image);
            printTextToCanvas(image, text, 0, 0x270F);
            drawWindowPictureBg2(image, (s16) (display->x + 5), (s16) (display->y + 6), display->window);
            clearTextKindFlag(display->values[3]);
            setTextKindFlag(display->values[4]);
            if (display->images[4].width != 0 && display->images[4].height != 0) {
                freeWindowImage(&display->images[4]);
                memset(&display->images[4], 0, sizeof(struct WindowImage));
            }
            if (display->digimon->expCurve == 0xFF) {
                text = (u16 *) allocVramTransferData(0x10);
                for (j = 0; j < 4; j++) {
                    text[j] = 0x18;
                }
                text[4] = 0xFFFF;
            } else {
                text = getExpCurveName(display->digimon->expCurve);
            }
            findTextTerminator(text);
            image         = &display->images[4];
            image->bg     = display->unkD8;
            image->tiles  = display->unkDA + 0x41;
            image->file   = display->unkDC;
            image->width  = 8;
            image->height = 2;
            image->pixels = allocVramTransferData(0x200);
            image->map    = allocVramTransferData(0x20);
            image->flags  = display->screenFlags;
            initTextCanvas(image);
            printTextToCanvas(image, text, 0, 0x270F);
            drawWindowPictureBg2(image, (s16) (display->x + 5), (s16) (display->y + 8), display->window);
            clearTextKindFlag(display->values[4]);
        }
    }
}
