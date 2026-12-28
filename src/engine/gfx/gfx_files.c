#include "engine/gfx/gfx_files.h"
#include "engine/data.h"
#include "engine/libs.h"
#include "engine/system/system.h"
#include "engine/ui/buttons.h"
#include "engine/ui/dial.h"
#include "nitro/fs.h"
#include "nitro/g2d.h"

/* Rearranges a background's screen data in place: rearrangeScreenBlocks copies its
 * tiles, in blocks of 32 by 32, into a block of the heap, which is copied back
 * over them. width and height are passed on the stack and rearrangeScreenBlocks may
 * change the width, which goes back in the screen data; the other arguments
 * are not read. */
void rearrangeScreenData(s32 bg, struct ScreenData *screen, s32 unk2, s32 unk3, s32 unk4, s32 unk5, s32 unk6, u16 width,
                         s32 height) {
    void *buffer;

    buffer = heapAlloc(screen->size, -8);
    rearrangeScreenBlocks(screen->data, buffer, &width, &height);
    screen->width = width;
    MIi_CpuCopy16(buffer, screen->data, screen->size);
    heapFree(buffer);
}

/* Rearranges the 32 by 32 tile blocks of a screen's data into a wider
 * screen: copies the used columns of up to four blocks of src into dst, a
 * row at a time, and writes the new width. match depends on the scans and
 * the first copy loop sharing j, the outer loop using i, and the order the
 * locals are cleared, which set the register allocation and store order. */
void rearrangeScreenBlocks(u16 *src, u16 *dst, u16 *width, u16 *height) {
    s32 i;
    u16 *block1;
    u16 *block2;
    u16 *block3;
    u16 width1;
    u16 width2;
    u16 width3;
    s32 j;
    s32 k;
    s32 l;
    s32 m;

    width2 = 0;
    block2 = NULL;
    block3 = NULL;
    width1 = 0;
    width3 = 0;
    block1 = src + 0x400;
    if (*height > 32) {
        block2 = block1 + 0x400;
        block3 = block2 + 0x400;
        width1 = 32;
        for (j = 0; j < 32; j++) {
            if (block2[j] == 0) {
                width2 = j;
                break;
            }
        }
        if (j == 32) {
            width2 = 32;
        }
        for (j = 0; j < 32; j++) {
            if (block3[j] == 0) {
                width3 = j;
                break;
            }
        }
        if (j == 32) {
            width3 = 32;
        }
    } else {
        for (j = 0; j < 32; j++) {
            if (block1[j] == 0) {
                width1 = j;
                break;
            }
        }
        if (j == 32) {
            width1 = 32;
        }
    }
    for (i = 0; i < 32; i++) {
        for (j = 0; j < 32; j++) {
            *dst++ = *src++;
        }
        if (block1 != NULL) {
            for (k = 0; k < width1; k++) {
                *dst++ = *block1++;
            }
            block1 += 32 - width1;
        }
        if (block2 != NULL) {
            for (l = 0; l < width2; l++) {
                *dst++ = *block2++;
            }
            block2 += 32 - width2;
        }
        if (block3 != NULL) {
            for (m = 0; m < width3; m++) {
                *dst++ = *block3++;
            }
            block3 += 32 - width3;
        }
    }
    *width = width1 + width2 + width3 + 32;
}

/* Loads a file whole into a block of the main heap, from its end. */
void *loadWholeFileAtHeapEnd(const char *path) {
    struct FSFile file;
    void *block;
    s32 length;

    block = NULL;
    FS_InitFile(&file);
    if (FS_OpenFile(&file, path) != 0) {
        length = FS_GetLength(&file);
        block  = heapAlloc(length, -8);
        if (FS_ReadFile(&file, block, length) != length) {
            heapFree(block);
            block = NULL;
        }
        FS_CloseFile(&file);
    }
    return block;
}

/* Reads a file whole into dest; returns its length, or 0 if it cannot be
 * opened. */
s32 readWholeFile(const char *path, void *dest) {
    struct FSFile file;
    s32 length;

    FS_InitFile(&file);
    length = 0;
    if (FS_OpenFile(&file, path) != 0) {
        length = FS_GetLength(&file);
        FS_ReadFile(&file, dest, length);
        FS_CloseFile(&file);
    }
    return length;
}

/* Loads a compressed graphics file: allocates its unpacked size at the front
 * of the main heap, decompresses it into *out by its format, frees the file
 * and returns the size. */
s32 loadCompressedGfxAtFront(void *file, void *path) {
    void *loaded;
    void **out = file;
    s32 size;

    loaded = loadWholeFileAtHeapEnd(path);
    if (loaded == NULL) {
        return 0;
    }
    size = ((*(u32 *) loaded >> 8) + 0xF) & ~0xF;
    *out = heapAlloc(size, 0x10);
    if (*out == NULL) {
        heapFree(loaded);
        return 0;
    }
    switch (*(u32 *) loaded & 0xF0) {
        case 0x10:
            MI_UncompressLZ16(loaded, *out);
            break;
        case 0x20:
            MI_UncompressHuffman(loaded, *out);
            break;
        case 0x30:
            MI_UncompressRL16(loaded, *out);
            break;
    }
    heapFree(loaded);
    return size;
}

