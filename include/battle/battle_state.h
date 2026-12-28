#ifndef BATTLE_BATTLE_STATE_H
#define BATTLE_BATTLE_STATE_H

/* The battle's state: its flags and the values the field gives it, and the
 * link partner's equipment. */

#include "engine/data.h"
#include "types.h"

extern u8 data_021bb8a8;
extern u8 BATTLE_FLAGS;
extern s8 data_021bb8b4;
extern u8 data_021bb8b8;
extern s16 data_021bb8bc;
extern s32 data_021bb8c0[5];
extern u8 data_021bc1b4[];

struct Digimon;

/* getBattleFlags's flag of a link battle. */
#define BATTLE_FLAG_LINK 0x40

u8 getAbilityEffect(u8 id);
s16 getItemEffectValue(u32 item, s32 amount);
s32 getItemEffectFlags(u32 item);
s32 applyItemToDigimon(u32 item, struct Digimon *digimon);
s32 applyRecoverySkill(u32 skill, struct Digimon *user, struct Digimon *target);
u8 getSkillKind(u32 id);
s32 *getBattleOpponentIds(void);
void setBattleOpponentIds(s32 value0, s32 value1, s32 value2, s32 value3, s32 value4);
s16 getBattleMusicId(void);
void setBattleMusicId(s16 value);
u8 getBattleBgId(void);
void setBattleBgId(u8 value);
u8 getBattleFlags(void);
void addBattleFlags(s32 flags);
void setBattleFlags(u8 flags);
u8 getEncounterBattleMode(void);
void setEncounterBattleMode(s8 value);
void startEncounterBattle(u16 id);
void resetBattleEncounterState(void);
void setLinkBattleOption(s32 index, u8 value);
u8 getLinkBattleOption(s32 index);
s32 addLinkPartyItem2(s32 id, u16 item);
u16 getLinkPartyItem2(s32 id);
s32 addLinkPartyItem1(s32 id, u16 item);
u16 getLinkPartyItem1(s32 id);
s32 isEveryThirdCall(void);

/* The callers test the flag as a value, which an inline function explains. */
static inline BOOL isLinkBattle(void) {
    if (getBattleFlags() & BATTLE_FLAG_LINK) {
        return TRUE;
    }
    return FALSE;
}

static inline BOOL isLocalBattle(void) {
    if (!(getBattleFlags() & BATTLE_FLAG_LINK)) {
        return TRUE;
    }
    return FALSE;
}

#endif /* BATTLE_BATTLE_STATE_H */
