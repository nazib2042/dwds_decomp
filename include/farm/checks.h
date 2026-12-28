#ifndef FARM_CHECKS_H
#define FARM_CHECKS_H

/* The checks of a digimon id that give 1 when it can be used or a negative
 * reason, and the freeing and remaking of the actors of the farm's digimon. */

#include "types.h"

void rebuildFarmDigimonActors(void);
void doNothingOnFarmEvent(u16 actor, s32 digimon, s16 event);
s32 checkDigimonCanDelete(s32 id);
s32 checkDigimonCanMoveElsewhere(s32 id);
s32 checkDigimonCanMoveToFarm(s32 id);
s32 checkDigimonCanJoinPartyNoLimit(s32 id);
s32 checkDigimonCanJoinParty(s32 id);
void tickDigiconvertTransitionTask(void);
void freeFarmTaskSprites(s32 id, s32 keepPicked);
void createFarmTaskSprites(s32 id);
void tickFarmDigimonInteractionTask(void);

#endif /* FARM_CHECKS_H */
