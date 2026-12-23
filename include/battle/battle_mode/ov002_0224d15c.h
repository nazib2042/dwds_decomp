#ifndef BATTLE_BATTLE_MODE_OV002_0224D15C_H
#define BATTLE_BATTLE_MODE_OV002_0224D15C_H

/* The battle's rewards: the Bits and EXP that the enemies beaten give, and
 * the actions the battle resolves each turn into. */

#include "types.h"

struct Battle;

void addEnemyExp(struct Battle *battle);
void addEnemyBits(struct Battle *battle);
void func_ov002_0224d1ec(struct Battle *battle);
void func_ov002_0224d3a0(struct Battle *battle);
s32 func_ov002_0224d640(struct Battle *battle);
s32 func_ov002_0224d75c(struct Battle *battle, s32 index, s32 delta);
s32 func_ov002_0224d818(struct Battle *battle, s32 index, s32 delta);
void func_ov002_0224d8d4(struct Battle *battle, s32 unit);

#endif /* BATTLE_BATTLE_MODE_OV002_0224D15C_H */
