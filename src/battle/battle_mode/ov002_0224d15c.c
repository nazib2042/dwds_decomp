#include "battle/battle_mode/ov002_0224d15c.h"
#include "battle/ability_bonus.h"
#include "battle/battle_mode/battle.h"
#include "battle/battle_mode/data.h"
#include "battle/battle_mode/start_battle.h"
#include "battle/battle_state.h"
#include "battle/exp_level_up.h"
#include "engine/digimon/game_data.h"
#include "engine/digimon/species_flags.h"
#include "engine/libs.h"
#include "engine/system/display_modes.h"

/* Soft-float helpers not yet declared in engine/libs.h. */
float func_0202b650(float a, float b);
float func_0202c628(float a, float b);
float func_0202d790(float a, float b);
float func_0202cfd8(u32 value);

/* The action the battle chose, at battle->unk3DF0. */
struct BattleActionRequest {
    s8 unit;
    u8 masks[5];
    u16 actionId;
    u8 unk8;
    u8 unk9[3];
};

/* The actions a turn resolves into, at battle->actor. */
struct BattleActionWork {
    s8 unk0;
    u8 unk1;
    s16 hp;
    s16 mp;
    u8 status;
    u8 unk7;
    s16 statusValue;
    u8 cure;
    u8 statKind;
    s16 statValue;
    u8 unkE;
    u8 unkF;
};

struct BattleActionResults {
    s8 actor;
    u8 unk1;
    u16 actionId;
    u8 masks[5];
    s16 valuesA[5];
    s16 valuesB[5];
    s16 valuesC[5];
    s8 lists[5][6];
    struct BattleActionWork actions[5][8];
};

struct BattleExpOverlay {
    u8 unk[0x6bec];
    s32 values[8];
};

struct BattleRewardsOverlay {
    u8 unk0[0x6c0e];
    u16 items[3];
    u8 unk1[4];
    s32 enemyIds[5];
    s32 enemyRates[5];
};

/* Resolves the battle's chosen action: the damage, status and stat changes to
 * each target, the action records the battle plays, and the item or support
 * effects. */
