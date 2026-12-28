#ifndef FARM_OPEN_PICK_FARM_H
#define FARM_OPEN_PICK_FARM_H

/* The window with a digimon's name and icon, and opening panel
 * FARM_PANEL_PICK_FARM to pick a farm for it. */

#include "types.h"

struct DigimonNameWindow;

void drawDigimonNameWindowName(struct DigimonNameWindow *task);
void drawDigimonNameWindowIcon(struct DigimonNameWindow *task);
void positionDigimonNameWindowPointer(struct DigimonNameWindow *task);
void tickDigimonNameWindowTask(void);
void freeDigimonNameWindow(struct DigimonNameWindow *task);
void createDigimonNameWindow(struct DigimonNameWindow *task);
void openFarmChoice(s32 digimon, s16 flags);

extern const struct FarmInteractionData data_ov005_0229513c[];

#endif /* FARM_OPEN_PICK_FARM_H */
