#define ENGINE_BG_BG_LAYERS_SOURCE
#include "engine/bg/bg_layers.h"
#include "engine/bg/bg_affine.h"
#include "engine/data.h"
#include "engine/gfx/gfx_files.h"
#include "engine/libs.h"
#include "engine/palette/palette_fade.h"
#include "engine/system/display.h"
#include "engine/system/system.h"
#include "nitro/g2.h"
#include "nitro/g2d.h"
#include "nitro/gx.h"

/* A BG layer's control register: its bits, as the SDK's bitfield union. */
union BgControl16 {
    /* 0x0 */ u16 raw;
    struct {
        u16 priority : 2;
        u16 charBase : 4;
        u16 mosaic : 1;
        u16 colorMode : 1;
        u16 screenBase : 5;
        u16 bgExtPltt : 1;
        u16 screenSize : 2;
    } bits;
};

/* Writes params's tiles to its BG layer of the main screen. */
struct BgData *copyMainBgScreen(u8 *params) {
    s32 screen;

    screen = getMainBgScreen(*params);
    return copyBgScreenRect(params, screen, getMainBgScreenSize(*params));
}

/* Writes params's tiles to its BG layer of the sub screen. */
struct BgData *copySubBgScreen(u8 *params) {
    s32 screen;

    screen = getSubBgScreen(*params);
    return copyBgScreenRect(params, screen, getSubBgScreenSize(*params));
}

/* The main screen's BG layer index, as its point address. */
s32 getMainBgScreen(s32 index) {
    if (index == 0) {
        return G2_GetBG0ScrPtr();
    }
    if (index == 1) {
        return G2_GetBG1ScrPtr();
    }
    if (index == 2) {
        return G2_GetBG2ScrPtr();
    }
    if (index == 3) {
        return G2_GetBG3ScrPtr();
    }
}

/* The sub screen's BG layer index, as its point address. */
s32 getSubBgScreen(s32 index) {
    if (index == 0) {
        return G2S_GetBG0ScrPtr();
    }
    if (index == 1) {
        return G2S_GetBG1ScrPtr();
    }
    if (index == 2) {
        return G2S_GetBG2ScrPtr();
    }
    if (index == 3) {
        return G2S_GetBG3ScrPtr();
    }
}

/* The size of one of the main screen's BG layers: 0 to 3 for the four
 * screen block layouts. */
s32 getMainBgScreenSize(s32 index) {
    union BgControl16 control0;
    union BgControl16 control1;
    union BgControl16 control2;
    union BgControl16 control3;
    vu16 raw0;
    vu16 raw1;
    vu16 raw2;
    vu16 raw3;

    if (index == 0) {
        raw0         = REG_BG0CNT;
        control0.raw = raw0;
        return control0.bits.screenSize;
    }
    if (index == 1) {
        raw1         = REG_BG1CNT;
        control1.raw = raw1;
        return control1.bits.screenSize;
    }
    if (index == 2) {
        raw2         = REG_BG2CNT;
        control2.raw = raw2;
        return control2.bits.screenSize;
    }
    if (index == 3) {
        raw3         = REG_BG3CNT;
        control3.raw = raw3;
        return control3.bits.screenSize;
    }
}

/* The same for the sub screen. */
s32 getSubBgScreenSize(s32 index) {
    union BgControl16 control0;
    union BgControl16 control1;
    union BgControl16 control2;
    union BgControl16 control3;
    vu16 raw0;
    vu16 raw1;
    vu16 raw2;
    vu16 raw3;

    if (index == 0) {
        raw0         = REG_DB_BG0CNT;
        control0.raw = raw0;
        return control0.bits.screenSize;
    }
    if (index == 1) {
        raw1         = REG_DB_BG1CNT;
        control1.raw = raw1;
        return control1.bits.screenSize;
    }
    if (index == 2) {
        raw2         = REG_DB_BG2CNT;
        control2.raw = raw2;
        return control2.bits.screenSize;
    }
    if (index == 3) {
        raw3         = REG_DB_BG3CNT;
        control3.raw = raw3;
        return control3.bits.screenSize;
    }
}

/* Copies a rectangle of a BG layer's screen (params is a struct ScreenCopy)
 * into a buffer of tiles, clipped to the screen and split at the right 32
 * tile block boundary, and queues the tiles to screen in VRAM. */
struct BgData *copyBgScreenRect(u8 *params, s32 screen, s32 size) {
    struct ScreenCopy *copy = (struct ScreenCopy *) params;
    struct BgData *data;
    struct VramCopy transfer;
    s16 maxWidth;
    s16 maxHeight;
    s16 x;
    s16 y;
    s16 width;
    s16 height;
    s16 firstWidth;
    s16 secondWidth;
    s32 row;

