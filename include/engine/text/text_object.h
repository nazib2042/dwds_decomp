#ifndef ENGINE_TEXT_TEXT_OBJECT_H
#define ENGINE_TEXT_TEXT_OBJECT_H

/* Window pictures (struct WindowImage): canvases texts are printed into,
 * put into windows; frames of graphics files; and the text flags. */

#include "engine/data.h"
#include "types.h"

extern u16 data_02117bb0[];

/* WindowImage flags: what it owns or has been given. */
#define WINDOW_IMAGE_PALETTE 0x1000 /* unk6 is the caller's, not the slot's */
#define WINDOW_IMAGE_COLOR 0x2000   /* unk8 is the caller's, not 0 */
#define WINDOW_IMAGE_VRAM_MAP 0x10000000 /* the map came from allocVramTransferData */
#define WINDOW_IMAGE_TILES 0x20000000
#define WINDOW_IMAGE_MAP 0x40000000
#define WINDOW_IMAGE_PIXELS 0x80000000

#define TILE_HALFWORDS 0x10 /* a 4bpp 8x8 tile */
#define FILE_HEADER 4    /* u16s before a graphics file's frames */

void setTextFlag80(void);
void clearTextFlag40(void);
void setTextFlag40(void);
void clearTextFlag20(void);
void setTextFlag20(void);
void drawWindowImage(s32 x, s32 y, void *picture);
void setWindowImageFile(void *picture, s16 file);
void setWindowImageUnk6(void *picture, s16 value);
void setWindowImageUnk8(void *picture, s16 value);
void setWindowImageUnk10(void *picture, s16 value);
void freeWindowImage(void *picture);
#ifdef ENGINE_TEXT_TEXT_OBJECT_SOURCE
void repositionTextCanvasSprites(void *picture, s32 x, s32 y);
void drawTextCanvasSprites(void *picture, s32 x, s32 y);
#else
/* Callers keep the s16 declarations: they pass the coordinates narrowed to
 * s16 (unit_panel_draw.c declares drawTextCanvasSprites the same way), while the
 * definitions read them as s32. */
void repositionTextCanvasSprites(void *picture, s16 x, s16 y);
void drawTextCanvasSprites(void *picture, s16 x, s16 y);
#endif
u16 *getSubGlyphFrame(s32 file, s32 index);
u16 *getMainGlyphFrame(s32 file, s32 index);
s32 getSubGlyphWidth(s32 file, s32 c);
s32 getMainGlyphWidth(s32 font, s32 c);
void shiftTileRowRight(u16 *tiles, s32 tileCount, s32 shift, u16 color);
void mergeGlyphTiles(u16 *pixels, u16 *tiles, s32 color, s32 tileCount);
void drawWindowPictureBg2(void *picture, s16 x, s16 y, u32 index);
void drawWindowPictureBg3(void *picture, s16 x, s16 y, u32 index);
BOOL drawGlyph(void *canvas, u16 c);
void replaceTileColor(u16 *pixels, s32 tileCount, s32 from, s32 to);

#endif /* ENGINE_TEXT_TEXT_OBJECT_H */
