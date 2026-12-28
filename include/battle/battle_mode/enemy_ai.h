#ifndef BATTLE_BATTLE_MODE_ENEMY_AI_H
#define BATTLE_BATTLE_MODE_ENEMY_AI_H

/* The enemies' choice of action: a recovery skill, or one of their skills by
 * its kind, and on whom. */

#include "types.h"

struct Battle;
struct EnemyData;

s32 rollTwoStageChance(s32 min1, u16 range1, s32 min2, u16 range2);
s32 findRecoverySkill(struct EnemyData *enemy);
u8 pickRandomSlotMask(struct Battle *battle, s32 count, s8 *slots);
/* Callers keep the old-style declarations; the unit source has the exact
 * definitions. */
#ifdef BATTLE_BATTLE_MODE_ENEMY_AI_SOURCE
void buildEnemyAttackAction(struct Battle *battle, s32 unit, s32 skillId);
s32 pickEnemySkillSlot(struct Battle *battle, s32 unit);
s32 tryEnemyFleeAction(struct Battle *battle, s32 unit);
s32 tryEnemyRecoveryAction(struct Battle *battle, s32 unit, s32 skillId);
#else
s32 buildEnemyAttackAction();
s32 pickEnemySkillSlot();
s32 tryEnemyFleeAction();
s32 tryEnemyRecoveryAction();
#endif
void chooseEnemyAction(struct Battle *battle, s32 unit);

#endif /* BATTLE_BATTLE_MODE_ENEMY_AI_H */
