#ifndef BATTLE_UNIT_PANEL_DRAW_H
#define BATTLE_UNIT_PANEL_DRAW_H

#include "types.h"

/* The battle units' panels: opening, moving and closing them. */

struct UnitPanel;
union Fixed16;

s32 findUnitPanel(s8 unit);
void func_0207d0fc(s8 unit);
s32 func_0207d358(s8 unit);
s32 func_0207d3a0(s8 unit);
u8 func_0207d3e8(s8 unit);
void func_0207d404(s8 unit, s32 id, s16 maxHp, s16 maxMp);
#ifdef BATTLE_UNIT_PANEL_DRAW_SOURCE
void func_0207d524(s8 unit, u16 value);
#else
/* Callers pass a full word; its definition reads the low half as u16. */
void func_0207d524(s8 unit, s32 value);
#endif
void func_0207d5c4(s32 closeAfterMove, s8 unit, union Fixed16 dx, union Fixed16 dy, u16 frames, u16 delay);
void func_0207d638(s8 unit, s16 x, s16 y);
s32 isUnitPanelStill(s8 unit);
void func_0207d920(s8 unit);
void func_0207d990(s8 unit, s16 x, s16 y);
void func_0207debc(s8 unit);
void func_0207dee8(struct UnitPanel *panel, s16 x, s16 y);
void func_0207dfc0(struct UnitPanel *panel, s32 digits);
void freeUnitPanelNumbers(struct UnitPanel *panel);

#endif /* BATTLE_UNIT_PANEL_DRAW_H */
