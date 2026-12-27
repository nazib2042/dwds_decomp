#ifndef ENGINE_BG_BG_SCREEN_TASK_H
#define ENGINE_BG_BG_SCREEN_TASK_H

#include "engine/data.h"
#include "types.h"

extern s32 (*data_0210ad00[4])(void);
extern s32 (*data_0210ad10[4])(void);
extern s32 (*data_0210ad30[4])(void);
extern s32 (*data_0210ad40[4])(void);
extern struct BgScreenTask *BG_SCREEN_TASK;
extern s32 BG_SCREEN_TASK_ID;

/* The start and the end of tickBgScreen's task, and the freeing of a
 * background's graphics. */

void freeBgScreenTask(void);
void freeBgGraphics(void *graphics); /* a struct BgGraphics */
/* Callers need the old-style declarations: the target call sites pass all
 * arguments promoted rather than converted to the s16 prototype types. */
#ifdef ENGINE_BG_BG_SCREEN_TASK_SOURCE
struct BgGraphics;

void func_02042668(struct BgGraphics *gfx, s32 index, s32 bg, s32 paletteRow, s16 x, s16 y, s16 srcX, s16 srcY, s16 width,
                   s16 height, s16 srcWidth, s16 srcHeight, s16 charSlot);
void func_0204252c(struct BgGraphics *gfx, s32 bg, s32 paletteRow, s16 x, s16 y, s16 srcX, s16 srcY, s16 width, s16 height,
                   s16 srcWidth, s16 srcHeight);
void func_020423f0(struct BgGraphics *gfx, s32 bg, s32 paletteRow, s16 x, s16 y, s16 srcX, s16 srcY, s16 width, s16 height,
                   s16 srcWidth, s16 srcHeight);
void func_020422ac(struct BgGraphics *gfx, s32 bg, s32 paletteRow, s16 x, s16 y, s16 srcX, s16 srcY, s16 width, s16 height,
                   s16 srcWidth, s16 srcHeight, s16 charSlot);
void func_02041fe4(void);
#else
s32 func_02042668();
s32 func_020422ac();
s32 func_020423f0();
s32 func_0204252c();
void func_02041fe4();
#endif
void startBgScreenTask(void *arg);

#endif /* ENGINE_BG_BG_SCREEN_TASK_H */