void func_ov002_0224d8d4(struct Battle *battle, s32 unit) {
    s32 damage;
    struct BattleStats *targetStatsI;
    u16 itemId;
    s32 chance;
    s32 targetCount;
    u8 isEnemy;
    BOOL hit;
    BOOL result;
    u8 actionCount;
    u8 activeGroup;
    s32 elem;
    s32 duration;
    u8 immunity;
    s32 upgraded;
    s32 groupHp;
    s32 attackerSpirit;
    s32 targetSpirit;
    s32 hitRate;
    s32 statBase;
    s32 resistance;
    s32 statBonus;
    struct BattleActionRequest *action;
    struct BattleActionResults *turn;
    struct BattleStats *stats;
    long statOffset;
    s32 critChance;
    s32 x;
    struct BattleActionWork *actionRow;
    u8 *maskPtr;
    s32 supportTargetCount;
    u8 *itemMaskPtr;
    s8 *listBase;
    s32 itemSlot;
    s32 supportTargetIndex;
    s32 slot;
    s32 targetIndex;
    float baseDamage;
    u8 supportActionCount;
    s32 j;
    s32 enemyIndex;
    s32 j_init_inner;
    struct BattleStats *targetStats;
    struct BattleUnit *target;
    struct BattleUnit *enemy1;
    struct SkillData *skill;
    struct SkillData *subSkill;
    struct BattleActionWork *actionEntry;
    s32 i;
    s32 unitIndex;
    s32 speed;
    s32 extra;
    s32 amount;
    s32 amount10;
    s32 supportChance;
    s32 flags;
    s32 damageBonus;
    u8 kindOrStatus;
    u8 valid;
    float factor;
    struct Digimon digimonCopy;
    struct Digimon targetCopy;

    action = (struct BattleActionRequest *) battle->unk3DF0;
    turn   = (struct BattleActionResults *) &battle->actor;
    for (i = 0; i < 5; i++) {
        turn->masks[i]   = 0;
        turn->valuesA[i] = 0;
        turn->valuesB[i] = 0;
        turn->valuesC[i] = 0;
        for (j_init_inner = 0; j_init_inner < 8; j_init_inner++) {
            actionEntry              = &turn->actions[i][j_init_inner];
            actionEntry->unk0        = -1;
            actionEntry->unk1        = 0xFF;
            actionEntry->hp          = 0;
            actionEntry->mp          = 0;
            actionEntry->status      = 0xFF;
            actionEntry->cure        = 0xFF;
            actionEntry->statKind    = 0xFF;
            actionEntry->statusValue = 0;
        }
    }
    turn->actor    = action->unit;
    turn->actionId = action->actionId;
    if (action->actionId == 0xFFFF) {
        actionEntry = &turn->actions[0][0];
        if (unit <= LAST_ALLY_UNIT) {
            result = (getBattleFlags() & 5) != 0;
            if (result != 0) {
                actionEntry->unk1 = 8;
                return;
            }
            if (func_ov002_0224d044(battle, unit) == 1) {
                actionEntry->unk1 = 7;
            } else {
                actionEntry->unk1 = 8;
            }
            return;
        }
        actionEntry->unk1 = 7;
        return;
    }
    if (action->actionId >= 0xFFFA) {
        if (action->actionId <= 0xFFFE) {
            return;
        }
    }
    upgraded = 0;
    if (action->actionId & 0x8000) {
        if ((action->actionId & ~0x8000) == 0x31) {
            func_ov002_0224cca0(battle, (u16) (action->actionId & ~0x8000));
            action->actionId = func_ov002_0224cff8(battle, action->unit);
            turn->actionId   = action->actionId;
            skill            = func_020a1268(action->actionId);
            action->masks[0] = skill->range.bytes[3] & 0x1F;
            if (turn->actionId == 0xEC) {
                action->masks[0] |= 0x40;
            }
            upgraded = 1;
        }
    }
    if (!(action->actionId & 0x8000)) {
        isEnemy = action->unit > LAST_ALLY_UNIT;
        target  = &battle->units[action->unit];
        stats   = &target->stats;
        if (stats->maxMp > 0) {
            skill  = func_020a1268(action->actionId);
            amount = getMpCost(battle, action->unit, skill->mpCost);
            stats->mp -= amount;
            for (i = 0; i < 7; i++) {
                if (stats->skills[i].id == -1) {
                    continue;
                }
                subSkill = func_020a1268((u16) stats->skills[i].id);
                if (subSkill->mpCost <= stats->mp) {
                    stats->skills[i].unk2 = 0;
                } else {
                    stats->skills[i].unk2 = 1;
                }
            }
        }
        skill = func_020a1268(action->actionId);
        if (skill->kind == 0) {
            factor     = (float) (stats->statParts[0][0] + stats->statParts[0][1] + stats->statParts[0][2]);
            baseDamage = (float) (stats->statParts[2][0] + stats->statParts[2][1] + stats->statParts[2][2]);
            factor     = func_0202b650(factor, func_0202d120(0.75f, baseDamage));
            if (isLinkBattle()) {
                factor = func_0202d120(factor, 1.2f);
            }
            speed       = stats->unk06[0];
            factor      = func_0202d120(factor, func_0202b650(1.0f, func_0202c628(func_0202cfd8((u32) speed), 400.0f)));
            factor      = func_0202c628(factor, 4.0f);
            factor      = func_0202d120(factor, func_0202b650(2.0f, func_0202c628((float) skill->effects[0].value, 14.0f)));
            baseDamage  = factor;
            elem        = skill->unk04;
            critChance  = (stats->unk06[1] + skill->unk14[2]) & 0xFF;
            statBonus   = *(s16 *) (stats->unk06 + 2);
            hitRate     = (stats->statParts[4][0]) + (stats->statParts[4][1]) + (skill->unk14[1]);
            hitRate     = hitRate * 10 + (speed * 10) / 5;
            activeGroup = 0;
            slot        = 0;
            statOffset  = (elem + 5) * 6;
            x           = elem - 1;
            for (; slot < 5; slot++) {
                maskPtr = &action->masks[slot] - 1;
                if (maskPtr[1] == 0) {
                    return;
                }
                turn->valuesA[activeGroup] = 0;
                turn->valuesB[activeGroup] = 0;
                turn->valuesC[activeGroup] = 0;
                i                          = 0;
                listBase                   = (s8 *) turn + activeGroup * 6;
                for (; i < 6; i++) {
                    turn->lists[activeGroup][i] = -1;
                }
                targetCount = isEnemy == 0 ? 6 : 3;
                actionCount = 0;
                targetIndex = 0;
                if (targetIndex < targetCount) {
                    actionRow = &turn->actions[activeGroup][0];
                    do {
                        if (isEnemy == 0) {
                            unitIndex = battle->unitOrder[1][targetIndex];
                        } else {
                            unitIndex = battle->unitOrder[0][targetIndex];
                        }
                        if (unitIndex == -1) {
                            continue;
                        }
                        target = &battle->units[unitIndex];
                        if (target->unk00 == -1) {
                            continue;
                        }
                        targetStats = &target->stats;
                        hit         = 0;
                        if ((target->unk01 & maskPtr[1]) != 0) {
                            if (isEnemy == 0 && battle->unk4F08[0x551] == 1) {
                                enemy1 = &battle->units[FIRST_ENEMY_UNIT];
                                for (j = FIRST_ENEMY_UNIT; j <= LAST_ENEMY_UNIT; enemy1++, j++) {
                                    if (enemy1->unk00 == -1) {
                                        continue;
                                    }
                                    if (enemy1->stats.id == func_0207f8d0(enemy1->stats.id)) {
                                        if (enemy1->stats.hp > 0) {
                                            hit = 1;
                                        }
                                        break;
                                    }
                                }
                            } else if (targetStats->hp > 0) {
                                hit = 1;
                            }
                        }
                        if (hit != 1) {
                            continue;
                        }
                        actionEntry       = &actionRow[actionCount];
                        actionEntry->unk0 = target->unk00;
                        chance            = targetStats->statParts[5][0] + targetStats->statParts[5][1];
                        chance            = 1000 - (chance * 10 + (stats->unk06[0] * 10) / 5);
                        result            = hitRate * chance / 1000 > getBattleRandom(1000);
                        if (result == 1) {
                            factor = (float) (targetStats->statParts[1][0] + targetStats->statParts[1][1] +
                                              targetStats->statParts[1][2]);
                            factor = func_0202b650(
                                factor, func_0202c628((float) (targetStats->statParts[2][0] + targetStats->statParts[2][1] +
                                                               targetStats->statParts[2][2]),
                                                      2.0f));
                            factor = func_0202d120(factor,
                                                   func_0202b650(func_0202c628((float) skill->effects[0].value, 64.0f), 0.4f));
                            damage = (s32) func_0202d790(baseDamage, factor);
                            if (elem != 0) {
                                resistance = *(s16 *) ((u8 *) (statOffset + (s32) targetStats + 0x60));
                                resistance += *(s16 *) ((u8 *) (statOffset + (s32) targetStats + 0x62));
                            } else {
                                resistance = 500;
                            }
                            damage = damage * ((1500 - resistance) * 100 / 1000);
                            damage = damage / 100;
                            damage -= func_ov002_0224ce70(battle, unitIndex, skill->unk04, damage);
                            if (upgraded == 1) {
                                damage += getAbilityBonus(0x2D, damage, stats->abilities);
                            }
                            extra = 0;
                            if (statBonus != 0) {
                                extra += statBonus;
                            }
                            result = critChance > getBattleRandom(100);
                            if (result == 1) {
                                actionEntry->unk1 = 1;
                                extra += damage / 2;
                            } else {
                                actionEntry->unk1 = 0;
                            }
                            damageBonus = getBattleRandom(11) + 95;
                            extra += damage * damageBonus / 100 - damage;
                            damage += extra;
                            if (damage <= 0) {
                                damage = 1;
                            }
                            if (damage > 9999) {
                                damage = 9999;
                            }
                            if (skill->effects[1].effect == 2) {
                                amount = damage * skill->effects[1].value / 100;
                                if (targetStats->hp < amount) {
                                    amount = targetStats->hp;
                                }
                                turn->valuesA[activeGroup] += amount;
                            } else if (skill->effects[1].effect == 3) {
                                amount = damage * skill->effects[1].value / 100;
                                if (targetStats->mp >= 0 && targetStats->mp < amount) {
                                    amount = targetStats->mp;
                                }
                                turn->valuesB[activeGroup] += amount;
                            }
                            actionEntry->hp = -damage;
                            if (unitIndex >= FIRST_ENEMY_UNIT && battle->unk4F08[0x551] == 1) {
                                target = &battle->units[FIRST_ENEMY_UNIT];
                                for (enemyIndex = FIRST_ENEMY_UNIT; enemyIndex <= LAST_ENEMY_UNIT; target++, enemyIndex++) {
                                    if (target->unk00 == -1) {
                                        continue;
                                    }
                                    if (target->stats.id == func_0207f8d0(target->stats.id)) {
                                        groupHp = target->stats.hp;
                                        break;
                                    }
                                }
                            } else {
                                groupHp = targetStats->hp;
                            }
                            if (damage + turn->valuesA[activeGroup] < groupHp) {
                                if (targetStats->unk58 == 4) {
                                    actionEntry->cure = 4;
                                }
                                if (targetStats->statKind == 0x18) {
                                    result = getBattleRandom(100) < 50;
                                    if (result == 1) {
                                        amount = damage * targetStats->statValue / 100;
                                        if (amount <= 0) {
                                            amount = 1;
                                        }
                                        turn->valuesC[activeGroup] -= amount;
                                        for (j = 0; j < 6; j++) {
                                            if (*(listBase + 0x28 + j) == -1) {
                                                *(listBase + 0x28 + j) = unitIndex;
                                                break;
                                            }
                                        }
                                    }
                                }
                                chance = 0;
                                if (skill->effects[1].effect >= 4 && skill->effects[1].effect <= 8) {
                                    if (skill->effects[1].effect == 5) {
                                        if (skill->effects[1].value > 0) {
                                            kindOrStatus = 0;
                                        } else {
                                            kindOrStatus = 1;
                                        }
                                        statBase = targetStats->statParts[0][0];
                                        chance   = 100;
                                        duration = skill->unk14[0];
                                    } else if (skill->effects[1].effect == 6) {
                                        if (skill->effects[1].value > 0) {
                                            kindOrStatus = 2;
                                        } else {
                                            kindOrStatus = 3;
                                        }
                                        statBase = targetStats->statParts[1][0];
                                        chance   = 100;
                                        duration = skill->unk14[0];
                                    } else if (skill->effects[1].effect == 7) {
                                        if (skill->effects[1].value > 0) {
                                            kindOrStatus = 4;
                                        } else {
                                            kindOrStatus = 5;
                                        }
                                        statBase = targetStats->statParts[2][0];
                                        chance   = 100;
                                        duration = skill->unk14[0];
                                    } else if (skill->effects[1].effect == 8) {
                                        if (skill->effects[1].value > 0) {
                                            kindOrStatus = 6;
                                        } else {
                                            kindOrStatus = 7;
                                        }
                                        statBase = targetStats->statParts[3][0];
                                        chance   = 100;
                                        duration = skill->unk14[0];
                                    } else if (skill->effects[1].effect == 4) {
                                        u8 t = x;
                                        if (skill->effects[1].value > 0) {
                                            kindOrStatus = t * 2 + 8;
                                        } else {
                                            kindOrStatus = t * 2 + 9;
                                        }
                                        statBase = targetStats->statParts[t + 6][0];
                                        chance   = 100;
                                        duration = skill->unk14[0];
                                    }
                                    result = chance > getBattleRandom(100);
                                    if (result == 1) {
                                        if (skill->effects[1].percent == 0) {
                                            statBase = skill->effects[1].value;
                                        } else {
                                            statBase = statBase * skill->effects[1].value / 100;
                                        }
                                        actionEntry->statKind  = kindOrStatus;
                                        actionEntry->statValue = statBase;
                                        actionEntry->unkE      = duration;
                                    }
                                } else {
                                    if (skill->effects[1].effect == 0xD) {
                                        kindOrStatus = 3;
                                        if (hasAbilityEffect(battle, unitIndex, 0x1E) == 1 ||
                                            hasAbilityEffect(battle, unitIndex, 0x31) == 1) {
                                            chance = 0;
                                        } else {
                                            chance = skill->effects[1].value - *(u16 *) (targetStats->unkAE + 6);
                                        }
                                        duration = skill->unk14[0];
                                    } else if (skill->effects[1].effect == 0xB) {
                                        kindOrStatus = 1;
                                        if (hasAbilityEffect(battle, unitIndex, 0x1F) == 1 ||
                                            hasAbilityEffect(battle, unitIndex, 0x31) == 1) {
                                            chance = 0;
                                        } else {
                                            chance = skill->effects[1].value - *(u16 *) (targetStats->unkAE + 2);
                                        }
                                        duration = skill->unk14[0];
                                    } else if (skill->effects[1].effect == 0xC) {
                                        kindOrStatus = 0;
                                        if (hasAbilityEffect(battle, unitIndex, 0x1D) == 1 ||
                                            hasAbilityEffect(battle, unitIndex, 0x31) == 1) {
                                            chance = 0;
                                        } else {
                                            chance = skill->effects[1].value - *(u16 *) targetStats->unkAE;
                                        }
                                        duration = skill->unk14[0];
                                    } else if (skill->effects[1].effect == 0xE) {
                                        kindOrStatus = 4;
                                        if (hasAbilityEffect(battle, unitIndex, 0x20) == 1 ||
                                            hasAbilityEffect(battle, unitIndex, 0x31) == 1) {
                                            chance = 0;
                                        } else {
                                            chance = skill->effects[1].value - *(u16 *) (targetStats->unkAE + 8);
                                        }
                                        duration = skill->unk14[0];
                                    } else if (skill->effects[1].effect == 0xA) {
                                        kindOrStatus = 2;
                                        if (hasAbilityEffect(battle, unitIndex, 0x31) == 1) {
                                            chance = 0;
                                        } else {
                                            chance = skill->effects[1].value - *(u16 *) (targetStats->unkAE + 4);
                                        }
                                        duration = skill->unk14[0];
                                    }
                                    result = chance > getBattleRandom(1000);
                                    if (result == 1) {
                                        actionEntry->status = kindOrStatus;
                                        actionEntry->unk7   = getEffectLength(battle, action->unit, duration);
                                        if (kindOrStatus == 0) {
                                            actionEntry->statusValue = -(targetStats->maxHp * 10) / 100;
                                            if (actionEntry->statusValue == 0) {
                                                actionEntry->statusValue = -1;
                                            }
                                        }
                                    }
                                }
                                if (targetStats->unk58 == 0xFF && actionEntry->status == 0xFF) {
                                    kindOrStatus = 5;
                                    if (hasAbilityEffect(battle, unitIndex, 0x21) == 1 ||
                                        hasAbilityEffect(battle, unitIndex, 0x31) == 1) {
                                        amount = 0;
                                    } else {
                                        amount = skill->unk14[3] - *(u16 *) (targetStats->unkAE + 10);
                                    }
                                    result = amount > getBattleRandom(100);
                                    if (result == 1) {
                                        for (j = 0; j < TURN_COUNT; j++) {
                                            if (battle->turns[j].unit == unitIndex) {
                                                actionEntry->status = 5;
                                                break;
                                            }
                                        }
                                    }
                                }
                            }
                        } else {
                            actionEntry->unk1   = 2;
                            actionEntry->hp     = 0;
                            actionEntry->mp     = 0;
                            actionEntry->status = 0xFF;
                            actionEntry->cure   = 0xFF;
                        }
                        func_ov002_0224c92c(targetStats, (struct BattleAction *) actionEntry);
                        actionCount++;
                    } while (++targetIndex < targetCount);
                }
                if (actionCount != 0) {
                    turn->masks[activeGroup] = maskPtr[1];
                    activeGroup++;
                }
            }
        } else {
            attackerSpirit = stats->statParts[2][0] + stats->statParts[2][1] + stats->statParts[2][2];
            if (isEnemy == 0) {
                if (action->masks[0] & 0x40) {
                    supportTargetCount = 3;
                } else {
                    supportTargetCount = 6;
                }
            } else {
                if (action->masks[0] & 0x40) {
                    supportTargetCount = 6;
                } else {
                    supportTargetCount = 3;
                }
            }
            supportActionCount = 0;
            supportTargetIndex = 0;
            turn->masks[0]     = action->masks[0];
            for (supportTargetIndex = 0; supportTargetIndex < supportTargetCount; supportTargetIndex++) {
                if (supportTargetCount == 3) {
                    unitIndex = battle->unitOrder[0][supportTargetIndex];
                } else {
                    unitIndex = battle->unitOrder[1][supportTargetIndex];
                }
                if (unitIndex == -1) {
                    continue;
                }
                target      = &battle->units[unitIndex];
                targetStats = &target->stats;
                if (target->unk00 == -1) {
                    continue;
                }
                if ((action->masks[0] & target->unk01) == 0) {
                    continue;
                }
                valid = 0;
                if (skill->effects[0].effect != 0x12) {
                    if (targetStats->hp > 0 || targetStats->maxHp < 0) {
                        valid = 1;
                    }
                } else {
                    if (targetStats->unk58 == 2) {
                        valid = 1;
                    }
                }
                if (valid == 0) {
                    continue;
                }
                actionEntry       = &turn->actions[0][supportActionCount];
                actionEntry->unk0 = target->unk00;
                actionEntry->hp   = 0;
                actionEntry->mp   = 0;
                actionEntry->cure = 0xFF;
                targetSpirit      = targetStats->statParts[2][0] + targetStats->statParts[2][1] + targetStats->statParts[2][2];
                for (i = 0; i < 2; i++) {
                    if ((skill->effects[i].effect >= 4 && skill->effects[i].effect <= 9) || skill->effects[i].effect == 0xF) {
                        if (skill->effects[i].effect == 5) {
                            if (skill->effects[i].value > 0) {
                                actionEntry->statKind = 0;
                            } else {
                                actionEntry->statKind = 1;
                            }
                            statBase = targetStats->statParts[0][0];
                        } else if (skill->effects[i].effect == 6) {
                            if (skill->effects[i].value > 0) {
                                actionEntry->statKind = 2;
                            } else {
                                actionEntry->statKind = 3;
                            }
                            statBase = targetStats->statParts[1][0];
                        } else if (skill->effects[i].effect == 7) {
                            if (skill->effects[i].value > 0) {
                                actionEntry->statKind = 4;
                            } else {
                                actionEntry->statKind = 5;
                            }
                            statBase = targetStats->statParts[2][0];
                        } else if (skill->effects[i].effect == 8) {
                            if (skill->effects[i].value > 0) {
                                actionEntry->statKind = 6;
                            } else {
                                actionEntry->statKind = 7;
                            }
                            statBase = targetStats->statParts[3][0];
                        } else if (skill->effects[i].effect == 0xF) {
                            if (skill->effects[i].value > 0) {
                                actionEntry->statKind = 0x16;
                            } else {
                                actionEntry->statKind = 0x17;
                            }
                        } else if (skill->effects[i].effect == 9) {
                            actionEntry->statKind = 0x18;
                        }
                        if (action->masks[0] & 0x40) {
                            chance = 100;
                        } else {
                            chance =
                                ((stats->unk06[0] * 5 + attackerSpirit) * 100) / (targetStats->unk06[0] * 5 + targetSpirit);
                        }
                        result = chance > getBattleRandom(100);
                        if (result == 1) {
                            if (skill->effects[i].percent == 0) {
                                actionEntry->statValue = skill->effects[i].value;
                            } else {
                                actionEntry->statValue = statBase * skill->effects[i].value / 100;
                            }
                            actionEntry->unkE = skill->unk14[0];
                            actionEntry->unk1 = 5;
                        } else {
                            actionEntry->unk1 = 6;
                        }
                    } else if (skill->effects[i].effect >= 0xA && skill->effects[i].effect <= 0xE) {
                        immunity = 0;
                        if (skill->effects[i].effect == 0xD) {
                            kindOrStatus = 3;
                            if (hasAbilityEffect(battle, unitIndex, 0x1E) == 1 ||
                                hasAbilityEffect(battle, unitIndex, 0x31) == 1) {
                                immunity   = 1;
                                resistance = 0;
                            } else {
                                resistance = *(u16 *) (targetStats->unkAE + 6);
                            }
                        } else if (skill->effects[i].effect == 0xB) {
                            kindOrStatus = 1;
                            if (hasAbilityEffect(battle, unitIndex, 0x1F) == 1 ||
                                hasAbilityEffect(battle, unitIndex, 0x31) == 1) {
                                immunity   = 1;
                                resistance = 0;
                            } else {
                                resistance = *(u16 *) (targetStats->unkAE + 2);
                            }
                        } else if (skill->effects[i].effect == 0xC) {
                            kindOrStatus = 0;
                            if (hasAbilityEffect(battle, unitIndex, 0x1D) == 1 ||
                                hasAbilityEffect(battle, unitIndex, 0x31) == 1) {
                                immunity   = 1;
                                resistance = 0;
                            } else {
                                resistance = *(u16 *) targetStats->unkAE;
                            }
                        } else if (skill->effects[i].effect == 0xE) {
                            kindOrStatus = 4;
                            if (hasAbilityEffect(battle, unitIndex, 0x20) == 1 ||
                                hasAbilityEffect(battle, unitIndex, 0x31) == 1) {
                                immunity   = 1;
                                resistance = 0;
                            } else {
                                resistance = *(u16 *) (targetStats->unkAE + 8);
                            }
                        } else if (skill->effects[i].effect == 0xA) {
                            kindOrStatus = 2;
                            if (hasAbilityEffect(battle, unitIndex, 0x31) == 1) {
                                immunity   = 1;
                                resistance = 0;
                            } else {
                                resistance = *(u16 *) (targetStats->unkAE + 4);
                            }
                        }
                        if (action->masks[0] & 0x40) {
                            supportChance = 100;
                        } else if (immunity != 0) {
                            supportChance = 0;
                        } else {
                            supportChance = ((stats->unk06[0] * 5 + attackerSpirit) * 100) /
                                            (targetStats->unk06[0] * 5 + targetSpirit + resistance);
                        }
                        result = supportChance > getBattleRandom(100);
                        if (result == 1 && (result = skill->effects[i].value > getBattleRandom(1000), result == 1)) {
                            actionEntry->status = kindOrStatus;
                            actionEntry->unk7   = getEffectLength(battle, action->unit, skill->unk14[0]);
                            actionEntry->unk1   = 5;
                            if (kindOrStatus == 0) {
                                actionEntry->statusValue = -(targetStats->maxHp * 10) / 100;
                                if (actionEntry->statusValue == 0) {
                                    actionEntry->statusValue = -1;
                                }
                            } else if (kindOrStatus == 2) {
                                actionEntry->hp = -targetStats->hp;
                            }
                        } else {
                            actionEntry->unk1 = 6;
                        }
                    } else if (skill->effects[i].effect == 0x10) {
                        func_ov002_0224cda4(stats, &digimonCopy);
                        func_ov002_0224cda4(targetStats, &targetCopy);
                        if (stats->maxMp > 0) {
                            amount10 = getMpCost(battle, action->unit, skill->mpCost);
                            digimonCopy.mp += amount10;
                        }
                        amount10 = func_02080c64(action->actionId, &digimonCopy, &targetCopy);
                        if (upgraded == 1) {
                            amount10 += getAbilityBonus(0x2D, amount10, stats->abilities);
                        }
                        if (targetStats->unk58 != 2) {
                            actionEntry->unk1 = 3;
                            actionEntry->hp   = amount10;
                        } else {
                            actionEntry->unk1 = 4;
                        }
                    } else if (skill->effects[i].effect == 0x11) {
                        func_ov002_0224cda4(stats, &digimonCopy);
                        func_ov002_0224cda4(targetStats, &targetCopy);
                        if (stats->maxMp > 0) {
                            amount = getMpCost(battle, action->unit, skill->mpCost);
                            digimonCopy.mp += amount;
                        }
                        amount = func_02080c64(action->actionId, &digimonCopy, &targetCopy);
                        if (upgraded == 1) {
                            amount += getAbilityBonus(0x2D, amount, stats->abilities);
                        }
                        if (targetStats->unk58 != 2) {
                            actionEntry->unk1 = 3;
                            actionEntry->mp   = amount;
                        } else {
                            actionEntry->unk1 = 4;
                        }
                    } else if (skill->effects[i].effect == 0x12) {
                        if (targetStats->unk58 != 2) {
                            actionEntry->unk1 = 4;
                        } else {
                            actionEntry->cure  = 2;
                            actionEntry->unk1  = 3;
                            targetStats->unk58 = 0xFF;
                        }
                    } else if (skill->effects[i].effect == 0x13) {
                        if (targetStats->unk58 == 0) {
                            actionEntry->cure = 0;
                            actionEntry->unk1 = 3;
                        } else {
                            actionEntry->unk1 = 4;
                        }
                    } else if (skill->effects[i].effect == 0x14) {
                        if (targetStats->unk58 != 0xFF && targetStats->unk58 != 2) {
                            actionEntry->cure = targetStats->unk58;
                            actionEntry->unk1 = 3;
                        } else if (actionEntry->unk1 == 0xFF) {
                            actionEntry->unk1 = 4;
                        }
                    }
                }
                func_ov002_0224c92c(targetStats, (struct BattleAction *) actionEntry);
                supportActionCount++;
            }
        }
    } else {
        itemId      = (u16) (action->actionId & ~0x8000);
        actionEntry = &turn->actions[0][0];
        for (itemSlot = 0; itemSlot < 5; itemSlot++) {
            itemMaskPtr = &action->masks[itemSlot] - 1;
            if (itemMaskPtr[1] == 0) {
                break;
            }
            turn->masks[itemSlot] = itemMaskPtr[1];
            supportActionCount    = 0;
            for (i = 0; i < 3; i++) {
                unitIndex = battle->unitOrder[0][i];
                if (unitIndex == -1) {
                    continue;
                }
                target = &battle->units[unitIndex];
                if ((target->unk01 & itemMaskPtr[1]) == 0) {
                    continue;
                }
                actionEntry       = &turn->actions[itemSlot][supportActionCount];
                actionEntry->unk0 = target->unk00;
                actionEntry->hp   = 0;
                actionEntry->mp   = 0;
                actionEntry->cure = 0xFF;
                targetStatsI      = &target->stats;
                func_ov002_0224cda4(targetStatsI, &digimonCopy);
                if (func_020809fc(itemId, &digimonCopy) == 1) {
                    flags = func_02080964(itemId);
                    if (flags & 2) {
                        actionEntry->mp = func_02080908(itemId, targetStatsI->maxMp);
                        digimonCopy.mp  = targetStatsI->mp;
                    }
                    if ((flags & 1) || (flags & 8)) {
                        actionEntry->hp = func_02080908(itemId, targetStatsI->maxHp);
                        digimonCopy.hp  = targetStatsI->hp;
                    }
                    kindOrStatus = targetStatsI->unk58;
                    func_ov002_0224cd48(targetStatsI, &digimonCopy);
                    if (kindOrStatus != 0xFF) {
                        if (digimonCopy.unk100 == 0xFFFF) {
                            actionEntry->cure = kindOrStatus;
                        }
                    }
                    actionEntry->unk1 = 3;
                } else {
                    actionEntry->unk1 = 4;
                }
                func_ov002_0224c92c(targetStatsI, (struct BattleAction *) actionEntry);
                supportActionCount++;
            }
        }
        func_ov002_0224cca0(battle, itemId);
        return;
    }
}

