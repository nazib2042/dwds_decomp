#define BATTLE_BATTLE_MODE_ENEMY_AI_SOURCE
#include "battle/battle_mode/enemy_ai.h"
#include "battle/battle_mode/data.h"
#include "battle/battle_mode/ov002_0224f520.h"
#include "battle/battle_state.h"
#include "engine/digimon/game_data.h"
#include "engine/system/system.h"

/* Chooses what an enemy does: its recovery skill when func_ov002_022509bc
 * uses it, else what func_ov002_02250934 does when the enemy's unk68 is 1,
 * else one of its skills, by the kind of the skill. */
void chooseEnemyAction(struct Battle *battle, s32 unit) {
    struct EnemyData *enemy;
    s32 index;

    /* func_020a14e8 returns the record as bytes. */
    enemy = (struct EnemyData *) func_020a14e8(battle->units[unit].unk04);
    index = findRecoverySkill(enemy);
    if (index > 0 && func_ov002_022509bc(battle, unit, enemy->skills[index]) == 1) {
        return;
    }
    if (enemy->unk68 == 1 && func_ov002_02250934(battle, unit) == 1) {
        return;
    }
    index = func_ov002_02250718(battle, unit);
    switch (((struct SkillData *) func_020a1268(enemy->skills[index]))->kind) {
        case SKILL_ATTACK:
            func_ov002_0225018c(battle, unit, enemy->skills[index]);
            break;
        case SKILL_SUPPORT:
            func_ov002_0224f82c(battle, unit, enemy->skills[index]);
            break;
        case SKILL_RECOVERY:
            break;
    }
}

/* Rolls a number from 1 to range1, and if it reaches min1 one from 1 to
 * range2: 1 if that one reaches min2 too. */
s32 func_ov002_02250de4(s32 min1, u16 range1, s32 min2, u16 range2) {
    if ((s32) (getRandom(range1) + 1) < min1) {
        return 0;
    }
    if ((s32) (getRandom(range2) + 1) >= min2) {
        return 1;
    }
    return 0;
}

/* Picks one of the count (1 to 3) units in slots at random, with the same
 * odds, and returns its unk01. */
u8 func_ov002_02250cf0(struct Battle *battle, s32 count, s8 *slots) {
    u16 roll;
    struct BattleUnit *unit;

    roll = getRandom(0x62) + 1;
    if (count == 1) {
        unit = &battle->units[slots[0]];
    } else if (count == 2) {
        if (roll <= 50) {
            unit = &battle->units[slots[0]];
        } else {
            unit = &battle->units[slots[1]];
        }
    } else {
        roll = getRandom(0x62) + 1;
        if (roll <= 33) {
            unit = &battle->units[slots[0]];
        } else if (roll <= 66) {
            unit = &battle->units[slots[1]];
        } else {
            unit = &battle->units[slots[2]];
        }
    }
    return unit->unk01;
}

/* The slot of the enemy's fifth skill when it has one and it is a recovery
 * skill, else -1. */
s32 findRecoverySkill(struct EnemyData *enemy) {
    u16 id;

    id = enemy->skills[4];
    if (id != 0xFFFF && id != -1U && func_02080de8(id) == SKILL_RECOVERY) {
        return 4;
    }
    return -1;
}

/* With the weakest enemy at or below a third of its max HP, rolls a chance;
 * on success it builds an attack whose mask follows the skill's range and the
 * target's unk01 (choosing a candidate mask by the total HP of the enemies it
 * reaches) and returns 1. */
/* Match depends on the declaration order and the postfix increments in the
 * mask-building loops. */
