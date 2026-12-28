#include "items/inventory.h"
#include "engine/data.h"
#include "engine/ui/gauge.h"
#include "items/equipment.h"
#include "items/inventory_queries.h"

/* Adds amount of an item to the stock (taking it away when negative); returns
 * how many it could not add or take away. */
s32 addItem(u16 item, s16 amount) {
    void *result;
    s16 remaining;

    remaining = amount;
    if (amount == 0) {
        return 0;
    }
    if (amount < 0) {
        remaining *= -1;
    }
    if (item < ITEM_ID_WEAPONS) {
        while (remaining > 0) {
            if (amount > 0) {
                result = adjustItemStock(item, 1);
            } else if (amount < 0) {
                result = adjustItemStock(item, -1);
            }
            if (result == NULL) {
                return remaining;
            }
            remaining--;
        }
        goto done;
    }
    if (item >= ITEM_ID_WEAPONS && item < ITEM_ID_ARMOR) {
        while (remaining > 0) {
            if (amount > 0) {
                if (addWeapon(item) == NULL) {
                    return remaining;
                }
            }
            remaining--;
        }
        goto done;
    }
    if (item >= ITEM_ID_ARMOR && item < ITEM_ID_ACCESSORIES) {
        while (remaining > 0) {
            if (amount > 0) {
                if (addArmor(item) == NULL) {
                    return remaining;
                }
            }
            remaining--;
        }
        goto done;
    }
    if (item >= ITEM_ID_ACCESSORIES && item < ITEM_ID_KEY_ITEMS) {
        while (remaining > 0) {
            if (amount > 0) {
                if (addAccessory(item) == NULL) {
                    return remaining;
                }
            }
            remaining--;
        }
        goto done;
    }
    if (item >= ITEM_ID_KEY_ITEMS && item < ITEM_ID_END) {
        if (amount > 0) {
            if (addKeyItem(item) == NULL) {
                return 0;
            }
        }
        if (amount < 0) {
            removeKeyItem(item);
            return 0;
        }
    }
done:
    return 0;
}

/* Whether amount of an item can be added to the stock. */
u8 canAddItem(u32 item, s32 amount) {
    struct ItemSlot *slots;
    s32 free;
    s16 count;

    if (amount <= 0) {
        return FALSE;
    }
    if (item < ITEM_ID_WEAPONS) {
        slots = ITEM_STOCK;
        if (findItemSlot(item) != -1) {
            goto fail;
        }
        if (amount > 0) {
            free = findFreeItemSlot();
            if (free == -1) {
                return FALSE;
            }
            count = (s16) (slots[free].count + amount);
            if (count > 99 || count < 0) {
                return FALSE;
            }
            return TRUE;
        }
        return FALSE;
    }
    if (item >= ITEM_ID_WEAPONS && item < ITEM_ID_ARMOR) {
        free = countFreeWeaponSlots();
        if (free == 0) {
            return FALSE;
        }
        if (amount < 0) {
            return FALSE;
        }
        return free >= amount;
    }
    if (item >= ITEM_ID_ARMOR && item < ITEM_ID_ACCESSORIES) {
        free = countFreeArmorSlots();
        if (free == 0) {
            return FALSE;
        }
        if (amount < 0) {
            return FALSE;
        }
        return free >= amount;
    }
    if (item >= ITEM_ID_ACCESSORIES && item < ITEM_ID_KEY_ITEMS) {
        free = countFreeAccessorySlots();
        if (free == 0) {
            return FALSE;
        }
        if (amount < 0) {
            return FALSE;
        }
        return free >= amount;
    }
    if (item >= ITEM_ID_KEY_ITEMS && item < ITEM_ID_END) {
        if (findKeyItem(item) != -1) {
            return FALSE;
        }
        return findFreeKeyItemSlot() != -1;
    }
fail:
    return FALSE;
}

