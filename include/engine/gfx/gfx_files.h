#ifndef ENGINE_GFX_GFX_FILES_H
#define ENGINE_GFX_GFX_FILES_H

#include "types.h"

/* The graphics file helpers (palette sizes, pixel expansion, paths, screen
 * data) and the dials' setup. */

struct ScreenData;

u32 getPaletteSize(s32 file, void *palette); /* a struct NNSG2dPaletteData */
void initGfxFiles(void);
void startGfxFilesTask(void);
void initDials(void);
void subtractColorFromRange(u16 *colors, s32 first, s32 last, u16 color);
void addColorToRange(u16 *colors, s32 first, s32 last, u16 color);
void expandPixels(u8 *src, u8 *dst, s32 base, u32 count);
void joinPath(); /* (char *dst, const char *a, const char *b) */
s32 loadCompressedGfxAtEnd(void *file, void *path);
s32 loadCompressedGfxAtFront(void *file, void *path);
s32 readWholeFile(const char *path, void *dest);
void *loadWholeFileAtHeapEnd(const char *path);
void rearrangeScreenBlocks(); /* (u16 *src, u16 *dst, u16 *width, u16 *height) */
void rearrangeScreenData(s32 bg, struct ScreenData *screen, s32 unk2, s32 unk3, s32 unk4, s32 unk5, s32 unk6, u16 width,
                         s32 height);

/* The graphics files' data. */
extern s32 data_021ab7a4;
extern s32 data_021ab7ac;
extern s32 data_021ab7e8[8];
extern s32 data_021ab828[8];
extern s32 data_021ab9e8[0x20];
extern s32 data_021aba68[0x20];
extern s32 data_021abae8[0x20];
extern s32 data_021abb68[0x20];
extern s32 data_021abc68[0x20];
extern s32 data_021abce8[0x20];

#endif /* ENGINE_GFX_GFX_FILES_H */
