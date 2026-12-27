#include "link/exchange_flow.h"
#include "engine/data.h"
#include "engine/digimon/game_data.h"
#include "engine/input/touch.h"
#include "engine/libs.h"
#include "engine/save/save_data.h"
#include "engine/system/system.h"
#include "engine/text/text_args.h"
#include "engine/ui/digimon_list.h"
#include "engine/window/message_box.h"
#include "farm/panel_digimon.h"
#include "farm/panel_pages.h"
#include "link/exchange_panels_task.h"
#include "link/link_session.h"
#include "link/link_transfer.h"

/* Steps the exchange's trade selection state: sends the chosen Digimon to
 * the partner and checks that it can be traded. */
void func_020674bc(struct Exchange *exchange, s32 unk) {
    s32 chosen;
    u16 reason;

    switch (exchange->subState) {
        case 0:
            func_02030f18(exchange->unk2C, 0, sizeof(struct Digimon));
            ((struct Digimon *) exchange->unk2C)->species = -1;
            if (isLinkTransferBusy() != 0) {
                return;
            }
            startLinkTransfer((s32) exchange->unk30, sizeof(struct Digimon), 3);
            exchange->subState++;
            return;
        case 1:
            if (unk == 3) {
                func_02071b4c();
                exchange->subState = 9999;
                return;
            }
            ((s16 *) exchange->unk54)[0] = getDigimonListCursor();
            ((s16 *) exchange->unk54)[1] = func_020adb8c();
            chosen                       = getChosenDigimon();
            if (chosen == 0) {
                return;
            }
            switch (chosen) {
                case -1:
                    exchange->subState = 0x14;
                    return;
                default:
                    exchange->unk48    = chosen;
                    exchange->subState = 0xA;
                    return;
            }
        case 10:
            closeDigimonList();
            func_ov005_0227fd00();
            exchange->subState++;
            return;
        case 11:
            reason = (u16) getTradeBlockReason((s32) getDigimon(exchange->unk48));
            switch (reason + 1) {
                case 1:
                    exchange->state++;
                    return;
                case 2:
                    exchange->state++;
                    return;
                case 3:
                    openFarmMessage(0x9E, 1, 0xA, 8, 0xA, 2);
                    exchange->subState++;
                    return;
                case 4:
                    openFarmMessage(0x9F, 1, 0xA, 8, 0xA, 2);
                    exchange->subState++;
                    return;
                case 5:
                    openFarmMessage(0xA0, 1, 0xA, 8, 0xA, 2);
                    exchange->subState++;
                    return;
                case 6:
                    openFarmMessage(0xA1, 1, 0xA, 8, 0xA, 2);
                    exchange->subState++;
                    return;
            }
            break;
        case 12:
            if ((getPadPressed() & 1) == 0 && getTouchPressed() == 0) {
                return;
            }
            func_020ac6f8();
            exchange->state += 3;
            exchange->wait = 0;
            return;
        case 20:
            func_ov005_0227fd00();
            exchange->subState++;
            return;
        case 21:
            openFarmMessage(0x7F, 1, 0xA, 8, 0xA, 0);
            exchange->subState++;
            return;
        case 22:
            if (unk == 3) {
                func_02071b4c();
                exchange->subState = 9999;
                return;
            }
            switch (func_020ac6b8()) {
                case 0:
                    func_020ac6f8();
                    exchange->state += 2;
                    exchange->wait = 0;
                    return;
                case 1:
                    func_020ac6f8();
                    exchange->state += 3;
                    exchange->wait = 0;
                    return;
            }
            return;
        case 9999:
            closeDigimonList();
            func_ov005_0227fd00();
            func_020ac6f8();
            exchange->state += 9;
            break;
    }
}

/* Steps the exchange's second selection state: sends the chosen Digimon and
 * shows the trade restriction's messages. */
