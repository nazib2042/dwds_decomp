#ifndef BATTLE_CHARACTERS_CHR_DRAW_H
#define BATTLE_CHARACTERS_CHR_DRAW_H

/* The battle characters' drawing: each screen's tile pool, draw order and BG
 * priority, and whether a character's sequence is done. */

#include "battle/characters/data.h"
#include "types.h"

void setMainBattleChrsPriority(s16 priority);
void setMainBattleChrPriority(u32 slot, s16 priority);
void freeSubBattleChrTiles(s16 offset);
s16 allocSubBattleChrTiles(s16 size);
void freeMainBattleChrTiles(s16 offset);
s16 allocMainBattleChrTiles(s16 size);
u8 findVisibleChrPlacePos(u16 place, s16 *x, s16 *y);
void getChrPlacePosWithUnk18Offset(u16 place, s16 *x, s16 *y);
void tickMainBattleChrs(void);
void sortMainBattleChrs(void);
void sortSubBattleChrs(void);
void tickSubBattleChrs(void);
void getChrPlacePosWithUnk1COffset(u16 place, s16 *x, s16 *y);
/* Takes the slot, but updateBattleAnimResets calls it with none: the slot it
 * checks is already in r0. */
u8 isMainBattleChrSeqDone();
u8 isSubBattleChrSeqDone(u32 slot);
void setSubBattleChrPriority(u32 slot, s16 priority);

extern s16 MAIN_BATTLE_CHR_TILES_USED;
extern s16 MAIN_BATTLE_CHR_VRAM;
extern s16 SUB_BATTLE_CHR_TILES_USED;
extern s16 SUB_BATTLE_CHR_VRAM;
extern struct BattleChr *MAIN_BATTLE_CHR_ORDER[BATTLE_CHR_COUNT];
extern struct BattleChr *SUB_BATTLE_CHR_ORDER[BATTLE_CHR_COUNT];
/* Whether the characters' sequences run. */
extern u8 data_ov001_02208ce0;

#endif /* BATTLE_CHARACTERS_CHR_DRAW_H */
