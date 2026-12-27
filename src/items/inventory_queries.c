#include "items/inventory_queries.h"
#include "engine/data.h"
#include "engine/libs.h"
#include "engine/ui/gauge.h"
#include "items/inventory.h"

/* The slot of a consumable item, -1 when there is none. */
s32 findItemSlot(s32 item) {
    s32 i;

    for (i = 0; i < ITEM_ID_WEAPONS; i++) {
        if (ITEM_STOCK[i].item == item) {
            return i;
        }
    }
    return -1;
}

/* Adds amount of a consumable item to the stock (taking slots away when it
 * is negative), keeping the stock sorted by item; returns the item's slot,
 * NULL if there is none. */
void *func_0205c728(u32 item, s32 amount) {
    struct ItemSlot temp;
    s32 i;
    s32 index;
    struct ItemSlot *slots;

    if (item >= ITEM_ID_WEAPONS) {
        return NULL;
    }
    slots = ITEM_STOCK;
    index = findItemSlot(item);
    if (index == -1) {
        if (amount > 0) {
            index = findFreeItemSlot();
            if (index == -1) {
                return NULL;
            }
            slots[index].id   = takeNextId();
            slots[index].item = (u16) item;
            for (i = index; i > 0; i--) {
                if (slots[i].item < slots[i - 1].item) {
                    index = i - 1;
                    func_020e2454(&slots[i], &temp, sizeof(temp));
                    func_020e2454(&slots[i - 1], &slots[i], sizeof(temp));
                    func_020e2454(&temp, &slots[i - 1], sizeof(temp));
                }
            }
        } else {
            return NULL;
        }
    }
    slots[index].count += amount;
    if (slots[index].count <= 0) {
        slots[index].id    = 0;
        slots[index].item  = 0xFFFF;
        slots[index].count = 0;
        for (i = index; i < ITEM_ID_WEAPONS - 1; i++) {
            slots[i].id    = slots[i + 1].id;
            slots[i].item  = slots[i + 1].item;
            slots[i].count = slots[i + 1].count;
        }
        return NULL;
    }
    if (slots[index].count >= 99) {
        slots[index].count = 99;
    }
    return &slots[index];
}

/* The stock slot of an item below the weapons, NULL when there is none. */
struct ItemSlot *getItemSlot(u16 item) {
    struct ItemSlot *slots = ITEM_STOCK;
    s32 index              = findItemSlot(item);

    if (index == -1) {
        return NULL;
    }
    return &slots[index];
}

/* The first free slot of the key items, -1 when they are full. */
s32 findFreeKeyItemSlot(void) {
    s32 i;
    u16 *items = KEY_ITEMS;

    for (i = 0; i < ITEM_ID_END - ITEM_ID_KEY_ITEMS; i++) {
        if (items[i] == 0xFFFF) {
            return i;
        }
    }
    return -1;
}

/* The slot of a key item, -1 when there is none. */
s32 findKeyItem(s32 item) {
    s32 i;

    for (i = 0; i < ITEM_ID_END - ITEM_ID_KEY_ITEMS; i++) {
        if (KEY_ITEMS[i] == item) {
            return i;
        }
    }
    return -1;
}

/* Adds a key item, or finds it if it is already there; returns its slot,
 * NULL if there is none to give it. */
u16 *addKeyItem(u16 item) {
    u16 *items = KEY_ITEMS;
    s32 index;

    index = findKeyItem(item);
    if (index != -1) {
        return &items[index];
    }
    index = findFreeKeyItemSlot();
    if (index == -1) {
        return NULL;
    }
    items[index] = item;
    return &items[index];
}

/* Takes a key item away: FALSE when there is none. */
BOOL removeKeyItem(u16 item) {
    u16 *items = KEY_ITEMS;
    s32 index;

    index = findKeyItem(item);
    if (index != -1) {
        items[index] = 0xFFFF;
        return TRUE;
    }
    return FALSE;
}

/* How many consumable items are in stock. */
s16 countItems(void) {
    s32 i;
    s32 count;
    struct ItemSlot *items = ITEM_STOCK;

    for (i = 0, count = 0; i < ITEM_ID_WEAPONS; i++) {
        if (items[i].item != 0xFFFF) {
            count++;
        }
    }
    return count;
}

/* How many weapons are in stock. */
s16 countWeapons(void) {
    s32 i;
    s32 count;

    for (i = 0, count = 0; i < EQUIP_STOCK_SIZE; i++) {
        if (WEAPON_STOCK[i].item != 0xFFFF) {
            count++;
        }
    }
    return count;
}

/* How many pieces of armor are in stock. */
s16 countArmor(void) {
    s32 i;
    s32 count;

    for (i = 0, count = 0; i < EQUIP_STOCK_SIZE; i++) {
        if (ARMOR_STOCK[i].item != 0xFFFF) {
            count++;
        }
    }
    return count;
}

/* How many accessories are in stock. */
s16 countAccessories(void) {
    s32 i;
    s32 count;

    for (i = 0, count = 0; i < EQUIP_STOCK_SIZE; i++) {
        if (ACCESSORY_STOCK[i].item != 0xFFFF) {
            count++;
        }
    }
    return count;
}

/* How many key items there are. */
s16 countKeyItems(void) {
    s32 i;
    s32 count;
    u16 *items = KEY_ITEMS;

    for (i = 0, count = 0; i < ITEM_ID_END - ITEM_ID_KEY_ITEMS; i++) {
        if (items[i] != 0xFFFF) {
            count++;
        }
    }
    return count;
}

