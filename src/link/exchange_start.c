#include "link/exchange_start.h"
#include "engine/bg/bg_load.h"
#include "engine/data.h"
#include "engine/debug/debug_print.h"
#include "engine/libs.h"
#include "engine/system/display.h"
#include "engine/system/system.h"
#include "engine/text/text_args.h"
#include "link/exchange.h"
#include "link/exchange_programs.h"
#include "link/link_session.h"
#include "link/training_menu.h"
#include "link/wifi.h"
#include "link/wifi_friend_roster_data.h"

/* Draws one row of the exchange's list of Wi-Fi friends, at index, and
 * records in state which drawing of it is up. */
void drawExchangeFriendRow(struct LinkSession *session, s32 index, s32 *state) {
    s16 positions[4];
    u8 *data;
    u8 *row;
    s32 bit;
    s16 x;
    s32 y;
    u16 *text;

    positions[0] = session->work->unk17A[0];
    positions[1] = session->work->unk17A[1];
    positions[2] = session->work->unk17A[2];
    positions[3] = session->work->unk17A[3];
    if (hasScannedParent(index) != 0) {
        data = (u8 *) getScannedParentBeacon(index);
        row  = data + 4;
        bit  = 1 << index;
        session->unk48 |= bit;
        if (*(s32 *) data == session->kind) {
            *(u16 *) (row + 0xA) = 0xFFFF;
            if (isShortTextTerminated((u16 *) row) != 0 && *(u64 *) (row + 0x2C) <= 0xE8D4A50FFF) {
                if (*state != 0) {
                    *state = 0;
                    y      = index * 2 + 7;
                    clearMainBgArea(4, (s16) y, 0x18, 2);
                    x = positions[index];
                    drawMainBgTextWithFlags(4, (s16) y, (u16 *) row, 2, (u16) x, 0);
                    text = (u16 *) allocVramTransferData(0x1A);
                    formatNumber64(*(u64 *) (row + 0x2C), 0xC, text, 1);
                    drawMainBgText(0xC, (s32) (s16) y, text, 2, (u16) (x + 0xA));
                }
            } else {
                session->unk48 &= ~bit;
                if (*state != 1) {
                    *state = 1;
                    y      = index * 2 + 7;
                    clearMainBgArea(4, (s16) y, 0x18, 2);
                    x = positions[index];
                    drawMainBgText(4, (s16) y, data_02116968, 2, (u16) x);
                    drawMainBgText(0xC, (s32) (s16) y, data_02116968, 2, (u16) (x + 0xA));
                }
            }
        } else {
            session->unk48 &= ~bit;
            if (*state != 2) {
                *state = 2;
                y      = index * 2 + 7;
                clearMainBgArea(4, (s16) y, 0x18, 2);
                x = positions[index];
                drawMainBgText(4, (s16) y, data_0211695c, 2, (u16) x);
                drawMainBgText(0xC, (s32) (s16) y, data_02116984, 2, (u16) (x + 0xA));
            }
        }
    } else {
        session->unk48 &= ~(1 << index);
        if (*state != 3) {
            *state = 3;
            y      = index * 2 + 7;
            clearMainBgArea(4, (s16) y, 0x18, 2);
            x = positions[index];
            drawMainBgText(4, (s16) y, data_0211695c, 2, (u16) x);
            drawMainBgText(0xC, (s32) (s16) y, data_02116984, 2, (u16) (x + 0xA));
        }
    }
}

/* Finds the partner's friend index in the Wi-Fi roster: the index whose
 * friend data matches friendData, or data_021b77dc over Wi-Fi. */
s32 findPartnerFriendIndex(struct WifiData *wifi, s32 unk1, s32 unk2, s32 friendData) {
    s32 i;

    if (DWC_CheckFriendKey() == 0) {
        for (i = 0; i < 16; i++) {
            if (DWC_IsValidFriendData(wifi->friends[i]) != 0 && DWC_IsEqualFriendData(friendData, wifi->friends[i]) != 0) {
                return i;
            }
        }
        return -1;
    }
    DWC_CreateFriendKeyToken(data_021b77dc, unk1, unk2);
    for (i = 0; i < 16; i++) {
        if (DWC_IsValidFriendData(wifi->friends[i]) != 0 && DWC_IsEqualFriendData(data_021b77dc, wifi->friends[i]) != 0) {
            return i;
        }
    }
    return -1;
}

