#ifndef MENUS_DIGIMON_TAMER_PLAY_TIME_H
#define MENUS_DIGIMON_TAMER_PLAY_TIME_H

/* The Tamer screen's play time and friend count, and the reload of its mtm_top
 * backgrounds. */

#include "types.h"

struct TamerScreen;

void drawTamerStatistics(struct TamerScreen *screen);
void reloadTamerMainBackgrounds(void);
s16 countRosterFriends(void);
void drawPlayTime(struct TamerScreen *screen);

#endif /* MENUS_DIGIMON_TAMER_PLAY_TIME_H */
