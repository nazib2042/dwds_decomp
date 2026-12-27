#ifndef MENUS_DIGIMON_DIGIMON_MENU_TABS_H
#define MENUS_DIGIMON_DIGIMON_MENU_TABS_H

/* The Digimon menu's three tabs and the menu of three by a row of its
 * equipment. */

#include "types.h"

struct ButtonGroup;
struct DigimonMenu;

void pauseDigimonMenuTabs(struct DigimonMenu *menu);
void resumeEquipSlotRows(struct DigimonMenu *menu);
void pauseEquipSlotRows(struct DigimonMenu *menu);
void closeDigimonMenuTabs(struct DigimonMenu *menu);
void closeEquipSlotPopup(struct DigimonMenu *menu);
void func_ov006_02284744(s16 button, s16 cursor, struct ButtonGroup *group);
void openDigimonMenuTabs(struct DigimonMenu *menu);
void func_ov006_0228498c(s16 button, s16 cursor, struct ButtonGroup *group);
void func_ov006_02284d28(s16 button, s16 cursor, struct ButtonGroup *group);
void openEquipSlotPopup(struct DigimonMenu *menu);

extern s16 data_ov006_0229f090[3 * 4]; /* x, y, width and height of each button */

extern s16 data_ov006_0229f0c0[];

#endif /* MENUS_DIGIMON_DIGIMON_MENU_TABS_H */