/* Adds delta to a unit's HP (or its paired enemy's in a linked battle), clamps it between 0 and its
 * max HP, and marks a unit at 0 HP as defeated; returns the HP. */
s32 func_ov002_0224d818(struct Battle *battle, s32 index, s32 delta) {
    s32 i;
    struct BattleUnit *unit;
    struct BattleUnit *enemy;
    struct BattleStats *stats;

    unit  = &battle->units[index];
    stats = &unit->stats;
    if (index >= FIRST_ENEMY_UNIT && battle->unk4F08[0x551] == 1) {
        enemy = &battle->units[FIRST_ENEMY_UNIT];
        for (i = FIRST_ENEMY_UNIT; i <= LAST_ENEMY_UNIT; i++, enemy++) {
            if (enemy->unk00 != -1 && enemy->stats.id == func_0207f8d0(stats->id)) {
                break;
            }
        }
        stats = &enemy->stats;
    }
    stats->hp += delta;
    if (stats->hp <= 0) {
        stats->hp    = 0;
        stats->unk58 = 2;
    }
    if (stats->maxHp < stats->hp) {
        stats->hp = stats->maxHp;
    }
    return stats->hp;
}

/* Adds delta to a unit's MP (or its paired enemy's in a linked battle), keeping it between 0 and
 * its max MP while it has MP; returns the MP. */