    maxWidth  = data_021365c8[size].width;
    maxHeight = data_021365c8[size].height;
    if (copy->x < 0) {
        x     = 0;
        width = copy->width + copy->x;
    } else {
        x     = copy->x;
        width = copy->width;
    }
    if (copy->y < 0) {
        y      = 0;
        height = copy->height + copy->y;
    } else {
        y      = copy->y;
        height = copy->height;
    }
    if (x + width > maxWidth) {
        width = maxWidth - x;
    }
    if (y + height > maxHeight) {
        height = maxHeight - y;
    }
    if (x >= maxWidth || y >= maxHeight) {
        return NULL;
    }
    if (x + width < 0 || y + height < 0) {
        return NULL;
    }
    if (width < 1 || height < 1) {
        return NULL;
    }
    data = buildBgTileBuffer((s16) (copy->srcX + (x - copy->x)), (s16) (copy->srcY + (y - copy->y)), width, height, params);
    if (x < 0x20 && x + width > 0x20) {
        firstWidth  = 0x20 - x;
        secondWidth = width - firstWidth;
    } else {
        firstWidth  = width;
        secondWidth = 0;
    }
    for (row = 0; row < height; row++) {
        transfer.flags = 2;
        transfer.src   = (u8 *) data + row * width * 2 + 4;
        transfer.dest  = (void *) (screen + getBgScreenOffset(size, x, y + row));
        transfer.size  = firstWidth * 2;
        queueVramTransfer(&transfer);
        if (secondWidth != 0) {
            transfer.flags = 2;
            transfer.src   = (u8 *) data + row * width * 2 + firstWidth * 2 + 4;
            transfer.dest  = (void *) (screen + getBgScreenOffset(size, x + firstWidth, y + row));
            transfer.size  = secondWidth * 2;
            queueVramTransfer(&transfer);
        }
    }
    return data;
}

/* Clears a rectangle of a BG layer's screen: fills the copy with the base
 * attributes on the sub screen (clearSubBgRect) or main screen. */
void clearMainBgRect(s32 bg, s16 x, s16 y, s16 width, s16 height, u16 data) {
    struct Rect rect;
    struct BgData *copy;
    s32 size;

    size        = getMainBgScreenSize(bg);
    rect.x      = x;
    rect.y      = y;
    rect.width  = width;
    rect.height = height;
    clipBgRect(&rect, size);
    if (rect.width <= 0) {
        return;
    }
    copy = (struct BgData *) allocVramTransferData(rect.width * rect.height * 2);
    MIi_CpuClear16(data, copy, rect.width * rect.height * 2);
    queueMainBgTiles(bg, rect.x, rect.y, rect.width, rect.height, (s32) copy);
}

/* The same for the sub screen. */
void clearSubBgRect(s32 bg, s16 x, s16 y, s16 width, s16 height, u16 data) {
    struct Rect rect;
    struct BgData *copy;
    s32 size;

    size        = getSubBgScreenSize(bg);
    rect.x      = x;
    rect.y      = y;
    rect.width  = width;
    rect.height = height;
    clipBgRect(&rect, size);
    if (rect.width <= 0) {
        return;
    }
    copy = (struct BgData *) allocVramTransferData(rect.width * rect.height * 2);
    MIi_CpuClear16(data, copy, rect.width * rect.height * 2);
    queueSubBgTiles(bg, rect.x, rect.y, rect.width, rect.height, (s32) copy);
}

/* Clips a rectangle to the screen size code: clips negative positions and
 * edges past the screen, and clears it when nothing is left. */
void clipBgRect(struct Rect *rect, s32 size) {
    s16 maxWidth;
    s16 maxHeight;

    maxWidth  = data_021365c8[size].width;
    maxHeight = data_021365c8[size].height;
    if (rect->x < 0) {
        rect->width += rect->x;
        rect->x = 0;
    }
    if (rect->y < 0) {
        rect->height += rect->y;
        rect->y = 0;
    }
    if (rect->x + rect->width > maxWidth) {
        rect->width = maxWidth - rect->x;
    }
    if (rect->y + rect->height > maxHeight) {
        rect->height = maxHeight - rect->y;
    }
    if (rect->x >= maxWidth || rect->y >= maxHeight || rect->width <= 0 || rect->height <= 0 || rect->x + rect->width < 1 ||
        rect->y + rect->height < 1) {
        rect->y      = 0;
        rect->x      = rect->y;
        rect->height = 0;
        rect->width  = rect->height;
    }
}

/* Runs queueBgTiles on the main screen's BG layer. */
void queueMainBgTiles(s32 layer, s16 x, s16 y, s16 width, s16 height, s32 src) {
    s32 screen;

    screen = getMainBgScreen(layer);
    queueBgTiles(x, y, width, height, (u16 *) src, screen, getMainBgScreenSize(layer));
}

/* Runs queueBgTiles on the sub screen's BG layer. */
void queueSubBgTiles(s32 layer, s16 x, s16 y, s16 width, s16 height, s32 src) {
    s32 screen;

    screen = getSubBgScreen(layer);
    queueBgTiles(x, y, width, height, (u16 *) src, screen, getSubBgScreenSize(layer));
}

/* Queues a rectangle of tiles, a row at a time, from src to the screen
 * buffer at the layer's starting address, splitting at column 32 when it
 * crosses it. */
