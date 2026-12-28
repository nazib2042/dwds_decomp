#ifndef BATTLE_BATTLE_MODE_BATTLE_END_FLOW_H
#define BATTLE_BATTLE_MODE_BATTLE_END_FLOW_H

/* The battle's setup and end flow after the map: its background layers, the
 * reward screen, the status windows and the map scroll. */

#include "types.h"

struct BattleTask;

void runBattleVictoryFlow(struct BattleTask *task);
void showBattleResultStatus(s8 unitIndex);
void applyBattleResultsToSave(void);
void freeBattleResources(void);
void runLinkBattleResultFlow(struct BattleTask *task);
void runBattleEndMessage(struct BattleTask *task);
void resetMapScroll(void);

#endif /* BATTLE_BATTLE_MODE_BATTLE_END_FLOW_H */
