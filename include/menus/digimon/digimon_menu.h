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

void closeDigimonMenuTwoChoices(struct DigimonMenu *menu);
void closeDigimonMenuRowPopup(struct DigimonMenu *menu);
void handleDigimonMenuRowPopupButtons(s16 button, s16 cursor, struct ButtonGroup *group);
void openDigimonMenuRowPopup(struct DigimonMenu *menu);
void queueDigimonMenuIconGraphics(void);
void openDigimonMenuTwoChoices(struct DigimonMenu *menu);
void handleDigimonMenuTwoChoiceButtons(s16 button, s16 cursor, struct ButtonGroup *group);

extern s16 data_ov006_0229f400[4 * 4]; /* x, y, width and height of each button */

extern const s16 data_ov006_0229f148[6 * 4];

void openDigimonMenuFirstTabList(struct DigimonMenu *menu);
void resumeFirstTabList(struct DigimonMenu *menu);
void pauseFirstTabList(struct DigimonMenu *menu);
void closeFirstTabList(struct DigimonMenu *menu);
void handleDigimonMenuFirstTabList(s16 button, s16 cursor, struct ButtonGroup *group);

void openDigimonMenuSecondTabList(struct DigimonMenu *menu);
void resumeSecondTabList(struct DigimonMenu *menu);
void pauseSecondTabList(struct DigimonMenu *menu);
void closeSecondTabList(struct DigimonMenu *menu);
void handleDigimonMenuSecondTabList(s16 button, s16 cursor, struct ButtonGroup *group);

void openDigimonMenuThirdTabList(struct DigimonMenu *menu);
void resumeThirdTabList(struct DigimonMenu *menu);
void pauseThirdTabList(struct DigimonMenu *menu);
void closeThirdTabList(struct DigimonMenu *menu);
void handleDigimonMenuThirdTabList(s16 button, s16 cursor, struct ButtonGroup *group);

void pauseDigimonMenuTabs(struct DigimonMenu *menu);
void resumeEquipSlotRows(struct DigimonMenu *menu);
void pauseEquipSlotRows(struct DigimonMenu *menu);
void closeDigimonMenuTabs(struct DigimonMenu *menu);
void closeEquipSlotPopup(struct DigimonMenu *menu);
void handleDigimonMenuTabs(s16 button, s16 cursor, struct ButtonGroup *group);
void openDigimonMenuTabs(struct DigimonMenu *menu);
void handleEquipSlotPopup(s16 button, s16 cursor, struct ButtonGroup *group);
void handleEquipSlotRows(s16 button, s16 cursor, struct ButtonGroup *group);
void openEquipSlotPopup(struct DigimonMenu *menu);

extern const s16 data_ov006_0229f090[3 * 4]; /* x, y, width and height of each button */
extern const s16 data_ov006_0229f0a8[6 * 2]; /* the text list's positions */

extern const s16 data_ov006_0229f0c0[3 * 4];

void closeEquipSlotRows(struct DigimonMenu *menu);
void openEquipSlotRows(struct DigimonMenu *menu);
void handleTraitRows(s16 button, s16 cursor, struct ButtonGroup *group);
void closeTraitRows(struct DigimonMenu *menu);
void openTraitRows(struct DigimonMenu *menu);
void handleTechniqueRows(s16 button, s16 cursor, struct ButtonGroup *group);

extern const s16 data_ov006_0229f120[5 * 4]; /* x, y, width and height of each button */

void handleUnk5CButtons(s16 button, s16 cursor, struct ButtonGroup *group);
void openTechniqueRows(struct DigimonMenu *menu);
void closeTechniqueRows(struct DigimonMenu *menu);

extern const s16 data_ov006_0229f178[6 * 4]; /* x, y, width and height of each button */

u8 areUnk5CButtonsClosed(struct DigimonMenu *menu);
void scheduleUnk5CButtonsStep(struct DigimonMenu *menu);
void removeUnk5CButtons(struct DigimonMenu *menu);
void createUnk5CButtons(struct DigimonMenu *menu);
void handleUnk58Buttons(s16 button, s16 cursor, struct ButtonGroup *group);

extern const s16 data_ov006_0229f0f8[5 * 4]; /* x, y, width and height of each button */

void closeEquipSlotDisplays(void);
void showEquipSlotDisplays(struct DigimonMenu *menu);
void redrawEquipSlotStatus(struct DigimonMenu *menu);
void refreshEquipSlotEquippedDisplay(struct DigimonMenu *menu);
void closeTraitPageDisplays(void);
void closeTechniquePageDisplays(void);
void closeDigimonMenuIconPopup(struct DigimonMenu *menu);
void openDigimonMenuIconPopup(struct DigimonMenu *menu);
void showEquipSlotEquippedDisplay(struct DigimonMenu *menu);
void openTechniquePageDisplays(struct DigimonMenu *menu);
void openTraitPageDisplays(struct DigimonMenu *menu);
void drawDigimonMenuAbilityName(s32 ability, u8 window, s16 x, s16 y, u16 tiles, u16 bg, u16 flags);

extern const s16 data_ov006_0229f1a8[8 * 4]; /* x, y, width and height of each button */

void closeDigimonMenuFifthWindowStatus(void);
void closeDigimonMenuThirdWindowStatus(void);
void redrawDigimonMenuStatus(void);
void closeDigimonMenuDetail(void);
void unloadDigimonMenuFonts(void);
void loadDigimonMenuFonts(void);
void clearDigimonMenuScreenBuffers(void);
void freeDigimonMenuBgs(struct DigimonMenu *menu);
void uploadDigimonMenuBackgrounds(struct DigimonMenu *menu);
void drawDigimonMenuFifthWindowStatus(struct DigimonMenu *menu);
void drawDigimonMenuThirdWindowStatus(struct DigimonMenu *menu);
void drawDigimonMenuDetail(struct DigimonMenu *menu);
void onDigimonMenuEnd(void);
void restoreDigimonMenu(void);
void openDigimonMenu(void);

extern struct DigimonMenu *DIGIMON_MENU;
extern s32 DIGIMON_MENU_TASK_ID;
void updateDigimonMenuBattleCharacter(struct DigimonMenu *menu);
void showDigimonMenuBattleCharacter(void);
void hideDigimonMenuBattleCharacter(void);
void redrawDigimonMenuBattleCharacter(void);
void drawDigimonMenuIconFlags(u8 flag0, u8 flag1, u8 flag2, u8 flag3, u8 flag4, u8 mode);
extern const s16 data_ov006_0229f0d8[8 * 2]; /* x and y of each icon, in tiles */
u8 isDigimonMenuClosed(void);
void destroyDigimonMenu(struct DigimonMenu *menu);

#endif /* MENUS_DIGIMON_DIGIMON_MENU_H */