void func_020670bc(struct Exchange *exchange, s32 unk) {
    s32 chosen;
    u16 reason;

    switch (exchange->subState) {
        case 0:
            func_02030f18(exchange->unk2C, 0, sizeof(struct Digimon));
            ((struct Digimon *) exchange->unk2C)->species = -1;
            if (isLinkTransferBusy() != 0) {
                return;
            }
            startLinkTransfer((s32) exchange->unk30, sizeof(struct Digimon), 3);
            exchange->subState++;
            return;
        case 1:
            if (unk == 3) {
                func_02071b4c();
                exchange->subState = 9999;
                return;
            }
            ((s16 *) exchange->unk54)[0] = getDigimonListCursor();
            ((s16 *) exchange->unk54)[1] = func_020adb8c();
            chosen                       = getChosenDigimon();
            if (chosen == 0) {
                return;
            }
            switch (chosen) {
                case -1:
                    exchange->subState = 0x14;
                    return;
                default:
                    exchange->unk48    = chosen;
                    exchange->subState = 0xA;
                    return;
            }
        case 10:
            closeDigimonList();
            func_ov005_0227fd00();
            exchange->subState++;
            return;
        case 11:
            reason = (u16) getTradeBlockReason((s32) getDigimon(exchange->unk48));
            switch (reason + 1) {
                case 1:
                    exchange->state++;
                    return;
                case 2:
                    exchange->state++;
                    return;
                case 3:
                    openFarmMessage(0xA3, 1, 0xA, 8, 0xA, 2);
                    exchange->subState++;
                    return;
                case 4:
                    openFarmMessage(0xA4, 1, 0xA, 8, 0xA, 2);
                    exchange->subState++;
                    return;
                case 5:
                    openFarmMessage(0xA5, 1, 0xA, 8, 0xA, 2);
                    exchange->subState++;
                    return;
                case 6:
                    openFarmMessage(0xA6, 1, 0xA, 8, 0xA, 2);
                    exchange->subState++;
                    return;
            }
            break;
        case 12:
            if ((getPadPressed() & 1) == 0 && getTouchPressed() == 0) {
                return;
            }
            func_020ac6f8();
            exchange->state += 3;
            exchange->wait = 0;
            return;
        case 20:
            func_ov005_0227fd00();
            exchange->subState++;
            return;
        case 21:
            openFarmMessage(0x89, 1, 0xA, 8, 0xA, 0);
            exchange->subState++;
            return;
        case 22:
            if (unk == 3) {
                func_02071b4c();
                exchange->subState = 9999;
                return;
            }
            switch (func_020ac6b8()) {
                case 0:
                    func_020ac6f8();
                    exchange->state += 2;
                    exchange->wait = 0;
                    return;
                case 1:
                    func_020ac6f8();
                    exchange->state += 3;
                    exchange->wait = 0;
                    return;
            }
            return;
        case 9999:
            closeDigimonList();
            func_ov005_0227fd00();
            func_020ac6f8();
            exchange->state += 9;
            break;
    }
}

/* Steps the exchange's training selection state: sends the chosen Digimon
 * and checks the training identity. */
void func_02066d94(struct Exchange *exchange, s32 unk) {
    struct Digimon *digimon;
    s32 chosen;

    switch (exchange->subState) {
        case 0:
            func_02030f18(exchange->unk2C, 0, sizeof(struct Digimon));
            ((struct Digimon *) exchange->unk2C)->species = -1;
            if (isLinkTransferBusy() != 0) {
                return;
            }
            startLinkTransfer((s32) exchange->unk30, sizeof(struct Digimon), 3);
            exchange->subState++;
            return;
        case 1:
            if (unk == 3) {
                func_02071b4c();
                exchange->subState = 9999;
                return;
            }
            ((s16 *) exchange->unk54)[0] = getDigimonListCursor();
            ((s16 *) exchange->unk54)[1] = func_020adb8c();
            chosen                       = getChosenDigimon();
            if (chosen == 0) {
                return;
            }
            switch (chosen) {
                case -1:
                    exchange->subState = 0x14;
                    return;
                default:
                    exchange->unk48    = chosen;
                    exchange->subState = 0xA;
                    return;
            }
        case 10:
            closeDigimonList();
            func_ov005_0227fd00();
            exchange->subState++;
            return;
        case 11:
            digimon = (struct Digimon *) getDigimon(exchange->unk48);
            if (digimon->unk10C == func_020719e0()) {
                exchange->state++;
                return;
            }
            openFarmMessage(0x9C, 1, 0xA, 8, 0xA, 2);
            exchange->subState++;
            return;
        case 12:
            if ((getPadPressed() & 1) == 0 && getTouchPressed() == 0) {
                return;
            }
            func_020ac6f8();
            exchange->state += 3;
            exchange->wait = 0;
            return;
        case 20:
            func_ov005_0227fd00();
            exchange->subState++;
            return;
        case 21:
            openFarmMessage(0x89, 1, 0xA, 8, 0xA, 0);
            exchange->subState++;
            return;
        case 22:
            if (unk == 3) {
                func_02071b4c();
                exchange->subState = 9999;
                return;
            }
            switch (func_020ac6b8()) {
                case 0:
                    func_020ac6f8();
                    exchange->state += 2;
                    exchange->wait = 0;
                    return;
                case 1:
                    func_020ac6f8();
                    exchange->state += 3;
                    exchange->wait = 0;
                    return;
            }
            return;
        case 9999:
            closeDigimonList();
            func_ov005_0227fd00();
            func_020ac6f8();
            exchange->state += 9;
            break;
    }
}