void queueBgTiles(s16 x, s16 y, s16 width, s16 height, u16 *src, s32 screen, s32 size) {
    struct VramCopy copy;
    s16 firstWidth;
    s16 secondWidth;
    s32 row;
    u16 *srcRow;

    if (x < 0x20 && x + width > 0x20) {
        firstWidth  = 0x20 - x;
        secondWidth = width - firstWidth;
    } else {
        firstWidth  = width;
        secondWidth = 0;
    }
    for (row = 0; row < height; row++) {
        srcRow     = &src[row * width];
        copy.flags = 2;
        copy.src   = srcRow;
        copy.dest  = (void *) (screen + getBgScreenOffset(size, x, y + row));
        copy.size  = firstWidth * 2;
        queueVramTransfer(&copy);
        if (secondWidth != 0) {
            copy.flags = 2;
            copy.src   = srcRow + firstWidth;
            copy.dest  = (void *) (screen + getBgScreenOffset(size, x + firstWidth, y + row));
            copy.size  = secondWidth * 2;
            queueVramTransfer(&copy);
        }
    }
    DC_FlushRange(src, width * height);
}

/* Writes a rectangle of source tiles into a buffer of width by height tiles,
 * adding attr (the character base and palette) to each tile, and returns the
 * buffer. */
struct BgData *buildBgTileBuffer(s16 x, s16 y, s16 width, s16 height, u8 *params) {
    struct ScreenCopy *copy = (struct ScreenCopy *) params;
    struct BgData *data;
    s16 size;
    u16 attr;

    data       = (struct BgData *) allocVramTransferData(width * height * 2 + 4);
    attr       = (u16) (copy->unk2 + ((u16) copy->unk4 << 12));
    data->unk0 = width;
    data->unk2 = height;
    size       = 0;
    if (copy->srcWidth > 0x20) {
        size = 1;
    }
    if (copy->srcHeight > 0x20) {
        size += 2;
    }
    copyBgTilesRectFromParams(x, y, width, height, copy->srcWidth, copy->src, data->data, size, attr);
    return data;
}

/* Sets up copyBgTilesRect's arguments from its parameters. */
void copyBgTilesRectFromParams(s16 x, s16 y, s16 width, s16 height, s16 srcWidth, void *src, void *dest, s16 size, u16 attr) {
    struct Rect rect;

    rect.x      = x;
    rect.y      = y;
    rect.width  = width;
    rect.height = height;
    copyBgTilesRect(rect, srcWidth, src, 0, 0, width, dest, size, attr);
}

/* Copies rect's tiles from the source map of tileWidth tiles a row into the
 * destination map at (x, y) with rows width tiles long, adding attr to each
 * tile; a null source fills the destination with attr. The source rect is
 * split at column 32. */
void copyBgTilesRect(struct Rect rect, s16 tileWidth, void *data, s16 x, s16 y, s16 width, void *map, s32 size, u16 attr) {
    s16 firstWidth;
    s16 secondWidth;
    s32 row;
    s32 col;
    u16 *src;

    if (rect.x < 0x20 && rect.x + rect.width > 0x20) {
        firstWidth  = 0x20 - rect.x;
        secondWidth = rect.width - firstWidth;
    } else {
        firstWidth  = rect.width;
        secondWidth = 0;
    }
    if (tileWidth > 0x20) {
        tileWidth = 0x20;
    }
    if (data == NULL) {
        for (row = 0; row < rect.height; row++) {
            for (col = 0; col < rect.width; col++) {
                ((u16 *) map)[x + col + width * (y + row)] = attr;
            }
        }
        return;
    }
    for (row = 0; row < rect.height; row++) {
        src = (u16 *) ((u8 *) data + getBgMapOffset(size, rect.x, rect.y + row, tileWidth));
        for (col = 0; col < firstWidth; col++) {
            ((u16 *) map)[x + col + width * (y + row)] = src[col] + attr;
        }
        if (secondWidth != 0) {
            src = (u16 *) ((u8 *) data + getBgMapOffset(size, rect.x + firstWidth, rect.y + row, tileWidth));
            for (col = 0; col < secondWidth; col++) {
                /* The destination column adds y, as the original does. */
                ((u16 *) map)[y + col + (width * (y + row) + firstWidth)] = src[col] + attr;
            }
        }
    }
}

/* The offset in bytes of tile (x, y) in a BG screen of the given size: the
 * screen is made of 32x32 tile blocks. */
s32 getBgScreenOffset(s32 size, s16 x, s16 y) {
    s32 offset;

    offset = ((x & 0x1F) + ((y & 0x1F) << 5)) * 2;
    if ((x & 0x3F) > 0x1F) {
        offset += BG_SCREEN_RIGHT_OFFSETS[size * 4];
    }
    if ((y & 0x3F) > 0x1F) {
        offset += BG_SCREEN_LOWER_OFFSETS[size * 4];
    }
    return offset;
}

