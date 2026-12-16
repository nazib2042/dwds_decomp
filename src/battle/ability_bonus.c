#include "battle/ability_bonus.h"
#include "battle/equip_bonus.h"
#include "battle/exp_level_up.h"
#include "battle/link_party.h"
#include "engine/data.h"
#include "engine/digimon/game_data.h"

/* The ability's value: for a percentage, that percent of the amount. */
s32 getAbilityValue(s32 id, s32 amount) {
    struct Ability *ability;

    ability = func_020a1250(id);
    if (ability->percent == 0) {
        return ability->value;
    }
    return amount * ability->value / 100;
}

/* Copies the abilities of the Digimon with the id, looked up by kind. */
void getAbilities(s32 kind, s32 id, s16 *abilities) {
    struct Digimon *digimon;

    if (kind == DIGIMON_KIND_OWN) {
        digimon = getDigimon(id);
    } else if (kind == DIGIMON_KIND_LINK) {
        digimon = findLinkPartyDigimon(id);
    }
    copyAbilities(kind, id, digimon, abilities);
}

/* Copies the 4 abilities of the Digimon with the id (its unk22), or of the
 * enemy record when kind says enemy, into abilities. */
void copyAbilities(s32 kind, s32 id, struct Digimon *digimon, s16 *abilities) {
    s32 i;
    struct EnemyData *enemy;

    if (kind != DIGIMON_KIND_ENEMY) {
        for (i = 0; i < 4; i++) {
            abilities[i] = digimon->unk22[i];
        }
    } else if (kind == DIGIMON_KIND_ENEMY) {
        enemy = (struct EnemyData *) func_020a14e8(id);
        for (i = 0; i < 4; i++) {
            abilities[i] = enemy->abilities[i];
        }
    }
}

/* Adds up the Digimon's abilities with the effect; when one of them has no
 * stacks, only the best of those counts instead. */
s32 getAbilityBonus(s32 effect, s32 amount, const s16 *abilities) {
    struct Ability *ability;
    s32 value;
    s32 i;
    s16 best;
    s32 total;
    s32 flag;

    flag  = 0;
    best  = 0;
    total = 0;
    i     = 0;
    for (; i < 4; i++) {
        if (abilities[i] == -1) {
            continue;
        }
        ability = func_020a1250((u16) abilities[i]);
        if (ability == NULL) {
            continue;
        }
        if (ability->effect != effect) {
            continue;
        }
        value = getAbilityValue((u8) abilities[i], amount);
        if (ability->stacks == 0) {
            if (best < value) {
                best = value;
            }
            flag = 1;
        } else {
            total += value;
        }
    }
    if (flag == 1) {
        total = best;
    }
    return total;
}

/* Empties the equipment record cache; registerItemCacheReset makes it a VBlank
 * callback. */
void clearItemCache(void) {
    s32 i;
    struct ItemCacheEntry *entry;

    entry = ITEM_CACHE;
    for (i = 0; i < ITEM_CACHE_COUNT; i++) {
        entry->id = NO_ITEM;
        entry++;
    }
    ITEM_CACHE_REGISTERED = 0;
}

/* The attack bonus of the Digimon with the id: computeAttackBonus's, with the record looked up by
 * kind. digimon is only used for an enemy, which has none. */
s32 getAttackBonus(s32 kind, s32 id, struct Digimon *digimon) {
    if (kind == DIGIMON_KIND_OWN) {
        digimon = getDigimon(id);
    } else if (kind == DIGIMON_KIND_LINK) {
        digimon = findLinkPartyDigimon(id);
    }
    return computeAttackBonus(kind, id, digimon);
}

/* The attack bonus of the Digimon's abilities, a percentage of its base attack
 * for some, and of its equipment. */
s32 computeAttackBonus(s32 kind, s32 id, struct Digimon *digimon) {
    s16 abilities[4];
    s16 base;
    s32 bonus;
    s32 digimonId;

    if (kind != DIGIMON_KIND_ENEMY) {
        base = digimon->unk48;
    } else {
        base = ((struct EnemyData *) func_020a14e8(id))->attack;
    }
    copyAbilities(kind, id, digimon, abilities);
    bonus = getAbilityBonus(ABILITY_ATTACK, base, abilities);
    if (kind != DIGIMON_KIND_ENEMY) {
        digimonId = digimon->id;
        if (digimonId != 0 && digimonId != -1) {
            bonus += getEquipAttack(kind, digimonId);
        }
    }
    return bonus;
}

/* The defense bonus of the Digimon with the id: computeDefenseBonus's, with the record looked up by
 * kind. digimon is only used for an enemy, which has none. */
s32 getDefenseBonus(s32 kind, s32 id, struct Digimon *digimon) {
    if (kind == DIGIMON_KIND_OWN) {
        digimon = getDigimon(id);
    } else if (kind == DIGIMON_KIND_LINK) {
        digimon = findLinkPartyDigimon(id);
    }
    return computeDefenseBonus(kind, id, digimon);
}

