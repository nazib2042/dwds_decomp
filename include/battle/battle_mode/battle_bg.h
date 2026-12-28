#ifndef BATTLE_BATTLE_MODE_BATTLE_BG_H
#define BATTLE_BATTLE_MODE_BATTLE_BG_H

/* The battle's screens: their setup, the blending set at the vblank, the
 * battle's backgrounds, and one-call wrappers of the unit panels' and sprite
 * slots' functions, which menus/widgets/unit_panel_slots.c and ov006 call
 * too. */

#include "types.h"

struct WindowLayout;

void initBattleScreens(void);
void setupUnitPanelStatus(s8 unit, s32 id, s16 maxHp, s16 maxMp);
void setUnitPanelPriority(s8 unit, s32 priority);
void moveUnitPanelTo(s8 unit, s16 x, s16 y);
void takeUnitPanelOff(s8 unit);
void showUnitPanel(s8 unit, s16 x, s16 y);
void attachUnitPanel(s8 unit);
void freeBattleUnitPanelTexts(void);
void initBattleUnitPanels(void);
void updateBattleUnitPanels(void);
void initBattleSpriteSlots(void);
void updateBattleSpriteSlots(void);
void applyBattleSubBlendOff(void);
void applyBattleMainBlendOff(void);
void applyBattleSubBlendWeights(void);
void applyBattleSubBlend(void);
void applyBattleMainBlend(void);
void fillUnitsByModeBit(s32 side, s8 *units);
void applyAdjacentAbilityBonuses(s32 side);
void updateAdjacentAbilities(s8 *units);
void applySubBg3Setup(void);
void loadBattleBgs(void);

extern struct WindowLayout data_ov002_02259d08;
extern s32 data_ov002_02259d34[];

#endif /* BATTLE_BATTLE_MODE_BATTLE_BG_H */
