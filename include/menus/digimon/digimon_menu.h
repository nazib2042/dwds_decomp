#ifndef MENUS_DIGIMON_DIGIMON_MENU_H
#define MENUS_DIGIMON_DIGIMON_MENU_H

/* The Digimon menu: its task, tabs, rows, icons, pages, popups, status
 * displays and data. */

#include "engine/data.h"
#include "types.h"

struct DigimonMenu;
struct ButtonGroup;

void loadDigimonMenuBgs(struct DigimonMenu *menu);
void tickDigimonMenu(void);

void func_ov006_0228210c(struct DigimonMenu *menu);
void func_ov006_02282620(struct DigimonMenu *menu);
void func_ov006_0228221c(s16 button, s16 cursor, struct ButtonGroup *group);
void func_ov006_02282654(struct DigimonMenu *menu);
void func_ov006_02281f70(void);
void func_ov006_02282140(struct DigimonMenu *menu);
void func_ov006_02282018(s16 button, s16 cursor, struct ButtonGroup *group);

extern s16 data_ov006_0229f400[4 * 4]; /* x, y, width and height of each button */

extern const s16 data_ov006_0229f148[6 * 4];

void func_ov006_022842a8(struct DigimonMenu *menu);
void resumeFirstTabList(struct DigimonMenu *menu);
void pauseFirstTabList(struct DigimonMenu *menu);
void closeFirstTabList(struct DigimonMenu *menu);
void func_ov006_02283cf4(s16 button, s16 cursor, struct ButtonGroup *group);

void func_ov006_02283854(struct DigimonMenu *menu);
void resumeSecondTabList(struct DigimonMenu *menu);
void pauseSecondTabList(struct DigimonMenu *menu);
void closeSecondTabList(struct DigimonMenu *menu);
void func_ov006_022832a8(s16 button, s16 cursor, struct ButtonGroup *group);

void func_ov006_02282e04(struct DigimonMenu *menu);
void resumeThirdTabList(struct DigimonMenu *menu);
void pauseThirdTabList(struct DigimonMenu *menu);
void closeThirdTabList(struct DigimonMenu *menu);
void func_ov006_02282850(s16 button, s16 cursor, struct ButtonGroup *group);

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

extern const s16 data_ov006_0229f090[3 * 4]; /* x, y, width and height of each button */
extern const s16 data_ov006_0229f0a8[6 * 2]; /* the text list's positions */

extern const s16 data_ov006_0229f0c0[3 * 4];

void closeEquipSlotRows(struct DigimonMenu *menu);
void openEquipSlotRows(struct DigimonMenu *menu);
void func_ov006_02285154(s16 button, s16 cursor, struct ButtonGroup *group);
void closeTraitRows(struct DigimonMenu *menu);
void openTraitRows(struct DigimonMenu *menu);
void func_ov006_02285424(s16 button, s16 cursor, struct ButtonGroup *group);

extern const s16 data_ov006_0229f120[5 * 4]; /* x, y, width and height of each button */

void func_ov006_022859a4(s16 button, s16 cursor, struct ButtonGroup *group);
void openTechniqueRows(struct DigimonMenu *menu);
void closeTechniqueRows(struct DigimonMenu *menu);

extern const s16 data_ov006_0229f178[6 * 4]; /* x, y, width and height of each button */

u8 func_ov006_0228666c(struct DigimonMenu *menu);
void func_ov006_022866dc(struct DigimonMenu *menu);
void func_ov006_02286688(struct DigimonMenu *menu);
void func_ov006_02286704(struct DigimonMenu *menu);
void func_ov006_022869cc(s16 button, s16 cursor, struct ButtonGroup *group);

extern const s16 data_ov006_0229f0f8[5 * 4]; /* x, y, width and height of each button */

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

extern const s16 data_ov006_0229f1a8[8 * 4]; /* x, y, width and height of each button */

void func_ov006_02287ca4(void);
void func_ov006_02287d5c(void);
void redrawDigimonMenuStatus(void);
void func_ov006_02287e54(void);
void unloadDigimonMenuFonts(void);
void loadDigimonMenuFonts(void);
void func_ov006_02288020(void);
void freeDigimonMenuBgs(struct DigimonMenu *menu);
void func_ov006_022880d0(struct DigimonMenu *menu);
void func_ov006_02287cc4(struct DigimonMenu *menu);
void func_ov006_02287dc4(struct DigimonMenu *menu);
void func_ov006_02287e74(struct DigimonMenu *menu);
void onDigimonMenuEnd(void);
void restoreDigimonMenu(void);
void openDigimonMenu(void);

extern struct DigimonMenu *DIGIMON_MENU;
extern s32 DIGIMON_MENU_TASK_ID;
void func_ov006_02281cd8(struct DigimonMenu *menu);
void func_ov006_02281c18(void);
void func_ov006_02281c58(void);
void func_ov006_02281c98(void);
void func_ov006_02281dd8(u8 flag0, u8 flag1, u8 flag2, u8 flag3, u8 flag4, u8 mode);
extern const s16 data_ov006_0229f0d8[8 * 2]; /* x and y of each icon, in tiles */
u8 isDigimonMenuClosed(void);
void func_ov006_0228b218(struct DigimonMenu *menu);

#endif /* MENUS_DIGIMON_DIGIMON_MENU_H */