/* As getBgScreenOffset, for a map whose rows are width tiles long. */
s32 getBgMapOffset(s32 size, s16 x, s16 y, s16 width) {
    s32 offset;

    offset = (((y & 0x1F) * width) + (x & 0x1F)) * 2;
    if ((x & 0x3F) > 0x1F) {
        offset += BG_SCREEN_RIGHT_OFFSETS[size * 4];
    }
    if ((y & 0x3F) > 0x1F) {
        offset += BG_SCREEN_LOWER_OFFSETS[size * 4];
    }
    return offset;
}

/* Loads a BG layer of the main screen (loadMainBg) and flushes its data. */
struct BgData *loadMainBgAndFlush(void *params) {
    struct BgData *data;

    data = loadMainBg(params);
    if (data != NULL) {
        DC_FlushRange(data->data, data->unk0 * data->unk2);
    }
    return data;
}

/* Loads a BG layer of the sub screen (loadSubBg) and flushes its data. */
struct BgData *loadSubBgAndFlush(void *params) {
    struct BgData *data;

    data = loadSubBg(params);
    if (data != NULL) {
        DC_FlushRange(data->data, data->unk0 * data->unk2);
    }
    return data;
}

/* Loads a main screen background layer's graphics, palette and map from a
 * struct BgLayer, returning its tiles. */
u16 loadMainBgLayer(struct BgGraphics *gfx, u8 bg, s16 charBase, s8 unk4, s16 x, s16 y, s16 width, s16 height, s16 srcX,
                    s16 srcY) {
    struct BgLayer layer;

    layer.bg           = bg;
    layer.charBase     = charBase;
    layer.unk4         = unk4;
    layer.paletteCount = getPaletteSize((s32) gfx->paletteFile, gfx->palette) >> 4;
    layer.x            = x;
    layer.y            = y;
    layer.width        = width;
    layer.height       = height;
    layer.srcX         = srcX;
    layer.srcY         = srcY;
    layer.palette      = gfx->palette;
    layer.chars        = gfx->chars;
    layer.screen       = gfx->screen;
    loadMainBgAndFlush(&layer);
    return (u16) layer.charBase;
}

/* The same for the sub screen. */
u16 loadSubBgLayer(struct BgGraphics *gfx, u8 bg, s16 charBase, s8 unk4, s16 x, s16 y, s16 width, s16 height, s16 srcX,
                   s16 srcY) {
    struct BgLayer layer;

    layer.bg           = bg;
    layer.charBase     = charBase;
    layer.unk4         = unk4;
    layer.paletteCount = getPaletteSize((s32) gfx->paletteFile, gfx->palette) >> 4;
    layer.x            = x;
    layer.y            = y;
    layer.width        = width;
    layer.height       = height;
    layer.srcX         = srcX;
    layer.srcY         = srcY;
    layer.palette      = gfx->palette;
    layer.chars        = gfx->chars;
    layer.screen       = gfx->screen;
    loadSubBgAndFlush(&layer);
    return (u16) layer.charBase;
}

/* Loads a BG layer of the main screen from a struct BgLayer: its characters,
 * its screen map into a buffer of tiles, and its palette. */
struct BgData *loadMainBg(void *params) {
    struct BgLayer *layer = params;
    struct ScreenCopy copy;
    struct BgData *data;

    data = NULL;
    if (layer->chars != NULL) {
        layer->charBase = loadMainBgChars(layer->bg, layer->charBase, layer->chars);
    }
    if (layer->screen != NULL) {
        copy.bg        = layer->bg;
        copy.unk2      = layer->charBase;
        copy.unk4      = layer->unk4;
        copy.x         = layer->x;
        copy.y         = layer->y;
        copy.srcX      = layer->srcX;
        copy.srcY      = layer->srcY;
        copy.width     = layer->width;
        copy.height    = layer->height;
        copy.src       = layer->screen->data;
        copy.srcWidth  = (u32) layer->screen->width >> 3;
        copy.srcHeight = (u32) layer->screen->height >> 3;
        data           = copyMainBgScreen((u8 *) &copy);
    }
    if (layer->palette != NULL) {
        loadMainPalette((u16) ((u16) copy.unk4 << 4), (u16) (layer->paletteCount << 4), (s32) layer->palette->pRawData);
    }
    return data;
}

/* The same for the sub screen. */
struct BgData *loadSubBg(void *params) {
    struct BgLayer *layer = params;
    struct ScreenCopy copy;
    struct BgData *data;

    data = NULL;
    if (layer->chars != NULL) {
        layer->charBase = loadSubBgChars(layer->bg, layer->charBase, layer->chars);
    }
    if (layer->screen != NULL) {
        copy.bg        = layer->bg;
        copy.unk2      = layer->charBase;
        copy.unk4      = layer->unk4;
        copy.x         = layer->x;
        copy.y         = layer->y;
        copy.srcX      = layer->srcX;
        copy.srcY      = layer->srcY;
        copy.width     = layer->width;
        copy.height    = layer->height;
        copy.src       = layer->screen->data;
        copy.srcWidth  = (u32) layer->screen->width >> 3;
        copy.srcHeight = (u32) layer->screen->height >> 3;
        data           = copySubBgScreen((u8 *) &copy);
    }
    if (layer->palette != NULL) {
        loadSubPalette((u16) ((u16) copy.unk4 << 4), (u16) (layer->paletteCount << 4), (s32) layer->palette->pRawData);
    }
    return data;
}

