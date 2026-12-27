#ifndef ENGINE_WINDOW_WINDOW_H
#define ENGINE_WINDOW_WINDOW_H

/* The windows of both screens: creating, querying, moving and closing them and their graphics
 * slots. */

#include "engine/data.h"
#include "types.h"

extern u16 *data_021e33f8[16];
extern u16 *data_021e3438[16];
extern struct Window WINDOWS[8];
extern struct GfxSlot GFX_SLOTS[24];
extern u16 data_021e3ad8[0x800];
extern u16 data_021e4ad8[0x800];

struct GfxSlot;
struct Window;
struct WindowParams;

void func_020a8e3c(u32 index, s16 x, s16 y);
void func_020a8e04(u32 index, s16 x, s16 y, s16 width, s16 height);
void *getWindow(u32 index);
void func_020a917c(void);
struct GfxSlot *getGfxSlot(s32 index);
BOOL func_020a8dcc(u32 index);
void closeWindow(u8 index);
void func_020a90dc(void *map, u32 flags);
u16 *func_020a9134(s32 size, s32 flags);
void closeAllWindows(void);
u8 func_020a91c4(struct WindowParams *params);
void func_020a95c0(void);
void func_020a95e4(s8 index);

#endif /* ENGINE_WINDOW_WINDOW_H */
