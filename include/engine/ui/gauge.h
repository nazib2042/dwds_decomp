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

void resetGameFlags(void);
s32 getGameFlag(s32 flag);
void clearGameFlag(s32 flag);
void setGameFlag(s32 flag);
s32 randomProduct16(void);
void resetSaveNewGame(struct SaveData *save);
void noop(void);
s32 getUiFlag(s32 flag);
void clearUiFlag(s32 flag);
void setUiFlag(s32 flag);
s32 freeNumberTiles(void *number); /* a struct NumberSprite; callers pass bytes */
void uploadSubNumberChars(u16 vram, u16 digits, u16 *pixels);
void uploadMainNumberChars(u16 vram, u16 digits, u16 *pixels);
void redrawNumberSprites(struct NumberSprite *number);
void setNumberPosition(struct NumberSprite *number, s16 x, s16 y);
u32 takeNextId(void);
void initNewGame(void);
void drawNumberInWindow(struct NumberSprite *number, s16 x, s16 y, u8 index);
void buildNumberTiles(struct NumberSprite *number);

#endif /* ENGINE_UI_GAUGE_H */
