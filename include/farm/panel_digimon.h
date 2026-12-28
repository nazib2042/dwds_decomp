#ifndef FARM_PANEL_DIGIMON_H
#define FARM_PANEL_DIGIMON_H

/* The digimon panels (FARM_PANEL_DIGIMON and FARM_PANEL_DIGIMON_B): a
 * digimon's actor and its view. */

#include "engine/data.h"
#include "types.h"

extern s32 data_021e5cb0;

struct ActorView;
struct Digimon;

void tickResultsGoodsListTask(void);
void openResultsGoodsList(s32 owner, s16 scroll, s16 cursor, s8 palette, s8 unk33, u16 unk2C);
void closeFarmDigimonPanel(void);
void showDigimonInFarmPanelB(struct Digimon *digimon);
void showDigimonInFarmPanel(struct Digimon *digimon);
void showDigimonInFarmPanelBById(s32 digimon);
void showDigimonInFarmPanelById(s32 digimon);
void closeFarmDigimonPanelB(void);
void redrawDigimonInFarmPanel(s32 digimon);
void endFarmActorView(struct ActorView *view);
void tickFarmActorViewTask(void);

#endif /* FARM_PANEL_DIGIMON_H */