/* Clears both screens' BG scroll offsets. */
void clearBgOffsets(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        MAIN_BG_OFFSETS[i].x = 0;
        MAIN_BG_OFFSETS[i].y = 0;
        SUB_BG_OFFSETS[i].x  = 0;
        SUB_BG_OFFSETS[i].y  = 0;
    }
}

/* Writes the BG layers' offsets to the registers, at VBlank; BG 2 and 3 only
 * when isMainBg2Affine and the like say so. */
void applyBgOffsets(void) {
    REG_BG0OFS = (MAIN_BG_OFFSETS[0].x & BG_OFFSET_MASK) | (0x01FF0000 & (MAIN_BG_OFFSETS[0].y << 0x10));
    REG_BG1OFS = (MAIN_BG_OFFSETS[1].x & BG_OFFSET_MASK) | (0x01FF0000 & (MAIN_BG_OFFSETS[1].y << 0x10));
    if (isMainBg2Affine() == 0) {
        REG_BG2OFS = (MAIN_BG_OFFSETS[2].x & BG_OFFSET_MASK) | (0x01FF0000 & (MAIN_BG_OFFSETS[2].y << 0x10));
    }
    if (isMainBg3Affine() == 0) {
        REG_BG3OFS = (MAIN_BG_OFFSETS[3].x & BG_OFFSET_MASK) | (0x01FF0000 & (MAIN_BG_OFFSETS[3].y << 0x10));
    }
    REG_DB_BG0OFS = (SUB_BG_OFFSETS[0].x & BG_OFFSET_MASK) | (0x01FF0000 & (SUB_BG_OFFSETS[0].y << 0x10));
    REG_DB_BG1OFS = (SUB_BG_OFFSETS[1].x & BG_OFFSET_MASK) | (0x01FF0000 & (SUB_BG_OFFSETS[1].y << 0x10));
    if (isSubBg2Affine() == 0) {
        REG_DB_BG2OFS = (SUB_BG_OFFSETS[2].x & BG_OFFSET_MASK) | (0x01FF0000 & (SUB_BG_OFFSETS[2].y << 0x10));
    }
    if (isSubBg3Affine() != 0) {
        return;
    }
    REG_DB_BG3OFS = (SUB_BG_OFFSETS[3].x & BG_OFFSET_MASK) | (0x01FF0000 & (SUB_BG_OFFSETS[3].y << 0x10));
}

/* Sets one of the main screen's BG layers' scroll offsets, in pixels. */
void setMainBgOffset(s32 index, s16 x, s16 y) {
    MAIN_BG_OFFSETS[index].x = x;
    MAIN_BG_OFFSETS[index].y = y;
}

/* The same for the sub screen. */
void setSubBgOffset(s32 index, s16 x, s16 y) {
    SUB_BG_OFFSETS[index].x = x;
    SUB_BG_OFFSETS[index].y = y;
}

/* Reads one of the main screen's BG layers' scroll offsets, in pixels. */
void getMainBgOffset(s32 index, s16 *x, s16 *y) {
    *x = MAIN_BG_OFFSETS[index].x;
    *y = MAIN_BG_OFFSETS[index].y;
}

/* The same for the sub screen. */
void getSubBgOffset(s32 index, s16 *x, s16 *y) {
    *x = SUB_BG_OFFSETS[index].x;
    *y = SUB_BG_OFFSETS[index].y;
}

/* Sets the bases of the main screen's VRAM stacks and empties them, then
 * empties its top stacks (initMainVramTopStacks). */
void initMainVramStacks(s16 base0, s16 base1, s16 base2, s16 base3, s16 base4) {
    MAIN_VRAM_STACKS[0].base  = base0;
    MAIN_VRAM_STACKS[1].base  = base1;
    MAIN_VRAM_STACKS[2].base  = base2;
    MAIN_VRAM_STACKS[3].base  = base3;
    MAIN_VRAM_STACKS[0].count = 0;
    MAIN_VRAM_STACKS[1].count = 0;
    MAIN_VRAM_STACKS[2].count = 0;
    MAIN_VRAM_STACKS[3].count = 0;
    MAIN_VRAM_STACKS[4].count = 0;
    MAIN_VRAM_STACKS[4].base  = base4;
    initMainVramTopStacks(VRAM_STACK_TOP, VRAM_STACK_TOP, VRAM_STACK_TOP, VRAM_STACK_TOP, VRAM_STACK_TOP);
}

/* Sets the bases of the sub screen's VRAM stacks and empties them, then
 * empties its top stacks (initSubVramTopStacks). */