s32 func_ov002_0224d75c(struct Battle *battle, s32 index, s32 delta) {
    s32 i;
    struct BattleUnit *unit;
    struct BattleUnit *enemy;
    struct BattleStats *stats;

    unit  = &battle->units[index];
    stats = &unit->stats;
    if (index >= FIRST_ENEMY_UNIT && battle->unk4F08[0x551] == 1) {
        enemy = &battle->units[FIRST_ENEMY_UNIT];
        for (i = FIRST_ENEMY_UNIT; i <= LAST_ENEMY_UNIT; i++, enemy++) {
            if (enemy->unk00 != -1 && enemy->stats.id == func_0207f8d0(stats->id)) {
                break;
            }
        }
        stats = &enemy->stats;
    }
    if (stats->mp > 0) {
        stats->mp += delta;
        if (stats->mp < 0) {
            stats->mp = 0;
        }
        if (stats->maxMp < stats->mp) {
            stats->mp = stats->maxMp;
        }
    }
    return stats->mp;
}

/* Adds each beaten enemy's experience values, raised by the party's EXP bonus ability, to the
 * battle's experience totals and returns their sum. */
s32 func_ov002_0224d640(struct Battle *battle) {
    s32 i;
    s32 j;
    s32 max;
    s32 rate;
    s16 bonus;
    struct BattleUnit *unit;
    struct EnemyData *enemy;
    s32 sum;
    struct BattleExpOverlay *exp;

    max  = 0;
    rate = 100;
    unit = &battle->units[0];
    for (i = 0; i <= LAST_ALLY_UNIT; i++, unit++) {
        if (unit->unk00 != -1) {
            bonus = getExpBonus(0, unit->unk04);
            if (max < bonus) {
                max = bonus;
            }
        }
    }
    rate += max;
    unit = &battle->units[FIRST_ENEMY_UNIT];
    for (i = 0; i < UNITS_PER_SIDE; i++, unit++) {
        if (unit->unk00 != -1 && unit->stats.hp <= 0) {
            enemy = func_020a14e8(unit->stats.id);
            exp   = (struct BattleExpOverlay *) battle;
            for (j = 0; j < 8; j++) {
                exp->values[j] += enemy->values[j] * rate / 100;
            }
        }
    }
    sum = 0;
    exp = (struct BattleExpOverlay *) battle;
    for (j = 0; j < 8; j++) {
        sum += exp->values[j];
    }
    return sum;
}

