#ifndef MENUS_DIGIMON_TAB_LIST3_H
#define MENUS_DIGIMON_TAB_LIST3_H

/* The list of the Digimon menu's third tab. */

#include "types.h"

struct ButtonGroup;
struct DigimonMenu;

void func_ov006_02282e04(struct DigimonMenu *menu);
void resumeThirdTabList(struct DigimonMenu *menu);
void pauseThirdTabList(struct DigimonMenu *menu);
void closeThirdTabList(struct DigimonMenu *menu);
void func_ov006_02282850(s16 button, s16 cursor, struct ButtonGroup *group);

#endif /* MENUS_DIGIMON_TAB_LIST3_H */
