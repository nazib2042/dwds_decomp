#ifndef ENGINE_BG_BG_SCREEN_H
#define ENGINE_BG_BG_SCREEN_H

#include "engine/data.h"
#include "types.h"

extern struct SpriteOffset SPRITE_OFFSETS[13]; /* the 13th, all zero, when no id matches */

/* The sprites' creation at a place, the screen of two backgrounds
 * (tickBgScreen) and the clearing of both screens. */

struct BgScreenTask;

void createSubSpriteAt(s32 kind, s32 x, s32 y, s32 palette, u16 arg, u32 index);
void createMainSpriteAt(s32 kind, s32 x, s32 y, s32 palette, u16 arg, u32 index);
void clearScreens(void);
u8 isBgScreenDone(void);
void closeBgScreen(struct BgScreenTask *task);
s32 func_020419c0(s32 x, s32 y, s32 width, s32 height);
s16 countWifiFriends(void);
void *getSpriteOffset(u16 id);
void tickBgScreen(void);
void initSprites(void);

#endif /* ENGINE_BG_BG_SCREEN_H */
