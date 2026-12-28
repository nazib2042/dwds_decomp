#define ENGINE_TEXT_TEXT_OBJECT_SOURCE
#include "engine/text/text_object.h"
#include "engine/bg/bg_layers.h"
#include "engine/data.h"
#include "engine/libs.h"
#include "engine/system/display.h"
#include "engine/system/setup.h"
#include "engine/system/system.h"
#include "engine/text/font.h"
#include "engine/text/print_text.h"
#include "engine/text/window_text.h"
#include "engine/ui/gauge.h"
#include "engine/window/window.h"
#include "engine/window/window_draw.h"

/* Replaces, in the tiles of a row, every pixel of one color with another. */
void replaceTileColor(u16 *pixels, s32 tileCount, s32 from, s32 to) {
    s32 i;

    if (from == to) {
        return;
    }
    for (i = 0; i < tileCount * TILE_HALFWORDS; i++) {
        if ((pixels[i] & 0xF) == from) {
            pixels[i] = (u16) ((pixels[i] & 0xFFF0) | to);
        }
        if ((pixels[i] & 0xF0) == (from << 4)) {
            pixels[i] = (u16) ((pixels[i] & 0xFF0F) | (to << 4));
        }
        if ((pixels[i] & 0xF00) == (from << 8)) {
            pixels[i] = (u16) ((pixels[i] & 0xF0FF) | (to << 8));
        }
        if ((pixels[i] & 0xF000) == (from << 12)) {
            pixels[i] = (u16) ((pixels[i] & 0xFFF) | (to << 12));
        }
    }
}

/* Frees what a window picture owns and empties it. */
void freeWindowImage(void *picture) {
    struct WindowImage *image = picture;
    u32 flags;
    void *map;
    void *pixels;

    flags = image->flags;
    if (flags & WINDOW_IMAGE_TILES) {
        if (flags & 1) {
            popSubVramToMark((u8) image->bg, image->tiles);
        } else {
            popMainVramToMark((u8) image->bg, image->tiles);
        }
    }
    if (image->flags & WINDOW_IMAGE_MAP) {
        map = image->map;
        heapFree(map);
    }
    if (image->flags & WINDOW_IMAGE_PIXELS) {
        pixels = image->pixels;
        heapFree(pixels);
    }
    image->flags = 0;
}

/* Draws a character of a text canvas's font at its cursor, with the colors
 * of the text flags, and advances the cursor. Returns FALSE when the
 * character does not fit. */
