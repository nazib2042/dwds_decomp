#ifndef MENUS_DIGIMON_TAB_LIST2_H
#define MENUS_DIGIMON_TAB_LIST2_H

/* The list of the Digimon menu's second tab. */

#include "types.h"

struct ButtonGroup;
struct DigimonMenu;

void func_ov006_02283854(struct DigimonMenu *menu);
void resumeSecondTabList(struct DigimonMenu *menu);
void pauseSecondTabList(struct DigimonMenu *menu);
void closeSecondTabList(struct DigimonMenu *menu);
void func_ov006_022832a8(s16 button, s16 cursor, struct ButtonGroup *group);

#endif /* MENUS_DIGIMON_TAB_LIST2_H */
