#ifndef BATTLE_BATTLE_MODE_BATTLE_END_H
#define BATTLE_BATTLE_MODE_BATTLE_END_H

/* The battle's per-frame effects (the message window's timer, popups, palette
 * flashes, units waiting on palette effects) and the check for the battle's
 * end. */

#include "types.h"

struct BattleTask;

s32 func_ov002_02234168(struct BattleTask *task);
void func_ov002_02234114(void);
void func_ov002_02234008(void);
void func_ov002_02233d2c(void);
void func_ov002_02233bb8(void);
void func_ov002_02233b48(void);
void func_ov002_02233a6c(void);
void func_ov002_022339e0(void);
void func_ov002_02233964(void);
void func_ov002_02233808(void);
BOOL checkBattleEnd(BOOL dryRun);
BOOL func_ov002_02233530(void);
void func_ov002_02231bc4(struct BattleTask *task);
void func_ov002_0223140c(struct BattleTask *task);
void func_ov002_02231084(struct BattleTask *task);
void func_ov002_02230abc(struct BattleTask *task);

#endif /* BATTLE_BATTLE_MODE_BATTLE_END_H */
