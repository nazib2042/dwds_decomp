#ifndef ITEMS_EQUIPMENT_H
#define ITEMS_EQUIPMENT_H

/* Numbers of three digit sprites, and whether a Digimon can equip a piece of
 * equipment. */

#include "engine/data.h"
#include "types.h"

extern void (*data_021167d8[])(u32 index, s16 anim, s16 loops);

BOOL canEquip(s32 digimonId, s32 id);
void placeDigitSprites(s16 x, s16 y, s32 left, s32 middle, s32 right, u8 subScreen);
void addEquipmentSkill(s32 id, u16 item);
void sortDigimonSkills(s32 id);
void removeEquipmentSkill(s32 id, u16 item);
s32 equipStockItem(u32 id, u32 equipId);
void setDigitSpritesValue(s32 sprite0, s32 sprite1, s32 sprite2, s32 value, s32 subScreen);

#endif /* ITEMS_EQUIPMENT_H */
