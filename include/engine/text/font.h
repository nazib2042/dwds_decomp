#ifndef ENGINE_TEXT_FONT_H
#define ENGINE_TEXT_FONT_H

/* The font graphics slots: loading and freeing the screens' fonts and graphics files. */

#include "engine/data.h"
#include "types.h"

extern s8 data_021e33b8;
extern s8 data_021e33bc;
extern s8 data_021e33c0;
extern s8 data_021e33c4;

/* Callers were built against the old-style declarations below; the source
 * mode gives this file the exact signatures its functions match with. */
#ifdef ENGINE_TEXT_FONT_SOURCE
void releaseFontSlot(s8 index);
void releaseGfxSlot(s8 index);
void *getSubCharGfxSlot(s32 file);
void *getMainCharGfxSlot(s32 file);
void releaseSubGfxSlot(s8 index);
void releaseMainGfxSlot(s8 index);
void releaseSubGfxSlotsWithFile(s32 file);
void releaseMainGfxSlotsWithFile(s32 file);
s8 findSubFontFileSlot(s32 file, s32 bg);
s8 findMainFontFileSlot(s32 file, s32 bg);
s8 findFreeGfxSlot(void);
s8 findSubFontEntrySlot(s32 file, s32 palette);
s8 findMainFontEntrySlot(s32 file, s32 palette);
s32 loadSubFontEntry(s32 index, s8 slot, s32 palette);
s32 loadMainFontEntry(s32 index, s8 slot, s32 palette);
s32 loadSubFontFileBgA(s32 file, s16 tiles, s32 palette);
s32 loadMainFontFileBgA(s32 file, s16 tiles, s32 palette);
void loadSubGfxFileBgA(void *files, s8 slot, s16 tiles, s32 palette);
void loadMainGfxFileBgA(void *files, s8 slot, s16 tiles, s32 palette);
/* Load a graphics file into a slot: its tiles at tiles (-1 for anywhere), its
 * palette at palette, on background bg. */
void loadSubGfxFile(const char **files, s8 slot, s16 tiles, s32 palette, u8 bg);
void loadMainGfxFile(const char **files, s8 slot, s16 tiles, s32 palette, u8 bg);
s32 loadSubFontFileSlot(s32 file, s16 tiles, s32 palette);
s32 loadMainFontFileSlot(s32 file, s16 tiles, s32 palette);
void loadSubGfxFileOnCurrentBg(void *file, s8 slot, s16 tiles, s32 palette);
void loadMainGfxFileOnCurrentBg(void *file, s8 slot, s16 tiles, s32 palette);
#else
void releaseFontSlot(s32 index);
void releaseGfxSlot(s32 index);
void *getSubCharGfxSlot();
void *getMainCharGfxSlot();
void releaseSubGfxSlot(s32 index);
void releaseMainGfxSlot(s32 index);
s32 releaseSubGfxSlotsWithFile();
s32 releaseMainGfxSlotsWithFile();
s32 loadSubFontEntry();
s32 loadSubFontFileBgA(s32 file, s32 slot, s32 palette);
s32 loadMainFontEntry();
s8 loadSubFontFileSlot();
s8 loadMainFontFileSlot();
s32 loadSubGfxFileOnCurrentBg(void *file, s32 slot, s32 tiles, s32 palette);
s32 loadMainGfxFileOnCurrentBg(void *file, s32 slot, s32 tiles, s32 palette);
s32 findFreeGfxSlot(void);
/* Load a graphics file into a slot: its tiles at tiles (-1 for anywhere), its
 * palette at palette, on background bg. */
s32 loadSubGfxFile(void *file, s32 slot, s32 tiles, s32 palette, u8 bg);
s32 loadMainGfxFile(void *file, s32 slot, s32 tiles, s32 palette, u8 bg);
s8 findSubFontFileSlot(s32 file, s32 bg);
s8 findMainFontFileSlot(s32 file, s32 bg);
s8 findSubFontEntrySlot(s32 file, s32 palette);
s8 findMainFontEntrySlot(s32 file, s32 palette);
s32 loadMainFontFileBgA(s32 file, s32 tiles, s32 palette);
void loadSubGfxFileBgA(void *files, s32 slot, s32 tiles, s32 palette);
void loadMainGfxFileBgA(void *files, s32 slot, s32 tiles, s32 palette);
#endif

#endif /* ENGINE_TEXT_FONT_H */