BOOL drawGlyph(void *canvas, u16 c) {
    struct WindowImage *image = canvas;
    struct GfxSlot *slot;
    u16 *header;
    u16 font;
    u16 *frame;
    s32 row;
    s16 glyphHeight;
    s16 col;
    u16 *tiles;
    s16 glyphWidth;
    s16 tilesPerRow;
    s16 rowTile;
    u16 *flags;

    flags = &data_021e33cc;

    /* match depends on the flags pointer and this operand order: they give
     * the original's loads and OR. */
    if (((*flags) | image->flags) & 0x10) {
        font = 1;
    } else {
        font = image->file;
    }
    if (image->flags & 1) {
        slot  = getSubCharGfxSlot(font);
        frame = getSubGlyphFrame(font, c);
    } else {
        slot  = getMainCharGfxSlot(font);
        frame = getMainGlyphFrame(font, c);
    }
    header      = slot->unk18;
    glyphWidth  = header[2] >> 3;
    glyphHeight = header[3] >> 3;
    if (image->unk16 + frame[0] > image->width * 8) {
        image->unk16 = 0;
        image->unk18 += glyphHeight * 8;
    }
    if (image->unk18 + glyphHeight * 8 > image->height * 8) {
        image->unk16 = 0;
        image->unk18 = 0;
        return FALSE;
    }
    tilesPerRow = glyphWidth + 1;
    tiles       = heapAlloc(tilesPerRow * 0x20, 4);
    col         = image->unk16 / 8;
    rowTile     = image->unk18 / 8;
    for (row = 0; row < glyphHeight; row++) {
        fillTiles(tiles, (u16) image->unk8, tilesPerRow);
        MIi_CpuCopy16(&frame[row * glyphWidth * TILE_HALFWORDS + 1], tiles, glyphWidth * 0x20);
        if (font == 2 || font == 3) {
            if (((*flags) & 0x40) != 0 || (image->flags & 0x40) != 0) {
                replaceTileColor(tiles, glyphWidth, 1, 10);
                replaceTileColor(tiles, glyphWidth, 2, 2);
            } else if (((*flags) & 0x20) != 0 || (image->flags & 0x20) != 0) {
                replaceTileColor(tiles, glyphWidth, 1, 9);
                replaceTileColor(tiles, glyphWidth, 2, 12);
            } else if (((*flags) & 0x80) != 0 || (image->flags & 0x80) != 0) {
                replaceTileColor(tiles, glyphWidth, 1, 8);
                replaceTileColor(tiles, glyphWidth, 2, 4);
            } else if (((*flags) & 0x400) != 0 || (image->flags & 0x400) != 0) {
                replaceTileColor(tiles, glyphWidth, 1, 5);
                replaceTileColor(tiles, glyphWidth, 2, 4);
            } else if (((*flags) & 0x100) != 0 || (image->flags & 0x100) != 0) {
                replaceTileColor(tiles, glyphWidth, 1, 14);
                replaceTileColor(tiles, glyphWidth, 2, 15);
            } else if (((*flags) & 0x200) != 0 || (image->flags & 0x200) != 0) {
                replaceTileColor(tiles, glyphWidth, 1, 11);
                replaceTileColor(tiles, glyphWidth, 2, 12);
            } else if (((*flags) & 0x4000) != 0 || (image->flags & 0x4000) != 0) {
                replaceTileColor(tiles, glyphWidth, 1, 4);
                replaceTileColor(tiles, glyphWidth, 2, 5);
            } else if (((*flags) & 0x8000) != 0 || (image->flags & 0x8000) != 0) {
                replaceTileColor(tiles, glyphWidth, 1, 6);
                replaceTileColor(tiles, glyphWidth, 2, 7);
            }
        }
        if ((u16) image->unk8 != 0) {
            replaceTileColor(tiles, glyphWidth, 0, (u16) image->unk8);
        }
        shiftTileRowRight(tiles, tilesPerRow, image->unk16 % 8, (u16) image->unk8);
        mergeGlyphTiles((u16 *) image->pixels + (image->width * (rowTile + row) + col) * TILE_HALFWORDS, tiles,
                        (u16) image->unk8, tilesPerRow);
        MIi_CpuCopy16(tiles, (u16 *) image->pixels + (image->width * (rowTile + row) + col) * TILE_HALFWORDS,
                      tilesPerRow * 0x20);
    }
    if (image->flags & 2) {
        image->unk16 += image->unk10;
    } else {
        image->unk16 += (s16) frame[0] + image->unkE;
    }
    heapFree(tiles);
    return TRUE;
}

/* Sets a window picture's unk10. */
void setWindowImageUnk10(void *picture, s16 value) {
    struct WindowImage *image = picture;

    image->unk10 = value;
}

/* Sets a window picture's unk8. */
void setWindowImageUnk8(void *picture, s16 value) {
    struct WindowImage *image = picture;

    image->unk8 = value;
}

/* Sets a window picture's unk6. */
void setWindowImageUnk6(void *picture, s16 value) {
    struct WindowImage *image = picture;

    image->unk6 = value;
}

/* Sets the graphics file of a window picture, and takes unk6, unkE and
 * unk10 from the slot that holds it. */
void setWindowImageFile(void *picture, s16 file) {
    struct WindowImage *image = picture;
    struct GfxSlot *slot;

    if (image->flags & 1) {
        slot = getSubCharGfxSlot(file);
    } else {
        slot = getMainCharGfxSlot(file);
    }
    image->file  = file;
    image->unk6  = slot->palette;
    image->unkE  = slot->unkC;
    image->unk10 = slot->unkE;
}

/* Keeps the new glyph's pixels out of the way of the canvas's own in the
 * glyph's tiles. */
void mergeGlyphTiles(u16 *pixels, u16 *tiles, s32 color, s32 tileCount) {
    s32 i;

    for (i = 0; i < tileCount * TILE_HALFWORDS; i++) {
        u16 value = pixels[i];

        if ((value & 0xF) != color) {
            tiles[i] = (u16) ((tiles[i] & 0xFFF0) | (value & 0xF));
        }
        if ((value & 0xF0) != (color << 4)) {
            tiles[i] = (u16) ((tiles[i] & 0xFF0F) | (value & 0xF0));
        }
        if ((value & 0xF00) != (color << 8)) {
            tiles[i] = (u16) ((tiles[i] & 0xF0FF) | (value & 0xF00));
        }
        if ((value & 0xF000) != (color << 12)) {
            tiles[i] = (u16) ((tiles[i] & 0xFFF) | (value & 0xF000));
        }
    }
}

/* Shifts one row of tiles to the right by a few pixels, filling from the
 * left with color. */
