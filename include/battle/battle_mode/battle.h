#ifndef BATTLE_BATTLE_MODE_BATTLE_H
#define BATTLE_BATTLE_MODE_BATTLE_H

/* The battle's state, its table of random numbers that both DS of a link
 * battle share, and the loading of the backgrounds' graphics. */

#include "types.h"

struct Battle;
struct BgGraphics;

void freeBattleBgGraphics(struct BgGraphics *gfx);
struct Battle *getBattle(void);
void tickBattleTask(void);
void loadBattleBgGraphics(s32 index, struct BgGraphics *gfx);
void applyBattleDispSelect(void);
s32 getBattleRandom(s32 range);

extern struct Battle *BATTLE;
extern struct Battle data_ov002_0225b488;
extern char data_ov002_0225a580[];

#endif /* BATTLE_BATTLE_MODE_BATTLE_H */
