#ifndef ITEMS_INVENTORY_H
#define ITEMS_INVENTORY_H

/* The equipment stocks, one for weapons, armor and accessories, and adding
 * and taking away items of any kind. */

#include "engine/data.h"
#include "types.h"

extern struct EquipSlot WEAPON_STOCK[EQUIP_STOCK_SIZE];
extern struct EquipSlot ARMOR_STOCK[EQUIP_STOCK_SIZE];
extern struct EquipSlot ACCESSORY_STOCK[EQUIP_STOCK_SIZE];
extern struct ItemSlot ITEM_STOCK[ITEM_ID_WEAPONS];
extern u16 KEY_ITEMS[ITEM_ID_END - ITEM_ID_KEY_ITEMS];

struct EquipSlot;

BOOL hasAccessory(u32 item);
BOOL hasArmor(u32 item);
BOOL hasWeapon(u32 item);
u8 hasItem(u32 item);
u8 canAddItem(u32 item, s32 amount);
s32 addItem(u16 item, s16 amount);
struct EquipSlot *addAccessory(s32 item);
struct EquipSlot *addArmor(s32 item);
struct EquipSlot *addWeapon(s32 item);
s32 removeAccessory(s32 id);
s32 removeArmor(s32 id);
s32 removeWeapon(s32 id);
struct EquipSlot *findAccessory(s32 id);
struct EquipSlot *findEquippedAccessory(s32 owner);
s32 countFreeAccessorySlots(void);
s32 findFreeAccessorySlot(void);
struct EquipSlot *findArmor(s32 id);
struct EquipSlot *findEquippedArmor(s32 owner);
s32 countFreeArmorSlots(void);
s32 findFreeArmorSlot(void);
struct EquipSlot *findWeapon(s32 id);
struct EquipSlot *findEquippedWeapon(s32 owner);
s32 countFreeWeaponSlots(void);
s32 findFreeWeaponSlot(void);
struct EquipSlot *unequipAccessory(s32 owner);
struct EquipSlot *unequipArmor(s32 owner);
struct EquipSlot *unequipWeapon(s32 owner);

#endif /* ITEMS_INVENTORY_H */