void shiftTileRowRight(u16 *tiles, s32 tileCount, s32 shift, u16 color) {
    s32 i;
    s32 tile;
    s32 row;
    u16 carry;

    for (i = 0; i < shift; i++) {
        for (tile = tileCount - 1; tile >= 0; tile--) {
            for (row = 0; row < 8; row++) {
                tiles[tile * TILE_HALFWORDS + row * 2 + 1] =
                    (u16) ((u16) (((tiles[tile * TILE_HALFWORDS + row * 2] >> 12) & 0xF)) |
                           (tiles[tile * TILE_HALFWORDS + row * 2 + 1] << 4));
                if (tile > 0) {
                    carry = (u16) ((tiles[(tile - 1) * TILE_HALFWORDS + row * 2 + 1] >> 12) & 0xF);
                } else {
                    carry = color;
                }
                tiles[tile * TILE_HALFWORDS + row * 2] = (u16) ((tiles[tile * TILE_HALFWORDS + row * 2] << 4) | carry);
            }
        }
    }
}

/* Returns a frame of a graphics file held in a slot with flag 4 clear. */
u16 *getMainGlyphFrame(s32 file, s32 index) {
    struct GfxSlot *slot = getMainCharGfxSlot(file);
    u16 *data            = slot->unk18;

    return &data[index * ((u16) (data[2] >> 3) * (u16) (data[3] >> 3) * TILE_HALFWORDS + 1) + FILE_HEADER];
}

/* The same, in a slot with flag 4 set. */
u16 *getSubGlyphFrame(s32 file, s32 index) {
    struct GfxSlot *slot = getSubCharGfxSlot(file);
    u16 *data            = slot->unk18;

    return &data[index * ((u16) (data[2] >> 3) * (u16) (data[3] >> 3) * TILE_HALFWORDS + 1) + FILE_HEADER];
}

/* Returns a frame's width of a graphics file held in a slot with flag 4
 * clear. */
s32 getMainGlyphWidth(s32 font, s32 c) {
    struct GfxSlot *slot = getMainCharGfxSlot(font);
    u16 *data;

    if (slot == NULL) {
        return 0;
    }
    data = slot->unk18;
    return data[c * ((u16) (data[2] >> 3) * (u16) (data[3] >> 3) * TILE_HALFWORDS + 1) + FILE_HEADER];
}

/* The same, in a slot with flag 4 set. */
s32 getSubGlyphWidth(s32 file, s32 c) {
    struct GfxSlot *slot = getSubCharGfxSlot(file);
    u16 *data;

    if (slot == NULL) {
        return 0;
    }
    data = slot->unk18;
    return data[c * ((u16) (data[2] >> 3) * (u16) (data[3] >> 3) * TILE_HALFWORDS + 1) + FILE_HEADER];
}

/* Puts a window picture's map at (x, y) of its background and loads its
 * tiles. */
void drawWindowImage(s32 x, s32 y, void *picture) {
    struct WindowImage *image = picture;

    if (image->flags & 1) {
        queueSubBgTiles((u8) image->bg, x, y, image->width, (s32) image->height, (s32) image->map);
        putSubBgChars((u8) image->bg, image->tiles, (s16) (image->width * image->height), (s32) image->pixels);
        return;
    }
    queueMainBgTiles((u8) image->bg, x, y, image->width, (s32) image->height, (s32) image->map);
    putMainBgChars((u8) image->bg, image->tiles, (s16) (image->width * image->height), (s32) image->pixels);
}

/* Puts a window picture into a window at (x, y), on the window's unk3
 * background, and redraws the window. */
void drawWindowPictureBg3(void *picture, s16 x, s16 y, u32 index) {
    struct WindowImage *image = picture;
    struct Window *window;

    window = getWindow(index);
    copyTilesToWindowMap20(index, x, y, image->width, image->height, image->map);
    if (window->flags & 1) {
        putSubBgChars(window->unk3, image->tiles, (s16) (image->width * image->height), (s32) image->pixels);
    } else {
        putMainBgChars(window->unk3, image->tiles, (s16) (image->width * image->height), (s32) image->pixels);
    }
    redrawWindow(index);
}

/* The same, on the window's unk2 background (copyTilesToWindowMap24). */
void drawWindowPictureBg2(void *picture, s16 x, s16 y, u32 index) {
    struct WindowImage *image = picture;
    struct Window *window;

    window = getWindow(index);
    copyTilesToWindowMap24(index, x, y, image->width, image->height, image->map);
    if (window->flags & 1) {
        putSubBgChars(window->unk2, image->tiles, (s16) (image->width * image->height), (s32) image->pixels);
    } else {
        putMainBgChars(window->unk2, image->tiles, (s16) (image->width * image->height), (s32) image->pixels);
    }
    redrawWindow(index);
}

/* Puts a text canvas's characters in the sprite VRAM, adds its sprites at
 * (x, y) to the OAM, and marks it. */
