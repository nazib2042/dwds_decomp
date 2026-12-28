#include "items/equipment.h"
#include "engine/data.h"
#include "engine/digimon/game_data.h"
#include "engine/sprite/sprite.h"
#include "items/inventory.h"

/* Adds the technique an equipment item teaches to the Digimon's list. */
void addEquipmentSkill(s32 id, u16 item) {
    s32 i;
    struct Digimon *digimon;
    struct ItemData *data;

    if (id == 0) {
        return;
    }
    if (id == -1) {
        return;
    }
    digimon = getDigimon(id);
    for (i = 0; i < 7; i++) {
        if (digimon->skills[i] >= SKILL_COUNT) {
            break;
        }
    }
    if (i == 7) {
        return;
    }
    data = (struct ItemData *) getEquipmentData(item);
    if (data == NULL) {
        return;
    }
    if (data->skill != NO_ITEM) {
        digimon->skills[i] = data->skill;
        digimon->unk62[i]  = item;
    }
}

/* Sorts the Digimon's skills, keeping the equipment that taught each with it. */
void sortDigimonSkills(s32 id) {
    struct Digimon *digimon;
    u16 tmp;
    s32 i;
    s32 j;

    if (id == 0) {
        return;
    }
    if (id == -1) {
        return;
    }
    digimon = getDigimon(id);
    for (i = 0; i < 7; i++) {
        for (j = 6; j > i; j--) {
            if (digimon->skills[j - 1] >= SKILL_COUNT) {
                tmp                    = digimon->skills[j];
                digimon->skills[j]     = digimon->skills[j - 1];
                digimon->skills[j - 1] = tmp;
                tmp                    = digimon->unk62[j];
                digimon->unk62[j]      = digimon->unk62[j - 1];
                digimon->unk62[j - 1]  = tmp;
            }
        }
    }
}

/* Removes the technique an equipment item taught from the Digimon's list. */
void removeEquipmentSkill(s32 id, u16 item) {
    s32 i;
    struct Digimon *digimon;
    struct ItemData *data;

    if (id == 0) {
        return;
    }
    if (id == -1) {
        return;
    }
    digimon = getDigimon(id);
    for (i = 0; i < 7; i++) {
        if (digimon->unk62[i] == item) {
            break;
        }
    }
    if (i == 7) {
        return;
    }
    data = (struct ItemData *) getEquipmentData(item);
    if (data == NULL) {
        return;
    }
    if (data->skill == NO_ITEM) {
        return;
    }
    digimon->skills[i] = NO_ITEM;
    digimon->unk62[i]  = NO_ITEM;
    sortDigimonSkills(id);
}

/* Equips the piece of equipment in stock with equipId on the Digimon. */
/* match depends on the declaration order and the local stock pointers: they
 * give the function the original's register allocation. */
s32 equipStockItem(u32 id, u32 equipId) {
    s32 kind;
    s32 i;
    struct EquipSlot *weapon;
    struct EquipSlot *armor;
    struct EquipSlot *accessory;
    struct EquipSlot *equipped;
    struct EquipSlot *weaponStock;
    struct EquipSlot *armorStock;
    struct EquipSlot *accessoryStock;

    if (id == 0 || id == -1) {
        return FALSE;
    }
    if (equipId == 0 || equipId == -1) {
        return FALSE;
    }
    if (!canEquip(id, equipId)) {
        return FALSE;
    }
    weaponStock    = WEAPON_STOCK;
    armorStock     = ARMOR_STOCK;
    accessoryStock = ACCESSORY_STOCK;
    kind           = -1;
    for (i = 0; i < EQUIP_STOCK_SIZE; i++) {
        if (weaponStock[i].id == equipId) {
            weapon = &weaponStock[i];
            kind   = 0;
            break;
        }
    }
    if (kind == -1) {
        for (i = 0; i < EQUIP_STOCK_SIZE; i++) {
            if (armorStock[i].id == equipId) {
                armor = &armorStock[i];
                kind  = 1;
                break;
            }
        }
    }
    if (kind == -1) {
        for (i = 0; i < EQUIP_STOCK_SIZE; i++) {
            if (accessoryStock[i].id == equipId) {
                accessory = &accessoryStock[i];
                kind      = 2;
                break;
            }
        }
    }
    switch (kind) {
        case 0:
            equipped = findEquippedWeapon(id);
            if (equipped == NULL) {
                if (weapon->owner == 0 || weapon->owner == -1 || weapon->owner == id) {
                    weapon->owner = id;
                    addEquipmentSkill(id, weapon->item);
                    return TRUE;
                }
            } else {
                if (weapon->owner == 0 || weapon->owner == -1 || weapon->owner == id) {
                    equipped->owner = 0;
                    removeEquipmentSkill(id, equipped->item);
                    weapon->owner = id;
                    addEquipmentSkill(id, weapon->item);
                    return TRUE;
                }
            }
            break;
        case 1:
            equipped = findEquippedArmor(id);
            if (equipped == NULL) {
                if (armor->owner == 0 || armor->owner == -1 || armor->owner == id) {
                    armor->owner = id;
                    addEquipmentSkill(id, armor->item);
                    return TRUE;
                }
            } else {
                if (armor->owner == 0 || armor->owner == -1 || armor->owner == id) {
                    equipped->owner = 0;
                    removeEquipmentSkill(id, equipped->item);
                    armor->owner = id;
                    addEquipmentSkill(id, armor->item);
                    return TRUE;
                }
            }
            break;
        case 2:
            equipped = findEquippedAccessory(id);
            if (equipped == NULL) {
                if (accessory->owner == 0 || accessory->owner == -1 || accessory->owner == id) {
                    accessory->owner = id;
                    return TRUE;
                }
            } else {
                if (accessory->owner == 0 || accessory->owner == -1 || accessory->owner == id) {
                    equipped->owner  = 0;
                    accessory->owner = id;
                    return TRUE;
                }
            }
            break;
    }
    return FALSE;
}

