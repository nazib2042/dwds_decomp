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

void freeKeyItemArrows(struct ItemMenu *menu);
void handleKeyItemHoldArrows(s16 button, s16 cursor, struct ButtonGroup *group);
void createKeyItemArrows(struct ItemMenu *menu);
void handleKeyItemArrowInput(s16 button, s16 cursor, struct ButtonGroup *group);
void resumeKeyItemList(struct ItemMenu *menu);
void pauseKeyItemList(struct ItemMenu *menu);
void closeKeyItemList(struct ItemMenu *menu);
void buildKeyItemList(struct ItemMenu *menu);

extern const s16 data_ov006_0229ef98[2 * 4]; /* x, y, width and height of each button */
extern const s16 data_ov006_0229eff0[6 * 4]; /* x, y, width and height of each button */

void queueItemIconGraphics(void);
void drawItemMenuIconFlags(u8 flag0, u8 flag1, u8 flag2, u8 flag3, u8 flag4, u8 mode);
void handleItemIconChoice(s16 button, s16 cursor, struct ButtonGroup *group);

extern const s16 data_ov006_0229efd0[8 * 2]; /* x and y of each icon, in tiles */

void closeItemTwoChoiceDialog(struct ItemMenu *menu);
void closeItemThreeChoiceMenu(struct ItemMenu *menu);
void closeItemPopup(struct ItemMenu *menu);
void openItemPopup(struct ItemMenu *menu);
void handleItemTwoChoiceDialog(s16 button, s16 cursor, struct ButtonGroup *group);
void openItemTwoChoiceDialog(struct ItemMenu *menu);
void handleItemThreeChoiceMenu(s16 button, s16 cursor, struct ButtonGroup *group);
void openItemThreeChoiceMenu(struct ItemMenu *menu);

extern const s16 data_ov006_0229ef78[2 * 4]; /* x, y, width and height of each button */
extern const s16 data_ov006_0229efb8[3 * 4]; /* x, y, width and height of each button, from the menu's corner */
extern const s16 data_ov006_0229f050[8 * 4]; /* x, y, width and height of each button */

void freeItemListArrows(struct ItemMenu *menu);
void handleItemHoldArrows(s16 button, s16 cursor, struct ButtonGroup *group);
void createItemListArrows(struct ItemMenu *menu);
void handleItemArrowInput(s16 button, s16 cursor, struct ButtonGroup *group);
void resumeItemList(struct ItemMenu *menu);
void pauseItemList(struct ItemMenu *menu);
void closeItemList(struct ItemMenu *menu);
void buildItemList(struct ItemMenu *menu);

extern const s16 data_ov006_0229efa8[2 * 4]; /* x, y, width and height of each button */
extern const s16 data_ov006_0229f020[6 * 4]; /* x, y, width and height of each button */

void uploadItemMenuBackgrounds(struct ItemMenu *menu);
void clearItemMenuScreenBuffers(void);
void loadItemMenuFonts(void);
void unloadItemMenuFonts(void);
void openItemMenuRecordDisplay(struct ItemMenu *menu);
void closeItemMenuRecordDisplay(void);
void openItemMenuBagDisplay(struct ItemMenu *menu);
void closeItemMenuBagDisplay(void);
void openItemMenuNameDisplay(struct ItemMenu *menu);
void closeItemMenuNameDisplay(void);
void openItemMenuKeyItemDisplay(struct ItemMenu *menu);
void closeItemMenuKeyItemDisplay(void);
void createItemChoiceButtons(struct ItemMenu *menu);
void freeItemChoiceButtons(struct ItemMenu *menu);
void handleItemChoiceButtons(s16 button, s16 cursor, struct ButtonGroup *group);

extern const s16 data_ov006_0229ef88[2 * 4]; /* x, y, width and height of each button */

void openItemMenu(void);
u8 isItemMenuClosed(void);
void onItemMenuEnd(void);
void destroyItemMenu(struct ItemMenu *menu);

extern struct ItemMenu *ITEM_MENU;

#endif /* MENUS_DIGIMON_ITEM_MENU_H */