void drawTextCanvasSprites(void *picture, s32 x, s32 y) {
    struct TextWindow *window = picture;
    s32 i;
    union OamAttr *attrs;
    union OamAttr *attr;
    s32 attr0;
    s32 attr1;
    s32 attr2;
    s32 attr3;

    if (window->unk20 == NULL) {
        window->unk20 = allocVramTransferData(((window->width + 1) / 2) * 8);
    }
    attrs = window->unk20;
    i     = 0;
    if ((window->width + 1) / 2 > 0) {
        attr  = attrs;
        attr0 = data_02117bb0[0xC];
        attr1 = data_02117bb0[0xD];
        attr2 = data_02117bb0[0xE];
        attr3 = data_02117bb0[0xF];
        /* match depends on the guarded do-while and the s32 template
         * locals: they give the original's preheader and spill order. */
        do {
            if (x <= 0x140 && y <= 0xC0) {
                attrs[i].halfwords[0] = attr0;
                attrs[i].halfwords[1] = attr1;
                attrs[i].halfwords[2] =
                    (u16) (attr2 | (window->unkA + i) | ((u16) window->unk26 << 10) | ((u16) window->unk6 << 12));
                attrs[i].halfwords[3] = attr3;
                attr->words[0]        = (attr->words[0] & 0xFE00FFFF) | (((u32) x & 0x1FF) << 16);
                attrs[i].bytes[0]     = (u8) y;
                if (window->flags & 1) {
                    addSubOamEntry(attr, (u16) window->unk24);
                } else {
                    addMainOamEntry(attr, (u16) window->unk24);
                }
            }
            x += 0x10;
            attr++;
            i++;
        } while (i < (window->width + 1) / 2);
    }
    if (window->flags & WINDOW_IMAGE_VRAM_MAP) {
        window->unk20 = NULL;
    }
    if (window->flags & 1) {
        uploadSubNumberChars(window->unkA, (u16) window->width, (u16 *) window->unk1C);
    } else {
        uploadMainNumberChars(window->unkA, (u16) window->width, (u16 *) window->unk1C);
    }
    window->flags |= 0x800;
}

/* Repositions a text canvas's sprites at (x, y). A canvas just drawn is left
 * for its first reposition. */
void repositionTextCanvasSprites(void *picture, s32 x, s32 y) {
    struct TextWindow *window = picture;
    s32 i;
    union OamAttr *attrs;
    union OamAttr *attr;
    s32 attr0;
    s32 attr1;
    s32 attr2;
    s32 attr3;

    if (window->flags & 0x800) {
        window->flags &= ~0x800;
        return;
    }
    if (window->unk20 == NULL) {
        window->unk20 = allocVramTransferData(((window->width + 1) / 2) * 8);
    }
    attrs = window->unk20;
    i     = 0;
    if ((window->width + 1) / 2 > 0) {
        attr  = attrs;
        attr0 = data_02117bb0[0xC];
        attr1 = data_02117bb0[0xD];
        attr2 = data_02117bb0[0xE];
        attr3 = data_02117bb0[0xF];
        /* match depends on the guarded do-while and the s32 template
         * locals: they give the original's preheader and spill order. */
        do {
            if (x <= 0x140 && y <= 0xC0) {
                attrs[i].halfwords[0] = attr0;
                attrs[i].halfwords[1] = attr1;
                attrs[i].halfwords[2] =
                    (u16) (attr2 | (window->unkA + i) | ((u16) window->unk26 << 10) | ((u16) window->unk6 << 12));
                attrs[i].halfwords[3] = attr3;
                attr->words[0]        = (attr->words[0] & 0xFE00FFFF) | (((u32) x & 0x1FF) << 16);
                attrs[i].bytes[0]     = (u8) y;
                if (window->flags & 1) {
                    addSubOamEntry(attr, (u16) window->unk24);
                } else {
                    addMainOamEntry(attr, (u16) window->unk24);
                }
            }
            x += 0x10;
            attr++;
            i++;
        } while (i < (window->width + 1) / 2);
    }
    if (window->flags & WINDOW_IMAGE_VRAM_MAP) {
        window->unk20 = NULL;
    }
}

/* Sets flag 0x20 of the text flags (data_021e33cc). */
void setTextFlag20(void) {
    data_021e33cc |= 0x20;
}

/* Clears flag 0x20 of the text flags. */
void clearTextFlag20(void) {
    data_021e33cc &= ~0x20;
}

/* Sets flag 0x40 of the text flags. */
void setTextFlag40(void) {
    data_021e33cc |= 0x40;
}

/* Clears flag 0x40 of the text flags. */
void clearTextFlag40(void) {
    data_021e33cc &= ~0x40;
}

/* Sets flag 0x80 of the text flags. */
void setTextFlag80(void) {
    data_021e33cc |= 0x80;
}
