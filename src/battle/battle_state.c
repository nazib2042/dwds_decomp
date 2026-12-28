#include "battle/battle_state.h"
#include "battle/ability_bonus.h"
#include "battle/link_party.h"
#include "engine/data.h"
#include "engine/digimon/game_data.h"

/* A consumable item's record of data_0210bc6c (getConsumableItemData). */
struct ItemRecord {
    /* 0x00 */ u8 unk0[0xE];
    /* 0x0E */ u8 effect; /* which values of the battle's flags item 02080964
                           * returns, and what applyItemToDigimon applies */
    /* 0x0F */ u8 percent; /* 0: value as it is; 1: a percentage of the max */
    /* 0x10 */ s16 value;
    /* 0x12 */ u8 unk12[2];
    /* 0x14 */ u32 unk14;
};

/* The item the link partner's Digimon with the id equips in its second slot,
 * or NO_ITEM. */
u16 getLinkPartyItem1(s32 id) {
    s32 i;
    struct LinkPartyItem *slot = LINK_PARTY_ITEMS1;

    for (i = 0; i < LINK_PARTY_DIGIMON_COUNT; i++, slot++) {
        if (slot->id == id) {
            return slot->item;
        }
    }
    return NO_ITEM;
}

/* Records the item the link partner's Digimon with the id equips in its second
 * slot, in a free entry; FALSE when there is none. */
s32 addLinkPartyItem1(s32 id, u16 item) {
    s32 i;
    struct LinkPartyItem *slot = LINK_PARTY_ITEMS1;

    for (i = 0; i < LINK_PARTY_DIGIMON_COUNT; i++, slot++) {
        if (slot->id == 0) {
            slot->id   = id;
            slot->item = item;
            return TRUE;
        }
    }
    return FALSE;
}

/* The item the link partner's Digimon with the id equips in its third slot. */
u16 getLinkPartyItem2(s32 id) {
    s32 i;
    struct LinkPartyItem *slot = LINK_PARTY_ITEMS2;

    for (i = 0; i < LINK_PARTY_DIGIMON_COUNT; i++, slot++) {
        if (slot->id == id) {
            return slot->item;
        }
    }
    return NO_ITEM;
}

/* Records the item the link partner's Digimon with the id equips in its third
 * slot. */
s32 addLinkPartyItem2(s32 id, u16 item) {
    s32 i;
    struct LinkPartyItem *slot = LINK_PARTY_ITEMS2;

    for (i = 0; i < LINK_PARTY_DIGIMON_COUNT; i++, slot++) {
        if (slot->id == 0) {
            slot->id   = id;
            slot->item = item;
            return TRUE;
        }
    }
    return FALSE;
}

/* The byte with the index of a table that the link battle's setup fills. */
u8 getLinkBattleOption(s32 index) {
    return data_021bc1b4[index];
}

/* Sets the byte with the index of a table that the link battle's setup fills. */
void setLinkBattleOption(s32 index, u8 value) {
    data_021bc1b4[index] = value;
}

/* Clears setEncounterBattleMode's value and isEveryThirdCall's counter. */
void resetBattleEncounterState(void) {
    data_021bb8b4 = 0;
    data_021bb8b8 = 0;
}

/* Picks a random entry of the encounter record of /dat/ec/ id and gives its
 * five values to setBattleOpponentIds. Match depends on the declaration order and
 * on getRandom's implicit int declaration (system.h is not included), which
 * truncates its result to u16. */
void startEncounterBattle(u16 id) {
    struct EncounterRecord *record;
    s16 i;
    struct EncounterEntry *entry;
    u16 roll;
    u16 total;

    data_021bb8b4 = 1;
    record        = getEncounterData(id);
    setBattleFlags(0);
    setBattleBgId((u8) record->unk0);
    setBattleMusicId(0x10);
    roll  = getRandom(10000);
    total = 0;
    entry = &record->entries[0];
    for (i = 0; i < 8; i++, entry++) {
        total += entry->weight;
        if (roll < total) {
            setBattleOpponentIds(entry->values[0], entry->values[1], entry->values[2], entry->values[3], entry->values[4]);
            return;
        }
    }
}

