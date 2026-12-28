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

extern u8 data_ov002_022589dc[5];
extern u16 data_ov002_022589e4[3];
extern u16 data_ov002_022589ec[4];
extern u16 data_ov002_022589f4[4];
extern u16 data_ov002_022589fc[4];
extern s16 data_ov002_02258a04[5];
extern s16 data_ov002_02258a10[5];
extern u16 data_ov002_02258a1c[6];
extern s16 data_ov002_02258a28[6];
extern s16 data_ov002_02258a34[6];
extern s16 data_ov002_02258a40[6];
extern s16 data_ov002_02258a4c[3][2];
extern s16 data_ov002_02258a58[6];
extern s16 data_ov002_02258a64[6];
extern s16 data_ov002_02258a70[6];
extern s16 data_ov002_02258a7c[6];

#endif /* BATTLE_BATTLE_MODE_BATTLE_END_FLOW_H */