/* The defense bonus of the Digimon's abilities, a percentage of its base defense
 * for some, and of its equipment. */
s32 computeDefenseBonus(s32 kind, s32 id, struct Digimon *digimon) {
    s16 abilities[4];
    s16 base;
    s32 bonus;
    s32 digimonId;

    if (kind != DIGIMON_KIND_ENEMY) {
        base = digimon->unk4A;
    } else {
        base = ((struct EnemyData *) func_020a14e8(id))->defense;
    }
    copyAbilities(kind, id, digimon, abilities);
    bonus = getAbilityBonus(ABILITY_DEFENSE, base, abilities);
    if (kind != DIGIMON_KIND_ENEMY) {
        digimonId = digimon->id;
        if (digimonId != 0 && digimonId != -1) {
            bonus += getEquipDefense(kind, digimonId);
        }
    }
    return bonus;
}

/* The spirit bonus of the Digimon with the id: computeSpiritBonus's, with the record looked up by
 * kind. digimon is only used for an enemy, which has none. */
s32 getSpiritBonus(s32 kind, s32 id, struct Digimon *digimon) {
    if (kind == DIGIMON_KIND_OWN) {
        digimon = getDigimon(id);
    } else if (kind == DIGIMON_KIND_LINK) {
        digimon = findLinkPartyDigimon(id);
    }
    return computeSpiritBonus(kind, id, digimon);
}

/* The spirit bonus of the Digimon's abilities, a percentage of its base spirit
 * for some, and of its equipment. */
s32 computeSpiritBonus(s32 kind, s32 id, struct Digimon *digimon) {
    s16 abilities[4];
    s16 base;
    s32 bonus;
    s32 digimonId;

    if (kind != DIGIMON_KIND_ENEMY) {
        base = digimon->unk4C;
    } else {
        base = ((struct EnemyData *) func_020a14e8(id))->spirit;
    }
    copyAbilities(kind, id, digimon, abilities);
    bonus = getAbilityBonus(ABILITY_SPIRIT, base, abilities);
    if (kind != DIGIMON_KIND_ENEMY) {
        digimonId = digimon->id;
        if (digimonId != 0 && digimonId != -1) {
            bonus += getEquipSpirit(kind, digimonId);
        }
    }
    return bonus;
}

/* The speed bonus of the Digimon with the id: computeSpeedBonus's, with the record looked up by
 * kind. digimon is only used for an enemy, which has none. */
s32 getSpeedBonus(s32 kind, s32 id, struct Digimon *digimon) {
    if (kind == DIGIMON_KIND_OWN) {
        digimon = getDigimon(id);
    } else if (kind == DIGIMON_KIND_LINK) {
        digimon = findLinkPartyDigimon(id);
    }
    return computeSpeedBonus(kind, id, digimon);
}

/* The speed bonus of the Digimon's abilities, a percentage of its base speed
 * for some, and of its equipment. */
s32 computeSpeedBonus(s32 kind, s32 id, struct Digimon *digimon) {
    s16 abilities[4];
    s16 base;
    s32 bonus;
    s32 digimonId;

    if (kind != DIGIMON_KIND_ENEMY) {
        base = digimon->unk4E;
    } else {
        base = ((struct EnemyData *) func_020a14e8(id))->speed;
    }
    copyAbilities(kind, id, digimon, abilities);
    bonus = getAbilityBonus(ABILITY_SPEED, base, abilities);
    if (kind != DIGIMON_KIND_ENEMY) {
        digimonId = digimon->id;
        if (digimonId != 0 && digimonId != -1) {
            bonus += getEquipSpeed(kind, digimonId);
        }
    }
    return bonus;
}

/* The hit rate bonus of the Digimon's abilities and equipment. */
s32 getHitRateBonus(s32 kind, s32 id) {
    s16 abilities[4];
    s32 bonus;

    getAbilities(kind, id, abilities);
    bonus = getAbilityBonus(ABILITY_HIT_RATE, 0, abilities);
    if (kind != DIGIMON_KIND_ENEMY) {
        bonus += getEquipHitRate(kind, id);
    }
    return bonus;
}

/* The dodge rate bonus of the Digimon's abilities and equipment. */
s32 func_020802bc(s32 kind, s32 id) {
    s16 abilities[4];
    s32 bonus;
    s16 base;
    struct Digimon *digimon;

    if (kind == DIGIMON_KIND_OWN) {
        digimon = getDigimon(id);
        base    = digimon->unk50;
    } else if (kind == DIGIMON_KIND_ENEMY) {
        base = ((struct EnemyData *) func_020a14e8(id))->unk12;
    } else {
        digimon = findLinkPartyDigimon(id);
        base    = digimon->unk50;
    }
    copyAbilities(kind, id, digimon, abilities);
    bonus = getAbilityBonus(ABILITY_DODGE_RATE, base, abilities);
    if (kind != DIGIMON_KIND_ENEMY) {
        bonus += getEquipDodgeRate(kind, digimon->id);
    }
    return bonus;
}

