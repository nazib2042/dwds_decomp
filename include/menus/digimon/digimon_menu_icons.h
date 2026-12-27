#ifndef MENUS_DIGIMON_DIGIMON_MENU_ICONS_H
#define MENUS_DIGIMON_DIGIMON_MENU_ICONS_H

/* The Digimon menu's unk5C buttons and unk340 sprites. */

#include "types.h"

struct ButtonGroup;
struct DigimonMenu;

u8 func_ov006_0228666c(struct DigimonMenu *menu);
void func_ov006_022866dc(struct DigimonMenu *menu);
void func_ov006_02286688(struct DigimonMenu *menu);
void func_ov006_02286704(struct DigimonMenu *menu);
void func_ov006_022869cc(s16 button, s16 cursor, struct ButtonGroup *group);

extern s16 data_ov006_0229f0f8[5 * 4]; /* x, y, width and height of each button */

#endif /* MENUS_DIGIMON_DIGIMON_MENU_ICONS_H */