/* Sets the battle's encounter mode (getEncounterBattleMode). */
void setEncounterBattleMode(s8 value) {
    data_021bb8b4 = value;
}

/* Returns the battle's encounter mode: 0 for a script's battle, 1 for an encounter record's
 * (startEncounterBattle). */
u8 getEncounterBattleMode(void) {
    return data_021bb8b4;
}

/* Sets the battle's flags (BATTLE_FLAG_*). */
void setBattleFlags(u8 flags) {
    BATTLE_FLAGS = flags;
}

/* Adds to the battle's flags. */
void addBattleFlags(s32 flags) {
    BATTLE_FLAGS |= flags;
}

/* The battle's flags. */
u8 getBattleFlags(void) {
    return BATTLE_FLAGS;
}

/* Sets the battle background's id (data_021bb8a8), which loadBattleMap and the battle's backgrounds
 * use. */
void setBattleBgId(u8 value) {
    data_021bb8a8 = value;
}

/* Returns the battle background's id (data_021bb8a8) that setBattleBgId sets. */
u8 getBattleBgId(void) {
    return data_021bb8a8;
}

/* Sets the battle's music id (data_021bb8bc), which getBattleMusicId gives playBgm. */
void setBattleMusicId(s16 value) {
    data_021bb8bc = value;
}

/* Returns the battle's music id (data_021bb8bc) that setBattleMusicId sets. */
s16 getBattleMusicId(void) {
    return data_021bb8bc;
}

/* Sets the five values that a script command (cmdSetBattleParameters) gives the next
 * battle. */
void setBattleOpponentIds(s32 value0, s32 value1, s32 value2, s32 value3, s32 value4) {
    data_021bb8c0[0] = value0;
    data_021bb8c0[1] = value1;
    data_021bb8c0[2] = value2;
    data_021bb8c0[3] = value3;
    data_021bb8c0[4] = value4;
}

/* Returns the five values setBattleOpponentIds sets (data_021bb8c0), which the battle copies into its
 * opponent ids. */
s32 *getBattleOpponentIds(void) {
    return data_021bb8c0;
}

/* TRUE every third call. */
s32 isEveryThirdCall(void) {
    data_021bb8b8++;
    if (data_021bb8b8 % 3 == 0) {
        data_021bb8b8 = 0;
        return TRUE;
    }
    return FALSE;
}

/* The skill's kind (enum SkillKind). */
u8 getSkillKind(u32 id) {
    struct SkillData *skill = getSkillData(id);

    return skill->kind;
}

/* Applies one of a recovery skill's two effects to target and returns what it
 * gave; -1 if it is not a recovery skill or uses more MP than user has. */
s32 applyRecoverySkill(u32 skillId, struct Digimon *user, struct Digimon *target) {
    struct SkillData *skill = getSkillData(skillId);
    s16 amount;
    s32 i;

    if (skill->kind != SKILL_RECOVERY) {
        return -1;
    }
    if (user->maxMp > 0) {
        if (user->mp < skill->mpCost) {
            return -1;
        }
        user->mp -= getAbilityBonus(0x1B, skill->mpCost, user->abilities);
    }
    for (i = 0; i < 2; i++) {
        if (skill->effects[i].effect == 0x10) {
            if (skill->effects[i].percent == 0) {
                amount = skill->effects[i].value;
            } else {
                amount = (s16) (target->maxHp * skill->effects[i].value / 100);
            }
            amount += getAbilityBonus(0x2C, amount, user->abilities);
            /* match depends on writing both updates out rather than with +=:
             * that keeps the truncated amount in r4 for the return. */
            target->hp = target->hp + amount;
            if (target->hp > 9999) {
                target->hp = 9999;
            }
            return amount;
        }
        if (skill->effects[i].effect == 0x11) {
            if (skill->effects[i].percent == 0) {
                amount = skill->effects[i].value;
            } else {
                amount = (s16) (target->maxMp * skill->effects[i].value / 100);
            }
            amount += getAbilityBonus(0x2C, amount, user->abilities);
            target->mp = target->mp + amount;
            if (target->mp > 9999) {
                target->mp = 9999;
            }
            return amount;
        }
    }
    return -1;
}

