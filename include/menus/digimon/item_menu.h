#ifndef MENUS_DIGIMON_ITEM_MENU_H
#define MENUS_DIGIMON_ITEM_MENU_H

/* The item menu: its task, its lists and their icons, its popups and its
 * choices, and their backgrounds, fonts and data. */

#include "engine/data.h"
#include "types.h"

struct ItemMenu;
struct ButtonGroup;
struct DigimonMenu;

void freeItemMenuBgs(struct ItemMenu *menu);
void loadItemMenuBgs(struct ItemMenu *menu);
void tickItemMenu(void);

void func_ov006_0227cd80(struct ItemMenu *menu);
void func_ov006_0227cbd0(s16 button, s16 cursor, struct ButtonGroup *group);
void func_ov006_0227cdc4(struct ItemMenu *menu);
void func_ov006_0227cee4(s16 button, s16 cursor, struct ButtonGroup *group);
void func_ov006_0227d2e4(struct ItemMenu *menu);
void func_ov006_0227d314(struct ItemMenu *menu);
void func_ov006_0227d344(struct ItemMenu *menu);
void func_ov006_0227d420(struct ItemMenu *menu);

extern const s16 data_ov006_0229ef98[2 * 4]; /* x, y, width and height of each button */
extern const s16 data_ov006_0229eff0[6 * 4]; /* x, y, width and height of each button */

void func_ov006_0227d780(void);
void func_ov006_0227d600(u8 flag0, u8 flag1, u8 flag2, u8 flag3, u8 flag4, u8 mode);
void func_ov006_0227d820(s16 button, s16 cursor, struct ButtonGroup *group);

extern const s16 data_ov006_0229efd0[8 * 2]; /* x and y of each icon, in tiles */

void func_ov006_0227e9a8(struct ItemMenu *menu);
void func_ov006_0227ec34(struct ItemMenu *menu);
void func_ov006_0227e520(struct ItemMenu *menu);
void func_ov006_0227e5c4(struct ItemMenu *menu);
void func_ov006_0227e804(s16 button, s16 cursor, struct ButtonGroup *group);
void func_ov006_0227e9dc(struct ItemMenu *menu);
void func_ov006_0227eac4(s16 button, s16 cursor, struct ButtonGroup *group);
void func_ov006_0227ec68(struct ItemMenu *menu);

extern const s16 data_ov006_0229ef78[2 * 4]; /* x, y, width and height of each button */
extern const s16 data_ov006_0229efb8[3 * 4]; /* x, y, width and height of each button, from the menu's corner */
extern const s16 data_ov006_0229f050[8 * 4]; /* x, y, width and height of each button */

void func_ov006_0227ef34(struct ItemMenu *menu);
void func_ov006_0227ed84(s16 button, s16 cursor, struct ButtonGroup *group);
void func_ov006_0227ef78(struct ItemMenu *menu);
void func_ov006_0227f098(s16 button, s16 cursor, struct ButtonGroup *group);
void func_ov006_0227f4a8(struct ItemMenu *menu);
void func_ov006_0227f4d8(struct ItemMenu *menu);
void func_ov006_0227f508(struct ItemMenu *menu);
void func_ov006_0227f604(struct ItemMenu *menu);

extern const s16 data_ov006_0229efa8[2 * 4]; /* x, y, width and height of each button */
extern const s16 data_ov006_0229f020[6 * 4]; /* x, y, width and height of each button */

void func_ov006_0227fe1c(struct ItemMenu *menu);
void func_ov006_0227fd6c(void);
void loadItemMenuFonts(void);
void unloadItemMenuFonts(void);
void func_ov006_0227fc08(struct ItemMenu *menu);
void func_ov006_0227fbe8(void);
void func_ov006_0227fb2c(struct ItemMenu *menu);
void func_ov006_0227fb0c(void);
void func_ov006_0227fa90(struct ItemMenu *menu);
void func_ov006_0227fa70(void);
void func_ov006_0227f9d8(struct ItemMenu *menu);
void func_ov006_0227f9b8(void);
void func_ov006_0227f904(struct ItemMenu *menu);
void func_ov006_0227f8dc(struct ItemMenu *menu);
void func_ov006_0227f7e4(s16 button, s16 cursor, struct ButtonGroup *group);

extern const s16 data_ov006_0229ef88[2 * 4]; /* x, y, width and height of each button */

void openItemMenu(void);
u8 isItemMenuClosed(void);
void onItemMenuEnd(void);
void func_ov006_02281b38(struct ItemMenu *menu);

extern struct ItemMenu *ITEM_MENU;

#endif /* MENUS_DIGIMON_ITEM_MENU_H */
