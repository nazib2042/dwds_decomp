#ifndef FARM_PANEL_PICK_FARM_H
#define FARM_PANEL_PICK_FARM_H

/* The panel that picks a farm (FARM_PANEL_PICK_FARM). */

#include "types.h"

s32 isFarmTabsOpen(void);
s32 isFarmChoiceOpen(void);
void tickFarmTabsTask(void);
void openFarmTabs(s16 farm);
void freeFarmChoiceView(void);
void closeFarmChoice(void);
s32 getChosenFarm(void);
void openFarmPages(s32 owner, s16 page, s8 palette);
void drawFarmChoiceInfo(s32 digimonId, s32 farmId, u8 window, s8 palette, u16 flags);
void tickFarmChoiceTask(void);
void onFarmTabsPanelButton(s32 touched, s32 selected, void *buttons);

#endif /* FARM_PANEL_PICK_FARM_H */
