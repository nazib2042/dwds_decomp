#ifndef LINK_EXCHANGE_DATA_H
#define LINK_EXCHANGE_DATA_H

/* The wireless exchange: what two DS send each other to visit each other's
 * farm, and the tasks that send it. */

#include "engine/data.h"
#include "types.h"

extern s32 data_021da414;
extern void *data_021da410;

/* The order of the farms, which packExchangeData copies as a whole, a byte at a
 * time: slots of farms, -1 for none (struct SaveData's farmOrder). */
struct FarmOrder {
    /* 0x0 */ s8 slots[4];
};

/* What packExchangeData packs of the save for the other DS, 0x41AC bytes. The
 * other's copy is at data_021da40c during a visit. */
struct ExchangeData {
    /* 0x0000 */ s16 unk0;
    /* 0x0002 */ struct PlayerName playerName;
    /* 0x000E */ u8 unkE[2];
    /* 0x0010 */ struct Digimon digimon[40];
    /* 0x3C10 */ struct FarmOrder farmOrder;
    /* 0x3C14 */ struct Farm farms[4];
    /* 0x3DC4 */ struct FarmGoods playerGoods[50];
};

/* The task of an exchange (tickWifiExchangeTask, tickLocalExchangeTask). */
struct ExchangeTask {
    /* 0x00 */ struct Task task;
    /* 0x1C */ s16 state;
    /* 0x1E */ s16 wait;
};

s16 incrementFarmVisits(void);
u8 isExchangeTaskIdle(void);
void startOtherFarmVisit(void);
void finishExchangeTask(void);
void tickWifiExchangeTask(void);
void tickLocalExchangeTask(void);
void packExchangeData(struct ExchangeData *data);

#endif /* LINK_EXCHANGE_DATA_H */
