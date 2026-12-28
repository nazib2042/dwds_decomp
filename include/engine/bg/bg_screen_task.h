#ifndef ENGINE_BG_BG_SCREEN_TASK_H
#define ENGINE_BG_BG_SCREEN_TASK_H

/* The start and the end of tickBgScreen's task, and the freeing of a
 * background's graphics. */

#include "engine/data.h"
#include "types.h"

extern s32 (*data_0210ad00[4])(void);
extern s32 (*data_0210ad10[4])(void);
extern s32 (*data_0210ad30[4])(void);
extern s32 (*data_0210ad40[4])(void);
extern struct BgScreenTask *BG_SCREEN_TASK;
extern s32 BG_SCREEN_TASK_ID;

void freeBgScreenTask(void);
void freeBgGraphics(void *graphics); /* a struct BgGraphics */
/* Callers need the old-style declarations: the target call sites pass all
 * arguments promoted rather than converted to the s16 prototype types. */
#ifdef ENGINE_BG_BG_SCREEN_TASK_SOURCE
struct BgGraphics;

void loadMainBgGraphicsEntryWithSlot(struct BgGraphics *gfx, s32 index, s32 bg, s32 paletteRow, s16 x, s16 y, s16 srcX,
                                     s16 srcY, s16 width, s16 height, s16 srcWidth, s16 srcHeight, s16 charSlot);
void putMainBgGraphics(struct BgGraphics *gfx, s32 bg, s32 paletteRow, s16 x, s16 y, s16 srcX, s16 srcY, s16 width, s16 height,
                       s16 srcWidth, s16 srcHeight);
void putSubBgGraphics(struct BgGraphics *gfx, s32 bg, s32 paletteRow, s16 x, s16 y, s16 srcX, s16 srcY, s16 width, s16 height,
                      s16 srcWidth, s16 srcHeight);
void putMainBgGraphicsWithSlot(struct BgGraphics *gfx, s32 bg, s32 paletteRow, s16 x, s16 y, s16 srcX, s16 srcY, s16 width,
                               s16 height, s16 srcWidth, s16 srcHeight, s16 charSlot);
void setupBgScreenDisplay(void);
#else
s32 loadMainBgGraphicsEntryWithSlot();
s32 putMainBgGraphicsWithSlot();
s32 putSubBgGraphics();
s32 putMainBgGraphics();
void setupBgScreenDisplay();
#endif
void startBgScreenTask(void *arg);

#endif /* ENGINE_BG_BG_SCREEN_TASK_H */
