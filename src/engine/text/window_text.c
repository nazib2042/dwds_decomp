#include "engine/text/window_text.h"
#include "engine/bg/bg_layers.h"
#include "engine/data.h"
#include "engine/libs.h"
#include "engine/script/interpreter.h"
#include "engine/sprite/sprite_create.h"
#include "engine/system/display.h"
#include "engine/system/system.h"
#include "engine/text/font.h"
#include "engine/text/print_text.h"
#include "engine/text/text_banks.h"
#include "engine/text/text_object.h"
#include "engine/window/dialogue_window.h"
#include "engine/window/window.h"
#include "nitro/gx.h"
#include "title/title_menu.h"

#define TILE_BYTES_SHIFT 5 /* a 4bpp 8x8 tile is 32 bytes */
#define MAIN_SCREEN_BGS 4  /* the backgrounds below 4 are the main screen's */
#define REG_DB_MOSAIC_BG (*(u8 *) 0x0400104C) /* the sub screen's mosaic: BG0 in the low nibble, BG1 in the high */

/* The text box task of startSubTextBox: fades the sub screen's BG mosaic down
 * while opening its window, waits, then fades it back up while closing. */
void runSubTextBoxTask(void) {
    struct TextBox *box;
    struct WindowParams params;
    struct Rect rect;

    box = (struct TextBox *) getCurrentTask();
    switch (box->state) {
        case 0:
            setSubWindowBackgrounds(1, 0);
            box->gfxSlot = loadSubFontFileSlot(0xB, -1, 0xE);
            loadSubFontEntry(1, -1, 0xF);
            loadSubFontEntry(2, -1, 0xF);
            box->state++;
            break;
        case 1:
            getMainTextSpriteRect(&rect, box->unk2E, box->unk26);
            params.flags    = 3;
            params.x        = rect.x;
            params.y        = rect.y;
            params.gfxSlot  = box->gfxSlot;
            params.unk8     = 0;
            params.unkA     = 0;
            params.width    = 0x17;
            params.height   = 8;
            params.unk10    = 0;
            params.unk12    = 0;
            params.unk14    = 0xFFFF;
            params.unk16    = 0xFFFF;
            params.unk18    = 0xFFFF;
            params.callback = NULL;
            box->window     = createWindow(&params);
            box->sprites[0] = 0xFFFF;
            box->sprites[1] = 0xFFFF;
            box->sprites[2] = 0xFFFF;
            box->spriteText = 0;
            playSound(5);
            box->unk3C = 10;
            box->unk40 = 10;
            REG_DB_BG0CNT |= 0x40;
            box->state++;
            /* fall through */
        case 2:
            REG_DB_MOSAIC_BG = (u8) (box->unk3C | (box->unk40 << 4));
            box->unk3C -= 2;
            box->unk40 -= 2;
            if (box->unk40 >= 0) {
                return;
            }
            REG_DB_BG0CNT &= ~0x40;
            data_021d8cb8 &= ~8;
            box->state = 0x12C;
            break;
        case 0x12C:
            break;
        case 0x2710:
            if (box->sprites[2] != 0xFFFF) {
                freeSubSprite(box->sprites[2]);
            }
            if (box->sprites[1] != 0xFFFF) {
                freeSubSprite(box->sprites[1]);
            }
            if (box->sprites[0] != 0xFFFF) {
                freeSubSprite(box->sprites[0]);
            }
            if (box->spriteText != 0) {
                freeSubSpriteText(box->spriteText);
            }
            box->sprites[2] = 0xFFFF;
            box->sprites[1] = 0xFFFF;
            box->sprites[0] = 0xFFFF;
            box->spriteText = 0;
            box->unk3C      = 0;
            box->unk40      = 0;
            REG_DB_BG0CNT |= 0x40;
            box->state++;
            /* fall through */
        case 0x2711:
            REG_DB_MOSAIC_BG = (u8) (box->unk3C | (box->unk40 << 4));
            box->unk3C += 2;
            box->unk40 += 1;
            if (box->unk3C < 10) {
                return;
            }
            REG_DB_BG0CNT &= ~0x40;
            closeWindow(box->window);
            releaseGfxSlot(box->gfxSlot);
            releaseSubGfxSlotsWithFile(1);
            releaseSubGfxSlotsWithFile(2);
            freeTextBank();
            endTask(box);
            data_021d8cb8 &= ~0xA;
            data_021e33dc = 0;
            break;
    }
}

