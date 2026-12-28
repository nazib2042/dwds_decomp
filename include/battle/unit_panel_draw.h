#ifndef BATTLE_UNIT_PANEL_DRAW_H
#define BATTLE_UNIT_PANEL_DRAW_H

#include "types.h"

/* The battle units' panels: opening, moving and closing them. */

struct UnitPanel;
union Fixed16;

s32 findUnitPanel(s8 unit);
void redrawUnitPanel(s8 unit);
s32 freeUnitPanelSlot(s8 unit);
s32 allocUnitPanelSlot(s8 unit);
u8 getUnitPanelPalette(s8 unit);
void initUnitPanelStatus(s8 unit, s32 id, s16 maxHp, s16 maxMp);
#ifdef BATTLE_UNIT_PANEL_DRAW_SOURCE
void applyUnitPanelPriority(s8 unit, u16 value);
#else
/* Callers pass a full word; its definition reads the low half as u16. */
void applyUnitPanelPriority(s8 unit, s32 value);
#endif
void startUnitPanelMove(s32 closeAfterMove, s8 unit, union Fixed16 dx, union Fixed16 dy, u16 frames, u16 delay);
void layoutUnitPanelAt(s8 unit, s16 x, s16 y);
s32 isUnitPanelStill(s8 unit);
void hideUnitPanel(s8 unit);
void showUnitPanelAt(s8 unit, s16 x, s16 y);
void bindUnitPanel(s8 unit);
void initUnitPanelPosition(struct UnitPanel *panel, s16 x, s16 y);
void initUnitPanelNumbers(struct UnitPanel *panel, s32 digits);
void freeUnitPanelNumbers(struct UnitPanel *panel);

#endif /* BATTLE_UNIT_PANEL_DRAW_H */