/* Whether there is at least one of the item in stock. */
u8 hasItem(u32 item) {
    if (item < ITEM_ID_WEAPONS) {
        return findItemSlot(item) != -1;
    }
    if (item >= ITEM_ID_WEAPONS && item < ITEM_ID_ARMOR) {
        return hasWeapon(item) != FALSE;
    }
    if (item >= ITEM_ID_ARMOR && item < ITEM_ID_ACCESSORIES) {
        return hasArmor(item) != FALSE;
    }
    if (item >= ITEM_ID_ACCESSORIES && item < ITEM_ID_KEY_ITEMS) {
        return hasAccessory(item) != FALSE;
    }
    if (item >= ITEM_ID_KEY_ITEMS && item < ITEM_ID_END) {
        return findKeyItem(item) != -1;
    }
    return FALSE;
}

/* The first free slot of the weapons stock, -1 when it is full. */
s32 findFreeWeaponSlot(void) {
    s32 i;

    for (i = 0; i < EQUIP_STOCK_SIZE; i++) {
        if (WEAPON_STOCK[i].item == 0xFFFF) {
            return i;
        }
    }
    return -1;
}

/* How many slots of the weapons stock are free. */
s32 countFreeWeaponSlots(void) {
    s32 count;
    s32 i;

    for (i = 0, count = 0; i < EQUIP_STOCK_SIZE; i++) {
        if (WEAPON_STOCK[i].item == 0xFFFF) {
            count++;
        }
    }
    return count;
}

/* Whether a weapon with the given id is in stock. */
BOOL hasWeapon(u32 item) {
    s32 i;

    for (i = 0; i < EQUIP_STOCK_SIZE; i++) {
        if (WEAPON_STOCK[i].id != 0 && WEAPON_STOCK[i].id != -1 && WEAPON_STOCK[i].item == item) {
            return TRUE;
        }
    }
    return FALSE;
}

/* Adds a weapon to the stock; returns its slot, NULL when there is none. */
struct EquipSlot *addWeapon(s32 item) {
    s32 index;
    struct EquipSlot *slots;

    slots = WEAPON_STOCK;
    index = findFreeWeaponSlot();
    if (index == -1) {
        return NULL;
    }
    slots[index].id    = takeNextId();
    slots[index].item  = item;
    slots[index].owner = 0;
    return &slots[index];
}

/* Removes a weapon with the given id from the stock: FALSE when there is no
 * such weapon. */
BOOL removeWeapon(s32 id) {
    s32 i;
    struct EquipSlot *slots;

    slots = WEAPON_STOCK;
    for (i = 0; i < EQUIP_STOCK_SIZE; i++) {
        if (slots[i].id == id) {
            break;
        }
    }
    if (i == EQUIP_STOCK_SIZE) {
        return FALSE;
    }
    for (; i < EQUIP_STOCK_SIZE - 1; i++) {
        slots[i].id    = slots[i + 1].id;
        slots[i].item  = slots[i + 1].item;
        slots[i].owner = slots[i + 1].owner;
    }
    slots[EQUIP_STOCK_SIZE - 1].id    = 0;
    slots[EQUIP_STOCK_SIZE - 1].item  = 0xFFFF;
    slots[EQUIP_STOCK_SIZE - 1].owner = 0;
    return TRUE;
}

/* The weapon with the given id that the owner equips, or NULL. */
struct EquipSlot *findEquippedWeapon(s32 owner) {
    s32 i;
    struct EquipSlot *slot;

    slot = WEAPON_STOCK;
    if (!owner || owner == -1) {
        return NULL;
    }
    for (i = 0; i < EQUIP_STOCK_SIZE; i++) {
        if (slot[i].id != 0 && slot[i].id != -1 && owner == slot[i].owner) {
            return &slot[i];
        }
    }
    return NULL;
}

/* Takes off the weapon the owner wears; returns its slot, or NULL. */
struct EquipSlot *unequipWeapon(s32 owner) {
    struct EquipSlot *slot;

    if (!owner || owner == -1) {
        return NULL;
    }
    slot = findEquippedWeapon(owner);
    if (!slot) {
        return NULL;
    }
    slot->owner = 0;
    removeEquipmentSkill(owner, slot->item);
    return slot;
}

/* The weapon with the given id in the stock, or NULL. */
struct EquipSlot *findWeapon(s32 id) {
    s32 i;
    struct EquipSlot *slot;

