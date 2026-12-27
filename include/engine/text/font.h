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
void func_020a9610(s8 index);
void releaseGfxSlot(s8 index);
void *func_020a9764(s32 file);
void *func_020a97c8(s32 file);
void func_020a982c(s8 index);
void func_020a9838(s8 index);
void func_020a9844(s32 file);
void func_020a98a8(s32 file);
s8 func_020a990c(s32 file, s32 bg);
s8 func_020a9978(s32 file, s32 bg);
s8 func_020a99dc(void);
s8 func_020a9a10(s32 file, s32 palette);
s8 func_020a9a78(s32 file, s32 palette);
s32 func_020a9ae0(s32 index, s8 slot, s32 palette);
s32 func_020a9c40(s32 index, s8 slot, s32 palette);
s32 func_020a9da0(s32 file, s16 tiles, s32 palette);
s32 func_020a9e08(s32 file, s16 tiles, s32 palette);
void func_020a9e70(void *files, s8 slot, s16 tiles, s32 palette);
void func_020a9ecc(void *files, s8 slot, s16 tiles, s32 palette);
/* Load a graphics file into a slot: its tiles at tiles (-1 for anywhere), its
 * palette at palette, on background bg. */
void func_020a9f28(const char **files, s8 slot, s16 tiles, s32 palette, u8 bg);
void func_020aa068(const char **files, s8 slot, s16 tiles, s32 palette, u8 bg);
s32 func_020aa1a4(s32 file, s16 tiles, s32 palette);
s32 func_020aa220(s32 file, s16 tiles, s32 palette);
void func_020aa29c(void *file, s8 slot, s16 tiles, s32 palette);
void func_020aa2c0(void *file, s8 slot, s16 tiles, s32 palette);
#else
void func_020a9610(s32 index);
void releaseGfxSlot(s32 index);
void *func_020a9764();
void *func_020a97c8();
void func_020a982c(s32 index);
void func_020a9838(s32 index);
s32 func_020a9844();
s32 func_020a98a8();
s32 func_020a9ae0();
s32 func_020a9da0(s32 file, s32 slot, s32 palette);
s32 func_020a9c40();
s8 func_020aa1a4();
s8 func_020aa220();
s32 func_020aa29c(void *file, s32 slot, s32 tiles, s32 palette);
s32 func_020aa2c0(void *file, s32 slot, s32 tiles, s32 palette);
s32 func_020a99dc(void);
/* Load a graphics file into a slot: its tiles at tiles (-1 for anywhere), its
 * palette at palette, on background bg. */
s32 func_020a9f28(void *file, s32 slot, s32 tiles, s32 palette, u8 bg);
s32 func_020aa068(void *file, s32 slot, s32 tiles, s32 palette, u8 bg);
s8 func_020a990c(s32 file, s32 bg);
s8 func_020a9978(s32 file, s32 bg);
s8 func_020a9a10(s32 file, s32 palette);
s8 func_020a9a78(s32 file, s32 palette);
s32 func_020a9e08(s32 file, s32 tiles, s32 palette);
void func_020a9e70(void *files, s32 slot, s32 tiles, s32 palette);
void func_020a9ecc(void *files, s32 slot, s32 tiles, s32 palette);
#endif

#endif /* ENGINE_TEXT_FONT_H */
