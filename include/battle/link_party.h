#ifndef BATTLE_LINK_PARTY_H
#define BATTLE_LINK_PARTY_H

/* The link partner's party in a link battle, and starting the battle and
 * returning from it. */

#include "engine/data.h"
#include "types.h"

extern s8 data_021bc1b0;
extern s32 LINK_PARTY_IDS[LINK_PARTY_SLOT_COUNT];
extern struct Digimon LINK_PARTY_DIGIMON[LINK_PARTY_DIGIMON_COUNT];
extern struct LinkPartyItem LINK_PARTY_ITEMS2[LINK_PARTY_DIGIMON_COUNT];
extern struct LinkPartyItem LINK_PARTY_ITEMS1[LINK_PARTY_DIGIMON_COUNT];
extern struct LinkPartyItem LINK_PARTY_ITEMS0[LINK_PARTY_DIGIMON_COUNT];

struct Digimon;

struct Digimon *findLinkPartyDigimon(s32 id);
struct Digimon *getLinkPartyDigimon(s32 index);
s32 *getLinkPartyIds(void);
void setLinkBattleResult(s8 value);
void runLinkBattleTask(void);
void runScriptedBattleTask(void);
void setLinkPartyDigimon(s8 index, const struct Digimon *digimon);
void setLinkPartyIds(const s32 *ids);
s32 addLinkPartyItem0(s32 id, u16 item);
u16 getLinkPartyItem0(s32 id);
void clearLinkParty(void);

#endif /* BATTLE_LINK_PARTY_H */