void initSubVramStacks(s16 base0, s16 base1, s16 base2, s16 base3, s16 base4) {
    SUB_VRAM_STACKS[0].base  = base0;
    SUB_VRAM_STACKS[1].base  = base1;
    SUB_VRAM_STACKS[2].base  = base2;
    SUB_VRAM_STACKS[3].base  = base3;
    SUB_VRAM_STACKS[0].count = 0;
    SUB_VRAM_STACKS[1].count = 0;
    SUB_VRAM_STACKS[2].count = 0;
    SUB_VRAM_STACKS[3].count = 0;
    SUB_VRAM_STACKS[4].count = 0;
    SUB_VRAM_STACKS[4].base  = base4;
    initSubVramTopStacks(VRAM_STACK_TOP, VRAM_STACK_TOP, VRAM_STACK_TOP, VRAM_STACK_TOP, VRAM_STACK_TOP);
}

/* Sets the bases of the main screen's top VRAM stacks and empties them. */
void initMainVramTopStacks(s16 base0, s16 base1, s16 base2, s16 base3, s16 base4) {
    MAIN_VRAM_TOP_STACKS[0].count = 0;
    MAIN_VRAM_TOP_STACKS[0].base  = base0;
    MAIN_VRAM_TOP_STACKS[1].count = 0;
    MAIN_VRAM_TOP_STACKS[1].base  = base1;
    MAIN_VRAM_TOP_STACKS[2].count = 0;
    MAIN_VRAM_TOP_STACKS[2].base  = base2;
    MAIN_VRAM_TOP_STACKS[3].count = 0;
    MAIN_VRAM_TOP_STACKS[3].base  = base3;
    MAIN_VRAM_TOP_STACKS[4].count = 0;
    MAIN_VRAM_TOP_STACKS[4].base  = base4;
}

/* Sets the bases of the sub screen's top VRAM stacks and empties them. */
void initSubVramTopStacks(s16 base0, s16 base1, s16 base2, s16 base3, s16 base4) {
    SUB_VRAM_TOP_STACKS[0].count = 0;
    SUB_VRAM_TOP_STACKS[0].base  = base0;
    SUB_VRAM_TOP_STACKS[1].count = 0;
    SUB_VRAM_TOP_STACKS[1].base  = base1;
    SUB_VRAM_TOP_STACKS[2].count = 0;
    SUB_VRAM_TOP_STACKS[2].base  = base2;
    SUB_VRAM_TOP_STACKS[3].count = 0;
    SUB_VRAM_TOP_STACKS[3].base  = base3;
    SUB_VRAM_TOP_STACKS[4].count = 0;
    SUB_VRAM_TOP_STACKS[4].base  = base4;
}

/* Pushes size tiles onto the main screen's VRAM stack, returning the stack's
 * new count. */
u8 pushMainVram(s32 index, s32 size) {
    s32 count;

    count = ++MAIN_VRAM_STACKS[index].count;
    if (count < 0x3F) {
        ((s16 *) &MAIN_VRAM_STACKS[index])[count + 1] = ((s16 *) &MAIN_VRAM_STACKS[index])[count] + size;
    }
    return count;
}

/* The same for the sub screen. */
u8 pushSubVram(s32 index, s32 size) {
    s32 count;

    count = ++SUB_VRAM_STACKS[index].count;
    if (count < 0x3F) {
        ((s16 *) &SUB_VRAM_STACKS[index])[count + 1] = ((s16 *) &SUB_VRAM_STACKS[index])[count] + size;
    }
    return count;
}

/* Allocates size tiles from the main screen's VRAM stack, returning where
 * they start. */
s16 allocMainVram(s32 index, s32 size) {
    s16 *marks = (s16 *) &MAIN_VRAM_STACKS[index];
    s32 count;

    count = pushMainVram(index, size);
    return marks[count];
}

/* The same for the sub screen. */
s16 allocSubVram(s32 index, s32 size) {
    s16 *marks = (s16 *) &SUB_VRAM_STACKS[index];
    s32 count;

    count = pushSubVram(index, size);
    return marks[count];
}

/* Pops the main screen's VRAM stack back to the mark matching value. */
void popMainVramToMark(s32 index, u16 mark) {
    s32 i;

    if (MAIN_VRAM_STACKS[index].count == 0) {
        return;
    }
    mark &= 0x3FF;
    for (i = 1; i <= MAIN_VRAM_STACKS[index].count; i++) {
        if (((s16 *) &MAIN_VRAM_STACKS[index])[i] == mark) {
            MAIN_VRAM_STACKS[index].count = i - 1;
            return;
        }
    }
}

/* The same for the sub screen. */
void popSubVramToMark(s32 index, u16 mark) {
    s32 i;

    if (SUB_VRAM_STACKS[index].count == 0) {
        return;
    }
    mark &= 0x3FF;
    for (i = 1; i <= SUB_VRAM_STACKS[index].count; i++) {
        if (((s16 *) &SUB_VRAM_STACKS[index])[i] == mark) {
            SUB_VRAM_STACKS[index].count = i - 1;
            return;
        }
    }
}

