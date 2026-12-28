#include "menus/widgets/status_window_draw.h"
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
#include "menus/widgets/status_window.h"
#include "menus/widgets/text_list.h"
#include "types.h"

/* Redraws the status windows: places their sprites, then, for each changed
 * window, redraws its numbers, name, HP, MP, level and stats images. */
/* match depends on the nested PANEL_CHANGED test and on the function returning
 * void: the test reuses the loaded flags register, and void leaves r0 free for
 * the hoisted constants and loop counter. */
void redrawStatusWindows(void) {
    struct Window *window;
    struct StatusWindowView *status;
    struct WindowImage *image;
    struct Sprite *sprite;
    u16 *buffer;
    u8 *name;
    s32 width;
    s32 i;

    for (i = 0; i < STATUS_WINDOW_COUNT; i++) {
        status = (struct StatusWindowView *) &STATUS_WINDOWS[i];
        if (!(status->flags & PANEL_IN_USE)) {
            continue;
        }
        if (status->digimon == NULL) {
            if (status->screenFlags & PANEL_ON_SUB_SCREEN) {
                addSubSpriteFlags(status->sprites[0], 0x10);
                addSubSpriteFlags(status->sprites[1], 0x10);
                addSubSpriteFlags(status->sprites[2], 0x10);
            } else {
                addMainSpriteFlags(status->sprites[0], 0x10);
                addMainSpriteFlags(status->sprites[1], 0x10);
                addMainSpriteFlags(status->sprites[2], 0x10);
            }
        } else if (status->screenFlags & PANEL_ON_SUB_SCREEN) {
            clearSubSpriteFlags(status->sprites[0], 0x10);
            clearSubSpriteFlags(status->sprites[1], 0x10);
            clearSubSpriteFlags(status->sprites[2], 0x10);
        } else {
            clearMainSpriteFlags(status->sprites[0], 0x10);
            clearMainSpriteFlags(status->sprites[1], 0x10);
            clearMainSpriteFlags(status->sprites[2], 0x10);
        }
        if (status->window == 0xFF) {
            if (status->screenFlags & PANEL_ON_SUB_SCREEN) {
                sprite = getSubSprite(status->sprites[0]);
            } else {
                sprite = getMainSprite(status->sprites[0]);
            }
            if (sprite != NULL) {
                sprite->x = status->x * TILE_SIZE;
                sprite->y = status->y * TILE_SIZE;
            }
            if (status->screenFlags & PANEL_ON_SUB_SCREEN) {
                sprite = getSubSprite(status->sprites[1]);
            } else {
                sprite = getMainSprite(status->sprites[1]);
            }
            if (sprite != NULL) {
                sprite->x = status->x * TILE_SIZE;
                sprite->y = (status->y - 5) * TILE_SIZE;
            }
            if (status->screenFlags & PANEL_ON_SUB_SCREEN) {
                sprite = getSubSprite(status->sprites[2]);
            } else {
                sprite = getMainSprite(status->sprites[2]);
            }
            if (sprite != NULL) {
                sprite->x = (status->x + 9) * TILE_SIZE;
                sprite->y = (status->y - 2) * TILE_SIZE;
            }
        } else {
            window = getWindow(status->window);
            if (status->screenFlags & PANEL_ON_SUB_SCREEN) {
                sprite = getSubSprite(status->sprites[0]);
            } else {
                sprite = getMainSprite(status->sprites[0]);
            }
            if (sprite != NULL) {
                sprite->x = (window->x + status->x) * TILE_SIZE;
                sprite->y = (window->y + status->y) * TILE_SIZE;
            }
            if (status->screenFlags & PANEL_ON_SUB_SCREEN) {
                sprite = getSubSprite(status->sprites[1]);
            } else {
                sprite = getMainSprite(status->sprites[1]);
            }
            if (sprite != NULL) {
                sprite->x = (window->x + status->x) * TILE_SIZE;
                sprite->y = (window->y + (status->y - 5)) * TILE_SIZE;
            }
            if (status->screenFlags & PANEL_ON_SUB_SCREEN) {
                sprite = getSubSprite(status->sprites[2]);
            } else {
                sprite = getMainSprite(status->sprites[2]);
            }
            if (sprite != NULL) {
                sprite->x = (window->x + (status->x + 9)) * TILE_SIZE;
                sprite->y = (window->y + (status->y - 2)) * TILE_SIZE;
            }
        }
        if (status->flags & PANEL_CHANGED) {
            status->flags &= ~PANEL_CHANGED;
            fillWindowMap24(status->window, status->unk6, status->unk8, 0xE, 5, 0);
            fillWindowMap24(status->window, status->x, status->y, 0xA, 0xA, 0);
            if (status->digimon == NULL) {
                redrawWindow(status->window);
                continue;
            }
            drawNumberInWindow(&status->numbers[0], (s16) (status->x + 2), (s16) (status->y - 2), status->window);
            drawNumberInWindow(&status->numbers[1], (s16) (status->x + 9), (s16) (status->y - 2), status->window);
            if (status->images[6].width != 0 && status->images[6].height != 0) {
                freeWindowImage(&status->images[6]);
                memset(&status->images[6], 0, sizeof(struct WindowImage));
            }
            buffer = (u16 *) allocVramTransferData(0x14);
            formatNumber(status->digimon->hp, 4, buffer, 0);
            buffer[4] = 0xB;
            formatNumber(status->digimon->maxHp, 4, buffer + 5, 0);
            image         = &status->images[6];
            image->bg     = status->unk30;
            image->tiles  = status->unk32 + 0x41;
            image->file   = 4;
            image->width  = 7;
            image->height = 1;
            image->pixels = allocVramTransferData(0xE0);
            image->map    = allocVramTransferData(0xE);
            image->flags  = status->screenFlags;
            initTextCanvas(image);
            setWindowImageUnk10(image, 5);
            printTextToCanvas(image, buffer, 0, 0x270F);
            drawWindowPictureBg2(image, status->x, (s16) (status->y - 1), status->window);
            if (status->images[7].width != 0 && status->images[7].height != 0) {
                freeWindowImage(&status->images[7]);
                memset(&status->images[7], 0, sizeof(struct WindowImage));
            }
            buffer = (u16 *) allocVramTransferData(0x14);
            formatNumber(status->digimon->mp, 4, buffer, 0);
            buffer[4] = 0xB;
            formatNumber(status->digimon->maxMp, 4, buffer + 5, 0);
            image         = &status->images[7];
            image->bg     = status->unk30;
            image->tiles  = status->unk32 + 0x48;
            image->file   = 4;
            image->width  = 7;
            image->height = 1;
            image->pixels = allocVramTransferData(0xE0);
            image->map    = allocVramTransferData(0xE);
            image->flags  = status->screenFlags;
            initTextCanvas(image);
            setWindowImageUnk10(image, 5);
            printTextToCanvas(image, buffer, 0, 0x270F);
            drawWindowPictureBg2(image, (s16) (status->x + 7), (s16) (status->y - 1), status->window);
            if (status->images[8].width != 0 && status->images[8].height != 0) {
                freeWindowImage(&status->images[8]);
                memset(&status->images[8], 0, sizeof(struct WindowImage));
            }
            buffer = (u16 *) allocVramTransferData(6);
            formatNumber(status->digimon->level, 2, buffer, 0);
            image         = &status->images[8];
            image->bg     = status->unk30;
            image->tiles  = status->unk32 + 0x4F;
            image->file   = 5;
            image->width  = 2;
            image->height = 1;
            image->pixels = allocVramTransferData(0x40);
            image->map    = allocVramTransferData(4);
            image->flags  = status->screenFlags;
            initTextCanvas(image);
            printTextToCanvas(image, buffer, 0, 0x270F);
            drawWindowPictureBg2(image, (s16) (status->x + 0xC), (s16) (status->y - 3), status->window);
            if (status->screenFlags & PANEL_ON_SUB_SCREEN) {
                setSubDigimonIconAnim(status->digimon->unk1A, (u16) status->sprites[2]);
            } else {
                setMainDigimonIconAnim(status->digimon->unk1A, (u16) status->sprites[2]);
            }
            if (status->images[0].width != 0 && status->images[0].height != 0) {
                freeWindowImage(&status->images[0]);
                memset(&status->images[0], 0, sizeof(struct WindowImage));
            }
            name          = status->digimon->name;
            image         = &status->images[0];
            image->bg     = status->unk30;
            image->tiles  = status->unk32 + 1;
            image->file   = 1;
            image->width  = 8;
            image->height = 2;
            image->pixels = allocVramTransferData(0x200);
            image->map    = allocVramTransferData(0x20);
            image->flags  = status->screenFlags;
            initTextCanvas(image);
            printTextToCanvas(image, name, 0, 0x270F);
            drawWindowPictureBg2(image, status->unk6, status->unk8, status->window);
            setTextKindFlag(status->values[0]);
            if (status->images[1].width != 0 && status->images[1].height != 0) {
                freeWindowImage(&status->images[1]);
                memset(&status->images[1], 0, sizeof(struct WindowImage));
            }
            buffer = (u16 *) allocVramTransferData(8);
            formatNumber(status->digimon->attack, 3, buffer, 0);
            width         = findTextTerminator(buffer);
            image         = &status->images[1];
            image->bg     = status->unk30;
            image->tiles  = status->unk32 + 0x11;
            image->file   = status->unk34;
            image->width  = 4;
            image->height = 2;
            image->pixels = allocVramTransferData(0x100);
            image->map    = allocVramTransferData(0x10);
            image->flags  = status->screenFlags | 8;
            initTextCanvas(image);
            printTextToCanvas(image, buffer, 0, 0x270F);
            drawWindowPictureBg2(image, (s16) (status->x + 5 + (3 - width)), status->y, status->window);
            clearTextKindFlag(status->values[0]);
            setTextKindFlag(status->values[1]);
            if (status->images[2].width != 0 && status->images[2].height != 0) {
                freeWindowImage(&status->images[2]);
                memset(&status->images[2], 0, sizeof(struct WindowImage));
            }
            buffer = (u16 *) allocVramTransferData(8);
            formatNumber(status->digimon->defense, 3, buffer, 0);
            width         = findTextTerminator(buffer);
            image         = &status->images[2];
            image->bg     = status->unk30;
            image->tiles  = status->unk32 + 0x19;
            image->file   = status->unk34;
            image->width  = 4;
            image->height = 2;
            image->pixels = allocVramTransferData(0x100);
            image->map    = allocVramTransferData(0x10);
            image->flags  = status->screenFlags | 8;
            initTextCanvas(image);
            printTextToCanvas(image, buffer, 0, 0x270F);
            drawWindowPictureBg2(image, (s16) (status->x + 5 + (3 - width)), (s16) (status->y + 2), status->window);
            clearTextKindFlag(status->values[1]);
            setTextKindFlag(status->values[2]);
            if (status->images[3].width != 0 && status->images[3].height != 0) {
                freeWindowImage(&status->images[3]);
                memset(&status->images[3], 0, sizeof(struct WindowImage));
            }
            buffer = (u16 *) allocVramTransferData(8);
            formatNumber(status->digimon->spirit, 3, buffer, 0);
            width         = findTextTerminator(buffer);
            image         = &status->images[3];
            image->bg     = status->unk30;
            image->tiles  = status->unk32 + 0x21;
            image->file   = status->unk34;
            image->width  = 4;
            image->height = 2;
            image->pixels = allocVramTransferData(0x100);
            image->map    = allocVramTransferData(0x10);
            image->flags  = status->screenFlags | 8;
            initTextCanvas(image);
            printTextToCanvas(image, buffer, 0, 0x270F);
            drawWindowPictureBg2(image, (s16) (status->x + 5 + (3 - width)), (s16) (status->y + 4), status->window);
            clearTextKindFlag(status->values[2]);
            setTextKindFlag(status->values[3]);
            if (status->images[4].width != 0 && status->images[4].height != 0) {
                freeWindowImage(&status->images[4]);
                memset(&status->images[4], 0, sizeof(struct WindowImage));
            }
            buffer = (u16 *) allocVramTransferData(8);
            formatNumber(status->digimon->speed, 3, buffer, 0);
            width         = findTextTerminator(buffer);
            image         = &status->images[4];
            image->bg     = status->unk30;
            image->tiles  = status->unk32 + 0x29;
            image->file   = status->unk34;
            image->width  = 4;
            image->height = 2;
            image->pixels = allocVramTransferData(0x100);
            image->map    = allocVramTransferData(0x10);
            image->flags  = status->screenFlags | 8;
            initTextCanvas(image);
            printTextToCanvas(image, buffer, 0, 0x270F);
            drawWindowPictureBg2(image, (s16) (status->x + 5 + (3 - width)), (s16) (status->y + 6), status->window);
            clearTextKindFlag(status->values[3]);
            setTextKindFlag(status->values[4]);
            if (status->images[5].width != 0 && status->images[5].height != 0) {
                freeWindowImage(&status->images[5]);
                memset(&status->images[5], 0, sizeof(struct WindowImage));
            }
            buffer = (u16 *) allocVramTransferData(8);
            formatNumber(status->digimon->maxLevel, 3, buffer, 0);
            width         = findTextTerminator(buffer);
            image         = &status->images[5];
            image->bg     = status->unk30;
            image->tiles  = status->unk32 + 0x31;
            image->file   = status->unk34;
            image->width  = 4;
            image->height = 2;
            image->pixels = allocVramTransferData(0x100);
            image->map    = allocVramTransferData(0x10);
            image->flags  = status->screenFlags | 8;
            initTextCanvas(image);
            printTextToCanvas(image, buffer, 0, 0x270F);
            drawWindowPictureBg2(image, (s16) (status->x + 5 + (3 - width)), (s16) (status->y + 8), status->window);
            clearTextKindFlag(status->values[4]);
        }
    }
}