/* Steps the exchange's first transfer state: shows the chosen Digimon's panel
 * and swaps its data across the link. */
void func_02066794(struct Exchange *exchange, s32 unk) {
    struct Digimon *digimon;

    switch (exchange->subState) {
        case 0:
            digimon = (struct Digimon *) getDigimon(exchange->unk48);
            func_02030f78(exchange->unk2C, digimon, sizeof(struct Digimon));
            ((struct Digimon *) exchange->unk2C)->id     = 0;
            ((struct Digimon *) exchange->unk2C)->homeId = digimon->id;
            func_0206872c(exchange);
            openDigimonPanel(exchange->unk2C, 10, 0);
            exchange->subState++;
            break;
        case 1:
            if (isLinkTransferBusy() != 0) {
                return;
            }
            startLinkTransfer((s32) exchange->unk30, sizeof(struct Digimon), 3);
            exchange->subState = 10;
            break;
        case 10:
            if (unk != 3) {
                return;
            }
            func_02068638(exchange);
            func_02071b4c();
            exchange->subState = 9999;
            break;
        case 11:
            exchange->subState = 0x14;
            break;
        case 12:
            func_ov005_0227fd00();
            exchange->subState = 0x1E;
            break;
        case 20:
            func_ov005_0227fd00();
            exchange->subState++;
            break;
        case 21:
            setTextArg(0, ((struct Digimon *) exchange->unk30)->name);
            setTextArg(1, ((struct Digimon *) exchange->unk28)->name);
            openFarmMessage(0x78, 1, 0xA, 8, 0xA, 0);
            exchange->subState++;
            break;
        case 22:
            if (unk == 3) {
                func_02071b4c();
                exchange->subState = 9999;
                break;
            }
            if (exchange->packetType != 0 && exchange->packetType != 2) {
                func_020ac6f8();
                exchange->subState = 0;
            }
            switch (func_020ac6b8()) {
                case 0:
                    func_020ac6f8();
                    exchange->subState = 0x32;
                    return;
                case 1:
                    func_020ac6f8();
                    exchange->subState = 0;
                    return;
            }
            break;
        case 30:
            exchange->state++;
            break;
        case 50:
            openFarmMessage(0x79, 1, 0xA, 8, 0xA, 2);
            exchange->subState++;
            break;
        case 51:
            if (unk == 3) {
                func_02071b4c();
                exchange->subState = 9999;
                break;
            }
            *(s32 *) exchange->unk24 = 1;
            if (!isLinkTransferBusy()) {
                startLinkTransfer((s32) exchange->unk24, 4, 2);
            }
            if (*(s32 *) exchange->unk20 == 1) {
                openFarmMessage(0x95, 1, 0xA, 8, 0xA, 2);
                exchange->subState++;
                exchange->wait = 0;
            }
            if (exchange->packetType == 0 || exchange->packetType == 2) {
                if ((getPadPressed() & 2) == 0) {
                    return;
                }
            }
            func_020ac6f8();
            exchange->subState = 0x5A;
            break;
        case 52:
            *(s32 *) exchange->unk24 = 1;
            if (!isLinkTransferBusy()) {
                startLinkTransfer((s32) exchange->unk24, 4, 2);
            }
            if (exchange->wait++ > 0xA) {
                exchange->subState = 0x3C;
                exchange->wait     = 0;
            }
            break;
        case 60:
            if (unk == 3) {
                func_02071b4c();
                exchange->subState = 9999;
                break;
            }
            *(s32 *) exchange->unk24 = 2;
            if (!isLinkTransferBusy()) {
                startLinkTransfer((s32) exchange->unk24, 4, 2);
            }
            if (*(s32 *) exchange->unk20 == 2) {
                exchange->subState = 0x46;
                return;
            }
            if (*(s32 *) exchange->unk20 == 1) {
                if (exchange->wait++ >= 0x1E) {
                    exchange->subState = 0x5A;
                    exchange->wait     = 0;
                }
                return;
            }
            exchange->subState = 0x5A;
            break;
        case 70:
            if (unk == 3) {
                func_02071b4c();
                exchange->subState = 9999;
                break;
            }
            func_02068bd8((struct Digimon *) getDigimon(exchange->unk48), exchange->unk28);
            exchange->state += 2;
            exchange->wait     = 0;
            exchange->subState = 0;
            break;
        case 90:
            openFarmMessage(0x7A, 1, 0xA, 8, 0xA, 2);
            exchange->subState++;
            break;
        case 91:
            if (unk == 3) {
                func_02071b4c();
                exchange->subState = 9999;
                break;
            }
            if ((getPadPressed() & 1) == 0 && getTouchPressed() == 0) {
                return;
            }
            func_020ac6f8();
            exchange->subState++;
            break;
        case 92:
            exchange->subState = 0;
            break;
        case 9999:
            func_ov005_0227fd00();
            func_020ac6f8();
            exchange->state += 9;
            break;
    }
}

