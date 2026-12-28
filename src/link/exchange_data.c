#include "link/exchange_data.h"
#include "engine/data.h"
#include "engine/digimon/digimon_records.h"
#include "engine/libs.h"
#include "engine/save/progress.h"
#include "engine/save/save_data.h"
#include "engine/system/system.h"
#include "farm/farms.h"
#include "link/farm_visit.h"
#include "link/link_session.h"
#include "link/link_start.h"
#include "link/wifi_matching.h"

/* The link exchange task's update: connects to the other DS, sends the save
 * and waits for the link session to end. */
void tickLocalExchangeTask(void) {
    struct ExchangeTask *task;
    s32 result;

    task   = (struct ExchangeTask *) getCurrentTask();
    result = getLinkSessionResultCode();
    if (task->wait != 0) {
        task->wait--;
        return;
    }
    switch (task->state) {
        case 0:
            data_021da40c = (struct ExchangeData *) heapAlloc(sizeof(struct ExchangeData), 4);
            data_021da410 = heapAlloc(sizeof(struct ExchangeData), 4);
            packExchangeData(data_021da410);
            task->state = 0x1F4;
            break;
        case 0x1F4:
            startLinkSessionWithSavePrompt(2);
            setLinkSessionExchangeBuffers((s32) data_021da410, (s32) data_021da40c, 0x41AC);
            task->state++;
            break;
        case 0x1F5:
            if (result == 3) {
                clearLinkSessionResultCode();
                task->wait  = 4;
                task->state = 0x1FE;
                return;
            }
            if (result == 2) {
                clearLinkSessionResultCode();
                task->wait  = 4;
                task->state = 0x208;
                return;
            }
            if (isMatchingLinkSessionReady() != 0) {
                task->wait = 0x10;
                task->state++;
            }
            break;
        case 0x1F6:
            endLinkSession();
            task->state++;
            break;
        case 0x1F7:
            if (isLinkSessionEnded() != 0) {
                task->state = 0x258;
            }
            break;
        case 0x1FE:
            endLinkSession();
            task->state++;
            break;
        case 0x1FF:
            if (isLinkSessionEnded() != 0) {
                task->state = 0x2710;
            }
            break;
        case 0x208:
            endLinkSession();
            task->state++;
            break;
        case 0x209:
            if (isLinkSessionEnded() != 0) {
                task->state = 0x2710;
            }
            break;
        case 0x258:
            startOtherFarmVisit();
            task->state++;
            break;
        case 0x259:
            if (isFarmVisitRunning() == 0) {
                task->state = 0x2710;
            }
            break;
        case 0x2710:
            finishExchangeTask();
            break;
    }
}
/* The exchange task's update: packs and sends the save, waits for the
 * matching to end, then visits the other farm. */
void tickWifiExchangeTask(void) {
    struct ExchangeTask *task;
    s32 result;

    task   = (struct ExchangeTask *) getCurrentTask();
    result = getWifiMatchingResult();
    if (task->wait != 0) {
        task->wait--;
        return;
    }
    switch (task->state) {
        case 0:
            data_021da40c = (struct ExchangeData *) heapAlloc(sizeof(struct ExchangeData), 4);
            data_021da410 = heapAlloc(sizeof(struct ExchangeData), 4);
            packExchangeData(data_021da410);
            task->state = 0x1F4;
            break;
        case 0x1F4:
            startWifiMatching(data_021da410, data_021da40c, 0x41AC);
            task->state++;
            break;
        case 0x1F5:
            if (result == 3) {
                clearWifiMatchingResult();
                task->wait  = 4;
                task->state = 0x1FE;
                return;
            }
            if (result == 2) {
                clearWifiMatchingResult();
                task->wait  = 4;
                task->state = 0x208;
                return;
            }
            if (isWifiMatchingComplete() != 0) {
                task->state++;
            }
            break;
        case 0x1F6:
            if (isWifiMatchingEnded() != 0) {
                task->state++;
            }
            break;
        case 0x1F7:
            task->state = 0x258;
            break;
        case 0x1FE:
            task->state++;
            break;
        case 0x1FF:
            if (isWifiMatchingEnded() != 0) {
                task->state = 0x2710;
            }
            break;
        case 0x208:
            task->state++;
            break;
        case 0x209:
            if (isWifiMatchingEnded() != 0) {
                task->state = 0x2710;
            }
            break;
        case 0x258:
            startOtherFarmVisit();
            task->state++;
            break;
        case 0x259:
            if (isFarmVisitRunning() == 0) {
                task->state = 0x2710;
            }
            break;
        case 0x2710:
            finishExchangeTask();
            break;
    }
}

/* Returns whether no exchange task runs. */
u8 isExchangeTaskIdle(void) {
    u8 done;

    if (data_021da414 == 0) {
        done = TRUE;
    } else {
        done = FALSE;
    }
    return done;
}

/* Ends the exchange task and frees the other DS's data. */
void finishExchangeTask(void) {
    struct ExchangeTask *task;

    task = findTask(data_021da414);
    heapFree(data_021da40c);
    heapFree(data_021da410);
    endTask(task);
    data_021da414 = 0;
}

/* Packs the player's name, Digimon and farms for the other DS. The Digimon
 * sent get flag 0x20. */
void packExchangeData(struct ExchangeData *data) {
    s32 i;

    data->unk0 = 0;
    /* match depends on copying the name and the order of the farms through
     * their addresses cast to integers: copied as members, the two copies
     * come out with other registers. */
    *(struct PlayerName *) (s32) &data->playerName = PLAYER_NAME;
    memcpy(data->digimon, data_021db82c, sizeof(data->digimon));
    *(struct FarmOrder *) (s32) &data->farmOrder = *(struct FarmOrder *) (s32) FARM_ORDER;
    memcpy(data->farms, FARMS, sizeof(data->farms));
    memcpy(data->playerGoods, PLAYER_GOODS, sizeof(data->playerGoods));
    for (i = 0; i < 40; i++) {
        if (data->digimon[i].id != 0) {
            data->digimon[i].unk108 |= 0x20;
        }
    }
}

/* Counts a farm visit, up to 99. */
s16 incrementFarmVisits(void) {
    data_021e0af8.visits++;
    if (data_021e0af8.visits > 99) {
        data_021e0af8.visits = 99;
    }
    return data_021e0af8.visits;
}

/* Starts the visit of the other DS's farm (runFarmVisit) and counts it. */
void startOtherFarmVisit(void) {
    struct FarmVisit *visit;

    visit         = createTask(runFarmVisit, 0x113);
    visit->state  = 0;
    visit->wait   = 0;
    data_021da408 = getTaskId(visit);
    incrementFarmVisits();
}