/* Pops the most recent allocation from the main screen's VRAM stack. */
void popMainVram(s32 index) {
    struct VramStack *stack = &MAIN_VRAM_STACKS[index];

    if (stack->count != 0) {
        stack->count--;
    }
}

/* Allocates size tiles from the main screen's top VRAM stack, returning
 * where they start. */
s16 allocMainVramTop(s32 index, s16 size) {
    s32 count;

    count = ++MAIN_VRAM_TOP_STACKS[index].count;
    if (count > 0x40) {
        OS_Terminate();
    }
    if (count < 0x3F) {
        ((s16 *) &MAIN_VRAM_TOP_STACKS[index])[count + 1] = ((s16 *) &MAIN_VRAM_TOP_STACKS[index])[count] - size;
        if (((s16 *) &MAIN_VRAM_TOP_STACKS[index])[count + 1] < 0) {
            OS_Terminate();
        }
    }
    return ((s16 *) &MAIN_VRAM_TOP_STACKS[index])[count + 1];
}

/* The same for the sub screen. */
s16 allocSubVramTop(s32 index, s16 size) {
    s32 count;

    count = ++SUB_VRAM_TOP_STACKS[index].count;
    if (count > 0x40) {
        OS_Terminate();
    }
    if (count < 0x3F) {
        ((s16 *) &SUB_VRAM_TOP_STACKS[index])[count + 1] = ((s16 *) &SUB_VRAM_TOP_STACKS[index])[count] - size;
        if (((s16 *) &SUB_VRAM_TOP_STACKS[index])[count + 1] < 0) {
            OS_Terminate();
        }
    }
    return ((s16 *) &SUB_VRAM_TOP_STACKS[index])[count + 1];
}

/* Pops the main screen's top VRAM stack back to the mark matching value. */
void popMainVramTopToMark(s32 index, u16 mark) {
    s32 i;

    if (MAIN_VRAM_TOP_STACKS[index].count == 0) {
        return;
    }
    mark &= 0x3FF;
    for (i = 0; i < MAIN_VRAM_TOP_STACKS[index].count; i++) {
        if (((s16 *) &MAIN_VRAM_TOP_STACKS[index])[i + 2] == mark) {
            MAIN_VRAM_TOP_STACKS[index].count = i;
            return;
        }
    }
}

/* The same for the sub screen. */
void popSubVramTopToMark(s32 index, u16 mark) {
    s32 i;

    if (SUB_VRAM_TOP_STACKS[index].count == 0) {
        return;
    }
    mark &= 0x3FF;
    for (i = 0; i < SUB_VRAM_TOP_STACKS[index].count; i++) {
        if (((s16 *) &SUB_VRAM_TOP_STACKS[index])[i + 2] == mark) {
            SUB_VRAM_TOP_STACKS[index].count = i;
            return;
        }
    }
}

/* Starts the sound task, loads sound group 0 and keeps the sound heap's level. */
void startSoundTask(void) {
    struct SoundTask *task;

    task = createTask(runSoundTask, 0xF000);
    NNS_SndHandleInit(&task->bgmHandle);
    NNS_SndHandleInit(&task->soundHandle);
    NNS_SndHandleInit(&task->groupSoundHandle);
    SOUND_TASK_ID    = task->task.id;
    task->state      = SOUND_TASK_RUN;
    task->bgm        = SOUND_NONE;
    task->nextBgm    = SOUND_NONE;
    task->sound      = SOUND_NONE;
    task->nextSound  = SOUND_NONE;
    task->soundGroup = SOUND_NONE;
    task->unk38      = 1;
    task->fadeTimer  = 0;
    task->fadeFrames = SOUND_FADE_FRAMES;
    task->baseLevel  = -1;
    task->bgmLevel   = -1;
    task->soundLevel = -1;
    NNS_SndArcLoadSeqArc(0, SOUND_HEAP);
    NNS_SndArcLoadBank(0, SOUND_HEAP);
    task->baseLevel = NNS_SndHeapSaveState(SOUND_HEAP);
}

/* The sound task's per-frame update: starts and stops what the requests ask
 * for, waits out BGM fades, and passes unk38 to NNS_SndPlayerPauseAll. */
void runSoundTask(void) {
    struct SoundTask *task = (struct SoundTask *) getCurrentTask();

    switch (task->state) {
        case SOUND_TASK_RUN:
            updateSound(task);
            updateBgm(task);
            break;
        case SOUND_TASK_FADE_OUT:
            if (task->fadeTimer-- != 0) {
                break;
            }
            task->bgm   = SOUND_NONE;
            task->state = SOUND_TASK_RUN;
            NNS_SndHeapLoadState(SOUND_HEAP, task->bgmLevel - 1);
            break;
        case SOUND_TASK_SET_UNK38:
            NNS_SndPlayerPauseAll(task->unk38);
            if (task->unk38 == 1) {
                task->unk38 = 0;
            } else {
                task->unk38 = 1;
            }
            task->state = SOUND_TASK_RUN;
            break;
    }
}

