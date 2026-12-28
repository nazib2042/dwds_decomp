#ifndef BATTLE_BATTLE_MODE_TURN_ORDER_H
#define BATTLE_BATTLE_MODE_TURN_ORDER_H

/* The turn order, the message window, the unit panels' units and icons, the
 * delayed values and the display settings changed at the vblank. */

#include "nitro/gx.h"
#include "types.h"

struct BattleTask;
struct TextWindow;
struct TouchRect;
struct Turn;
struct WindowLayout;
struct WindowParams;

s8 getUnitPanelUnit(u8 index);
void copyWindowLayout(struct WindowLayout *layout, struct TextWindow *window);
void disableBattleSubBlend(void);
void disableBattleMainBlend(void);
void changeBattleSubBlendWeights(s32 ev1, s32 ev2);
void setBattleSubBlend(s32 plane1, s32 plane2, s32 ev1, s32 ev2);
void setBattleMainBlend(s32 plane1, s32 plane2, s32 ev1, s32 ev2);
void setBattleSubBg3Setup(s8 value, s8 subBg3Setup);
void setBattleDispSelect(enum GXDispSelect sel);
void refreshUnitPanel(s32 index);
BOOL queueDelayedSound(s16 value, u16 frames);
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
u8 fillBattleUnitFromSource(u8 unit);
void setupBattleScene(struct BattleTask *task);
void updateBattlePanelAnimation(void);
void refreshFirstUnitPanel(void);
void cleanupBattleSubScreen(void);
void setupBattleEndSubBgs(void);
void setupBattleEndUnitSprites(void);
void freeDisplayedUnitPanels(void);
u16 showSpriteNumber(s16 value, s16 x, s16 y, s32 halfWidth);
void showBattleMessage(u8 kind, u16 id);

extern struct TouchRect data_ov002_02258d2c[1];
extern struct TouchRect data_ov002_02258d34[7];
extern s16 *data_ov002_02258dac[16];
extern struct WindowParams data_ov002_02258dec[2];
extern s16 data_ov002_02258d6c[16][2];
extern s32 data_ov002_02258e2c[16];
extern u16 data_ov002_02258e6c[35];
extern s16 data_ov002_02258eb4[35];
extern u16 data_ov002_02258efc[35];

#endif /* BATTLE_BATTLE_MODE_TURN_ORDER_H */