/* Whether the Digimon can equip the piece of equipment of the stock: it needs
 * the piece's level, and the piece has to be for anyone (10) or for its unk1A. */
BOOL canEquip(s32 digimonId, s32 id) {
    struct Digimon *digimon;
    struct EquipSlot *slot;
    u16 item;
    struct ItemData *data;
    u8 kind;

    digimon = getDigimon(digimonId);
    if (digimon == NULL) {
        return FALSE;
    }
    slot = findWeapon(id);
    if (slot == NULL) {
        slot = findArmor(id);
        if (slot == NULL) {
            slot = findAccessory(id);
            if (slot == NULL) {
                return FALSE;
            }
            item = slot->item;
        } else {
            item = slot->item;
        }
    } else {
        item = slot->item;
    }
    data = (struct ItemData *) getEquipmentData(item); /* declared u8 * */
    if (digimon->level >= data->minLevel) {
        kind = data->unk3;
        if (kind == 10 || digimon->unk1A == kind) {
            return TRUE;
        }
    }
    return FALSE;
}

/* Places three sprites in a row, 14 pixels apart, on the main screen or on
 * the sub screen: the digits setDigitSpritesValue sets. */
void placeDigitSprites(s16 x, s16 y, s32 left, s32 middle, s32 right, u8 subScreen) {
    struct Sprite *sprite0;
    struct Sprite *sprite1;
    struct Sprite *sprite2;

    if (subScreen == FALSE) {
        sprite0 = getMainSprite(left);
        sprite1 = getMainSprite(middle);
        sprite2 = getMainSprite(right);
    } else {
        sprite0 = getSubSprite(left);
        sprite1 = getSubSprite(middle);
        sprite2 = getSubSprite(right);
    }
    sprite0->x = x;
    sprite0->y = y;
    sprite1->x = x + 14;
    sprite1->y = y;
    sprite2->x = x + 28;
    sprite2->y = y;
}

/* Sets the animation of the three digit sprites to show value. */
/* match depends on the unsigned casts of value: the original tests the ranges
 * unsigned but divides value as a signed number. */
void setDigitSpritesValue(s32 sprite0, s32 sprite1, s32 sprite2, s32 value, s32 subScreen) {
    void (*setAnim)(u32 index, s16 anim, s16 loops);

    if (value == 0) {
        setAnim = data_021167d8[subScreen];
        setAnim(sprite0, 0, -1);
        setAnim(sprite1, 0, -1);
        setAnim(sprite2, 0, -1);
        return;
    }
    if ((u32) value >= 100) {
        setAnim = data_021167d8[subScreen];
        setAnim(sprite0, 5, -1);
        setAnim(sprite1, 5, -1);
        setAnim(sprite2, 5, -1);
        return;
    }
    if (value == 99) {
        setAnim = data_021167d8[subScreen];
        setAnim(sprite0, 4, -1);
        setAnim(sprite1, 4, -1);
        setAnim(sprite2, 4, -1);
        return;
    }
    if (value == 1) {
        setAnim = data_021167d8[subScreen];
        setAnim(sprite0, 1, -1);
        setAnim(sprite1, 0, -1);
        setAnim(sprite2, 0, -1);
        return;
    }
    if ((u32) value <= 0x21) {
        setAnim = data_021167d8[subScreen];
        setAnim(sprite0, value / 9 + 1, -1);
        setAnim(sprite1, 0, -1);
        setAnim(sprite2, 0, -1);
        return;
    }
    if ((u32) value <= 0x42) {
        setAnim = data_021167d8[subScreen];
        setAnim(sprite0, 4, -1);
        setAnim(sprite1, (value - 0x21) / 9 + 1, -1);
        setAnim(sprite2, 0, -1);
        return;
    }
    if ((u32) value <= 0x63) {
        setAnim = data_021167d8[subScreen];
        setAnim(sprite0, 4, -1);
        setAnim(sprite1, 4, -1);
        setAnim(sprite2, (value - 0x42) / 9 + 1, -1);
        return;
    }
}
