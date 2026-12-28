#include "battle/battle_mode/start_battle.h"
#include "battle/ability_bonus.h"
#include "battle/battle_mode/battle.h"
#include "battle/battle_mode/data.h"
#include "battle/battle_state.h"
#include "battle/exp_level_up.h"
#include "engine/digimon/game_data.h"
#include "engine/system/display_modes.h"
#include "engine/system/system.h"
#include "engine/window/message_box.h"

/* Whether the party can flee the enemy units: compares the average speed of
 * the living enemies with the selected unit's, with the flee rate bonus.
 * Match depends on the declaration order (i before the pointers) and on
 * dividing total in place. */
s32 canFleeBattle(struct Battle *battle, s32 unit) {
    s32 i;
    struct BattleUnit *enemy;
    struct BattleUnit *target;
    struct BattleStats *stats;
    s32 bonus;
    u16 total;
    u8 count;
    u16 speed;

    total = 0;
    count = 0;
    for (i = FIRST_ENEMY_UNIT, enemy = &battle->units[FIRST_ENEMY_UNIT]; i <= LAST_ENEMY_UNIT; i++, enemy++) {
        if (enemy->unk00 != -1) {
            stats = &enemy->stats;
            if (stats->hp > 0) {
                count++;
                total = stats->statParts[3][0] + stats->statParts[3][1] + total;
            }
        }
    }
    total /= count;
    target = &battle->units[unit];
    stats  = &target->stats;
    speed  = stats->statParts[3][0] + stats->statParts[3][1] + stats->statParts[3][2];
    bonus  = getFleeRateBonus(0, target->unk04);
    if (total < speed) {
        if (getBattleRandom(0x6A) < bonus + 0x4B) {
            return 1;
        }
    } else if (getBattleRandom(0x6A) < bonus + 0x32) {
        return 1;
    }
    return 0;
}
/* A skill of the pairs from 0xE6 on (Positron Laser, Mega Tornado, ...): the
 * pair is the unit's unk05, and the second of it is taken once the Digimon's
 * stage (getSpeciesStage) is above 1. */
u16 getPairSkillId(struct Battle *battle, s32 index) {
    struct BattleUnit *unit;
    struct BattleStats *stats;
    u32 grown;

    unit  = &battle->units[index];
    stats = &unit->stats;
    if ((u32) getSpeciesStage(stats->id) > 1) {
        grown = 1;
    } else {
        grown = 0;
    }
    return grown + (stats->unk05 * 2 + 0xE6);
}

/* Whether one of the unit's abilities has the given effect. */
s32 hasAbilityEffect(struct Battle *battle, s32 unit, s32 effect) {
    s32 i;
    s16 id;

    for (i = 0; i < 4; i++) {
        id = battle->units[unit].stats.abilities[i];
        if (id != -1 && effect == getAbilityEffect(id)) {
            return 1;
        }
    }
    return 0;
}

/* The MP a skill costs the unit, less what its abilities take off (effect
 * 0x1B, "Reduces the MP required to use skills"). */
s16 getMpCost(struct Battle *battle, s32 unit, s16 cost) {
    cost -= getAbilityBonus(0x1B, cost, battle->units[unit].stats.abilities);
    if (cost < 0) {
        cost = 0;
    }
    return cost;
}

/* A skill's effect length for the unit, more what its abilities add (effect
 * 0x1C, "increases the length of time of a skill's effect"). */
u8 getEffectLength(struct Battle *battle, s32 unit, s32 length) {
    return length + getAbilityBonus(0x1C, length, battle->units[unit].stats.abilities);
}

/* The bonus a skill of the given kind and value gets from the unit's
 * abilities: kind 1 to 7 selects effects 0x24 to 0x2A, and all kinds get
 * effect 0x2B. */
