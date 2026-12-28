#include "battle/battle_mode/battle_special_actions.h"
#include "battle/battle_mode/battle.h"
#include "battle/battle_mode/data.h"
#include "battle/battle_mode/enemy_ai.h"
#include "battle/exp_level_up.h"
#include "engine/digimon/game_data.h"
#include "engine/digimon/species_flags.h"
#include "engine/system/display_modes.h"
#include "engine/system/system.h"

/* Builds the action of an enemy support skill: picks the range mask from
 * the units it reaches or the best stat/HP candidates, narrows it to the
 * skill's width, and writes the unit, skill and five masks into
 * battle->unk3DF0. */
/* Match depends on the local declaration order, storing the whole-range test
 * in a BOOL before branching, reading the range's first two bytes as a u16,
 * and the order of the bestScore/masks updates in the single-target enemy
 * branch. */
void buildEnemySupportAction(struct Battle *battle, s32 unit, s32 skillId) {
    struct BattleUnit *target;
    struct BattleStats *stats;
    u8 tieCount;
    u8 *action;
    u8 reach;
    u8 count;
    u8 mask;
    s8 targets[3];
    u8 bestMasks[5];
    u8 masks[6];
    u8 hits;
    s32 i;
    s32 kind;
    u16 bestScore;
    u16 value;
    s32 bestLevel;
    s32 minHp;
    struct SkillData *skill;
    u8 levelCount;
    u8 targetCount;
    s32 choice;
    s32 j;
    s32 unitIndex;
    BOOL fullRange;

    action = (u8 *) battle->unk3DF0;
    skill  = getSkillData(skillId);
    reach  = skill->range.bytes[3] & 0x1F;
    count  = 0;
    for (i = 0; i < 5; i++) {
        if (reach & (0x10 >> i)) {
            count++;
        }
    }
    fullRange = (count == 5 || (skill->range.flags >> 31) == 1);
    if (fullRange) {
        mask = reach;
        if (*(u16 *) &skill->range == 1) { /* the range's first two bytes as a u16 */
            mask = battle->units[unit].unk01;
        }
        *(action + 0)         = unit;
        *(u16 *) (action + 6) = skillId;
        for (i = 0; i < 5; i++) {
            if (i < skill->range.bytes[2]) {
                *(action + i + 1) = mask;
                if (((skill->range.flags << 1) >> 31) == 1) {
                    *(action + i + 1) |= 0x40;
                }
            } else {
                *(action + i + 1) = 0;
            }
        }
        return;
    }
    if (((skill->range.flags << 1) >> 31) == 0) {
        if (count > 1) {
            while (1) {
                if (reach & 0x10) {
                    break;
                }
                reach <<= 1;
            }
            targetCount = 0;
            while (1) {
                hits = 0;
                for (j = 0; j < 3; j++) {
                    unitIndex = battle->unitOrder[0][j];
                    if (unitIndex == -1) {
                        continue;
                    }
                    target = &battle->units[unitIndex];
                    if (target->stats.hp <= 0) {
                        continue;
                    }
                    if (reach & target->unk01) {
                        hits++;
                    }
                }
                if (targetCount < hits) {
                    targetCount  = hits;
                    tieCount     = 1;
                    bestMasks[0] = reach;
                } else if (targetCount != 0 && targetCount == hits) {
                    bestMasks[tieCount] = reach;
                    tieCount++;
                }
                if (reach & 1) {
                    break;
                }
                reach >>= 1;
            }
            if (targetCount > 1) {
                if (tieCount <= 1) {
                    mask = bestMasks[0];
                } else {
                    mask = bestMasks[getRandom(tieCount)];
                }
                *(action + 0)         = unit;
                *(u16 *) (action + 6) = skillId;
                for (i = 0; i < 5; i++) {
                    if (i < skill->range.bytes[2]) {
                        *(action + i + 1) = mask;
                    } else {
                        *(action + i + 1) = 0;
                    }
                }
                return;
            }
        }
        kind = 0xFF;
        if (skill->unk06[0] == 5) {
            kind = 0;
        } else if (skill->unk06[0] == 8) {
            kind = 3;
        } else if (skill->unk06[0] == 7) {
            kind = 2;
        }
        if (kind != 0xFF) {
            targetCount = 0;
            bestScore   = 0;
            for (i = 0; i < 3; i++) {
                unitIndex = battle->unitOrder[0][i];
                if (unitIndex == -1) {
                    continue;
                }
                target = &battle->units[unitIndex];
                stats  = &target->stats;
                if (stats->hp <= 0) {
                    continue;
                }
                value = (u16) (stats->statParts[kind][0] + stats->statParts[kind][1]);
                if (bestScore < value) {
                    bestScore   = value;
                    targetCount = 1;
                    masks[0]    = target->unk01;
                } else if (bestScore == value) {
                    masks[targetCount] = target->unk01;
                    targetCount++;
                }
            }
            if (targetCount <= 1) {
                bestMasks[0] = masks[0];
            } else {
                bestMasks[0] = masks[getRandom(targetCount)];
            }
        } else {
            for (i = 0; i < 3; i++) {
                targets[i]   = -1;
                masks[i]     = 0;
                bestMasks[i] = masks[i];
            }
            minHp       = 0x270F;
            tieCount    = 0;
            levelCount  = 0;
            targetCount = 0;
            bestLevel   = 0;
            for (i = 0; i < 3; i++) {
                unitIndex = battle->unitOrder[0][i];
                if (unitIndex == -1) {
                    continue;
                }
                target = &battle->units[unitIndex];
                stats  = &target->stats;
                if (stats->hp <= 0) {
                    continue;
                }
                if (bestLevel <= stats->unk06[0]) {
                    bestLevel             = stats->unk06[0];
                    bestMasks[levelCount] = target->unk01;
                    levelCount++;
                }
                if (stats->hp <= minHp) {
                    minHp           = stats->hp;
                    masks[tieCount] = target->unk01;
                    tieCount++;
                }
                targets[targetCount] = unitIndex;
                targetCount++;
            }
            if (skill->unk06[0] == 6 || skill->unk06[0] == 0xC) {
                choice = 0;
                if ((s32) getRandom(0x7C) + 1 <= 0x50) {
                    choice = 1;
                }
                if (choice == 0) {
                    if ((s32) getRandom(0x7C) + 1 <= 0x41) {
                        choice = 2;
                    }
                }
                if (choice == 0) {
                    if ((s32) getRandom(0x7C) + 1 <= 0x50) {
                        choice = 1;
                    }
                }
                if (choice == 0) {
                    if ((s32) getRandom(0x7C) + 1 <= 0x41) {
                        choice = 2;
                    }
                }
                if (choice == 0) {
                    bestMasks[0] = pickRandomSlotMask(battle, targetCount, targets);
                } else if (choice == 1) {
                    bestMasks[0] = bestMasks[getRandom(levelCount)];
                } else if (choice == 2) {
                    bestMasks[0] = masks[getRandom(tieCount)];
                }
            } else {
                bestMasks[0] = bestMasks[getRandom(levelCount)];
            }
        }
    } else {
        if (count > 1) {
            while (1) {
                if (reach & 0x10) {
                    break;
                }
                reach <<= 1;
            }
            targetCount = 0;
            while (1) {
                hits   = 0;
                target = &battle->units[FIRST_ENEMY_UNIT];
                for (i = FIRST_ENEMY_UNIT; i <= LAST_ENEMY_UNIT; target++, i++) {
                    if (target->unk00 == -1) {
                        continue;
                    }
                    if (target->stats.hp <= 0) {
                        continue;
                    }
                    if (reach & target->unk01) {
                        hits++;
                    }
                }
                if (targetCount < hits) {
                    targetCount  = hits;
                    tieCount     = 1;
                    bestMasks[0] = reach;
                } else if (targetCount != 0 && targetCount == hits) {
                    bestMasks[tieCount] = reach;
                    tieCount++;
                }
                if (reach & 1) {
                    break;
                }
                reach >>= 1;
            }
            if (targetCount > 1) {
                if (tieCount <= 1) {
                    mask = bestMasks[0];
                } else {
                    mask = bestMasks[getRandom(targetCount)];
                }
                *(action + 0)         = unit;
                *(u16 *) (action + 6) = skillId;
                mask |= 0x40;
                for (i = 0; i < 5; i++) {
                    if (i < skill->range.bytes[2]) {
                        *(action + i + 1) = mask;
                    } else {
                        *(action + i + 1) = 0;
                    }
                }
                return;
            }
        }
        kind = 0xFF;
        if (skill->unk06[0] == 5) {
            kind = 0;
        } else if (skill->unk06[0] == 8) {
            kind = 3;
        } else if (skill->unk06[0] == 7) {
            kind = 2;
        } else if (skill->unk06[0] == 6) {
            kind = 1;
        }
        if (kind != 0xFF) {
            bestScore   = 0x270F;
            targetCount = 0;
            target      = &battle->units[FIRST_ENEMY_UNIT];
            for (i = FIRST_ENEMY_UNIT; i <= LAST_ENEMY_UNIT; i++, target++) {
                if (target->unk00 == -1) {
                    continue;
                }
                stats = &target->stats;
                if (stats->hp <= 0) {
                    continue;
                }
                value = (u16) (stats->statParts[kind][0] + stats->statParts[kind][1]);
                if (value < bestScore) {
                    bestScore   = value;
                    masks[0]    = target->unk01;
                    targetCount = 1;
                } else if (value == bestScore) {
                    masks[targetCount] = target->unk01;
                    targetCount++;
                }
            }
        } else if (skill->unk06[0] == 9) {
            targetCount = 0;
            bestScore   = 0;
            target      = &battle->units[FIRST_ENEMY_UNIT];
            for (i = FIRST_ENEMY_UNIT; i <= LAST_ENEMY_UNIT; i++, target++) {
                if (target->unk00 == -1) {
                    continue;
                }
                if (target->stats.hp <= 0) {
                    continue;
                }
                if (bestScore < target->stats.hp) {
                    bestScore   = target->stats.hp;
                    targetCount = 1;
                    masks[0]    = target->unk01;
                } else if (bestScore == target->stats.hp) {
                    masks[targetCount] = target->unk01;
                    targetCount++;
                }
            }
        }
        if (targetCount <= 1) {
            bestMasks[0] = masks[0];
        } else {
            bestMasks[0] = masks[getRandom(targetCount)];
        }
    }
    if (count > 1) {
        mask = skill->range.bytes[3] & 0x1F;
        if (bestMasks[0] & 0x10) {
            while (1) {
                if (mask & 0x10) {
                    break;
                }
                mask <<= 1;
            }
        } else if (bestMasks[0] & 0x1) {
            while (1) {
                if (mask & 0x1) {
                    break;
                }
                mask >>= 1;
            }
        } else if (count == 2) {
            if (getRandom(100) & 1) {
                while (1) {
                    if (mask & 0x10) {
                        break;
                    }
                    mask <<= 1;
                }
                while (1) {
                    if (bestMasks[0] & mask) {
                        break;
                    }
                    if (mask & 0x1) {
                        break;
                    }
                    mask >>= 1;
                }
            } else {
                while (1) {
                    if (mask & 0x1) {
                        break;
                    }
                    mask >>= 1;
                }
                while (1) {
                    if (bestMasks[0] & mask) {
                        break;
                    }
                    if (mask & 0x10) {
                        break;
                    }
                    mask <<= 1;
                }
            }
        } else if (count == 3) {
            if (bestMasks[0] & 0x8) {
                mask = 0x1C;
            } else if (bestMasks[0] & 0x4) {
                mask = 0xE;
            } else if (bestMasks[0] & 0x2) {
                mask = 0x7;
            }
        } else {
            if ((getRandom(100) & 1) && (mask & 1) == 0) {
                mask >>= 1;
            }
        }
    } else {
        mask = bestMasks[0];
    }
    *(action + 0)         = unit;
    *(u16 *) (action + 6) = skillId;
    for (i = 0; i < 5; i++) {
        if (i < skill->range.bytes[2]) {
            *(action + i + 1) = mask;
            if (((skill->range.flags << 1) >> 31) == 1) {
                *(action + i + 1) |= 0x40;
            }
        } else {
            *(action + i + 1) = 0;
        }
    }
}