/* The same as loadCompressedGfxAtFront, the unpacked block at the end of the main heap. */
s32 loadCompressedGfxAtEnd(void *file, void *path) {
    void *loaded;
    void **out = file;
    s32 size;

    loaded = loadWholeFileAtHeapEnd(path);
    if (loaded == NULL) {
        return 0;
    }
    size = ((*(u32 *) loaded >> 8) + 0xF) & ~0xF;
    *out = heapAlloc(size, -16);
    if (*out == NULL) {
        heapFree(loaded);
        return 0;
    }
    switch (*(u32 *) loaded & 0xF0) {
        case 0x10:
            MI_UncompressLZ16(loaded, *out);
            break;
        case 0x20:
            MI_UncompressHuffman(loaded, *out);
            break;
        case 0x30:
            MI_UncompressRL16(loaded, *out);
            break;
    }
    heapFree(loaded);
    return size;
}

/* Joins a and b into dst. match depends on the while (1) loops with the
 * break: a plain while loop compiles with separate loads of the characters. */
void joinPath(char *dst, const char *a, const char *b) {
    s32 i = 0;

    while (1) {
        if (*a == 0) {
            break;
        }
        dst[i++] = *a++;
    }
    while (1) {
        if (*b == 0) {
            break;
        }
        dst[i++] = *b++;
    }
    dst[i] = 0;
}

/* Adds a color's components to a range of colors, clamping each at 31. */
void addColorToRange(u16 *colors, s32 first, s32 last, u16 color) {
    u16 tr;
    u16 tg;
    u16 tb;
    u16 r;
    u16 g;
    u16 b;
    u16 c;
    s32 i;

    tr = color & PALETTE_R_MASK;
    tg = (color & PALETTE_G_MASK) >> 5;
    tb = (color & PALETTE_B_MASK) >> 10;
    for (i = first; i <= last; i++) {
        c = colors[i];
        r = c & PALETTE_R_MASK;
        g = (c & PALETTE_G_MASK) >> 5;
        b = (c & PALETTE_B_MASK) >> 10;
        r += tr;
        g += tg;
        b += tb;
        if (r >= 31) {
            r = 31;
        }
        if (g >= 31) {
            g = 31;
        }
        if (b >= 31) {
            b = 31;
        }
        colors[i] = r | (g << 5) | (b << 10);
    }
}

/* Subtracts a color's components from a range of colors. */
void subtractColorFromRange(u16 *colors, s32 first, s32 last, u16 color) {
    s16 tr;
    s16 tg;
    s16 tb;
    u16 r;
    u16 g;
    u16 b;
    u16 c;
    s32 i;

    tr = color & PALETTE_R_MASK;
    tg = (color & PALETTE_G_MASK) >> 5;
    tb = (color & PALETTE_B_MASK) >> 10;
    for (i = first; i <= last; i++) {
        c = colors[i];
        r = c & PALETTE_R_MASK;
        g = (c & PALETTE_G_MASK) >> 5;
        b = (c & PALETTE_B_MASK) >> 10;
        r -= tr;
        g -= tg;
        b -= tb;
        /* match depends on the comparison against -1: the u16 channels keep
         * mwcc's signed 16-bit clamp form. */
        if (r < -1) {
            r = 0;
        }
        if (g < -1) {
            g = 0;
        }
        if (b < -1) {
            b = 0;
        }
        colors[i] = r | (g << 5) | (b << 10);
    }
}

/* Expands 4-bit pixels to a byte each, adding base to every one but 0. */
void expandPixels(u8 *src, u8 *dst, s32 base, u32 count) {
    u32 i;
    u8 lo;
    u8 hi;

    for (i = 0; i < count; i++) {
        lo     = *src & 0xF;
        hi     = *src >> 4;
        dst[0] = lo;
        if (lo != 0) {
            dst[0] += base;
        }
        dst[1] = hi;
        if (hi != 0) {
            dst[1] += base;
        }
        src++;
        dst += 2;
    }
}

/* Starts the task initGfxFiles and runs it once. */
void startGfxFilesTask(void) {
    struct Task *task = createTask(initGfxFiles, 0x101);

    task->onEnd = NULL;
    initGfxFiles();
}

/* Initializes the graphics files' state. */
void initGfxFiles(void) {
    memset(data_021ab7e8, 0, sizeof(data_021ab7e8));
    CLEAR(data_021abce8, sizeof(data_021abce8));
    CLEAR(data_021abc68, sizeof(data_021abc68));
    CLEAR(data_021abb68, sizeof(data_021abb68));
    data_021ab7ac = 0;
    memset(data_021ab828, 0, sizeof(data_021ab828));
    CLEAR(data_021abae8, sizeof(data_021abae8));
    CLEAR(data_021aba68, sizeof(data_021aba68));
    CLEAR(data_021ab9e8, sizeof(data_021ab9e8));
    data_021ab7a4 = 0;
}

/* The size in bytes of a palette file's colors: for a compressed one, its
 * count of palettes of 16 colors, or of 256 (format 4, GX_TEXFMT_PLTT256). The
 * file stays an s32 and the palette a void * for the callers that pass them
 * so (menus/digimon/item_menu_icons.c passes a u8 *). */
u32 getPaletteSize(s32 file, void *data) {
    struct NNSG2dPaletteData *palette = data;
    u16 *compressInfo; /* NNSG2dPaletteCompressInfo, its count of palettes first */
    s32 colors;

    compressInfo = NULL;
    if (NNS_G2dGetUnpackedPaletteCompressInfo(file, &compressInfo) != 0) {
        colors = 16;
        if (palette->fmt == 4) {
            colors = 256;
        }
        return *compressInfo * colors * 2;
    }
    return palette->szByte;
}

/* Closes every dial's slot. */
void initDials(void) {
    s32 i;

    for (i = 0; i < DIAL_COUNT; i++) {
        DIAL_TASK_IDS[i] = -1;
    }
}