s32 func_ov002_022509bc(struct Battle *battle, s32 unit, s32 skillId) {
    u8 shifts;
    struct BattleUnit *target;
    struct BattleStats *stats;
    struct SkillData *skill;
    s32 bestHp;
    s32 hp;
    s32 i;
    s32 j;
    s32 total;
    struct BattleUnit *enemy;
    s32 roll;
    s8 bestUnit;
    u8 mask;
    u8 targetMask;
    u8 reach;
    u8 bits;
    u8 maskCount;
    u8 masks[8];
    u8 candidate;
    u8 *action;

    bestHp   = 0x270F;
    bestUnit = -1;
    enemy    = &battle->units[FIRST_ENEMY_UNIT];
    for (i = FIRST_ENEMY_UNIT; i <= LAST_ENEMY_UNIT; i++, enemy++) {
        if (enemy->unk00 == -1) {
            continue;
        }
        stats = &enemy->stats;
        hp    = stats->hp;
        if (hp <= 0) {
            continue;
        }
        if (hp > stats->maxHp / 3) {
            continue;
        }
        if (hp < bestHp) {
            bestHp   = hp;
            bestUnit = i;
        }
    }
    if (bestUnit == -1) {
        return 0;
    }
    if (func_ov002_02250de4(0x96, 0xDC, 0x96, 0xDC) == 1) {
        target     = &battle->units[bestUnit];
        targetMask = target->unk01;
        skill      = (struct SkillData *) func_020a1268(skillId);
        reach      = skill->range.bytes[3] & 0x1F;
        mask       = reach;
        bits       = 0;
        for (i = 0; i < 5; i++) {
            if (mask & (0x10 >> i)) {
                bits++;
            }
        }
        if (bits == 1) {
            mask = targetMask;
        } else if (bits != 5) {
            if (targetMask & 0x10) {
                for (i = 0; i < 5; i++) {
                    if (mask & 0x10) {
                        break;
                    }
                    mask = (u8) (mask << 1);
                }
            } else if (targetMask & 0x1) {
                for (i = 0; i < 5; i++) {
                    if (mask & 0x1) {
                        break;
                    }
                    mask = (u8) (mask >> 1);
                }
            } else {
                while (1) {
                    if (mask & 0x10) {
                        break;
                    }
                    mask <<= 1;
                }
                roll = getRandom(0xDB) + 1;
                if (roll <= 0xB1) {
                    shifts = (u8) (6 - bits);
                    for (i = 0; i < shifts; i++) {
                        if (mask & targetMask) {
                            total = 0;
                            for (j = FIRST_ENEMY_UNIT, enemy = &battle->units[FIRST_ENEMY_UNIT]; j <= LAST_ENEMY_UNIT;
                                 enemy++, j++) {
                                if (enemy->unk00 == -1) {
                                    continue;
                                }
                                if (enemy->stats.hp <= 0) {
                                    continue;
                                }
                                stats = &enemy->stats;
                                if (enemy->unk01 & mask) {
                                    total += stats->hp;
                                }
                            }
                            if (total > 0 && total < 50000) {
                                candidate = mask;
                            }
                        }
                        mask = (u8) (mask >> 1);
                    }
                    mask = candidate;
                } else {
                    shifts    = (u8) (6 - bits);
                    maskCount = 0;
                    for (i = 0; i < shifts; i++) {
                        if (mask & targetMask) {
                            masks[maskCount++] = mask;
                        }
                        mask = (u8) (mask >> 1);
                    }
                    mask = masks[getRandom(maskCount)];
                }
            }
        }
        action                = (u8 *) battle->unk3DF0;
        action[0]             = unit;
        *(u16 *) (action + 6) = skillId;
        action[1]             = mask | 0x40;
        action[5]             = 0;
        action[4]             = action[5];
        action[3]             = action[4];
        action[2]             = action[3];
        return 1;
    }
    return 0;
}

/* If the unit is at half HP or less, rolls against the enemy's unk6A: on
 * success it fills battle->unk3DF0 with a 0xFFFF action and returns 1. */
s32 func_ov002_02250934(struct Battle *battle, s32 unit) {
    struct BattleUnit *target;
    struct BattleStats *stats;
    struct EnemyData *enemy;
    s8 *action;

    target = &battle->units[unit];
    stats  = &target->stats;
    if (stats->hp <= stats->maxHp / 2) {
        enemy = (struct EnemyData *) func_020a14e8(target->unk04);
        /* The original reads offset 0x6A as s16; struct EnemyData in the
         * shared header ends at 0x68 and still needs that field. */
        if (getRandom(100) < *(s16 *) ((u8 *) enemy + 0x6A)) {
            action                = battle->unk3DF0;
            action[0]             = unit;
            *(u16 *) (action + 6) = 0xFFFF;
            return 1;
        }
    }
    return 0;
}