/* Clears a unit's stat change when its timer runs out, or counts it down;
 * when the unit is one of a species group, clears the enemies' too. Returns
 * the stat kind when it runs out, or 0xFF. */
u8 tickStatChangeTimer(struct Battle *battle, s32 index) {
    struct BattleUnit *target;
    struct BattleStats *stats;
    u8 kind;
    s32 i;
    s32 count;
    s32 j;

    target = &battle->units[index];
    stats  = &target->stats;
    kind   = stats->statKind;
    if (kind != 0xFF) {
        if (stats->statUnk == 0) {
            if (getSpeciesGroupCount(stats->id) >= 2) {
                if (stats->id == getSpeciesGroupFirstId(stats->id)) {
                    count  = 6;
                    target = &battle->units[FIRST_ENEMY_UNIT];
                } else {
                    return 0xFF;
                }
            } else {
                count = 1;
            }
            i = 0;
            if (count > 0) {
                stats = &target->stats;
                for (; i < count; i++) {
                    stats->statKind = 0xFF;
                    if (kind == 0x16 || kind == 0x17) {
                        for (j = 6; j < 13; j++) {
                            stats->statParts[j][1] = 0;
                        }
                    } else if (kind != 0x18) {
                        stats->statParts[kind / 2][1] = 0;
                    }
                }
            }
            return kind;
        }
        stats->statUnk--;
    }
    return 0xFF;
}

