#ifndef FARM_STATS_WINDOW_H
#define FARM_STATS_WINDOW_H

/* The window that compares a digimon's stats before and after the farm day. */

#include "types.h"

void closeStatsCompare(void);
void showStatsCompare(s32 digimon);
void tickStatsCompareTask(void);

#endif /* FARM_STATS_WINDOW_H */
