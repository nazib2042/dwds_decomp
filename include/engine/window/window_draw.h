#ifndef ENGINE_WINDOW_WINDOW_DRAW_H
#define ENGINE_WINDOW_WINDOW_DRAW_H

/* Drawing windows and the sprites and tiles in them. */

#include "types.h"

struct Rect;

s32 func_020a8610(void);
void func_020a8a98(u32 window, s16 x, s16 y, s16 width, s16 height, u16 color);
void func_020a8974(u8 window, s32 gfxSlot, struct Rect rect, s16 arg3, s16 arg4);
void func_020a89f4(u8 window, s32 arg1, struct Rect rect, s16 arg3, s16 arg4);
void redrawWindow(u32 index);
s32 func_020a85a0(u16 kind, void *text, void *text2);
void func_020a8638(u32 index, s32 slot, s16 anim);
void func_020a8704(u32 index, s32 slot);
void func_020a8b6c(u32 window, s16 x, s16 y, s16 width, s16 height, u16 color);
void func_020a8d80(u32 index, s32 x, s32 y);
void func_020a8c40(u32 window, s16 x, s16 y, s16 width, s16 height, void *tiles);
void func_020a8ce0(u32 window, s16 x, s16 y, s16 width, s16 height, void *tiles);
void func_020a8888(u8 window, s32 gfxSlot, struct Rect rect, s16 x, s16 y, void *map);
s32 func_020a8744(s32 kind, s32 x, s32 y, s32 palette, u16 arg4, s32 unk1D, u16 priority, s16 anim, u8 window, s32 slot);
void func_020a869c(u32 index, s32 slot, s32 x, s32 y);

#endif /* ENGINE_WINDOW_WINDOW_DRAW_H */
