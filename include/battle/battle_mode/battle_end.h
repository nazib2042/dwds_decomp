#ifndef BATTLE_BATTLE_MODE_BATTLE_END_H
#define BATTLE_BATTLE_MODE_BATTLE_END_H

/* The battle's per-frame effects (the message window's timer, popups, palette
 * flashes, units waiting on palette effects) and the check for the battle's
 * end. */

#include "types.h"

struct BattleTask;

s32 runBattleActionScript(struct BattleTask *task);
void updateBattleMessageTimer(void);
void updateBattlePopups(void);
void updateBattleShakes(void);
void updateBattlePaletteFlashes(void);
void updateBattleAnimResets(void);
void updateScriptedMapScroll(void);
void updateBattleRemovals(void);
void updateBattleReveals(void);
void updateBattleBgScrolls(void);
BOOL checkBattleEnd(BOOL dryRun);
BOOL areActivePartyDown(void);
void runBenchUnitChoice(struct BattleTask *task);
void advanceNextTurnPanels(struct BattleTask *task);
void advanceTurnEndPanels(struct BattleTask *task);
void rebuildFallenUnitPanels(struct BattleTask *task);

#endif /* BATTLE_BATTLE_MODE_BATTLE_END_H */
