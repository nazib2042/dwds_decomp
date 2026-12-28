#ifndef FARM_OPEN_RESULTS_H
#define FARM_OPEN_RESULTS_H

/* Opening the results of the farm day. */

#include "types.h"

struct ButtonGroup;

s32 getResultsGoodsSelection(void);
void openResults(void);
s16 collectFarmGoodsEntries(s32 owner, s8 *entries);
void closeResultsGoodsList(void);
void showResultsGoodsList(s32 owner, s16 scroll, s16 cursor);
void onResultsGoodsListButton(s16 touched, s16 cursor, struct ButtonGroup *group);

#endif /* FARM_OPEN_RESULTS_H */