/* Applies the item's effect to a Digimon: TRUE if it did, FALSE if the
 * Digimon was not the right one for it. */
s32 applyItemToDigimon(u32 itemId, struct Digimon *digimon) {
    struct ItemRecord *item = getConsumableItemData(itemId);

    if (item->effect != 4 && digimon->hp <= 0) {
        return 0;
    }
    switch (item->effect) {
        case 0:
        case 10:
        case 12:
            break;
        case 1:
            digimon->hp += getItemEffectValue(itemId, digimon->maxHp);
            if (digimon->maxHp < digimon->hp) {
                digimon->hp = digimon->maxHp;
            }
            break;
        case 2:
            digimon->mp += getItemEffectValue(itemId, digimon->maxMp);
            if (digimon->maxMp < digimon->mp) {
                digimon->mp = digimon->maxMp;
            }
            break;
        case 3:
            if (digimon->unk100 != 1) {
                return 0;
            }
            digimon->unk100 = 0xFFFF;
            break;
        case 4:
            if (digimon->hp > 0) {
                return 0;
            }
            digimon->hp = getItemEffectValue(itemId, digimon->maxHp);
            break;
        case 5:
            if (digimon->unk100 != 3) {
                return 0;
            }
            digimon->unk100 = 0xFFFF;
            break;
        case 6:
            if (digimon->unk100 != 0) {
                return 0;
            }
            digimon->unk100 = 0xFFFF;
            break;
        case 7:
            if (digimon->unk100 != 4) {
                return 0;
            }
            digimon->unk100 = 0xFFFF;
            break;
        case 8:
            if (digimon->unk100 == 0xFFFF) {
                return 0;
            }
            digimon->unk100 = 0xFFFF;
            digimon->hp += getItemEffectValue(itemId, digimon->maxHp);
            if (digimon->maxHp < digimon->hp) {
                digimon->hp = digimon->maxHp;
            }
            break;
        case 9:
            digimon->unk100 = 0xFFFF;
            digimon->hp += getItemEffectValue(itemId, digimon->maxHp);
            if (digimon->maxHp < digimon->hp) {
                digimon->hp = digimon->maxHp;
            }
            digimon->mp += getItemEffectValue(itemId, digimon->maxMp);
            if (digimon->maxMp < digimon->mp) {
                digimon->mp = digimon->maxMp;
            }
            break;
        case 11:
            digimon->unk72 -= getItemEffectValue(itemId, 0);
            if (digimon->unk72 < 0) {
                digimon->unk72 = 0;
            }
            break;
    }
    return 1;
}

/* The battle flags of which kinds of effect the item has. */
s32 getItemEffectFlags(u32 itemId) {
    struct ItemRecord *item = getConsumableItemData(itemId);
    s32 flags;

    switch (item->effect) {
        case 1:
            flags = 1;
            break;
        case 2:
            flags = 2;
            break;
        case 4:
            flags = 8;
            break;
        case 3:
        case 5:
        case 6:
        case 7:
            flags = 4;
            break;
        case 8:
            flags = 4;
            break;
        case 9:
            flags = 7;
            break;
        case 10:
            flags = 0x10;
            break;
        case 11:
            flags = 0x20;
            break;
        case 12:
            flags = 0x40;
            break;
    }
    return flags;
}

/* The item's effect value, scaled by amount when it is a percentage. */
s16 getItemEffectValue(u32 itemId, s32 amount) {
    struct ItemRecord *item = getConsumableItemData(itemId);
    s16 value;

    if (item->percent == 0) {
        value = item->value;
    } else if (item->percent == 1) {
        value = (s16) (amount * item->value / 100);
    }
    return value;
}

/* What the ability does (enum AbilityEffect). */
u8 getAbilityEffect(u8 id) {
    struct Ability *ability = getAbilityData(id);

    return ability->effect;
}
