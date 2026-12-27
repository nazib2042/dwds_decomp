#ifndef BATTLE_BATTLE_MODE_BATTLE_SPECIAL_ACTIONS_H
#define BATTLE_BATTLE_MODE_BATTLE_SPECIAL_ACTIONS_H

/* Checks that put a special action (0xFFFE, 0xFFFD) in place of a unit's, and
 * the enemies' support skills (func_ov002_0224f82c). */

#include "types.h"

struct Battle;

u8 func_ov002_0224f720(struct Battle *battle, s32 unit);
u8 func_ov002_0224f6d0(struct Battle *battle, s32 unit);
s32 func_ov002_0224f610(struct Battle *battle, s32 unit);
s32 func_ov002_0224f520(struct Battle *battle, s32 unit);
s32 func_ov002_0224f570(struct Battle *battle, s32 unit);
void func_ov002_0224f82c(struct Battle *battle, s32 unit, s32 skillId);

#endif /* BATTLE_BATTLE_MODE_BATTLE_SPECIAL_ACTIONS_H */
