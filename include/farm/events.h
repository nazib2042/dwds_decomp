#ifndef FARM_EVENTS_H
#define FARM_EVENTS_H

/* Starting an event of FARM_EVENTS for a digimon of a farm. */

#include "types.h"

void startFarmEventTask(u16 slot, u16 event, s16 unk72, s32 unk8C);
void freeFarmEventNumberTask(s32 taskId);
void tickFarmEventNumberTask(void);
void tickFarmEventMenuTask(void);

extern const struct FarmEventData FARM_EVENTS[51];

#endif /* FARM_EVENTS_H */
