#ifndef BATTLE_BATTLE_MODE_BATTLE_END_FLOW_H
#define BATTLE_BATTLE_MODE_BATTLE_END_FLOW_H

/* The battle's setup and end flow after the map: its background layers, the
 * reward screen, the status windows and the map scroll. */

#include "types.h"

struct BattleTask;

void func_ov002_0222e578(struct BattleTask *task);
void func_ov002_0222dcc0(s8 unitIndex);
void func_ov002_0222d8f8(void);
void func_ov002_0222d710(void);
void func_ov002_0222c5a4(struct BattleTask *task);
void func_ov002_0222c3fc(struct BattleTask *task);
void resetMapScroll(void);

#endif /* BATTLE_BATTLE_MODE_BATTLE_END_FLOW_H */
