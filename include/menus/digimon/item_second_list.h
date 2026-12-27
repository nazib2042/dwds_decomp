#ifndef MENUS_DIGIMON_ITEM_SECOND_LIST_H
#define MENUS_DIGIMON_ITEM_SECOND_LIST_H

/* The item menu's second list: its arrows and their callback, and its closing. */

#include "types.h"

struct ButtonGroup;
struct ItemMenu;

void func_ov006_0227cd80(struct ItemMenu *menu);
void func_ov006_0227cbd0(s16 button, s16 cursor, struct ButtonGroup *group);
void func_ov006_0227cdc4(struct ItemMenu *menu);
void func_ov006_0227cee4(s16 button, s16 cursor, struct ButtonGroup *group);
void func_ov006_0227d2e4(struct ItemMenu *menu);
void func_ov006_0227d314(struct ItemMenu *menu);
void func_ov006_0227d344(struct ItemMenu *menu);
void func_ov006_0227d420(struct ItemMenu *menu);

extern s16 data_ov006_0229ef98[2 * 4]; /* x, y, width and height of each button */
extern s16 data_ov006_0229eff0[6 * 4]; /* x, y, width and height of each button */

#endif /* MENUS_DIGIMON_ITEM_SECOND_LIST_H */
