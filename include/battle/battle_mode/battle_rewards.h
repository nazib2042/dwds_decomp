#ifndef BATTLE_BATTLE_MODE_BATTLE_REWARDS_H
#define BATTLE_BATTLE_MODE_BATTLE_REWARDS_H

/* The battle's rewards: the Bits and EXP that the enemies beaten give, and
 * the actions the battle resolves each turn into. */

#include "types.h"

struct Battle;

void addEnemyExp(struct Battle *battle);
void addEnemyBits(struct Battle *battle);
void fillBattleRewardEnemyRates(struct Battle *battle);
void rollEnemyItemDrops(struct Battle *battle);
s32 addBeatenEnemyExp(struct Battle *battle);
s32 addBattleUnitMp(struct Battle *battle, s32 index, s32 delta);
s32 addBattleUnitHp(struct Battle *battle, s32 index, s32 delta);
void resolveBattleAction(struct Battle *battle, s32 unit);

#endif /* BATTLE_BATTLE_MODE_BATTLE_REWARDS_H */
