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

void drawFarmGoodsShopList(struct Shop *shop);
void drawFarmGoodsOwnedCount(u16 dataIndex, struct Shop *shop);
void clearFarmGoodsOwnedCount(struct Shop *shop);
void freeStatsScreenResources(struct StatsScreen *screen);
void openStatsScreen(struct Digimon *digimon);
void reopenStatsScreen(void);
void endStatsScreen(void);
u8 isStatsScreenClosed(void);

#endif /* MENUS_FARM_STATS_STATS_OPEN_H */
