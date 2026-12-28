#ifndef BATTLE_BATTLE_MODE_BATTLE_SPECIAL_ACTIONS_H
#define BATTLE_BATTLE_MODE_BATTLE_SPECIAL_ACTIONS_H

/* Checks that put a special action (0xFFFE, 0xFFFD) in place of a unit's, and
 * the enemies' support skills (buildEnemySupportAction). */

#include "types.h"

struct Battle;

u8 tickStatChangeTimer(struct Battle *battle, s32 unit);
u8 tickStatusTimer(struct Battle *battle, s32 unit);
s32 getStatusSpecialAction(struct Battle *battle, s32 unit);
s32 getLowUnkBAAction(struct Battle *battle, s32 unit);
s32 getHighStageSpecialAction(struct Battle *battle, s32 unit);
void buildEnemySupportAction(struct Battle *battle, s32 unit, s32 skillId);

#endif /* BATTLE_BATTLE_MODE_BATTLE_SPECIAL_ACTIONS_H */