/* Adds up the Bits the enemies beaten give, raised by the best Bits bonus of
 * the party's abilities. */
void addEnemyBits(struct Battle *battle) {
    s32 i;
    s32 max;
    s32 rate;
    s16 bonus;
    struct BattleUnit *unit;
    struct EnemyData *enemy;

    max  = 0;
    rate = 100;
    for (i = 0; i <= LAST_ALLY_UNIT; i++) {
        unit = &battle->units[i];
        if (unit->unk00 != -1) {
            bonus = getBitsBonus(0, unit->unk04);
            if (max < bonus) {
                max = bonus;
            }
        }
    }
    rate += max;
    unit = &battle->units[FIRST_ENEMY_UNIT];
    for (i = 0; i < UNITS_PER_SIDE; i++, unit++) {
        if (unit->unk00 != -1 && unit->stats.hp <= 0) {
            enemy = func_020a14e8(unit->stats.id);
            battle->bits += enemy->bits * rate / 100;
        }
    }
}

/* Rolls the items dropped by the beaten enemies, raised by the party's item-drop bonus ability, and
 * records up to three in the battle's rewards. */
void func_ov002_0224d3a0(struct Battle *battle) {
    s32 i;
    s32 j;
    s32 chance;
    u8 count;
    u16 item;
    s32 max;
    s16 bonus;
    struct BattleUnit *unit;
    struct Digimon *digimon;
    struct Ability *ability;
    struct EnemyData *enemy;
    BOOL success;

    max  = 0;
    unit = &battle->units[0];
    for (i = 0; i <= LAST_ALLY_UNIT; i++, unit++) {
        if (unit->unk00 != -1) {
            digimon = (struct Digimon *) getDigimon(unit->unk04);
            bonus   = 0;
            for (j = 0; j < 4; j++) {
                if (digimon->abilities[j] == -1) {
                    continue;
                }
                ability = (struct Ability *) func_020a1250((u16) digimon->abilities[j]);
                if (ability->effect != 0x1a) {
                    continue;
                }
                if (ability->stacks == 0) {
                    if (bonus < ability->value) {
                        bonus = ability->value;
                    }
                } else {
                    bonus += ability->value;
                }
            }
            if (max < bonus) {
                max = bonus;
            }
        }
    }
    count = 0;
    unit  = &battle->units[FIRST_ENEMY_UNIT];
    for (i = 0; i < UNITS_PER_SIDE; i++, unit++) {
        if (unit->unk00 == -1) {
            continue;
        }
        if (unit->stats.hp > 0) {
            continue;
        }
        item    = 0xFFFF;
        enemy   = func_020a14e8(unit->stats.id);
        chance  = enemy->dropChance + max;
        success = chance > getBattleRandom(1000);
        if (success == 1) {
            item = enemy->dropItem;
        }
        if (item != 0xFFFF) {
            chance  = enemy->rareChance + max;
            success = chance > getBattleRandom(1000);
            if (success == 1) {
                item = enemy->rareItem;
            }
        }
        if (item != 0xFFFF) {
            ((struct BattleRewardsOverlay *) battle)->items[count] = item;
            count++;
        }
        if (count >= 3) {
            return;
        }
    }
}

