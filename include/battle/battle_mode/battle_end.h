#ifndef BATTLE_BATTLE_MODE_BATTLE_END_H
#define BATTLE_BATTLE_MODE_BATTLE_END_H

/* The battle's per-frame effects (the message window's timer, popups, palette
 * flashes, units waiting on palette effects) and the check for the battle's
 * end. */

#include "types.h"

struct BattleTask;
struct TouchRect;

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

extern struct TouchRect data_ov002_02258a88[1];
extern struct TouchRect data_ov002_02258a90[1];
extern s32 data_ov002_02258a98[4];
extern s16 data_ov002_02258aa8[4][2];
extern s32 data_ov002_02258ab8[4];
extern s16 data_ov002_02258ac8[4][2];
extern u16 data_ov002_02258ad8[8];
extern s16 data_ov002_02258ae8[4][2];
extern s16 data_ov002_02258af8[4][2];
extern s16 data_ov002_02258b08[8];
extern u16 data_ov002_02258b18[8];
extern s16 data_ov002_02258b28[5][2];
extern s16 data_ov002_02258b3c[5][2];
extern s16 data_ov002_02258b50[5][2];
extern struct TouchRect data_ov002_02258b64[3];
extern struct TouchRect data_ov002_02258b7c[3];

#endif /* BATTLE_BATTLE_MODE_BATTLE_END_H */
