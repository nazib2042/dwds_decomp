#ifndef MENUS_FARM_STATS_STATS_OPEN_H
#define MENUS_FARM_STATS_STATS_OPEN_H

/* Opening and closing the View Stats screen (openStatsScreen opens it), then
 * the start of the farm goods shop's helpers. */

#include "engine/data.h"
#include "types.h"

extern s32 STATS_SCREEN_TASK_ID;                 /* the View Stats screen's task id, -1 for none */
extern struct StatsScreen *STATS_SCREEN; /* the View Stats screen, NULL for none */

struct Digimon;
struct Shop;
struct StatsScreen;

void func_020cd800(struct Shop *shop);
void func_020cd6b8(u16 dataIndex, struct Shop *shop);
void func_020cd6ac(struct Shop *shop);
void func_020cd508(struct StatsScreen *screen);
void openStatsScreen(struct Digimon *digimon);
void func_020cd0ec(void);
void endStatsScreen(void);
u8 isStatsScreenClosed(void);

#endif /* MENUS_FARM_STATS_STATS_OPEN_H */
