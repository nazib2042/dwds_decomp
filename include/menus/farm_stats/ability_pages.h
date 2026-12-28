#ifndef MENUS_FARM_STATS_ABILITY_PAGES_H
#define MENUS_FARM_STATS_ABILITY_PAGES_H

/* The View Stats screen's button pages: the five ability pages (openAbilityPages)
 * and the six buttons of openSkillButtons. */

#include "engine/data.h"
#include "types.h"

extern s16 data_021283d4[]; /* the skill pages' tabs, 4 each: x, y, width and height */
extern s16 data_02128424[]; /* the section menu's six buttons, 4 each: x, y, width and height */

struct StatsScreen;

/* The ability pages: one for each of a Digimon's four abilities and one for its
 * species'. Their tabs are colors 0x37 to 0x3B, which shiftMainPalette lights. */
#define ABILITY_PAGE_COUNT 5
#define ABILITY_TAB_COLORS 0x37

/* The six buttons of openSkillButtons, colors 0x31 to 0x36. */
#define MENU_TAB_COUNT 6
#define MENU_TAB_COLORS 0x31

/* How much shiftMainPalette brightens a lit tab's colors. */
#define TAB_LIGHT 8

void drawAbilityNameInWindow(s32 ability, u8 window, s16 x, s16 y, u16 tiles, u16 bg, u16 flags);
void handleAbilityPageButtons(s16 touched, s16 cursor, struct ButtonGroup *group);
void handleSkillButtons(s16 touched, s16 cursor, struct ButtonGroup *group);
void openSkillButtons(struct StatsScreen *screen);
void closeSkillButtons(struct StatsScreen *screen);
void handleSectionMenuButtons(s16 touched, s16 cursor, struct ButtonGroup *group);
void closeAbilityPages(struct StatsScreen *screen);
void openAbilityPages(struct StatsScreen *screen);

#endif /* MENUS_FARM_STATS_ABILITY_PAGES_H */