    slot = WEAPON_STOCK;
    if (!id || id == -1) {
        return NULL;
    }
    for (i = 0; i < EQUIP_STOCK_SIZE; i++) {
        if (slot[i].id != 0 && slot[i].id != -1 && id == slot[i].id) {
            return &slot[i];
        }
    }
    return NULL;
}

/* The first free slot of the armor stock, -1 when it is full. */
s32 findFreeArmorSlot(void) {
    s32 i;

    for (i = 0; i < EQUIP_STOCK_SIZE; i++) {
        if (ARMOR_STOCK[i].item == 0xFFFF) {
            return i;
        }
    }
    return -1;
}

/* How many slots of the armor stock are free. */
s32 countFreeArmorSlots(void) {
    s32 count;
    s32 i;

    for (i = 0, count = 0; i < EQUIP_STOCK_SIZE; i++) {
        if (ARMOR_STOCK[i].item == 0xFFFF) {
            count++;
        }
    }
    return count;
}

/* Whether armor with the given id is in stock. */
BOOL hasArmor(u32 item) {
    s32 i;

    for (i = 0; i < EQUIP_STOCK_SIZE; i++) {
        if (ARMOR_STOCK[i].id != 0 && ARMOR_STOCK[i].id != -1 && ARMOR_STOCK[i].item == item) {
            return TRUE;
        }
    }
    return FALSE;
}

/* Adds armor to the stock; returns its slot, NULL when there is none. */
struct EquipSlot *addArmor(s32 item) {
    s32 index;
    struct EquipSlot *slots;

    slots = ARMOR_STOCK;
    index = findFreeArmorSlot();
    if (index == -1) {
        return NULL;
    }
    slots[index].id    = takeNextId();
    slots[index].item  = item;
    slots[index].owner = 0;
    return &slots[index];
}

/* Removes armor with the given id from the stock: FALSE when there is no such
 * armor. */
BOOL removeArmor(s32 id) {
    s32 i;
    struct EquipSlot *slots;

    slots = ARMOR_STOCK;
    for (i = 0; i < EQUIP_STOCK_SIZE; i++) {
        if (slots[i].id == id) {
            break;
        }
    }
    if (i == EQUIP_STOCK_SIZE) {
        return FALSE;
    }
    for (; i < EQUIP_STOCK_SIZE - 1; i++) {
        slots[i].id    = slots[i + 1].id;
        slots[i].item  = slots[i + 1].item;
        slots[i].owner = slots[i + 1].owner;
    }
    slots[EQUIP_STOCK_SIZE - 1].id    = 0;
    slots[EQUIP_STOCK_SIZE - 1].item  = 0xFFFF;
    slots[EQUIP_STOCK_SIZE - 1].owner = 0;
    return TRUE;
}

/* The armor with the given id that the owner wears, or NULL. */
struct EquipSlot *findEquippedArmor(s32 owner) {
    s32 i;
    struct EquipSlot *slot;

    slot = ARMOR_STOCK;
    if (!owner || owner == -1) {
        return NULL;
    }
    for (i = 0; i < EQUIP_STOCK_SIZE; i++) {
        if (slot[i].id != 0 && slot[i].id != -1 && owner == slot[i].owner) {
            return &slot[i];
        }
    }
    return NULL;
}

/* Takes off the armor the owner wears; returns its slot, or NULL. */
struct EquipSlot *unequipArmor(s32 owner) {
    struct EquipSlot *slot;

    if (!owner || owner == -1) {
        return NULL;
    }
    slot = findEquippedArmor(owner);
    if (!slot) {
        return NULL;
    }
    slot->owner = 0;
    removeEquipmentSkill(owner, slot->item);
    return slot;
}

/* The armor with the given id in the stock, or NULL. */
struct EquipSlot *findArmor(s32 id) {
    s32 i;
    struct EquipSlot *slot;

    slot = ARMOR_STOCK;
    if (!id || id == -1) {
        return NULL;
    }
    for (i = 0; i < EQUIP_STOCK_SIZE; i++) {
        if (slot[i].id != 0 && slot[i].id != -1 && id == slot[i].id) {
            return &slot[i];
        }
    }
    return NULL;
}

