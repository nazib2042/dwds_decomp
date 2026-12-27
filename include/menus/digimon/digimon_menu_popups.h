#ifndef MENUS_DIGIMON_DIGIMON_MENU_POPUPS_H
#define MENUS_DIGIMON_DIGIMON_MENU_POPUPS_H

/* The Digimon menu's icon characters, its two choices and its menu of three by
 * a row. */

#include "types.h"

struct ButtonGroup;
struct DigimonMenu;

void func_ov006_0228210c(struct DigimonMenu *menu);
void func_ov006_02282620(struct DigimonMenu *menu);
void func_ov006_0228221c(s16 button, s16 cursor, struct ButtonGroup *group);
void func_ov006_02282654(struct DigimonMenu *menu);
void func_ov006_02281f70(void);
void func_ov006_02282140(struct DigimonMenu *menu);
void func_ov006_02282018(s16 button, s16 cursor, struct ButtonGroup *group);

extern s16 data_ov006_0229f400[4 * 4]; /* x, y, width and height of each button */

extern s16 data_ov006_0229f148[];

#endif /* MENUS_DIGIMON_DIGIMON_MENU_POPUPS_H */