/* Steps the exchange's second transfer state: receives the partner's Digimon
 * for training. */
void func_020661c4(struct Exchange *exchange, s32 unk) {
    struct Digimon *digimon;

    switch (exchange->subState) {
        case 0:
            digimon = (struct Digimon *) getDigimon(exchange->unk48);
            func_02030f78(exchange->unk2C, digimon, sizeof(struct Digimon));
            ((struct Digimon *) exchange->unk2C)->id     = 0;
            ((struct Digimon *) exchange->unk2C)->homeId = digimon->id;
            func_0206872c(exchange);
            openDigimonPanel(exchange->unk2C, 10, 0);
            exchange->subState++;
            break;
        case 1:
            if (isLinkTransferBusy() != 0) {
                return;
            }
            startLinkTransfer((s32) exchange->unk30, sizeof(struct Digimon), 3);
            exchange->subState = 10;
            break;
        case 10:
            if (unk != 3) {
                return;
            }
            func_02068638(exchange);
            func_02071b4c();
            exchange->subState = 9999;
            break;
        case 11:
            exchange->subState = 0x14;
            break;
        case 12:
            func_ov005_0227fd00();
            exchange->subState = 0x1E;
            break;
        case 20:
            func_ov005_0227fd00();
            exchange->subState++;
            break;
        case 21:
            setTextArg(0, ((struct Digimon *) exchange->unk30)->name);
            openFarmMessage(0x82, 1, 0xA, 8, 0xA, 0);
            exchange->subState++;
            break;
        case 22:
            if (unk == 3) {
                func_02071b4c();
                exchange->subState = 9999;
                break;
            }
            switch (func_020ac6b8()) {
                case 0:
                    func_020ac6f8();
                    exchange->subState = 0x32;
                    return;
                case 1:
                    func_020ac6f8();
                    exchange->subState = 0;
                    return;
            }
            break;
        case 30:
            exchange->state++;
            break;
        case 50:
            openFarmMessage(0x83, 1, 0xA, 8, 0xA, 2);
            exchange->subState++;
            break;
        case 51:
            if (unk == 3) {
                func_02071b4c();
                exchange->subState = 9999;
                break;
            }
            *(s32 *) exchange->unk24 = 1;
            if (!isLinkTransferBusy()) {
                startLinkTransfer((s32) exchange->unk24, 4, 2);
            }
            if (*(s32 *) exchange->unk20 == 1) {
                openFarmMessage(0x95, 1, 0xA, 8, 0xA, 2);
                exchange->subState++;
                exchange->wait = 0;
            }
            if (exchange->packetType == 0 || exchange->packetType == 2) {
                if ((getPadPressed() & 2) == 0) {
                    return;
                }
            }
            func_020ac6f8();
            exchange->subState = 0x5A;
            break;
        case 52:
            *(s32 *) exchange->unk24 = 1;
            if (!isLinkTransferBusy()) {
                startLinkTransfer((s32) exchange->unk24, 4, 2);
            }
            if (exchange->wait++ > 0xA) {
                exchange->subState = 0x3C;
                exchange->wait     = 0;
            }
            break;
        case 60:
            if (unk == 3) {
                func_02071b4c();
                exchange->subState = 9999;
                break;
            }
            *(s32 *) exchange->unk24 = 2;
            if (!isLinkTransferBusy()) {
                startLinkTransfer((s32) exchange->unk24, 4, 2);
            }
            if (*(s32 *) exchange->unk20 == 2) {
                exchange->subState = 0x46;
                return;
            }
            if (*(s32 *) exchange->unk20 == 1) {
                if (exchange->wait++ >= 0x1E) {
                    exchange->subState = 0x5A;
                    exchange->wait     = 0;
                }
                return;
            }
            exchange->subState = 0x5A;
            break;
        case 70:
            if (unk == 3) {
                func_02071b4c();
                exchange->subState = 9999;
                break;
            }
            receiveTrainingGuest((struct Digimon *) getDigimon(exchange->unk48), (struct Digimon *) exchange->unk28);
            exchange->state += 2;
            exchange->wait     = 0;
            exchange->subState = 0;
            break;
        case 90:
            openFarmMessage(0x84, 1, 0xA, 8, 0xA, 2);
            exchange->subState++;
            break;
        case 91:
            if (unk == 3) {
                func_02071b4c();
                exchange->subState = 9999;
                break;
            }
            if ((getPadPressed() & 1) == 0 && getTouchPressed() == 0) {
                return;
            }
            func_020ac6f8();
            exchange->subState++;
            break;
        case 92:
            exchange->subState = 0;
            break;
        case 9999:
            func_ov005_0227fd00();
            func_020ac6f8();
            exchange->state += 9;
            break;
    }
}

