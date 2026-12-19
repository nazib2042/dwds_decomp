#ifndef FARM_EXIT_QUESTION_H
#define FARM_EXIT_QUESTION_H

/* The "Exit DigiFarm?" question of the farm screen. */

#include "types.h"

struct ButtonGroup;
struct Task02292f48;

void askExitFarm(void);
void func_ov005_02292750(void);
void func_ov005_022929f4(void);
void func_ov005_02292f48(void);
void func_ov005_02292cfc(struct Task02292f48 *task);
void func_ov005_02292c28(struct Task02292f48 *task);
void func_ov005_02292d5c(u8 window, s32 text);
void func_ov005_02292dac(s16 touched, s16 selected, struct ButtonGroup *group);

#endif /* FARM_EXIT_QUESTION_H */
