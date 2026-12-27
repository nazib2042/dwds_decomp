#ifndef MENUS_WIDGETS_ITEM_DISPLAYS_H
#define MENUS_WIDGETS_ITEM_DISPLAYS_H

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

/* The item and equipment displays: the key items, the item names, the bag, an
 * item's record, the equipment on a Digimon and a piece of equipment. */

#ifdef ITEM_DISPLAYS_SOURCE
struct Params0204f200;
struct Params0204f9d8;
struct Params020503d0;
struct Params02050ffc;
struct Params02051edc;
struct Params02052c00;

void func_0204f5f4(void);
void func_0204fc04(void);
void func_02050974(void);
void func_0205140c(void);
void func_0205244c(void);
void func_02052f6c(void);
void func_0204f200(s16 index, struct Params0204f200 *params);
void func_0204f9d8(s16 index, struct Params0204f9d8 *params);
void func_020503d0(s16 index, struct Params020503d0 *params);
void func_02050ffc(s16 index, struct Params02050ffc *params);
void func_02051edc(s16 index, struct Params02051edc *params);
void func_02052c00(s16 index, struct Params02052c00 *params);
#else
s32 func_0204f5f4();
s32 func_0204fc04();
s32 func_02050974();
s32 func_0205140c();
s32 func_0205244c();
s32 func_02052f6c();
void func_0204f200();
void func_0204f9d8();
void func_020503d0();
void func_02050ffc();
void func_02051edc();
s32 func_02052c00();
#endif
u8 *getKeyItemDisplayList(s16 index);
void closeKeyItemDisplay(s16 index);
void func_0204f8c8(s16 index, u16 value);
u8 *func_020501f4(s16 index);
void func_02050218(s16 index, s32 mode, s16 value);
void func_02050edc(s16 index, u16 value);
void func_02051dd8(s16 index, s32 value);
void closeEquippedDisplay(s16 index);
void func_02052a98(s16 index, u16 value);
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
