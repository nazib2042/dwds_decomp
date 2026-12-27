#ifndef ENGINE_UI_GAUGE_H
#define ENGINE_UI_GAUGE_H

/* The game flags and the UI flags, ids, a new game, and numbers drawn into
 * windows. */

#include "engine/data.h"
#include "types.h"

extern u16 GAME_FLAGS[];
extern u16 UI_FLAGS[];
extern u8 data_021270f4[][8];
extern u8 data_0212711c[][8];

struct NumberSprite;
struct SaveData;

void func_020a45c0(void);
s32 getGameFlag(s32 flag);
void clearGameFlag(s32 flag);
void setGameFlag(s32 flag);
s32 func_020a4670(void);
void func_020a4694(struct SaveData *save);
void func_020a472c(void);
s32 getUiFlag(s32 flag);
void clearUiFlag(s32 flag);
void setUiFlag(s32 flag);
s32 func_020a4c9c(void *number); /* a struct NumberSprite; callers pass bytes */
void func_020a4818(u16 vram, u16 digits, u16 *pixels);
void func_020a48cc(u16 vram, u16 digits, u16 *pixels);
void func_020a4980(struct NumberSprite *number);
void func_020a4ad4(struct NumberSprite *number, s16 x, s16 y);
u32 takeNextId(void);
void initNewGame(void);
void func_020a4bf4(struct NumberSprite *number, s16 x, s16 y, u8 index);
void func_020a4d18(struct NumberSprite *number);

#endif /* ENGINE_UI_GAUGE_H */
