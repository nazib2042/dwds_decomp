#ifndef MENUS_WIDGETS_ITEM_DISPLAYS_H
#define MENUS_WIDGETS_ITEM_DISPLAYS_H

/* The item and equipment displays: the key items, the item names, the bag, an
 * item's record, the equipment on a Digimon and a piece of equipment. */

#include "engine/data.h"
#include "types.h"

extern s16 data_0213566c[12];
extern s16 data_02135684[12];
extern s16 data_021356cc[12];
extern struct ItemNameDisplay ITEM_NAME_DISPLAY[1];
extern struct ItemRecordDisplay ITEM_RECORD_DISPLAY[1];
extern struct EquipmentDisplay EQUIPMENT_DISPLAY[1];
extern struct EquippedDisplay EQUIPPED_DISPLAY[1];
extern struct BagDisplay BAG_DISPLAY[1];
extern struct KeyItemDisplay KEY_ITEM_DISPLAY[1];

#ifdef ITEM_DISPLAYS_SOURCE
struct Params0204f200;
struct Params0204f9d8;
struct Params020503d0;
struct Params02050ffc;
struct Params02051edc;
struct Params02052c00;

void redrawItemNameDisplay(void);
void redrawBagDisplay(void);
void redrawItemRecordDisplay(void);
void redrawEquippedDisplay(void);
void redrawEquipmentDisplay(void);
void redrawMoveListDisplay(void);
void openKeyItemDisplay(s16 index, struct Params0204f200 *params);
void openItemNameDisplay(s16 index, struct Params0204f9d8 *params);
void openBagDisplay(s16 index, struct Params020503d0 *params);
void openItemRecordDisplay(s16 index, struct Params02050ffc *params);
void openEquippedDisplay(s16 index, struct Params02051edc *params);
void openEquipmentDisplay(s16 index, struct Params02052c00 *params);
#else
s32 redrawItemNameDisplay();
s32 redrawBagDisplay();
s32 redrawItemRecordDisplay();
s32 redrawEquippedDisplay();
s32 redrawEquipmentDisplay();
s32 redrawMoveListDisplay();
void openKeyItemDisplay();
void openItemNameDisplay();
void openBagDisplay();
void openItemRecordDisplay();
void openEquippedDisplay();
s32 openEquipmentDisplay();
#endif
u8 *getKeyItemDisplayList(s16 index);
void closeKeyItemDisplay(s16 index);
void setItemNameDisplayItem(s16 index, u16 value);
u8 *getBagDisplayItems(s16 index);
void relistBagDisplayItems(s16 index, s32 mode, s16 value);
void setItemRecordDisplayItem(s16 index, u16 value);
void setEquippedDisplayDigimon(s16 index, s32 value);
void closeEquippedDisplay(s16 index);
void setEquipmentDisplayItem(s16 index, u16 value);
void refreshKeyItemDisplay(s16 index, s32 mode, s16 value);
void freeKeyItemDisplaySprites(s16 index);
void freeItemNameDisplaySprite(s16 index);
void closeItemNameDisplay(s16 index);
void closeBagDisplay(s16 index);
void freeItemRecordDisplaySprites(s16 index);
void closeItemRecordDisplay(s16 index);
void freeEquipmentDisplaySprites(s16 index);
void freeBagDisplaySprites(s16 index);
void freeEquippedDisplaySprites(s16 index);
void closeEquipmentDisplay(s16 index);

#endif /* MENUS_WIDGETS_ITEM_DISPLAYS_H */
