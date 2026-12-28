#ifndef BATTLE_BATTLE_MODE_PANELS_H
#define BATTLE_BATTLE_MODE_PANELS_H

/* The panels of the battle's screens about the party's units, and the packets
 * from the other DS in a link battle. */

#include "types.h"

struct BattlePanel;
struct BattleTask;
struct TextWindow;
struct TouchRect;
struct WindowLayout;
union Fixed16;

void exchangeBattleRandomTable(struct BattleTask *task);
void updateBattleOpening(struct BattleTask *task);
void initBattle(struct BattleTask *task);
void sendBattlePacket(struct BattleTask *task);
void receiveBattlePacket(struct BattleTask *task);
void clearBattlePanelSprites(void);
void initBattlePanelDisplay(void);
void drawBattlePanelValues(struct TextWindow *window, u16 value, u16 max);
void initBattlePanelNumbers(struct BattlePanel *panel);
void refreshBattlePanels(void);
void freeBattlePanelWindows(void);
void initBattlePanels();
void changeUnitPanelMp(s8 unit, u8 flag, s32 value);
void changeUnitPanelHp(s8 unit, u8 flag, s32 value);
void updateUnitPanelStatus(s8 unit, u8 value);
void setBattlePanelPalette(u8 index, u16 palette, u16 unk12);
BOOL isBattlePanelStill(u8 index);
void moveBattlePanel(s32 closeAfterMove, u8 index, union Fixed16 dx, union Fixed16 dy, u16 frames, u16 delay);
void moveFirstBattlePanel(s32 closeAfterMove, union Fixed16 dx, union Fixed16 dy, u16 frames, u16 delay);
void setupBattlePanel(u8 index, s16 x, s16 y);
void setupFirstBattlePanel(s16 x, s16 y);
void closeUnitPanel(s32 index);
void closeFirstUnitPanel(void);

extern struct UnitPanel data_ov002_0225a9e8[5]; /* the panels after the first */
extern struct UnitPanel data_ov002_0225a7c8;    /* the first unit's panel */
extern struct TouchRect data_ov002_02258c64[3];
extern struct TouchRect data_ov002_02258c7c[5];
extern struct WindowLayout data_ov002_02258ca4;
extern struct WindowLayout data_ov002_02258cd0;
extern u8 data_ov002_0225a7b0[5];
extern s16 data_ov002_0225a7b8[4][2];

#endif /* BATTLE_BATTLE_MODE_PANELS_H */