/* Steps the exchange's third transfer state: takes back the trained Digimon
 * and sends the partner's own back. */
void func_02065bac(struct Exchange *exchange, s32 unk) {
    switch (exchange->subState) {
        case 0:
            func_02030f78(exchange->unk2C, getDigimon(exchange->unk48), sizeof(struct Digimon));
            ((struct Digimon *) exchange->unk2C)->id = 0;
            func_0206872c(exchange);
            func_ov005_02280d24(exchange->unk48, 10, 0);
            exchange->subState++;
            break;
        case 1:
            if (isLinkTransferBusy() != 0) {
                return;
            }
            startLinkTransfer((s32) exchange->unk30, sizeof(struct Digimon), 3);
            exchange->subState = 10;
            break;
        case 10:
            if (unk != 3) {
                return;
            }
            func_02068638(exchange);
            func_02071b4c();
            exchange->subState = 9999;
            break;
        case 11:
            func_02068638(exchange);
            exchange->subState = 0x14;
            break;
        case 12:
            func_02068638(exchange);
            exchange->subState = 0x1E;
            break;
        case 20:
            func_ov005_0227fd00();
            exchange->subState++;
            break;
        case 21:
            setTextArg(0, ((struct Digimon *) exchange->unk30)->name);
            setTextArg(1, func_0207198c());
            openFarmMessage(0x8B, 1, 0xA, 8, 0xA, 0);
            exchange->subState++;
            break;
        case 22:
            if (unk == 3) {
                func_02071b4c();
                exchange->subState = 9999;
                break;
            }
            switch (func_020ac6b8()) {
                case 0:
                    func_020ac6f8();
                    exchange->subState = 0x32;
                    return;
                case 1:
                    func_020ac6f8();
                    exchange->subState = 0;
                    return;
            }
            break;
        case 30:
            exchange->state++;
            break;
        case 50:
            openFarmMessage(0x79, 1, 0xA, 8, 0xA, 2);
            exchange->subState++;
            break;
        case 51:
            if (unk == 3) {
                func_02071b4c();
                exchange->subState = 9999;
                break;
            }
            *(s32 *) exchange->unk24 = 1;
            if (!isLinkTransferBusy()) {
                startLinkTransfer((s32) exchange->unk24, 4, 2);
            }
            if (*(s32 *) exchange->unk20 == 1) {
                openFarmMessage(0x95, 1, 0xA, 8, 0xA, 2);
                exchange->subState++;
                exchange->wait = 0;
            }
            if (exchange->packetType == 0 || exchange->packetType == 2) {
                if ((getPadPressed() & 2) == 0) {
                    return;
                }
            }
            func_020ac6f8();
            exchange->subState = 0x5A;
            break;
        case 52:
            *(s32 *) exchange->unk24 = 1;
            if (!isLinkTransferBusy()) {
                startLinkTransfer((s32) exchange->unk24, 4, 2);
            }
            if (exchange->wait++ > 0xA) {
                exchange->subState = 0x3C;
                exchange->wait     = 0;
            }
            break;
        case 60:
            if (unk == 3) {
                func_02071b4c();
                exchange->subState = 9999;
                break;
            }
            *(s32 *) exchange->unk24 = 2;
            if (!isLinkTransferBusy()) {
                startLinkTransfer((s32) exchange->unk24, 4, 2);
            }
            if (*(s32 *) exchange->unk20 == 2) {
                exchange->subState = 0x46;
                return;
            }
            if (*(s32 *) exchange->unk20 == 1) {
                if (exchange->wait++ >= 0x1E) {
                    exchange->subState = 0x5A;
                    exchange->wait     = 0;
                }
                return;
            }
            exchange->subState = 0x5A;
            break;
        case 70:
            if (unk == 3) {
                func_02071b4c();
                exchange->subState = 9999;
                break;
            }
            func_02030f78(exchange->unk34, getDigimon(((struct Digimon *) exchange->unk28)->homeId), sizeof(struct Digimon));
            ((struct Digimon *) exchange->unk34)->id = 0;
            func_02030f78(exchange->unk38, exchange->unk28, sizeof(struct Digimon));
            ((struct Digimon *) exchange->unk38)->id = 0;
            receiveTrainedDigimon((struct Digimon *) getDigimon(exchange->unk48), (struct Digimon *) exchange->unk28);
            exchange->state += 2;
            exchange->wait     = 0;
            exchange->subState = 0;
            break;
        case 90:
            openFarmMessage(0x7A, 1, 0xA, 8, 0xA, 2);
            exchange->subState++;
            break;
        case 91:
            if (unk == 3) {
                func_02071b4c();
                exchange->subState = 9999;
                break;
            }
            if ((getPadPressed() & 1) == 0 && getTouchPressed() == 0) {
                return;
            }
            func_020ac6f8();
            exchange->subState++;
            break;
        case 92:
            exchange->subState = 0;
            break;
        case 9999:
            func_ov005_0227fd00();
            func_020ac6f8();
            exchange->state += 9;
            break;
    }
}