s32 getSkillAbilityBonus(struct Battle *battle, s32 unit, s32 kind, s32 value) {
    s16 *abilities;
    s32 effect;

    switch (kind) {
        case 1:
            effect = 0x24;
            break;
        case 2:
            effect = 0x25;
            break;
        case 3:
            effect = 0x26;
            break;
        case 4:
            effect = 0x27;
            break;
        case 5:
            effect = 0x28;
            break;
        case 6:
            effect = 0x29;
            break;
        case 7:
            effect = 0x2A;
            break;
        default:
            return 0;
    }
    abilities = battle->units[unit].stats.abilities;
    return getAbilityBonus(effect, value, abilities) + getAbilityBonus(0x2B, value, abilities);
}

/* Copies a unit's stats into a Digimon record, for the damage formulas. */
void copyBattleStatsToDigimon(struct BattleStats *stats, struct Digimon *digimon) {
    s32 i;

    digimon->hp      = stats->hp;
    digimon->maxHp   = stats->maxHp;
    digimon->mp      = stats->mp;
    digimon->maxMp   = stats->maxMp;
    digimon->attack  = stats->statParts[0][0] + stats->statParts[0][1] + stats->statParts[0][2];
    digimon->defense = stats->statParts[1][0] + stats->statParts[1][1] + stats->statParts[1][2];
    digimon->spirit  = stats->statParts[2][0] + stats->statParts[2][1] + stats->statParts[2][2];
    digimon->speed   = stats->statParts[3][0] + stats->statParts[3][1] + stats->statParts[3][2];
    if (stats->unk58 == 0xFF) {
        digimon->unk100 = 0xFFFF;
    } else {
        digimon->unk100 = stats->unk58;
    }
    digimon->unk72 = stats->unkBC;
    for (i = 0; i < 4; i++) {
        digimon->abilities[i] = stats->abilities[i];
    }
}

/* Copies back what copyBattleStatsToDigimon copied and a damage formula changed. */
void copyDigimonToBattleStats(struct BattleStats *stats, struct Digimon *digimon) {
    u16 unk100;

    stats->hp    = digimon->hp;
    stats->maxHp = digimon->maxHp;
    stats->mp    = digimon->mp;
    stats->maxMp = digimon->maxMp;
    unk100       = digimon->unk100;
    if (unk100 == 0xFFFF) {
        stats->unk58 = 0xFF;
        stats->unk59 = 0;
        stats->unk5A = 0;
    } else {
        stats->unk58 = unk100;
    }
    stats->unkBC = digimon->unk72;
}

/* One of battle->unk3614's 50 four-byte counts: an id and how many are left. */
struct BattleCount {
    u16 id;
    u8 count;
    u8 unk3;
};

/* Takes one from the count of the entry with id; once a count reaches 0,
 * removes the entry and moves the ones after it down. */
void decrementBattleCount(struct Battle *battle, u16 id) {
    s32 i;
    struct BattleCount *entry;
    struct BattleCount *next;

    entry = (struct BattleCount *) battle->unk3614;
    for (i = 0; i < 0x32; i++, entry++) {
        if (entry->id == id) {
            entry->count--;
            if (entry->count != 0) {
                return;
            }
            next = entry + 1;
            for (; i < 0x31; i++, entry++, next++) {
                if (next->id == 0xFFFF) {
                    break;
                }
                entry->id    = next->id;
                entry->count = next->count;
            }
            for (; i < 0x32; i++) {
                (entry++)->id = 0xFFFF;
            }
            return;
        }
    }
}

/* Applies an action to a unit's stats: its HP, MP, status, the usability of
 * its seven skills, and then its stat change to the enemy group when it is
 * one of a species group of more than one. Match depends on the declaration
 * order, on the skill flag's branches in increasing order, and on indexing the
 * enemy slice through a pointer to its first unit. */
