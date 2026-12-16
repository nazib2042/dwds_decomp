#ifndef ENGINE_WINDOW_WINDOW_DRAW_H
#define ENGINE_WINDOW_WINDOW_DRAW_H

#include "types.h"

struct Rect;

s32 func_020a8610(void);
s32 func_020a8a98();
void func_020a8974(u8 window, s8 gfxSlot, struct Rect rect, s8 arg3, s8 arg4);
void func_020a89f4(u8 window, s32 arg1, struct Rect rect, s16 arg3, s16 arg4);
void redrawWindow(u32 index);
s32 func_020a85a0();
void func_020a8638(u32 index, s32 slot, s16 anim);
void func_020a8704(u32 index, s32 slot);
void func_020a8b6c();
void func_020a8d80(u32 index, s32 x, s32 y);
s32 func_020a8c40();
void func_020a8ce0();
void func_020a869c(u32 index, s32 slot, s32 x, s32 y);

#endif /* ENGINE_WINDOW_WINDOW_DRAW_H */
