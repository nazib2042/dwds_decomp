#ifndef BATTLE_BATTLE_MODE_START_BATTLE_H
#define BATTLE_BATTLE_MODE_START_BATTLE_H

/* The start of the battle's task, and the units' skills, MP costs and
 * abilities as the battle reads them. */

#include "types.h"

struct Battle;
struct BattleAction;
struct BattleStats;
struct Digimon;

void startBattleTask(s8 value);
u8 getEffectLength(struct Battle *battle, s32 unit, s32 length);
s16 getMpCost(struct Battle *battle, s32 unit, s16 cost);
void copyDigimonToBattleStats(struct BattleStats *stats, struct Digimon *digimon);
u16 getPairSkillId(struct Battle *battle, s32 index);
s32 hasAbilityEffect(struct Battle *battle, s32 unit, s32 effect);
void copyBattleStatsToDigimon(struct BattleStats *stats, struct Digimon *digimon);
s32 getSkillAbilityBonus(struct Battle *battle, s32 unit, s32 kind, s32 value);
void decrementBattleCount(struct Battle *battle, u16 id);
void applyBattleActionToStats(struct BattleStats *stats, struct BattleAction *action);
s32 canFleeBattle(struct Battle *battle, s32 unit);

#endif /* BATTLE_BATTLE_MODE_START_BATTLE_H */
