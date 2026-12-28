#ifndef BATTLE_BATTLE_MODE_TURN_ORDER_H
#define BATTLE_BATTLE_MODE_TURN_ORDER_H

/* The turn order, the message window, the unit panels' units and icons, the
 * delayed values and the display settings changed at the vblank. */

#include "nitro/gx.h"
#include "types.h"

struct BattleTask;
struct TextWindow;
struct Turn;
struct WindowLayout;

s8 getUnitPanelUnit(s32 index);
void copyWindowLayout(struct WindowLayout *layout, struct TextWindow *window);
void disableBattleSubBlend(void);
void disableBattleMainBlend(void);
void changeBattleSubBlendWeights(s32 ev1, s32 ev2);
void setBattleSubBlend(s32 plane1, s32 plane2, s32 ev1, s32 ev2);
void setBattleMainBlend(s32 plane1, s32 plane2, s32 ev1, s32 ev2);
void setBattleSubBg3Setup(s8 value, s8 subBg3Setup);
void setBattleDispSelect(enum GXDispSelect sel);
void refreshUnitPanel(s32 index);
BOOL queueDelayedSound(s16 value, s16 frames);
void updateDelayedSounds(void);
void setUnitPanelUnit(s32 index, s8 unit);
void setFirstUnitPanelUnit(s8 unit);
void closeBattleMessage(void);
void initDisplayedUnitPanels();
void setupBattleSubBgs();
void rebuildTurnOrder(struct BattleTask *task);
void selectNextTurn(struct Turn *turn);
void updateTurnIntervals(s32 reset);
void initBattleUnitStats(u8 unit);
void updateBattlePanelAnimation(void);
void refreshFirstUnitPanel(void);

#endif /* BATTLE_BATTLE_MODE_TURN_ORDER_H */
