#ifndef MENUS_DIGIMON_DIGIMON_MENU_PAGES_H
#define MENUS_DIGIMON_DIGIMON_MENU_PAGES_H

/* The Digimon menu's pages: the displays that show its Digimon, and the unk58
 * buttons over its icons. */

#include "types.h"

struct DigimonMenu;

void func_ov006_02287574(void);
void func_ov006_022875b4(struct DigimonMenu *menu);
void func_ov006_022876f8(struct DigimonMenu *menu);
void func_ov006_02287710(struct DigimonMenu *menu);
void func_ov006_0228778c(void);
void func_ov006_02287ab4(void);
void func_ov006_022873d0(struct DigimonMenu *menu);
void func_ov006_02287458(struct DigimonMenu *menu);
void func_ov006_02287728(struct DigimonMenu *menu);
void func_ov006_02287af4(struct DigimonMenu *menu);
void func_ov006_022877cc(struct DigimonMenu *menu);
void func_ov006_02287954(s32 ability, u8 window, s16 x, s16 y, u16 tiles, u16 bg, u16 flags);

extern s16 data_ov006_0229f1a8[8 * 4]; /* x, y, width and height of each button */

#endif /* MENUS_DIGIMON_DIGIMON_MENU_PAGES_H */
