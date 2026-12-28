#ifndef FARM_FARM_COMMANDS_H
#define FARM_FARM_COMMANDS_H

/* The farm's command menu task and switching the farm screen's modes. */

#include "types.h"

void tickFarmCommandTask(void);
void startFarmTask(s16 slot);
s32 findDigimonIdWithStatusMask(s32 mask);

extern s16 data_02137864[3][4]; /* the farm task's texts by choice and step */

#endif /* FARM_FARM_COMMANDS_H */