/* Closes the text box of data_021e33d8 (startMainTextBox), if one is open. */
void closeMainTextBox(void) {
    struct TextBox *box = findTask(data_021e33d8);
    s32 text;

    if (box == NULL) {
        return;
    }
    if (box->sprites[2] != 0xFFFF) {
        freeMainSprite(box->sprites[2]);
    }
    if (box->sprites[1] != 0xFFFF) {
        freeMainSprite(box->sprites[1]);
    }
    if (box->sprites[0] != 0xFFFF) {
        freeMainSprite(box->sprites[0]);
    }
    text = box->spriteText;
    if (text != 0) {
        freeMainSpriteText(text);
    }
    closeWindow(box->window);
    releaseGfxSlot(box->gfxSlot);
    releaseMainGfxSlotsWithFile(1);
    releaseMainGfxSlotsWithFile(2);
    freeTextBank();
    endTask(box);
    data_021d8cb8 &= ~5;
    data_021e33d8 = 0;
}

/* Sets up a text canvas: its font slot's palette, its tile allocation, its
 * pixel buffer and its map. */
void initTextCanvas(void *picture) {
    struct WindowImage *image = picture;
    struct GfxSlot *slot;
    s32 size;
    s32 mapSize;
    s32 i;

    if (image->flags & 1) {
        slot = getSubCharGfxSlot(image->file);
    } else {
        slot = getMainCharGfxSlot(image->file);
    }
    image->unk16 = 0;
    image->unk18 = 0;
    if ((image->flags & WINDOW_IMAGE_PALETTE) == 0) {
        image->unk6 = slot->palette;
    }
    if ((image->flags & WINDOW_IMAGE_COLOR) == 0) {
        image->unk8 = 0;
    }
    image->unkE  = slot->unkC;
    image->unk10 = slot->unkE;
    if (image->tiles == 0xFFFF) {
        if (image->bg < MAIN_SCREEN_BGS) {
            if (image->flags & 1) {
                image->tiles = allocSubVram((u8) image->bg, (s16) (image->height * image->width));
            } else {
                image->tiles = allocMainVram((u8) image->bg, (s16) (image->height * image->width));
            }
        } else if (image->flags & 1) {
            image->tiles = allocSubVramTop((u8) image->bg, (s16) (((image->height + 1) / 2) * (image->width + 1) / 2));
        } else {
            image->tiles = allocMainVramTop((u8) image->bg, (s16) (((image->height + 1) / 2) * (image->width + 1) / 2));
        }
        image->flags |= WINDOW_IMAGE_TILES;
    }
    if (image->bg < MAIN_SCREEN_BGS) {
        size = (image->width * image->height) << TILE_BYTES_SHIFT;
    } else {
        size = (image->width + 1) / 2 * 0x80;
    }
    if (image->pixels == NULL) {
        image->pixels = heapAlloc(size, 4);
        image->flags |= WINDOW_IMAGE_PIXELS;
    } else if (image->pixels == (void *) -1) {
        image->pixels = allocVramTransferData(size);
    }
    if (image->bg < MAIN_SCREEN_BGS) {
        mapSize = image->width * image->height * 2;
    } else {
        mapSize = (image->width + 1) / 2 * 8;
    }
    if (image->map == NULL) {
        image->map = heapAlloc(mapSize, 4);
        image->flags |= WINDOW_IMAGE_MAP;
    } else if (image->map == (void *) -1) {
        image->map = allocVramTransferData(mapSize);
        image->flags |= WINDOW_IMAGE_VRAM_MAP;
    }
    MIi_CpuClear16((u16) (image->unk8 | (image->unk8 << 4) | (image->unk8 << 8) | (image->unk8 << 12)), image->pixels, size);
    if (image->bg < MAIN_SCREEN_BGS) {
        for (i = 0; i < image->width * image->height; i++) {
            ((u16 *) image->map)[i] = (u16) ((image->tiles + i) | (image->unk6 << 12));
        }
    }
}