/* Lists the consumable items in stock, from their slots, in list; returns
 * how many were listed. */
s16 func_0205c474(u16 *list, struct ItemSlot *items) {
    s32 i;
    s32 count;

    func_02030f18(list, -1, 0x64);
    for (i = 0, count = 0; i < ITEM_ID_WEAPONS; i++) {
        if (items[i].item != 0xFFFF) {
            list[count] = items[i].item;
            count++;
        }
    }
    return (s16) count;
}

/* Lists the weapons in stock as ids from ITEM_ID_WEAPONS; returns how many
 * were listed. */
s16 func_0205c410(u16 *list, struct EquipSlot *slots) {
    s32 i;
    s32 count;

    func_02030f18(list, -1, 0x64);
    for (i = 0, count = 0; i < EQUIP_STOCK_SIZE; i++) {
        if (slots[i].item != 0xFFFF) {
            list[count] = (u16) (slots[i].item - ITEM_ID_WEAPONS);
            count++;
        }
    }
    return (s16) count;
}

/* Lists the weapons in stock as their equipment slots, in list; returns how many were listed. */
s16 func_0205c3b4(struct EquipSlot **list, struct EquipSlot *slots) {
    s32 i;
    s32 count;

    func_02030f18(list, 0, 0xC8);
    for (i = 0, count = 0; i < EQUIP_STOCK_SIZE; i++) {
        if (slots[i].item != 0xFFFF) {
            list[count] = &slots[i];
            count++;
        }
    }
    return (s16) count;
}

/* Lists the pieces of armor in stock as ids from ITEM_ID_ARMOR; returns how
 * many were listed. */
s16 func_0205c350(u16 *list, struct EquipSlot *slots) {
    s32 i;
    s32 count;

    func_02030f18(list, -1, 0x64);
    for (i = 0, count = 0; i < EQUIP_STOCK_SIZE; i++) {
        if (slots[i].item != 0xFFFF) {
            list[count] = (u16) (slots[i].item - ITEM_ID_ARMOR);
            count++;
        }
    }
    return (s16) count;
}

/* Lists the pieces of armor in stock as their equipment slots, in list; returns how many were
 * listed. */
s16 func_0205c2f4(struct EquipSlot **list, struct EquipSlot *slots) {
    s32 i;
    s32 count;

    func_02030f18(list, 0, 0xC8);
    for (i = 0, count = 0; i < EQUIP_STOCK_SIZE; i++) {
        if (slots[i].item != 0xFFFF) {
            list[count] = &slots[i];
            count++;
        }
    }
    return (s16) count;
}

/* Lists the accessories in stock as ids from ITEM_ID_ACCESSORIES; returns
 * how many were listed. */
s16 func_0205c288(u16 *list, struct EquipSlot *slots) {
    s32 i;
    s32 count;

    func_02030f18(list, -1, 0x64);
    for (i = 0, count = 0; i < EQUIP_STOCK_SIZE; i++) {
        if (slots[i].item != 0xFFFF) {
            list[count] = (u16) (slots[i].item - ITEM_ID_ACCESSORIES);
            count++;
        }
    }
    return (s16) count;
}

/* Lists the accessories in stock as their equipment slots, in list; returns how many were listed. */
s16 func_0205c22c(struct EquipSlot **list, struct EquipSlot *slots) {
    s32 i;
    s32 count;

    func_02030f18(list, 0, 0xC8);
    for (i = 0, count = 0; i < EQUIP_STOCK_SIZE; i++) {
        if (slots[i].item != 0xFFFF) {
            list[count] = &slots[i];
            count++;
        }
    }
    return (s16) count;
}

/* Lists the consumable items in stock, from their slots, in list; returns
 * how many were listed. */
s16 func_0205c1cc(u16 *list, struct ItemSlot *items) {
    s32 i;
    s32 count;

    func_02030f18(list, -1, 0x64);
    for (i = 0, count = 0; i < ITEM_ID_WEAPONS; i++) {
        if (items[i].item != 0xFFFF) {
            list[count] = items[i].item;
            count++;
        }
    }
    return (s16) count;
}

/* Lists the key items that are there as ids from ITEM_ID_KEY_ITEMS, in list;
 * returns how many were listed. */
s16 func_0205c164(void *listData, void *itemsData) {
    u16 *list  = listData;
    u16 *items = itemsData;
    s32 i;
    s32 count;

    func_02030f18(list, -1, 0x8C);
    for (i = 0, count = 0; i < ITEM_ID_END - ITEM_ID_KEY_ITEMS; i++) {
        if (items[i] != 0xFFFF) {
            list[count] = (u16) (items[i] - ITEM_ID_KEY_ITEMS);
            count++;
        }
    }
    return (s16) count;
}

/* The item the Digimon equips as its weapon, armor or accessory, 0xFFFF for
 * none. */
s32 getEquippedItem(s32 owner, s32 kind) {
    struct EquipSlot *slot;

    switch (kind) {
        case EQUIP_WEAPON:
            slot = findEquippedWeapon(owner);
            return slot != NULL ? slot->item : 0xFFFF;
        case EQUIP_ARMOR:
            slot = findEquippedArmor(owner);
            return slot != NULL ? slot->item : 0xFFFF;
        case EQUIP_ACCESSORY:
            slot = findEquippedAccessory(owner);
            return slot != NULL ? slot->item : 0xFFFF;
        default:
            return 0xFFFF;
    }
}
