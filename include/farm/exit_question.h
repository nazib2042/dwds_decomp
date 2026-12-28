#ifndef FARM_EXIT_QUESTION_H
#define FARM_EXIT_QUESTION_H

/* The "Exit DigiFarm?" question of the farm screen. */

#include "types.h"

struct ButtonGroup;
struct Task02292f48;

void askExitFarm(void);
void tickFarmPickTask(void);
void tickFarmPagesReturnTask(void);
void tickFarmMenuScreenTask(void);
void loadFarmMenuBackdrop(struct Task02292f48 *task);
void loadFarmMenuBackgrounds(struct Task02292f48 *task);
void drawFarmTextInWindow(u8 window, s32 text);
void onFarmPageTabButton(s16 touched, s16 selected, struct ButtonGroup *group);

#endif /* FARM_EXIT_QUESTION_H */