/* Steps the exchange's saving and ending state: swaps the final packets,
 * saves the exchange and copies its save block back into the game's save. */
void func_02065220(struct Exchange *exchange, s32 unk) {
    u16 *name;

    switch (exchange->subState) {
        case 0:
            *(s32 *) exchange->unk24 = 3;
            if (!isLinkTransferBusy()) {
                startLinkTransfer((s32) exchange->unk24, 4, 2);
            }
            if (*(s32 *) exchange->unk20 == 3) {
                exchange->subState++;
                exchange->wait = 0;
            }
            if (exchange->packetType != 0 && exchange->packetType != 2) {
                func_020ac6f8();
                exchange->subState = 0x46;
            }
            if (unk != 3) {
                return;
            }
            func_020ac6f8();
            exchange->subState = 0x46;
            return;
        case 1:
            *(s32 *) exchange->unk24 = 3;
            if (!isLinkTransferBusy()) {
                startLinkTransfer((s32) exchange->unk24, 4, 2);
            }
            if (exchange->wait++ > 0xA) {
                exchange->subState = 0xA;
                exchange->wait     = 0;
            }
            return;
        case 10:
            *(s32 *) exchange->unk24 = 3;
            if (!isLinkTransferBusy()) {
                startLinkTransfer((s32) exchange->unk24, 4, 2);
            }
            runSaveWriter();
            func_0206267c();
            exchange->subState++;
            return;
        case 11:
            *(s32 *) exchange->unk24 = 3;
            if (!isLinkTransferBusy()) {
                startLinkTransfer((s32) exchange->unk24, 4, 2);
            }
            if (runSaveWriter() != 1) {
                exchange->subState = 0x50;
                return;
            }
            if (isSaveWriterIdle() != 0) {
                exchange->subState++;
            }
            return;
        case 12:
            *(s32 *) exchange->unk24 = 3;
            if (!isLinkTransferBusy()) {
                startLinkTransfer((s32) exchange->unk24, 4, 2);
            }
            exchange->subState = 0x14;
            return;
        case 20:
            *(s32 *) exchange->unk24 = 4;
            if (!isLinkTransferBusy()) {
                startLinkTransfer((s32) exchange->unk24, 4, 2);
            }
            if (*(s32 *) exchange->unk20 == 4) {
                exchange->subState = 0x1E;
                exchange->wait     = 0;
                return;
            }
            if (*(s32 *) exchange->unk20 == 3) {
                if (exchange->wait++ >= 0x12C) {
                    exchange->subState = 0x5A;
                    exchange->wait     = 0;
                }
                return;
            }
            exchange->subState = 0x5A;
            return;
        case 30:
            *(s32 *) exchange->unk24 = 4;
            if (!isLinkTransferBusy()) {
                startLinkTransfer((s32) exchange->unk24, 4, 2);
            }
            if (exchange->wait++ < 0xA) {
                return;
            }
            exchange->subState++;
            exchange->wait = 0;
            return;
        case 31:
            func_020ac6f8();
            exchange->subState++;
            return;
        case 32:
            switch (exchange->unk6C[0]) {
                case 1:
                    openFarmMessage(0x7C, 1, 0xA, 8, 0xA, 2);
                    break;
                case 2:
                    setTextArg(0, ((struct Digimon *) exchange->unk30)->name);
                    setTextArg(1, func_0207198c());
                    openFarmMessage(0x86, 1, 0xA, 8, 0xA, 2);
                    break;
                case 3:
                    setTextArg(0, ((struct Digimon *) exchange->unk28)->name);
                    openFarmMessage(0x8F, 1, 0xA, 8, 0xA, 2);
                    break;
            }
            exchange->subState++;
            exchange->wait = 0;
            return;
        case 33:
            if (exchange->wait++ < 0x78) {
                return;
            }
            func_020ac6f8();
            exchange->subState++;
            exchange->wait = 0;
            return;
        case 34:
            exchange->state++;
            return;
        case 70:
            switch (exchange->unk6C[0]) {
                case 1:
                    openFarmMessage(0x80, 1, 0xA, 8, 0xA, 2);
                    break;
                case 2:
                    name = (u16 *) ((struct Digimon *) getDigimon(exchange->unk48))->name;
                    setTextArg(0, name);
                    openFarmMessage(0x8A, 1, 0xA, 8, 0xA, 2);
                    break;
                case 3:
                    name = (u16 *) ((struct Digimon *) getDigimon(exchange->unk48))->name;
                    setTextArg(0, name);
                    openFarmMessage(0x8A, 1, 0xA, 8, 0xA, 2);
                    break;
            }
            if (unk == 3) {
                func_02071b4c();
            }
            exchange->subState++;
            return;
        case 71:
            endLinkSession();
            exchange->subState++;
            return;
        case 72:
            if (isLinkSessionEnded() == 0) {
                return;
            }
            func_02030f78(&data_021db5f8, exchange->unk40, 0x7DC0);
            exchange->subState++;
            return;
        case 73:
            if ((getPadPressed() & 1) == 0 && getTouchPressed() == 0) {
                return;
            }
            func_020ac6f8();
            exchange->state += 2;
            return;
        case 80:
            *(s32 *) exchange->unk24 = 5;
            if (!isLinkTransferBusy()) {
                startLinkTransfer((s32) exchange->unk24, 4, 2);
            }
            switch (exchange->unk6C[0]) {
                case 1:
                    openFarmMessage(0x97, 1, 0xA, 8, 0xA, 2);
                    break;
                case 2:
                    name = (u16 *) ((struct Digimon *) getDigimon(exchange->unk48))->name;
                    setTextArg(0, name);
                    openFarmMessage(0x97, 1, 0xA, 8, 0xA, 2);
                    break;
                case 3:
                    name = (u16 *) ((struct Digimon *) getDigimon(exchange->unk48))->name;
                    setTextArg(0, name);
                    openFarmMessage(0x97, 1, 0xA, 8, 0xA, 2);
                    break;
            }
            exchange->subState++;
            exchange->wait = 0;
            return;
        case 81:
            *(s32 *) exchange->unk24 = 5;
            if (!isLinkTransferBusy()) {
                startLinkTransfer((s32) exchange->unk24, 4, 2);
            }
            if (exchange->wait++ < 0xA) {
                return;
            }
            endLinkSession();
            exchange->subState++;
            return;
        case 82:
            if (isLinkSessionEnded() == 0) {
                return;
            }
            func_02030f78(&data_021db5f8, exchange->unk40, 0x7DC0);
            exchange->subState++;
            return;
        case 90:
            switch (exchange->unk6C[0]) {
                case 1:
                    openFarmMessage(0x80, 1, 0xA, 8, 0xA, 2);
                    break;
                case 2:
                    name = (u16 *) ((struct Digimon *) getDigimon(exchange->unk48))->name;
                    setTextArg(0, name);
                    openFarmMessage(0x8A, 1, 0xA, 8, 0xA, 2);
                    break;
                case 3:
                    name = (u16 *) ((struct Digimon *) getDigimon(exchange->unk48))->name;
                    setTextArg(0, name);
                    openFarmMessage(0x8A, 1, 0xA, 8, 0xA, 2);
                    break;
            }
            if (unk == 3) {
                func_02071b4c();
            }
            exchange->subState++;
            return;
        case 91:
            runSaveWriter();
            func_0206262c();
            exchange->subState++;
            return;
        case 92:
            runSaveWriter();
            if (isSaveWriterIdle() == 0) {
                return;
            }
            endLinkSession();
            exchange->subState++;
            return;
        case 93:
            if (isLinkSessionEnded() == 0) {
                return;
            }
            func_02030f78(&data_021db5f8, exchange->unk40, 0x7DC0);
            exchange->subState++;
            return;
        case 94:
            if ((getPadPressed() & 1) == 0 && getTouchPressed() == 0) {
                return;
            }
            func_020ac6f8();
            exchange->state += 2;
            return;
    }
}

