#ifndef MENUS_DIGIMON_TAB_LIST1_H
#define MENUS_DIGIMON_TAB_LIST1_H

/* The list of the Digimon menu's first tab. */

#include "types.h"

struct ButtonGroup;
struct DigimonMenu;

void func_ov006_022842a8(struct DigimonMenu *menu);
void resumeFirstTabList(struct DigimonMenu *menu);
void pauseFirstTabList(struct DigimonMenu *menu);
void closeFirstTabList(struct DigimonMenu *menu);
void func_ov006_02283cf4(s16 button, s16 cursor, struct ButtonGroup *group);

#endif /* MENUS_DIGIMON_TAB_LIST1_H */
