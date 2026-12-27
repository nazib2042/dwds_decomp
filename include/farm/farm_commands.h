#ifndef FARM_FARM_COMMANDS_H
#define FARM_FARM_COMMANDS_H

/* The farm's command menu task and switching the farm screen's modes. */

#include "types.h"

void func_020b3614(void);
void startFarmTask(s16 slot);
s32 func_020b35cc(s32 mask);

#endif /* FARM_FARM_COMMANDS_H */
