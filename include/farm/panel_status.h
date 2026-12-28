#ifndef FARM_PANEL_STATUS_H
#define FARM_PANEL_STATUS_H

/* The status of the digimon shown in the digimon panels (FARM_PANEL_DIGIMON
 * and FARM_PANEL_DIGIMON_B). */

#include "types.h"

struct Digimon;
struct DigimonPanel;

void tickFarmPanelBTask(void);
void tickFarmPanelTask(void);
void updateFarmPanelBDigimonDetails(struct DigimonPanel *panel, struct Digimon *digimon);
void updateFarmPanelDigimonDetails(struct DigimonPanel *panel, struct Digimon *digimon);
void updateFarmPanelBDigimonStatus(struct DigimonPanel *panel, struct Digimon *digimon);
void updateFarmPanelDigimonStatus(struct DigimonPanel *panel, struct Digimon *digimon);

#endif /* FARM_PANEL_STATUS_H */
