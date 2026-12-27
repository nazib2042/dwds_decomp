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

s16 func_020b48a4(void);
s32 func_020b492c(s32 id, s32 flags);
s32 func_020b4be4(s32 id);
void clearAllDigimonFlags(s32 flags);
void func_020b4a58(s32 id, s32 flags);
void setAllDigimonFlags(s32 flags);
BOOL func_020b4b64(void);
void func_020b4b80(void);
struct Farm *getFarm(s32 slot);
void func_020b4e10(void);
s32 func_020b4e5c(s16 item);
#ifdef FARM_SCREEN_SOURCE
void func_020b4e64(s32 owner, s32 digimon, s16 item, u8 kind);
#else
void func_020b4e64(s32 owner, s32 digimon, s16 item, s8 kind);
#endif
void *getFarmText(s32 index);
void closeWindowAndClear(u8 *window);
void func_020b48b4(s32 id, s16 unk50);
s8 func_020b4cf8(struct Digimon *digimon);
void func_020b4f50(void);
void clearDigimonFlags(s32 id, s32 flags);
void setDigimonFlags(s32 id, s32 flags);
struct DigimonItem *getDigimonItem(s32 index);
s8 func_020b4c80(s32 id);
s32 func_020b4c34(s32 id);
void func_020b4cb4(s32 key);
struct Farm *getFarmById(s32 id);
void clearDigimonItems(void);
u8 *getFarmInOrder(s32 index);
void clearFarms(void);
void deleteFriend(struct WifiData *wifi, s32 index);
s32 func_020b4ab8(s32 id, s32 digimon, s32 flags);

extern s32 TEMP_FARM;
extern const s16 data_ov005_022950c0[28]; /* item ids given kind 2, -1 ended */

#endif /* FARM_FARM_GROUPS_H */