/* Copies the partner's row of data_021db718 to dest, if findPartnerFriendIndex finds
 * it. */
void copyExchangePartnerRow(struct WifiData *wifi, s32 unk1, s32 unk2, s32 friendData, void *dest) {
    s32 index;

    index = findPartnerFriendIndex(wifi, unk1, unk2, friendData);
    if (index != -1) {
        MI_CpuCopy8(dest, data_021db718[index], sizeof(data_021db718[0]));
    }
}

/* Resets the exchange's globals. */
void resetExchangeGlobals(void) {
    EXCHANGE_TASK_ID = -1;
    EXCHANGE_ACTIVE  = 0;
}

/* Starts the trade exchange: makes its task, allocates its blocks and sets up
 * its state. */
void startTradeExchange(void) {
    struct Exchange *exchange;
    u8 *block;

    closeDebugPrint();
    stopDebugPrint();
    exchange             = (struct Exchange *) createTask(runExchange, 0x11A);
    exchange->task.onEnd = onExchangeEnd;
    EXCHANGE_TASK_ID     = getTaskId(exchange);
    EXCHANGE_ACTIVE      = (s32) exchange;
    exchange->work       = heapAlloc(sizeof(struct ExchangeWork), 4);
    memset(exchange->work, 0, sizeof(struct ExchangeWork));
    exchange->work->panels.nameSprites[0]  = -1;
    exchange->work->panels.nameSprites[1]  = -1;
    exchange->work->panels.levelSprites[0] = -1;
    exchange->work->panels.levelSprites[1] = -1;
    exchange->work->panels.actors[0]       = -1;
    exchange->work->panels.actors[1]       = -1;
    exchange->unk20                        = heapAlloc(4, 4);
    block                                  = exchange->unk20;
    block[0]                               = 0;
    block[1]                               = 0;
    block[2]                               = 0;
    block[3]                               = 0;
    exchange->unk24                        = heapAlloc(4, 4);
    block                                  = (u8 *) exchange->unk24;
    block[0]                               = 0;
    block[1]                               = 0;
    block[2]                               = 0;
    block[3]                               = 0;
    exchange->unk28                        = heapAlloc(sizeof(struct Digimon), 4);
    memset(exchange->unk28, 0, sizeof(struct Digimon));
    ((struct Digimon *) exchange->unk28)->species = -1;
    exchange->unk2C                               = heapAlloc(sizeof(struct Digimon), 4);
    memset(exchange->unk2C, -1, sizeof(struct Digimon));
    ((struct Digimon *) exchange->unk2C)->species = -1;
    exchange->unk30                               = exchange->unk2C;
    exchange->unk34                               = heapAlloc(sizeof(struct Digimon), 4);
    memset(exchange->unk34, 0, sizeof(struct Digimon));
    ((struct Digimon *) exchange->unk34)->species = -1;
    exchange->unk38                               = heapAlloc(sizeof(struct Digimon), 4);
    memset(exchange->unk38, 0, sizeof(struct Digimon));
    ((struct Digimon *) exchange->unk38)->species = -1;
    exchange->unk4C                               = heapAlloc(4, 4);
    block                                         = (u8 *) exchange->unk4C;
    block[0]                                      = 0;
    block[1]                                      = 0;
    block[2]                                      = 0;
    block[3]                                      = 0;
    exchange->unk50                               = heapAlloc(4, 4);
    block                                         = (u8 *) exchange->unk50;
    block[0]                                      = 0;
    block[1]                                      = 0;
    block[2]                                      = 0;
    block[3]                                      = 0;
    exchange->unk54                               = heapAlloc(4, 4);
    block                                         = (u8 *) exchange->unk54;
    block[0]                                      = 0;
    block[1]                                      = 0;
    block[2]                                      = 0;
    block[3]                                      = 0;
    exchange->unk40                               = heapAlloc(0x7DC0, 4);
    memset(exchange->unk40, 0, 0x7DC0);
    exchange->state      = 0;
    exchange->wait       = 0;
    exchange->packetType = 0;
    exchange->unk48      = 0;
    exchange->unk44      = 0;
    exchange->fonts[0]   = -1;
    exchange->fonts[1]   = -1;
    exchange->fonts[2]   = -1;
    exchange->fonts[3]   = -1;
    exchange->unk6C[0]   = 0;
}
