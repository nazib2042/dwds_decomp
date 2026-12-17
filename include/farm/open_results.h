#ifndef FARM_OPEN_RESULTS_H
#define FARM_OPEN_RESULTS_H

/* Opening the results of the farm day. */

#include "types.h"

struct ButtonGroup;

s32 func_ov005_0227ee2c(void);
void openResults(void);
s16 func_ov005_0227ee88(s32 owner, s8 *entries);
void func_ov005_0227eefc(void);
void func_ov005_0227ef98(s32 owner, s16 scroll, s16 cursor);
void func_ov005_0227f23c(s16 touched, s16 cursor, struct ButtonGroup *group);

#endif /* FARM_OPEN_RESULTS_H */