/* Picks one of the enemy's first four skills that can reach a live unit and
 * rolls one of them by its weight in unk36; its slot or -1. */
s32 func_ov002_02250718(struct Battle *battle, s32 unit) {
    s8 i;
    u8 count;
    struct EnemyData *enemy;
    struct SkillData *skill;
    u16 total;
    u16 sum;
    s8 slots[4];
    s32 roll;
    struct BattleUnit *target;
    s8 j;
    s8 index;
    u8 reach;
    s32 unitIndex;
    u32 flags;
    s32 hit;

    enemy = (struct EnemyData *) func_020a14e8(battle->units[unit].unk04);
    total = 0;
    count = 0;
    for (i = 0; i < 4; i++) {
        if (enemy->skills[i] == 0xFFFF || enemy->skills[i] == -1U) {
            continue;
        }
        if (enemy->unk36[i] < 1 || enemy->unk36[i] > 100) {
            continue;
        }
        skill = (struct SkillData *) func_020a1268(enemy->skills[i]);
        hit   = 0;
        flags = skill->range.flags;
        reach = skill->range.bytes[3] & 0x1F;
        if ((flags >> 31) == 1) {
            if (((flags << 1) >> 31) == 0) {
                for (j = 0; j < 3; j++) {
                    unitIndex = battle->unitOrder[0][j];
                    if (unitIndex == -1) {
                        continue;
                    }
                    target = &battle->units[unitIndex];
                    if (target->stats.hp <= 0) {
                        continue;
                    }
                    if (target->unk01 & reach) {
                        hit = 1;
                        break;
                    }
                }
            } else {
                for (j = 0; j < 6; j++) {
                    unitIndex = battle->unitOrder[1][j];
                    if (unitIndex == -1) {
                        continue;
                    }
                    target = &battle->units[unitIndex];
                    if (target->stats.hp <= 0) {
                        continue;
                    }
                    if (target->unk01 & reach) {
                        hit = 1;
                        break;
                    }
                }
            }
        } else {
            hit = 1;
        }
        if (hit == 1) {
            slots[count++] = i;
            total += enemy->unk36[i];
        }
    }
    roll = (u16) (s32) getRandom(total);
    sum  = 0;
    for (j = 0; j < count; j++) {
        index = slots[j];
        sum += enemy->unk36[index];
        if ((u32) roll < sum) {
            return index;
        }
    }
    return -1;
}

/* Builds an attack action for one enemy unit: for a multi-bit range it
 * scores aligned range masks by how many units they hit (and, on a tie with
 * more than one hit, by the units' unk06 sum), else falls back to a random
 * live target's unk01, then narrows the mask by the skill's width and writes
 * skillId and the mask into battle->unk3DF0. */
/* Match depends on the fallback loop reusing the u8 mask for its maximum
 * unk06 value (the (s32) casts keep the comparison signed), highCount being
 * kept separate, fallback using target/stats rather than split pointers,
 * j2/j3 being separate loop counters, split postfix-increment statements,
 * and the local declaration order. */