/* Starts the BGM request, fading the playing BGM out first when there is one. */
void updateBgm(struct SoundTask *task) {
    s16 seq;
    s16 group;

    switch (task->nextBgm) {
        case SOUND_STOP:
            NNS_SndPlayerStopSeq(&task->bgmHandle, task->fadeFrames);
            task->fadeTimer = task->fadeFrames;
            task->state     = SOUND_TASK_FADE_OUT;
            task->nextBgm   = SOUND_NONE;
            break;
        case SOUND_NONE:
            break;
        default:
            seq   = BGM_SEQS[task->nextBgm].seq;
            group = BGM_SEQS[task->nextBgm].group;
            if (task->bgm == SOUND_NONE) {
                NNS_SndArcLoadBank(group, SOUND_HEAP);
                NNS_SndArcLoadSeq(seq, SOUND_HEAP);
                NNS_SndArcPlayerStartSeq(&task->bgmHandle, seq);
                task->bgmLevel = NNS_SndHeapSaveState(SOUND_HEAP);
                task->bgm      = task->nextBgm;
                task->nextBgm  = SOUND_NONE;
            } else {
                NNS_SndPlayerStopSeq(&task->bgmHandle, task->fadeFrames);
                task->fadeTimer = task->fadeFrames;
                task->state     = SOUND_TASK_FADE_OUT;
            }
            break;
    }
}

/* Starts the sound request when the BGM request is finished, or stops the
 * playing sound when asked to. */
void updateSound(struct SoundTask *task) {
    if (task->nextBgm != SOUND_NONE) {
        return;
    }
    switch (task->nextSound) {
        case SOUND_STOP:
            if (SOUND_GROUPS[task->sound] == 0) {
                NNS_SndPlayerStopSeq(&task->soundHandle, 1);
            } else {
                NNS_SndPlayerStopSeq(&task->groupSoundHandle, 1);
            }
            task->sound     = SOUND_NONE;
            task->nextSound = SOUND_NONE;
            break;
        case SOUND_NONE:
            break;
        default:
            if (SOUND_GROUPS[task->nextSound] == 0) {
                NNS_SndArcPlayerStartSeqArc(&task->soundHandle, 0, task->nextSound);
            } else {
                loadSoundGroup(SOUND_GROUPS[task->nextSound]);
                NNS_SndArcPlayerStartSeqArc(&task->groupSoundHandle, 0, task->nextSound);
            }
            task->sound     = task->nextSound;
            task->nextSound = SOUND_NONE;
            break;
    }
}

/* Plays a BGM, fading the one playing out first. */
void playBgm(s16 bgm) {
    struct SoundTask *task;

    task = getSoundTask();
    if (task->bgm == bgm) {
        return;
    }
    task->nextBgm = bgm;
    stopSound();
    unloadSoundGroup();
}

/* Fades the BGM out. */
void stopBgm(void) {
    struct SoundTask *task;

    task = getSoundTask();
    if (task->bgm == SOUND_NONE) {
        return;
    }
    task->nextBgm = SOUND_STOP;
    stopSound();
    unloadSoundGroup();
}

/* Has the sound task pass 1 to NNS_SndPlayerPauseAll. */
void pauseSoundPlayers(void) {
    struct SoundTask *task;

    task        = getSoundTask();
    task->state = SOUND_TASK_SET_UNK38;
    task->unk38 = 1;
}

/* Has the sound task pass 0 to NNS_SndPlayerPauseAll. */
void resumeSoundPlayers(void) {
    struct SoundTask *task;

    task        = getSoundTask();
    task->state = SOUND_TASK_SET_UNK38;
    task->unk38 = 0;
}

/* The BGM playing, or SOUND_NONE. */
s16 getBgm(void) {
    return getSoundTask()->bgm;
}

/* Plays a sound beside the BGM. */
void playSound(s16 sound) {
    getSoundTask()->nextSound = sound;
}

/* Stops the sound playing beside the BGM. */
void stopSound(void) {
    getSoundTask()->nextSound = SOUND_STOP;
}

/* Loads a sound's group into the sound heap, unloading the last one. */
void loadSoundGroup(s16 group) {
    s16 loaded;
    struct SoundTask *task;

    task   = getSoundTask();
    loaded = task->soundGroup;
    if (group == loaded) {
        return;
    }
    if (loaded != SOUND_NONE) {
        unloadSoundGroup();
    }
    NNS_SndArcLoadSeqArc(0, SOUND_HEAP);
    NNS_SndArcLoadBank(group, SOUND_HEAP);
    task->soundLevel = NNS_SndHeapSaveState(SOUND_HEAP);
    task->soundGroup = group;
}

/* Unloads the sound's group from the sound heap. */
void unloadSoundGroup(void) {
    struct SoundTask *task;

    task = getSoundTask();
    if (task->soundGroup == SOUND_NONE) {
        return;
    }
    NNS_SndHeapLoadState(SOUND_HEAP, task->soundLevel - 1);
    task->soundGroup = SOUND_NONE;
    task->soundLevel = -1;
}
