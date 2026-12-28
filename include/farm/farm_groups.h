#ifndef FARM_FARM_GROUPS_H
#define FARM_FARM_GROUPS_H

/* The save's farms, their order and player goods, the Digimon flags and the farm text lookup. */

#include "engine/data.h"
#include "types.h"

extern s32 FARM_TEXTS[];
extern s16 data_021e5ca4;
extern struct DigimonItem data_021df9d0[8];
extern s16 data_02127644[][2];

struct Digimon;
struct DigimonItem;
struct Farm;
struct WifiData;

s16 getFarmCommandResult(void);
s32 pickRandomActiveFarmDigimonId(s32 id, s32 flags);
s32 countAvailableFarmDigimon(s32 id);
void clearAllDigimonFlags(s32 flags);
void clearFarmDigimonFlags(s32 id, s32 flags);
void setAllDigimonFlags(s32 flags);
BOOL isFarmTaskInactive(void);
void resetFarmDayState(void);
struct Farm *getFarm(s32 slot);
void setFarmDayOverFlag(void);
s32 isDigimonItemAllowed(s16 item);
#ifdef FARM_SCREEN_SOURCE
void addDigimonItem(s32 owner, s32 digimon, s16 item, u8 kind);
#else
void addDigimonItem(s32 owner, s32 digimon, s16 item, s8 kind);
#endif
void *getFarmText(s32 index);
void closeWindowAndClear(u8 *window);
void startFarmCommandTask(s32 id, s16 unk50);
s8 addDigimonToFreeFarm(struct Digimon *digimon);
void startFarmMenuScreen(void);
void clearDigimonFlags(s32 id, s32 flags);
void setDigimonFlags(s32 id, s32 flags);
struct DigimonItem *getDigimonItem(s32 index);
s8 getFarmDigimonCapacity(s32 id);
s32 countFarmDigimon(s32 id);
void lookupFarmErrorText(s32 key);
struct Farm *getFarmById(s32 id);
void clearDigimonItems(void);
u8 *getFarmInOrder(s32 index);
void clearFarms(void);
void deleteFriend(struct WifiData *wifi, s32 index);
s32 setFlagsOnOtherFarmDigimon(s32 id, s32 digimon, s32 flags);

extern s32 TEMP_FARM;
extern const s16 data_ov005_022950c0[28]; /* item ids given kind 2, -1 ended */

#endif /* FARM_FARM_GROUPS_H */