/* The first free slot of the accessories stock, -1 when it is full. */
s32 findFreeAccessorySlot(void) {
    s32 i;

    for (i = 0; i < EQUIP_STOCK_SIZE; i++) {
        if (ACCESSORY_STOCK[i].item == 0xFFFF) {
            return i;
        }
    }
    return -1;
}

/* How many slots of the accessories stock are free. */
s32 countFreeAccessorySlots(void) {
    s32 count;
    s32 i;

    for (i = 0, count = 0; i < EQUIP_STOCK_SIZE; i++) {
        if (ACCESSORY_STOCK[i].item == 0xFFFF) {
            count++;
        }
    }
    return count;
}

/* Whether an accessory with the given id is in stock. */
BOOL hasAccessory(u32 item) {
    s32 i;

    for (i = 0; i < EQUIP_STOCK_SIZE; i++) {
        if (ACCESSORY_STOCK[i].id != 0 && ACCESSORY_STOCK[i].id != -1 && ACCESSORY_STOCK[i].item == item) {
            return TRUE;
        }
    }
    return FALSE;
}

/* Adds an accessory to the stock; returns its slot, NULL when there is none. */
struct EquipSlot *addAccessory(s32 item) {
    s32 index;
    struct EquipSlot *slots;

    slots = ACCESSORY_STOCK;
    index = findFreeAccessorySlot();
    if (index == -1) {
        return NULL;
    }
    slots[index].id    = takeNextId();
    slots[index].item  = item;
    slots[index].owner = 0;
    return &slots[index];
}

/* Removes an accessory with the given id from the stock: FALSE when there is
 * no such accessory. */
BOOL removeAccessory(s32 id) {
    s32 i;
    struct EquipSlot *slots;

    slots = ACCESSORY_STOCK;
    for (i = 0; i < EQUIP_STOCK_SIZE; i++) {
        if (slots[i].id == id) {
            break;
        }
    }
    if (i == EQUIP_STOCK_SIZE) {
        return FALSE;
    }
    for (; i < EQUIP_STOCK_SIZE - 1; i++) {
        slots[i].id    = slots[i + 1].id;
        slots[i].item  = slots[i + 1].item;
        slots[i].owner = slots[i + 1].owner;
    }
    slots[EQUIP_STOCK_SIZE - 1].id    = 0;
    slots[EQUIP_STOCK_SIZE - 1].item  = 0xFFFF;
    slots[EQUIP_STOCK_SIZE - 1].owner = 0;
    return TRUE;
}

/* The accessory the owner wears, or NULL. */
struct EquipSlot *findEquippedAccessory(s32 owner) {
    s32 i;
    struct EquipSlot *slot;

    slot = ACCESSORY_STOCK;
    if (!owner || owner == -1) {
        return NULL;
    }
    for (i = 0; i < EQUIP_STOCK_SIZE; i++) {
        if (slot[i].id != 0 && slot[i].id != -1 && owner == slot[i].owner) {
            return &slot[i];
        }
    }
    return NULL;
}

/* Takes off the accessory the owner wears; returns its slot, or NULL. */
struct EquipSlot *unequipAccessory(s32 owner) {
    struct EquipSlot *slot;

    if (!owner || owner == -1) {
        return NULL;
    }
    slot = findEquippedAccessory(owner);
    if (!slot) {
        return NULL;
    }
    slot->owner = 0;
    return slot;
}

/* The accessory with the given id in the stock, or NULL. */
struct EquipSlot *findAccessory(s32 id) {
    s32 i;
    struct EquipSlot *slot;

    slot = ACCESSORY_STOCK;
    if (!id || id == -1) {
        return NULL;
    }
    for (i = 0; i < EQUIP_STOCK_SIZE; i++) {
        if (slot[i].id != 0 && slot[i].id != -1 && id == slot[i].id) {
            return &slot[i];
        }
    }
    return NULL;
}

/* The first free slot of the item stock, -1 when it is full. */
s32 findFreeItemSlot(void) {
    s32 i;
    struct ItemSlot *items = ITEM_STOCK;

    for (i = 0; i < ITEM_ID_WEAPONS; i++) {
        if (items[i].item == 0xFFFF) {
            return i;
        }
    }
    return -1;
}
