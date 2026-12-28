#ifndef MENUS_FARM_STATS_SECTIONS_H
#define MENUS_FARM_STATS_SECTIONS_H

/* The View Stats screen's section menu (setupSectionMenu, callback handleSectionMenuButtons)
 * and the windows of Digimon displays each section shows. */

#include "engine/data.h"
#include "menus/farm_stats/ability_pages.h"
#include "types.h"

extern s16 data_021283fc[]; /* the section menu's four buttons, 4 each: x, y, width and height */
void setupSectionMenu(struct StatsScreen *screen);
u8 isSectionMenuClosed(struct StatsScreen *screen);
void startSectionMenuClose(struct StatsScreen *screen);
void hideStatsMoveSection(void);
void hideStatsAbilitySection(void);
void closeStatsStatusWindow4(void);
void closeStatsStatusWindow2(void);
void hideStatsDigimonDetail(void);
void closeSectionMenu(struct StatsScreen *screen);
void showStatsMoveSection(struct StatsScreen *screen);
void drawStatsStatusWindow4(struct StatsScreen *screen);
void drawStatsStatusWindow2(struct StatsScreen *screen);
void showStatsDigimonDetail(struct StatsScreen *screen);
void showStatsAbilitySection(struct StatsScreen *screen);

#endif /* MENUS_FARM_STATS_SECTIONS_H */
