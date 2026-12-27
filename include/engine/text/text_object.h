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

void func_020a5848(void);
void func_020a5860(void);
void func_020a5878(void);
void func_020a5890(void);
void func_020a58a8(void);
void func_020a5d1c(s32 x, s32 y, void *picture);
void func_020a60bc(void *picture, s16 file);
void func_020a6110(void *picture, s16 value);
void func_020a6118(void *picture, s16 value);
void func_020a6120(void *picture, s16 value);
void freeWindowImage(void *picture);
#ifdef ENGINE_TEXT_TEXT_OBJECT_SOURCE
void func_020a58c0(void *picture, s32 x, s32 y);
void func_020a5a2c(void *picture, s32 x, s32 y);
#else
/* Callers keep the s16 declarations: they pass the coordinates narrowed to
 * s16 (unit_panel_draw.c declares func_020a5a2c the same way), while the
 * definitions read them as s32. */
void func_020a58c0(void *picture, s16 x, s16 y);
void func_020a5a2c(void *picture, s16 x, s16 y);
#endif
u16 *func_020a5e88(s32 file, s32 index);
u16 *func_020a5ecc(s32 file, s32 index);
s32 func_020a5de0(s32 file, s32 c);
s32 func_020a5e34(s32 font, s32 c);
void func_020a5f10(u16 *tiles, s32 tileCount, s32 shift, u16 color);
void func_020a5fe0(u16 *pixels, u16 *tiles, s32 color, s32 tileCount);
void func_020a5bbc(void *picture, s16 x, s16 y, u32 index);
void func_020a5c6c(void *picture, s16 x, s16 y, u32 index);
BOOL func_020a6128(void *canvas, u16 c);
void func_020a6724(u16 *pixels, s32 tileCount, s32 from, s32 to);

#endif /* ENGINE_TEXT_TEXT_OBJECT_H */