/* Fills in the battle's reward enemy ids and rates, raising the rates by the party's ability with
 * effect 0x2E and lowering them for enemies staged above the current stage. */
void func_ov002_0224d1ec(struct Battle *battle) {
    s32 i;
    s32 j;
    s16 bonus;
    s32 max;
    s32 rate;
    s32 stage;
    struct BattleUnit *unit;
    struct Digimon *digimon;
    struct Ability *ability;

    for (i = 0; i < 5; i++) {
        ((struct BattleRewardsOverlay *) battle)->enemyRates[i] = 0;
        ((struct BattleRewardsOverlay *) battle)->enemyIds[i]   = 0xFFFF;
    }
    if (func_02080f0c() == 0) {
        return;
    }
    max  = 0;
    rate = 100;
    unit = &battle->units[0];
    for (i = 0; i <= LAST_ALLY_UNIT; i++, unit++) {
        if (unit->unk00 != -1) {
            digimon = (struct Digimon *) getDigimon(unit->unk04);
            bonus   = 0;
            for (j = 0; j < 4; j++) {
                if (digimon->abilities[j] == -1) {
                    continue;
                }
                ability = (struct Ability *) func_020a1250((u16) digimon->abilities[j]);
                if (ability->effect != 0x2e) {
                    continue;
                }
                if (ability->stacks == 0) {
                    if (bonus < ability->value) {
                        bonus = ability->value;
                    }
                } else {
                    bonus += ability->value;
                }
            }
            if (max < bonus) {
                max = bonus;
            }
        }
    }
    rate += max;
    stage = func_020a0eb0();
    unit  = &battle->units[FIRST_ENEMY_UNIT];
    for (i = 0; i < UNITS_PER_SIDE; i++, unit++) {
        if (unit->unk00 != -1) {
            ((struct BattleRewardsOverlay *) battle)->enemyIds[i] = unit->unk04;
            j = 15 - (getSpeciesStage(unit->unk04) - stage) * 5 * rate / 100;
            if (j <= 0) {
                j = 1;
            }
            ((struct BattleRewardsOverlay *) battle)->enemyRates[i] = j;
        }
    }
}

/* Adds up the EXP the enemies beaten give. */
void addEnemyExp(struct Battle *battle) {
    s32 i;
    struct BattleUnit *unit;

    unit = &battle->units[FIRST_ENEMY_UNIT];
    for (i = 0; i < UNITS_PER_SIDE; i++, unit++) {
        if (unit->unk00 != -1 && unit->stats.hp <= 0) {
            battle->exp += (func_020a14e8(unit->stats.id))->exp * 100 / 100;
        }
    }
}