/* Counts down a unit's status; once its timer is out, clears it and returns
 * the status, else 0xFF. */
u8 tickStatusTimer(struct Battle *battle, s32 index) {
    struct BattleUnit *unit;
    struct BattleStats *stats;
    u8 status;

    unit   = &battle->units[index];
    stats  = &unit->stats;
    status = stats->unk58;
    if (status != 0xFF) {
        if (stats->unk59 == 0) {
            stats->unk58 = 0xFF;
            stats->unk5A = 0;
            return status;
        }
        stats->unk59 = stats->unk59 - 1;
    }
    return 0xFF;
}

/* The special action of a unit's status: 0xFFFA above 0x19, 0xFFFB above
 * 0x32, or 0xFFFC, one time in 0x65 when the status value is above zero. */
s32 getStatusSpecialAction(struct Battle *battle, s32 index) {
    struct BattleUnit *unit;
    struct BattleStats *stats;
    s32 action;
    s32 value;
    BOOL fail;

    unit  = &battle->units[index];
    stats = &unit->stats;
    value = stats->unkBA;
    switch (stats->unk58) {
        case 1:
            value -= 0x19;
            action = 0xFFFA;
            break;
        case 3:
            value -= 0x32;
            action = 0xFFFB;
            break;
        case 4:
            value  = 0;
            action = 0xFFFC;
            break;
        case 0:
        case 2:
        default:
            action = 0;
            break;
    }
    if (action != 0) {
        if (value > 0) {
            fail = value > getBattleRandom(0x65);
            if (fail) {
                goto zero;
            }
        }
        return action;
    }
zero:
    return 0;
}

/* The command 0xFFFE in place of the unit's, one time in three, when its
 * Digimon's stage is above what getSaveUnk3E34's value (0 to 5) allows; 0
 * otherwise. */
s32 getHighStageSpecialAction(struct Battle *battle, s32 unit) {
    s32 stage;

    stage = getSpeciesStage(battle->units[unit].stats.id);
    switch (getSaveUnk3E34()) {
        case 0:
            if (stage <= 1) {
                return 0;
            }
            break;
        case 1:
            if (stage <= 2) {
                return 0;
            }
            break;
        case 2:
            if (stage <= 3 || stage == 5) {
                return 0;
            }
            break;
        case 3:
        case 4:
        case 5:
            return 0;
    }
    if (getRandom(3) != 0) {
        return 0;
    }
    return 0xFFFE;
}

/* The command 0xFFFD in place of an ally's, one time in four, while its
 * unkBA is below 33; 0 otherwise. */
s32 getLowUnkBAAction(struct Battle *battle, s32 unit) {
    s32 value;

    value = battle->units[unit].stats.unkBA;
    if (unit <= LAST_ALLY_UNIT && value < 0x21 && getRandom(4) == 0) {
        return 0xFFFD;
    }
    return 0;
}