void func_ov002_0225018c(struct Battle *battle, s32 unit, s32 skillId) {
    s32 j2;
    u16 bestScore;
    u8 bestCount;
    s8 targets[3];
    u8 hits;
    u8 mask;
    u8 *action;
    s32 minHp;
    s32 j3;
    u8 highCount;
    u8 bestMasks[4];
    u8 bestHits;
    u8 reach;
    s32 j;
    struct BattleStats *stats;
    u8 chosenMasks[4];
    u16 sum;
    struct SkillData *skill;
    u8 chosenCount;
    u8 count;
    s32 unitIndex;
    u8 aliveCount;
    s32 i;
    struct BattleUnit *target;

    action = (u8 *) battle->unk3DF0;
    skill  = (struct SkillData *) func_020a1268(skillId);
    reach  = skill->range.bytes[3] & 0x1F;
    count  = 0;
    for (i = 0; i < 5; i++) {
        if (reach & (0x10 >> i)) {
            count++;
        }
    }
    if (count == 5 || (skill->range.flags >> 31) == 1) {
        action[0]             = unit;
        *(u16 *) (action + 6) = skillId;
        for (i = 0; i < 5; i++) {
            if (i < skill->range.bytes[2]) {
                *(action + i + 1) = reach;
            } else {
                *(action + i + 1) = 0;
            }
        }
        return;
    }
    if (count > 1) {
        while (1) {
            if (reach & 0x10) {
                break;
            }
            reach <<= 1;
        }
        bestHits = 0;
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
            if (bestHits < hits) {
                bestHits     = hits;
                bestCount    = 1;
                bestMasks[0] = reach;
            } else if (bestHits != 0 && bestHits == hits) {
                bestMasks[bestCount] = reach;
                bestCount++;
            }
            if (reach & 1) {
                break;
            }
            reach >>= 1;
        }
        if (bestHits > 1) {
            if (bestCount > 1) {
                chosenCount = 0;
                bestScore   = 0;
                for (i = 0; i < bestCount; i++) {
                    sum = 0;
                    for (j2 = 0; j2 < 3; j2++) {
                        unitIndex = battle->unitOrder[0][j2];
                        if (unitIndex == -1) {
                            continue;
                        }
                        target = &battle->units[unitIndex];
                        stats  = &target->stats;
                        if (stats->hp <= 0) {
                            continue;
                        }
                        if (bestMasks[i] & target->unk01) {
                            sum = (u16) (sum + stats->unk06[0]);
                        }
                    }
                    if (bestScore < sum) {
                        bestScore      = sum;
                        chosenCount    = 1;
                        chosenMasks[0] = bestMasks[i];
                    } else if (bestScore == sum) {
                        chosenMasks[chosenCount] = bestMasks[i];
                        chosenCount++;
                    }
                }
                if (chosenCount <= 1) {
                    mask = chosenMasks[0];
                } else {
                    mask = chosenMasks[getRandom(chosenCount)];
                }
            } else {
                mask = bestMasks[0];
            }
            if (func_ov002_02250de4(0x6E, 0xDC, 0x6E, 0xDC) == 1) {
                action[0]             = unit;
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
    }
    for (i = 0; i < 3; i++) {
        targets[i]   = -1;
        bestMasks[i] = chosenMasks[i] = 0;
    }
    bestCount  = 0;
    minHp      = 0x270F;
    highCount  = 0;
    aliveCount = 0;
    mask       = 0;
    for (j3 = 0; j3 < 3; j3++) {
        unitIndex = battle->unitOrder[0][j3];
        if (unitIndex == -1) {
            continue;
        }
        target = &battle->units[unitIndex];
        stats  = &target->stats;
        if (stats->hp <= 0) {
            continue;
        }
        if ((s32) mask < stats->unk06[0]) {
            mask         = stats->unk06[0];
            highCount    = 1;
            bestMasks[0] = target->unk01;
        } else if ((s32) mask == stats->unk06[0]) {
            bestMasks[highCount] = target->unk01;
            highCount++;
        }
        if (stats->hp < minHp) {
            minHp          = stats->hp;
            bestCount      = 1;
            chosenMasks[0] = target->unk01;
        } else if (minHp == stats->hp) {
            chosenMasks[bestCount] = target->unk01;
            bestCount++;
        }
        targets[aliveCount] = unitIndex;
        aliveCount++;
    }
    bestMasks[0] = func_ov002_02250cf0(battle, aliveCount, targets);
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
    action[0]             = unit;
    *(u16 *) (action + 6) = skillId;
    for (i = 0; i < 5; i++) {
        if (i < skill->range.bytes[2]) {
            *(action + i + 1) = mask;
        } else {
            *(action + i + 1) = 0;
        }
    }
}
