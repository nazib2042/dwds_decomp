#ifndef ENGINE_BG_BG_LOAD_H
#define ENGINE_BG_BG_LOAD_H

#include "engine/data.h"
#include "types.h"

extern s32 (*data_0210ad20[4])(void);
extern s32 (*data_0210ad50[4])(void);

/* The task of freeLater: frees its block of the heap and ends. */
struct FreeLaterTask {
    /* 0x00 */ struct Task task;
    /* 0x1C */ void *block;
};

void func_020427c4(struct BgGraphics *gfx, s32 index, s32 bg, s32 paletteRow, s16 x, s16 y, s16 srcX, s16 srcY, s16 width,
                   s16 height, s16 srcWidth, s16 srcHeight);
void func_02042918(struct BgGraphics *gfx, s32 index, s32 bg, s32 paletteRow, s16 x, s16 y, s16 srcX, s16 srcY, s16 width,
                   s16 height, s16 srcWidth, s16 srcHeight);
void func_02042a6c(void *unk0, s32 unk1, s32 unk2, s32 unk3);
s32 func_02042aa8(void *unk0, s32 unk1, s32 unk2, s32 unk3);
void func_02042ae4(s32 x, s32 y, void *text, s32 font, u16 tiles, u32 flags, s16 width);
void func_02042be8(s32 x, s32 y, void *text, s32 font, u16 tiles, u32 flags, s16 width);
void func_02042ce8(s32 x, s32 y, u16 *text, s32 font, u16 tiles, u32 flags);
void func_02042d58(s32 x, s32 y, u16 *text, s32 font, u16 tiles);
void func_02042e78(void);
void func_02042e7c(s16 x, s16 y, s16 width, s16 height);
void func_02042ee0(s16 x, s16 y, s16 width, s16 height);
void func_02042f44(void);
s8 func_02042f48(void);
s8 func_02042f58(void);
void freeLater(void *block);
void tickFreeLater(void);

#endif /* ENGINE_BG_BG_LOAD_H */