/* Fills tiles with one color: the 4-bit color in each pixel. */
void fillTiles(void *tiles, s32 color, s32 count) {
    MIi_CpuClear16((u16) (color | (color << 4) | (color << 8) | (color << 12)), tiles, count << TILE_BYTES_SHIFT);
}

/* Clears a text canvas's pixels and fills its map with its tiles. */
void clearTextCanvas(void *picture) {
    struct WindowImage *image = picture;
    s32 i;

    image->unk16 = 0;
    image->unk18 = 0;
    if (image->pixels != NULL) {
        MIi_CpuClear16((u16) (image->unk8 | (image->unk8 << 4) | (image->unk8 << 8) | (image->unk8 << 12)), image->pixels,
                       image->width * image->height << TILE_BYTES_SHIFT);
    }
    if (image->map != NULL) {
        for (i = 0; i < image->width * image->height; i++) {
            ((u16 *) image->map)[i] = (u16) ((image->tiles + i) | (image->unk6 << 12));
        }
    }
}

/* Draws a text into a window's background with its font slot's palette. */
void drawWindowText(u8 windowIndex, s16 x, s16 y, s32 width, s16 height, void *text, u16 tiles, u16 font, u16 flags) {
    struct WindowImage image;
    struct Window *window;

    window = getWindow(windowIndex);
    if (window->flags & 1) {
        flags |= 1;
    }
    image.flags  = flags;
    image.bg     = window->unk2;
    image.tiles  = (u16) (window->unk8 + tiles);
    image.file   = font;
    image.width  = width;
    image.height = height;
    image.pixels = (void *) -1;
    image.map    = (void *) -1;
    initTextCanvas(&image);
    printWrappedText(&image, text, (s16) (width << 3));
    drawWindowPictureBg2(&image, x, y, windowIndex);
    freeWindowImage(&image);
}

/* Draws a text into a window's unk2 background, with its own palette and
 * fill color. */
void drawWindowTextBg2(u8 windowIndex, s16 x, s16 y, s32 width, s16 height, void *text, u16 tiles, u8 palette, u8 color,
                       u16 font, u16 flags) {
    struct WindowImage image;
    struct Window *window;

    window = getWindow(windowIndex);
    if (window->flags & 1) {
        flags |= 1;
    }
    image.flags  = flags | (WINDOW_IMAGE_PALETTE | WINDOW_IMAGE_COLOR);
    image.bg     = window->unk2;
    image.tiles  = (u16) (window->unk8 + tiles);
    image.file   = font;
    image.unk6   = palette;
    image.unk8   = color;
    image.width  = width;
    image.height = height;
    image.pixels = (void *) -1;
    image.map    = (void *) -1;
    initTextCanvas(&image);
    printWrappedText(&image, text, (s16) (width << 3));
    drawWindowPictureBg2(&image, x, y, windowIndex);
    freeWindowImage(&image);
}

/* Draws a text into a window's unk3 background, with its own palette and
 * fill color. */
void drawWindowTextBg3(u8 windowIndex, s16 x, s16 y, s32 width, s16 height, void *text, u16 tiles, u8 palette, u8 color,
                       u16 font, u16 flags) {
    struct WindowImage image;
    struct Window *window;

    window = getWindow(windowIndex);
    if (window->flags & 1) {
        flags |= 1;
    }
    image.flags  = flags | (WINDOW_IMAGE_PALETTE | WINDOW_IMAGE_COLOR);
    image.bg     = window->unk3;
    image.tiles  = (u16) (window->unkA + tiles);
    image.file   = font;
    image.unk6   = palette;
    image.unk8   = color;
    image.width  = width;
    image.height = height;
    image.pixels = (void *) -1;
    image.map    = (void *) -1;
    initTextCanvas(&image);
    printWrappedText(&image, text, (s16) (width << 3));
    drawWindowPictureBg3(&image, x, y, windowIndex);
    freeWindowImage(&image);
}