/* The critical rate bonus of the Digimon's abilities and equipment, with 5
 * more when its unk70 is 100 or more. */
s32 func_02080220(s32 kind, s32 id) {
    s16 abilities[4];
    s32 bonus;
    struct Digimon *digimon;

    if (kind == DIGIMON_KIND_OWN) {
        digimon = getDigimon(id);
    } else if (kind == DIGIMON_KIND_ENEMY) {
        func_020a14e8(id);
    } else {
        digimon = findLinkPartyDigimon(id);
    }
    copyAbilities(kind, id, digimon, abilities);
    bonus = getAbilityBonus(ABILITY_CRITICAL_RATE, 0, abilities);
    if (kind != DIGIMON_KIND_ENEMY) {
        if (digimon->unk70 >= 100) {
            bonus += 5;
        }
        bonus += getEquipCriticalRate(kind, digimon->id);
    }
    return bonus;
}

/* The flee rate bonus of the Digimon's abilities and equipment. */
s32 getFleeRateBonus(s32 kind, s32 id) {
    s16 abilities[4];
    s32 bonus;

    getAbilities(kind, id, abilities);
    bonus = getAbilityBonus(ABILITY_FLEE_RATE, 0, abilities);
    if (kind != DIGIMON_KIND_ENEMY) {
        bonus += getEquipFleeRate(kind, id);
    }
    return bonus;
}

/* The skill damage bonus of the Digimon's abilities and equipment. */
s32 getSkillDamageBonus(s32 kind, s32 id) {
    s16 abilities[4];
    s32 bonus;

    getAbilities(kind, id, abilities);
    bonus = getAbilityBonus(ABILITY_SKILL_DAMAGE, 0, abilities);
    if (kind != DIGIMON_KIND_ENEMY) {
        bonus += getEquipSkillDamage(kind, id);
    }
    return bonus;
}

/* The bits bonus of the Digimon's abilities and equipment. */
s32 getBitsBonus(s32 kind, s32 id) {
    s16 abilities[4];
    s32 bonus;

    getAbilities(kind, id, abilities);
    bonus = getAbilityBonus(ABILITY_BITS, 0, abilities);
    if (kind != DIGIMON_KIND_ENEMY) {
        bonus += getEquipBitsBonus(kind, id);
    }
    return bonus;
}

/* The experience bonus of the Digimon's abilities and equipment. */
s32 getExpBonus(s32 kind, s32 id) {
    s16 abilities[4];
    s32 bonus;

    getAbilities(kind, id, abilities);
    bonus = getAbilityBonus(ABILITY_EXP, 0, abilities);
    if (kind != DIGIMON_KIND_ENEMY) {
        bonus += getEquipExpBonus(kind, id);
    }
    return bonus;
}

/* The resistance bonus to one of the 7 skill elements (status 1 to 7): its
 * resistance as the amount, the abilities' bonuses for the element and all
 * skills, and its equipment's resistance. */
s32 func_02080008(s32 kind, s32 id, s32 status) {
    s16 abilities[4];
    struct Digimon *digimon;
    s16 base;
    s32 bonus;

    if (status == 0) {
        return 0;
    }
    if (kind == DIGIMON_KIND_OWN) {
        digimon = getDigimon(id);
        base    = ((s16 *) &digimon->history.unk50)[status];
    } else if (kind == DIGIMON_KIND_ENEMY) {
        base = ((struct EnemyData *) func_020a14e8(id))->skillResists[status];
    } else {
        digimon = findLinkPartyDigimon(id);
        base    = ((s16 *) &digimon->history.unk50)[status];
    }
    copyAbilities(kind, id, digimon, abilities);
    bonus = getAbilityBonus((u8) (ABILITY_RESIST_DARK + status), base, abilities);
    bonus += getAbilityBonus(ABILITY_RESIST_ALL_SKILLS, base, abilities);
    if (kind != DIGIMON_KIND_ENEMY) {
        bonus += func_0207ea48(kind, digimon->id, status);
    }
    return bonus;
}

/* The resistance bonus of the Digimon's abilities and equipment to the status
 * (ABILITY_RESIST_POISON on), the abilities for all of them included. */
s32 getStatusResistBonus(s32 kind, s32 id, s32 status) {
    s16 abilities[4];
    s32 bonus;

    getAbilities(kind, id, abilities);
    bonus = getAbilityBonus((u8) (ABILITY_RESIST_POISON + status), 0, abilities);
    bonus += getAbilityBonus(ABILITY_RESIST_ALL_STATUS, 0, abilities);
    if (kind != DIGIMON_KIND_ENEMY) {
        bonus += getEquipStatusResist(kind, id, status);
    }
    return bonus;
}
