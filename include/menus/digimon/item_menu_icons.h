#ifndef MENUS_DIGIMON_ITEM_MENU_ICONS_H
#define MENUS_DIGIMON_ITEM_MENU_ICONS_H

/* The item menu's icons on background 0 and the copy of their characters. */

#include "types.h"

struct ButtonGroup;

void func_ov006_0227d780(void);
void func_ov006_0227d600(u8 flag0, u8 flag1, u8 flag2, u8 flag3, u8 flag4, u8 mode);
void func_ov006_0227d820(s16 button, s16 cursor, struct ButtonGroup *group);

extern s16 data_ov006_0229efd0[8 * 2]; /* x and y of each icon, in tiles */

#endif /* MENUS_DIGIMON_ITEM_MENU_ICONS_H */