void applyBattleActionToStats(struct BattleStats *stats, struct BattleAction *action) {
    s32 count;
    struct Battle *battle;
    s32 i;
    s32 id;
    struct SkillData *skill;

    if (getSpeciesGroupCount(stats->id) >= 2) {
        battle = getBattle();
        id     = getSpeciesGroupFirstId(stats->id);
        for (i = FIRST_ENEMY_UNIT; i < BATTLE_UNIT_COUNT; i++) {
            if (battle->units[i].stats.id == id) {
                stats = &battle->units[i].stats;
                count = 5;
                break;
            }
        }
    } else {
        count = 1;
    }
    stats->hp += action->hp;
    if (stats->hp < 0) {
        stats->hp    = 0;
        stats->unk58 = 2;
        if ((stats->unk04 & 1) == 0) {
            if (stats->unkBA >= 5) {
                stats->unkBA -= 5;
            } else {
                stats->unkBA = 0;
            }
            stats->unk04 |= 1;
        }
    } else if (stats->maxHp < stats->hp) {
        stats->hp = stats->maxHp;
    }
    if (stats->maxMp > 0) {
        stats->mp += action->mp;
        if (stats->mp < 0) {
            stats->mp = 0;
        } else if (stats->maxMp < stats->mp) {
            stats->mp = stats->maxMp;
        }
        for (i = 0; i < 7; i++) {
            if (stats->skills[i].id == -1) {
                continue;
            }
            skill = getSkillData((u16) stats->skills[i].id);
            if (skill->mpCost <= stats->mp) {
                stats->skills[i].unk2 = 0;
            } else {
                stats->skills[i].unk2 = 1;
            }
        }
    }
    if (action->cure != 0xFF) {
        stats->unk58 = 0xFF;
        stats->unk59 = 0;
        stats->unk5A = 0;
    }
    if (action->status != 0xFF && stats->unk58 != action->status) {
        stats->unk58 = action->status;
        stats->unk59 = action->unk7;
        if (action->status == 0) {
            stats->unk5A = action->statusValue;
        } else if (action->status == 5) {
            stats->nextTurn += stats->turnInterval;
        }
    }
    for (i = 0; i < count; i++) {
        if (count == 5) {
            if ((&battle->units[FIRST_ENEMY_UNIT])[i].unk00 == -1) {
                continue;
            }
            stats = &battle->units[FIRST_ENEMY_UNIT + i].stats;
        }
        if (action->statKind == 0xFF) {
            continue;
        }
        switch (action->statKind) {
            case 0:
            case 1:
                stats->statParts[0][1] = action->statValue;
                break;
            case 2:
            case 3:
                stats->statParts[1][1] = action->statValue;
                break;
            case 4:
            case 5:
                stats->statParts[2][1] = action->statValue;
                break;
            case 6:
            case 7:
                stats->statParts[3][1] = action->statValue;
                break;
            case 8:
            case 9:
                stats->statParts[6][1] = action->statValue;
                break;
            case 10:
            case 11:
                stats->statParts[7][1] = action->statValue;
                break;
            case 12:
            case 13:
                stats->statParts[8][1] = action->statValue;
                break;
            case 14:
            case 15:
                stats->statParts[9][1] = action->statValue;
                break;
            case 16:
            case 17:
                stats->statParts[10][1] = action->statValue;
                break;
            case 18:
            case 19:
                stats->statParts[11][1] = action->statValue;
                break;
            case 20:
            case 21:
                stats->statParts[12][1] = action->statValue;
                break;
            case 22:
            case 23:
                for (i = 6; i <= 12; i++) {
                    stats->statParts[i][1] = action->statValue;
                }
                break;
        }
        stats->statKind  = action->statKind;
        stats->statUnk   = action->unkE;
        stats->statValue = action->statValue;
    }
}

/* Starts the battle's task; the game passes 0. */
void startBattleTask(s8 value) {
    struct BattleTask *task;

    clearMainScreenGraphics();
    clearSubScreenGraphics();
    task        = createTask(&tickBattleTask, 0x117);
    task->unk44 = value;
    task->phase = 0;
    task->step  = 0;
}