/* Steps the exchange's final trade state: shows the closing messages and
 * waits for the final packet swaps before the session ends. */
void func_02064e84(struct Exchange *exchange, s32 unk) {
    switch (exchange->subState) {
        case 0:
            openFarmMessage(0x7D, 1, 0xA, 8, 0xA, 0);
            exchange->subState++;
            return;
        case 1:
            if (unk == 3) {
                func_02071b4c();
                exchange->subState = 9999;
                return;
            }
            if (*(s32 *) exchange->unk20 == 8) {
                func_020ac6f8();
                exchange->subState = 0x14;
                exchange->wait     = 0;
                return;
            }
            switch (func_020ac6b8()) {
                case 0:
                    func_020ac6f8();
                    exchange->subState = 0xA;
                    exchange->wait     = 0;
                    return;
                case 1:
                    func_020ac6f8();
                    exchange->subState = 0x14;
                    exchange->wait     = 0;
                    return;
            }
            return;
        case 10:
            openFarmMessage(0x79, 1, 0xA, 8, 0xA, 2);
            exchange->subState++;
            return;
        case 11:
            if (unk == 3) {
                func_02071b4c();
                exchange->subState = 9999;
                return;
            }
            *(s32 *) exchange->unk24 = 6;
            if (!isLinkTransferBusy()) {
                startLinkTransfer((s32) exchange->unk24, 4, 2);
            }
            if (*(s32 *) exchange->unk20 == 6) {
                func_020ac6f8();
                exchange->subState++;
                exchange->wait = 0;
            } else if (*(s32 *) exchange->unk20 == 8) {
                func_020ac6f8();
                exchange->subState = 0x14;
                exchange->wait     = 0;
            }
            if ((getPadPressed() & 2) != 0) {
                func_020ac6f8();
                exchange->subState = 0;
            }
            return;
        case 12:
            if (unk == 3) {
                func_02071b4c();
                exchange->subState = 9999;
                return;
            }
            *(s32 *) exchange->unk24 = 6;
            if (!isLinkTransferBusy()) {
                startLinkTransfer((s32) exchange->unk24, 4, 2);
            }
            if (exchange->wait++ < 10) {
                return;
            }
            exchange->subState++;
            exchange->wait = 0;
            return;
        case 13:
            exchange->state++;
            return;
        case 20:
            openFarmMessage(0x7A, 1, 0xA, 8, 0xA, 2);
            exchange->subState++;
            exchange->wait = 0;
            return;
        case 21:
            *(s32 *) exchange->unk24 = 8;
            if (!isLinkTransferBusy()) {
                startLinkTransfer((s32) exchange->unk24, 4, 2);
            }
            if (exchange->wait++ < 0x3C) {
                return;
            }
            func_020ac6f8();
            exchange->state += 2;
            exchange->wait = 0;
            return;
        case 9999:
            func_020ac6f8();
            exchange->state += 9;
            return;
    }
}
