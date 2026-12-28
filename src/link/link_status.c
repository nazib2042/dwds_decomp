#include "link/link_status.h"
#include "engine/data.h"
#include "engine/input/touch.h"
#include "engine/libs.h"
#include "engine/save/save_data.h"
#include "engine/sprite/sprite_create.h"
#include "engine/system/display.h"
#include "engine/system/system.h"
#include "engine/text/text_args.h"
#include "engine/text/text_banks.h"
#include "engine/ui/digimon_list.h"
#include "engine/window/message_box.h"
#include "link/exchange_start.h"
#include "link/link_screen.h"
#include "link/link_transfer.h"
#include "link/training_menu.h"
#include "link/wifi.h"
#include "nitro/pad.h"

/* The bg_load.h row drawers take an s32 y, but the link code narrows its
 * row coordinates to s16 at every call; the s16 declarations keep that
 * conversion in the caller. */
void clearMainBgArea(s16 x, s16 y, s16 width, s16 height);
void drawMainBgTextWidth(s32 x, s16 y, void *text, s32 font, u16 tiles, u32 flags, s16 width);
void drawMainBgTextWithFlags(s32 x, s16 y, u16 *text, s32 font, u16 tiles, u32 flags);
void drawMainBgText(s32 x, s16 y, u16 *text, s32 font, u16 tiles);

/* The first 12 bytes of data_021e5d00, a friend's data (strongly inferred to
 * be NitroDWC's DWCFriendData). */
struct FriendData {
    u8 bytes[12];
};

/* One DS's info in the link beacon's unk18 data, after the 4-byte kind. */
struct LinkPartnerRow {
    /* 0x00 */ struct PlayerName name;
    /* 0x0C */ s32 score; /* the save's unk3E38 */
    /* 0x10 */ s16 wins;
    /* 0x12 */ s16 losses;
    /* 0x14 */ s32 visits;
    /* 0x18 */ u8 rank; /* the save's unk3E34 */
    /* 0x19 */ u8 unk19; /* the session's unk4C */
    /* 0x1A */ u8 unk1A[2];
    /* 0x1C */ s32 unk1C; /* the save's unk1E0 */
    /* 0x20 */ struct FriendData friendData;
    /* 0x2C */ s64 key; /* getWifiFriendKey's */
};

/* The link beacon's unk18 data: the session's kind and its own row. */
struct LinkBeaconData {
    /* 0x00 */ s32 kind;
    /* 0x04 */ struct LinkPartnerRow row;
};

/* The six bytes of a three-character label. */
struct ShortText {
    u8 bytes[6];
};

/* Shows the messages to save for and leave the exchange, writing the
 * save and advancing the session by the answer. */
void stepLinkSaveAndLeavePrompt(struct LinkSession *session) {
    switch (session->step) {
        case 0:
            openFarmMessage(0x94, 1, 8, 5, 5, 4);
            session->step++;
            break;
        case 1:
            switch (getMessageWindowResult()) {
                case 0:
                    openFarmMessage(0x95, 1, 8, 5, 5, 6);
                    session->step = 0xA;
                    break;
                case 1:
                    closeMessageWindow();
                    session->state += 9;
                    break;
            }
            break;
        case 0xA:
            runSaveWriter();
            requestSaveWriter1And3();
            session->step = 0xF;
            break;
        case 0xF:
            if (runSaveWriter() != 1) {
                clearDisplayFlag2();
                session->step = 0x270F;
                break;
            }
            if (isSaveWriterIdle() == 0) {
                break;
            }
            openFarmMessage(0x96, 1, 8, 5, 5, 6);
            session->step++;
            break;
        case 0x10:
            if ((getPadPressed() & PAD_BUTTON_A) == 0 && getTouchPressed() == 0) {
                break;
            }
            closeMessageWindow();
            session->state++;
            session->unk3C = 1;
            break;
        case 0x270F:
            openFarmMessage(0x97, 1, 8, 5, 5, 6);
            session->step++;
            break;
        /* match depends on this empty case: it keeps the switch tree's last
         * compare against 0x2710. */
        case 0x2710:
            break;
    }
}

/* Steps the link's battle exchange: frees the status panels and
 * sprites, sends the battle data, shows the result messages and advances the
 * session. */
void stepBattleLinkExchange(struct LinkSession *session) {
    struct ScreenCopy copy;
    u16 *text;

    readSessionLinkPacket(session);
    switch (session->step) {
        case 0x2710:
            session->state += 9;
            break;
        case 0:
            copy.bg        = 1;
            copy.unk2      = 0;
            copy.unk4      = 0;
            copy.x         = 0;
            copy.y         = 0;
            copy.srcX      = 0;
            copy.srcY      = 0;
            copy.width     = 0x20;
            copy.height    = 0x18;
            copy.src       = NULL;
            copy.srcWidth  = 0x20;
            copy.srcHeight = 0x20;
            copyMainBgScreenAndFlush((u8 *) &copy);
            copy.bg = 2;
            copyMainBgScreenAndFlush((u8 *) &copy);
            freeMainSprite(session->work->unk14C[0]);
            session->work->unk14C[0] = -1;
            if (session->work->unk15C[1] != -1) {
                freeMainSprite(session->work->unk15C[1]);
                session->work->unk15C[1] = -1;
            }
            session->step++;
            break;
        case 1:
            setTextArg(0, session->unk24);
            setTextArg(1, getTamerRankName(((struct LinkPartnerRow *) session->unk24)->rank));
            text = (u16 *) allocVramTransferData(0xE);
            formatNumber(((struct LinkPartnerRow *) session->unk24)->score, 6, text, 0);
            setTextArg(2, text);
            text = (u16 *) allocVramTransferData(8);
            formatNumber(((struct LinkPartnerRow *) session->unk24)->visits, 3, text, 0);
            setTextArg(3, text);
            openFarmMessage(0xA7, 1, 8, 5, 5, 0x806);
            session->step++;
            break;
        case 2:
            if (readLinkState() == 1 || session->unk78 != 0) {
                session->step = 0x270F;
                break;
            }
            if (getPartnerLinkAid() != 0 && countLinkedConsoles() == 1) {
                session->step = 0x270F;
                break;
            }
            session->unk6C = 1;
            if (isLinkTransferBusy() == 0) {
                startLinkTransfer((s32) &session->unk6C, 4, 5);
            }
            if (session->unk70 == 1) {
                session->unk36 = 0;
                session->step++;
                break;
            }
            if (session->unk36++ > 0xF0) {
                session->unk36 = 0;
                session->step  = 0x270F;
            }
            break;
        case 3:
            session->unk6C = 1;
            if (isLinkTransferBusy() == 0) {
                startLinkTransfer((s32) &session->unk6C, 4, 5);
            }
            if (session->unk36++ >= 8) {
                session->step  = 0xA;
                session->unk36 = 0;
            }
            break;
        case 0xA:
            if (readLinkState() == 1 || session->unk78 != 0) {
                session->step = 0x270F;
                break;
            }
            if (getPartnerLinkAid() != 0 && countLinkedConsoles() == 1) {
                session->step = 0x270F;
                break;
            }
            if (session->unk60[0] == 0) {
                session->step = 0x270F;
                break;
            }
            if (isLinkTransferBusy() != 0) {
                break;
            }
            startLinkTransfer(session->unk60[0], session->unk60[2], 4);
            session->step++;
            break;
        case 0xB:
            if (readLinkState() == 1 || session->unk78 != 0) {
                session->step = 0x270F;
                break;
            }
            if (getPartnerLinkAid() != 0 && countLinkedConsoles() == 1) {
                session->step = 0x270F;
                break;
            }
            if (isLinkTransferBusy() == 0) {
                session->unk36 = 0;
                session->step  = 0x14;
            }
            break;
        case 0x14:
            if (readLinkState() == 1 || session->unk78 != 0) {
                session->step = 0x270F;
                break;
            }
            if (getPartnerLinkAid() != 0 && countLinkedConsoles() == 1) {
                session->step = 0x270F;
                break;
            }
            session->unk6C = 2;
            if (isLinkTransferBusy() == 0) {
                startLinkTransfer((s32) &session->unk6C, 4, 5);
            }
            if (session->unk70 == 2) {
                session->unk36 = 0;
                session->step++;
                break;
            }
            if (session->unk36++ > 0xF0) {
                session->unk36 = 0;
                session->step  = 0x270F;
            }
            break;
        case 0x15:
            session->unk6C = 2;
            if (isLinkTransferBusy() == 0) {
                startLinkTransfer((s32) &session->unk6C, 4, 5);
            }
            if (session->unk36++ >= 8) {
                session->unk36 = 0;
                session->step  = 0x1E;
            }
            break;
        case 0x1E:
            setTextArg(0, session->unk24);
            setTextArg(1, getTamerRankName(((struct LinkPartnerRow *) session->unk24)->rank));
            text = (u16 *) allocVramTransferData(0xE);
            formatNumber(((struct LinkPartnerRow *) session->unk24)->score, 6, text, 0);
            setTextArg(2, text);
            text = (u16 *) allocVramTransferData(8);
            formatNumber(((struct LinkPartnerRow *) session->unk24)->visits, 3, text, 0);
            setTextArg(3, text);
            openFarmMessage(0xA8, 1, 8, 5, 5, 0x806);
            session->step++;
            break;
        case 0x1F:
            if ((getPadPressed() & PAD_BUTTON_A) == 0 && getTouchPressed() == 0) {
                break;
            }
            closeMessageWindow();
            session->step = 0x28;
            break;
        case 0x28:
            setTextArg(0, session->unk24);
            openFarmMessage(0xA9, 1, 8, 5, 5, 6);
            session->step++;
            session->unk36 = 0;
            break;
        case 0x29:
            if (session->unk36++ <= 0x78) {
                break;
            }
            closeMessageWindow();
            session->step++;
            break;
        case 0x2A:
            session->state++;
            break;
        case 0x270F:
            closeMessageWindow();
            session->step++;
            break;
    }
}

/* Draws the trade mode's partner row. */
void drawTradePartnerRow(struct LinkSession *session, s32 index, s32 *state) {
    u16 *name;
    struct LinkPartnerRow *row;
    s32 bit;
    s32 y;
    u16 *text;

    bit  = 1 << (index + 1);
    row  = (struct LinkPartnerRow *) session->unk24;
    name = (u16 *) row;
    if ((session->unk4A & bit) != 0) {
        name[5] = 0xFFFF;
        if (isShortTextTerminated(name) != 0 && row->rank < 6 && row->score >= 0 && row->score <= 0xF423F) {
            if (name[0] != data_02135764[0] || name[1] != data_02135764[1] || name[2] != data_02135764[2] ||
                name[3] != data_02135764[3] || name[4] != data_02135764[4] || name[5] != data_02135764[5]) {
                data_02135764[0] = name[0];
                data_02135764[1] = name[1];
                data_02135764[2] = name[2];
                data_02135764[3] = name[3];
                data_02135764[4] = name[4];
                data_02135764[5] = name[5];
                *state           = 2;
            }
            if (*state < 3) {
                if (*state < 2) {
                    session->unk4A &= ~bit;
                    *state = 2;
                } else {
                    y      = index * 2 + 7;
                    *state = 3;
                    clearMainBgArea(4, y, 0x18, 2);
                    drawMainBgTextWidth(4, y, name, 2, (u16) session->work->unk17A[0], 0, 5);
                    drawMainBgTextWidth(0xC, y, getTamerRankName(row->rank), 2, (u16) (session->work->unk17A[0] + 0xA), 0, 8);
                    text = (u16 *) allocVramTransferData(0xE);
                    formatNumber(row->score, 6, text, 0);
                    drawMainBgTextWidth(0x16, y, text, 2, (u16) (session->work->unk17A[0] + 0x1A), 8, 4);
                }
            }
        } else if (*state != 0) {
            *state = 0;
            session->unk4A &= ~bit;
            y = index * 2 + 7;
            clearMainBgArea(4, y, 0x18, 2);
            drawMainBgTextWidth(4, y, data_02116968, 2, (u16) session->work->unk17A[0], 0, 5);
            drawMainBgTextWidth(0xC, y, data_02116968, 2, (u16) (session->work->unk17A[0] + 0xA), 0, 8);
            drawMainBgTextWidth(0x16, y, data_02116968, 2, (u16) (session->work->unk17A[0] + 0x1A), 8, 4);
        }
        openLinkPrompt(session);
        return;
    }
    if (*state != 1) {
        *state = 1;
        y      = index * 2 + 7;
        clearMainBgArea(4, y, 0x18, 2);
        drawMainBgTextWidth(4, y, data_0211695c, 2, (u16) session->work->unk17A[0], 0, 6);
        drawMainBgTextWidth(0xC, y, data_02116984, 2, (u16) (session->work->unk17A[0] + 0xC), 0, 8);
        drawMainBgTextWidth(0x16, y, data_02116974, 2, (u16) (session->work->unk17A[0] + 0x1C), 8, 4);
    }
}

/* Draws the training mode's partner row. */
void drawTrainingPartnerRow(struct LinkSession *session, s32 index, s32 *state) {
    u16 *name;
    struct LinkPartnerRow *row;
    s32 bit;
    s32 y;
    u16 *text;

    bit  = 1 << (index + 1);
    row  = (struct LinkPartnerRow *) session->unk24;
    name = (u16 *) row;
    if ((session->unk4A & bit) != 0) {
        name[5] = 0xFFFF;
        if (isShortTextTerminated(name) != 0 && row->rank < 6 && row->score >= 0 && row->score <= 0xF423F) {
            if (name[0] != data_02135770[0] || name[1] != data_02135770[1] || name[2] != data_02135770[2] ||
                name[3] != data_02135770[3] || name[4] != data_02135770[4] || name[5] != data_02135770[5]) {
                data_02135770[0] = name[0];
                data_02135770[1] = name[1];
                data_02135770[2] = name[2];
                data_02135770[3] = name[3];
                data_02135770[4] = name[4];
                data_02135770[5] = name[5];
                *state           = 2;
            }
            if (*state < 3) {
                if (*state < 2) {
                    session->unk4A &= ~bit;
                    *state = 2;
                } else {
                    y      = index * 2 + 7;
                    *state = 3;
                    clearMainBgArea(4, y, 0x18, 2);
                    drawMainBgTextWidth(4, y, name, 2, (u16) session->work->unk17A[0], 0, 5);
                    drawMainBgTextWidth(0xC, y, getTamerRankName(row->rank), 2, (u16) (session->work->unk17A[0] + 0xA), 0, 8);
                    text = (u16 *) allocVramTransferData(0xE);
                    formatNumber(row->score, 6, text, 0);
                    drawMainBgTextWidth(0x16, y, text, 2, (u16) (session->work->unk17A[0] + 0x1A), 8, 4);
                }
            }
        } else if (*state != 0) {
            *state = 0;
            session->unk4A &= ~bit;
            y = index * 2 + 7;
            clearMainBgArea(4, y, 0x18, 2);
            drawMainBgTextWidth(4, y, data_02116968, 2, (u16) session->work->unk17A[0], 0, 5);
            drawMainBgTextWidth(0xC, y, data_02116968, 2, (u16) (session->work->unk17A[0] + 0xA), 0, 8);
            drawMainBgTextWidth(0x16, y, data_02116968, 2, (u16) (session->work->unk17A[0] + 0x1A), 8, 4);
        }
        openLinkPrompt(session);
        return;
    }
    if (*state != 1) {
        *state = 1;
        y      = index * 2 + 7;
        clearMainBgArea(4, y, 0x18, 2);
        drawMainBgTextWidth(4, y, data_0211695c, 2, (u16) session->work->unk17A[0], 0, 5);
        drawMainBgTextWidth(0xC, y, data_02116984, 2, (u16) (session->work->unk17A[0] + 0xC), 0, 8);
        drawMainBgTextWidth(0x16, y, data_02116974, 2, (u16) (session->work->unk17A[0] + 0x1C), 8, 4);
    }
}

/* Draws the matching mode's partner row. */
/* match depends on bit being the first local declared: it fixes the
 * callee-saved registers the compiler gives the row variables. */
void drawMatchingPartnerRow(struct LinkSession *session, s32 index, s32 *state) {
    s32 bit;
    u16 *name;
    struct LinkPartnerRow *row;
    s32 y;
    u16 *text;

    bit  = 1 << (index + 1);
    row  = (struct LinkPartnerRow *) session->unk24;
    name = (u16 *) row;
    if ((session->unk4A & bit) != 0) {
        name[5] = 0xFFFF;
        if (isShortTextTerminated(name) != 0 && row->visits >= 0 && row->visits <= 0x3E7) {
            if (name[0] != data_0213577c[0] || name[1] != data_0213577c[1] || name[2] != data_0213577c[2] ||
                name[3] != data_0213577c[3] || name[4] != data_0213577c[4] || name[5] != data_0213577c[5]) {
                data_0213577c[0] = name[0];
                data_0213577c[1] = name[1];
                data_0213577c[2] = name[2];
                data_0213577c[3] = name[3];
                data_0213577c[4] = name[4];
                data_0213577c[5] = name[5];
                *state           = 2;
            }
            if (*state < 3) {
                if (*state < 2) {
                    session->unk4A &= ~bit;
                    *state = 2;
                } else {
                    y      = index * 2 + 7;
                    *state = 3;
                    clearMainBgArea(4, y, 0x18, 2);
                    drawMainBgTextWidth(4, y, name, 2, (u16) session->work->unk17A[0], 0, 5);
                    text = (u16 *) allocVramTransferData(0x40);
                    formatNumber(row->visits, 3, text, 0);
                    *(struct PlayerName *) (text + 3) = *(struct PlayerName *) getMenuHelpText(0x3B);
                    drawMainBgTextWidth(0xC, y, text, 2, (u16) (session->work->unk17A[0] + 0xA), 0, 8);
                    text = (u16 *) allocVramTransferData(0xE);
                    formatNumber(row->score, 6, text, 0);
                    drawMainBgTextWidth(0x16, y, text, 2, (u16) (session->work->unk17A[0] + 0x1A), 8, 4);
                }
            }
        } else if (*state != 0) {
            *state = 0;
            session->unk4A &= ~bit;
            y = index * 2 + 7;
            clearMainBgArea(4, y, 0x18, 2);
            drawMainBgTextWidth(4, y, data_02116968, 2, (u16) session->work->unk17A[0], 0, 5);
            drawMainBgTextWidth(0xC, y, data_02116968, 2, (u16) (session->work->unk17A[0] + 0xA), 0, 8);
            drawMainBgTextWidth(0x16, y, data_02116968, 2, (u16) (session->work->unk17A[0] + 0x1A), 8, 4);
        }
        openLinkPrompt(session);
        return;
    }
    if (*state != 1) {
        *state = 1;
        y      = index * 2 + 7;
        clearMainBgArea(4, y, 0x18, 2);
        drawMainBgTextWidth(4, y, data_0211695c, 2, (u16) session->work->unk17A[0], 0, 5);
        drawMainBgTextWidth(0xC, y, data_02116984, 2, (u16) (session->work->unk17A[0] + 0xC), 0, 8);
        drawMainBgTextWidth(0x16, y, data_02116974, 2, (u16) (session->work->unk17A[0] + 0x1C), 8, 4);
    }
}

/* Draws the battle mode's partner row. */
void drawBattlePartnerRow(struct LinkSession *session, s32 index, s32 *state) {
    u16 *name;
    struct LinkPartnerRow *row;
    s32 bit;
    s32 y;
    u16 *text;
    struct ShortText *dst;
    struct ShortText *src;

    bit  = 1 << (index + 1);
    row  = (struct LinkPartnerRow *) session->unk24;
    name = (u16 *) row;
    if ((session->unk4A & bit) != 0) {
        name[5] = 0xFFFF;
        if (isShortTextTerminated(name) != 0 && row->wins >= 0 && row->wins <= 0x3E7 && row->losses >= 0 &&
            row->losses <= 0x3E7) {
            if (name[0] != data_0213574c[0] || name[1] != data_0213574c[1] || name[2] != data_0213574c[2] ||
                name[3] != data_0213574c[3] || name[4] != data_0213574c[4] || name[5] != data_0213574c[5]) {
                data_0213574c[0] = name[0];
                data_0213574c[1] = name[1];
                data_0213574c[2] = name[2];
                data_0213574c[3] = name[3];
                data_0213574c[4] = name[4];
                data_0213574c[5] = name[5];
                *state           = 2;
            }
            if (*state < 3) {
                if (*state < 2) {
                    session->unk4A &= ~bit;
                    *state = 2;
                } else {
                    y      = index * 2 + 7;
                    *state = 3;
                    clearMainBgArea(4, y, 0x18, 2);
                    drawMainBgText(4, y, name, 2, (u16) session->work->unk17A[0]);
                    text = (u16 *) allocVramTransferData(0x1C);
                    formatNumber(row->wins, 3, text + 3, 0);
                    formatNumber(row->losses, 3, text + 10, 0);
                    dst                       = (struct ShortText *) text;
                    *(struct ShortText *) dst = *(struct ShortText *) getMenuHelpText(0x39);
                    src                       = (struct ShortText *) getMenuHelpText(0x3A);
                    dst                       = (struct ShortText *) ((u8 *) dst + 0xE);
                    *(struct ShortText *) dst = *(struct ShortText *) src;
                    text[6]                   = 0xB;
                    text[13]                  = 0xFFFF;
                    drawMainBgText(0xC, y, text, 2, (u16) (session->work->unk17A[0] + 0xA));
                }
            }
        } else if (*state != 0) {
            *state = 0;
            session->unk4A &= ~bit;
            y = index * 2 + 7;
            clearMainBgArea(4, y, 0x18, 2);
            drawMainBgText(4, y, data_02116968, 2, (u16) session->work->unk17A[0]);
            drawMainBgText(0xC, y, data_02116968, 2, (u16) (session->work->unk17A[0] + 0xA));
        }
        openLinkPrompt(session);
        return;
    }
    if (*state != 1) {
        *state = 1;
        y      = index * 2 + 7;
        clearMainBgArea(4, y, 0x18, 2);
        drawMainBgText(4, y, data_0211695c, 2, (u16) session->work->unk17A[0]);
        drawMainBgText(0xC, y, data_02116984, 2, (u16) (session->work->unk17A[0] + 0xC));
    }
}

/* Draws the Wi-Fi mode's partner row. */
void drawWifiPartnerRow(struct LinkSession *session, s32 index, s32 *state) {
    u16 *name;
    struct LinkPartnerRow *row;
    s32 bit;
    s32 valid;
    s32 y;

    bit  = 1 << (index + 1);
    row  = (struct LinkPartnerRow *) session->unk24;
    name = (u16 *) row;
    if ((session->unk4A & bit) != 0) {
        valid   = DWC_GetFriendDataType(row->friendData.bytes);
        name[5] = 0xFFFF;
        if (isShortTextTerminated(name) != 0 && valid != 0) {
            if (name[0] != data_02135758[0] || name[1] != data_02135758[1] || name[2] != data_02135758[2] ||
                name[3] != data_02135758[3] || name[4] != data_02135758[4] || name[5] != data_02135758[5]) {
                data_02135758[0] = name[0];
                data_02135758[1] = name[1];
                data_02135758[2] = name[2];
                data_02135758[3] = name[3];
                data_02135758[4] = name[4];
                data_02135758[5] = name[5];
                *state           = 2;
            }
            if (*state < 3) {
                if (*state < 2) {
                    session->unk4A &= ~bit;
                    *state = 2;
                } else {
                    y      = index * 2 + 7;
                    *state = 3;
                    clearMainBgArea(4, y, 0x18, 2);
                    drawMainBgTextWithFlags(4, y, name, 2, (u16) session->work->unk17A[0], 0);
                    valid = (s32) allocVramTransferData(0x1A);
                    formatNumber64(row->key, 0xC, (u16 *) valid, 1);
                    drawMainBgText(0xC, y, (u16 *) valid, 2, (u16) (session->work->unk17A[0] + 0xA));
                }
            }
        } else if (*state != 0) {
            *state = 0;
            session->unk4A &= ~bit;
            y = index * 2 + 7;
            clearMainBgArea(4, y, 0x18, 2);
            drawMainBgText(4, y, data_02116968, 2, (u16) session->work->unk17A[0]);
            drawMainBgText(0xC, y, data_02116968, 2, (u16) (session->work->unk17A[0] + 0xA));
        }
        openLinkPrompt(session);
        return;
    }
    if (*state != 1) {
        *state = 1;
        y      = index * 2 + 7;
        clearMainBgArea(4, y, 0x18, 2);
        drawMainBgText(4, y, data_0211695c, 2, (u16) session->work->unk17A[0]);
        drawMainBgText(0xC, y, data_02116984, 2, (u16) (session->work->unk17A[0] + 0xC));
    }
}

/* Draws the trade mode's row of the link's four-hole status row. */
void drawTradeStatusRow(struct LinkSession *session, s32 index, s32 *state) {
    s16 positions[4];
    struct LinkBeaconData *data;
    struct LinkPartnerRow *row;
    s32 bit;
    s16 x;
    s32 y;
    u16 *text;

    positions[0] = session->work->unk17A[0];
    positions[1] = session->work->unk17A[1];
    positions[2] = session->work->unk17A[2];
    positions[3] = session->work->unk17A[3];
    if (hasScannedParent(index) != 0) {
        data = (struct LinkBeaconData *) getScannedParentBeacon(index);
        row  = &data->row;
        bit  = 1 << index;
        session->unk48 |= bit;
        if (data->kind == session->kind) {
            *(u16 *) &row->name.text[0xA] = 0xFFFF;
            if (isShortTextTerminated((u16 *) row) != 0 && row->rank < 6 && row->score >= 0 && row->score <= 0xF423F) {
                if (*state != 0) {
                    *state = 0;
                    y      = index * 2 + 7;
                    clearMainBgArea(4, y, 0x18, 2);
                    x = positions[index];
                    drawMainBgTextWidth(4, y, row, 2, (u16) x, 0, 5);
                    drawMainBgTextWidth(0xC, y, getTamerRankName(row->rank), 2, (u16) (x + 0xA), 0, 8);
                    text = (u16 *) allocVramTransferData(0xE);
                    formatNumber(row->score, 6, text, 0);
                    drawMainBgTextWidth(0x16, y, text, 2, (u16) (x + 0x1A), 8, 4);
                }
            } else {
                session->unk48 &= ~bit;
                if (*state != 1) {
                    *state = 1;
                    y      = index * 2 + 7;
                    clearMainBgArea(4, y, 0x18, 2);
                    x = positions[index];
                    drawMainBgTextWidth(4, y, data_02116968, 2, (u16) x, 0, 5);
                    drawMainBgTextWidth(0xC, y, data_02116968, 2, (u16) (x + 0xA), 0, 8);
                    drawMainBgTextWidth(0x16, y, data_02116968, 2, (u16) (x + 0x1A), 8, 4);
                }
            }
        } else {
            session->unk48 &= ~bit;
            if (*state != 2) {
                *state = 2;
                y      = index * 2 + 7;
                clearMainBgArea(4, y, 0x18, 2);
                x = positions[index];
                drawMainBgTextWidth(4, y, data_0211695c, 2, (u16) x, 0, 5);
                drawMainBgTextWidth(0xC, y, data_02116984, 2, (u16) (x + 0xA), 0, 8);
                drawMainBgTextWidth(0x16, y, data_02116974, 2, (u16) (x + 0x1A), 8, 4);
            }
        }
    } else {
        session->unk48 &= ~(1 << index);
        if (*state != 3) {
            *state = 3;
            y      = index * 2 + 7;
            clearMainBgArea(4, y, 0x18, 2);
            x = positions[index];
            drawMainBgTextWidth(4, y, data_0211695c, 2, (u16) x, 0, 5);
            drawMainBgTextWidth(0xC, y, data_02116984, 2, (u16) (x + 0xA), 0, 8);
            drawMainBgTextWidth(0x16, y, data_02116974, 2, (u16) (x + 0x1A), 8, 4);
        }
    }
}

/* Draws the training mode's row of the link's four-hole status row. */
void drawTrainingStatusRow(struct LinkSession *session, s32 index, s32 *state) {
    s16 positions[4];
    struct LinkBeaconData *data;
    struct LinkPartnerRow *row;
    s32 bit;
    s16 x;
    s32 y;
    void *text;

    positions[0] = session->work->unk17A[0];
    positions[1] = session->work->unk17A[1];
    positions[2] = session->work->unk17A[2];
    positions[3] = session->work->unk17A[3];
    if (hasScannedParent(index) != 0) {
        data = (struct LinkBeaconData *) getScannedParentBeacon(index);
        row  = &data->row;
        bit  = 1 << index;
        session->unk48 |= bit;
        if (data->kind == session->kind) {
            *(u16 *) &row->name.text[0xA] = 0xFFFF;
            if (isShortTextTerminated((u16 *) row) != 0 && row->unk19 <= 1) {
                if (*state != 0) {
                    *state = 0;
                    y      = index * 2 + 7;
                    clearMainBgArea(4, y, 0x18, 2);
                    x = positions[index];
                    drawMainBgTextWithFlags(4, y, (u16 *) row, 2, (u16) x, 0);
                    if (row->unk19 == 0) {
                        text = getMenuHelpText(0x37);
                    } else {
                        text = getMenuHelpText(0x38);
                    }
                    drawMainBgTextWidth(0xC, y, text, 2, (u16) (x + 0xA), 0, 0x11);
                }
            } else {
                session->unk48 &= ~bit;
                if (*state != 1) {
                    *state = 1;
                    y      = index * 2 + 7;
                    clearMainBgArea(4, y, 0x18, 2);
                    x = positions[index];
                    drawMainBgText(4, y, data_02116968, 2, (u16) x);
                    drawMainBgText(0xC, y, data_02116968, 2, (u16) (x + 0xA));
                }
            }
        } else {
            session->unk48 &= ~bit;
            if (*state != 2) {
                *state = 2;
                y      = index * 2 + 7;
                clearMainBgArea(4, y, 0x18, 2);
                x = positions[index];
                drawMainBgText(4, y, data_0211695c, 2, (u16) x);
                drawMainBgText(0xC, y, data_02116984, 2, (u16) (x + 0xA));
            }
        }
    } else {
        session->unk48 &= ~(1 << index);
        if (*state != 3) {
            *state = 3;
            y      = index * 2 + 7;
            clearMainBgArea(4, y, 0x18, 2);
            x = positions[index];
            drawMainBgText(4, y, data_0211695c, 2, (u16) x);
            drawMainBgText(0xC, y, data_02116984, 2, (u16) (x + 0xA));
        }
    }
}

/* Draws the matching mode's row of the link's four-hole status row. */
void drawMatchingStatusRow(struct LinkSession *session, s32 index, s32 *state) {
    s16 positions[4];
    struct LinkBeaconData *data;
    struct LinkPartnerRow *row;
    s32 bit;
    s16 x;
    s32 y;
    u16 *text;

    positions[0] = session->work->unk17A[0];
    positions[1] = session->work->unk17A[1];
    positions[2] = session->work->unk17A[2];
    positions[3] = session->work->unk17A[3];
    if (hasScannedParent(index) != 0) {
        data = (struct LinkBeaconData *) getScannedParentBeacon(index);
        row  = &data->row;
        bit  = 1 << index;
        session->unk48 |= bit;
        if (data->kind == session->kind) {
            *(u16 *) &row->name.text[0xA] = 0xFFFF;
            if (isShortTextTerminated((u16 *) row) != 0 && row->visits >= 0 && row->visits <= 0x3E7 && row->score >= 0 &&
                row->score <= 0xF423F) {
                if (*state != 0) {
                    *state = 0;
                    y      = index * 2 + 7;
                    clearMainBgArea(4, y, 0x18, 2);
                    x = positions[index];
                    drawMainBgTextWithFlags(4, y, (u16 *) row, 2, (u16) x, 0);
                    text = (u16 *) allocVramTransferData(0x40);
                    formatNumber(row->visits, 3, text, 0);
                    *(struct PlayerName *) (text + 3) = *(struct PlayerName *) getMenuHelpText(0x3B);
                    drawMainBgText(0xC, y, text, 2, (u16) (x + 0xA));
                    text = (u16 *) allocVramTransferData(0xE);
                    formatNumber(row->score, 6, text, 0);
                    drawMainBgText(0x16, y, text, 2, (u16) (x + 0x1A));
                }
            } else {
                session->unk48 &= ~bit;
                if (*state != 1) {
                    *state = 1;
                    y      = index * 2 + 7;
                    clearMainBgArea(4, y, 0x18, 2);
                    x = positions[index];
                    drawMainBgText(4, y, data_02116968, 2, (u16) x);
                    drawMainBgText(0xC, y, data_02116968, 2, (u16) (x + 0xA));
                    drawMainBgText(0x16, y, data_02116968, 2, (u16) (x + 0x1A));
                }
            }
        } else {
            session->unk48 &= ~bit;
            if (*state != 2) {
                *state = 2;
                y      = index * 2 + 7;
                clearMainBgArea(4, y, 0x18, 2);
                x = positions[index];
                drawMainBgText(4, y, data_0211695c, 2, (u16) x);
                drawMainBgText(0xC, y, data_02116984, 2, (u16) (x + 0xA));
                drawMainBgText(0x16, y, data_02116974, 2, (u16) (x + 0x1A));
            }
        }
    } else {
        session->unk48 &= ~(1 << index);
        if (*state != 3) {
            *state = 3;
            y      = index * 2 + 7;
            clearMainBgArea(4, y, 0x18, 2);
            x = positions[index];
            drawMainBgText(4, y, data_0211695c, 2, (u16) x);
            drawMainBgText(0xC, y, data_02116984, 2, (u16) (x + 0xA));
            drawMainBgText(0x16, y, data_02116974, 2, (u16) (x + 0x1A));
        }
    }
}

/* Draws the battle mode's row of the link's four-hole status row. */
void drawBattleStatusRow(struct LinkSession *session, s32 index, s32 *state) {
    s16 positions[4];
    struct LinkBeaconData *data;
    struct LinkPartnerRow *row;
    s32 bit;
    s16 x;
    s32 y;
    u16 *text;
    struct ShortText *dst;
    struct ShortText *src;

    positions[0] = session->work->unk17A[0];
    positions[1] = session->work->unk17A[1];
    positions[2] = session->work->unk17A[2];
    positions[3] = session->work->unk17A[3];
    if (hasScannedParent(index) != 0) {
        data = (struct LinkBeaconData *) getScannedParentBeacon(index);
        row  = &data->row;
        bit  = 1 << index;
        session->unk48 |= bit;
        if (data->kind == session->kind) {
            *(u16 *) &row->name.text[0xA] = 0xFFFF;
            if (isShortTextTerminated((u16 *) row) != 0 && row->wins >= 0 && row->wins <= 0x3E7 && row->losses >= 0 &&
                row->losses <= 0x3E7) {
                if (*state != 0) {
                    *state = 0;
                    y      = index * 2 + 7;
                    clearMainBgArea(4, y, 0x18, 2);
                    x = positions[index];
                    drawMainBgText(4, y, (u16 *) row, 2, (u16) x);
                    text = (u16 *) allocVramTransferData(0x1C);
                    formatNumber(row->wins, 3, text + 3, 0);
                    formatNumber(row->losses, 3, text + 10, 0);
                    dst                       = (struct ShortText *) text;
                    *(struct ShortText *) dst = *(struct ShortText *) getMenuHelpText(0x39);
                    src                       = (struct ShortText *) getMenuHelpText(0x3A);
                    dst                       = (struct ShortText *) ((u8 *) dst + 0xE);
                    *(struct ShortText *) dst = *(struct ShortText *) src;
                    text[6]                   = 0xB;
                    text[13]                  = 0xFFFF;
                    drawMainBgText(0xC, y, text, 2, (u16) (x + 0xA));
                }
            } else {
                session->unk48 &= ~bit;
                if (*state != 1) {
                    *state = 1;
                    y      = index * 2 + 7;
                    clearMainBgArea(4, y, 0x18, 2);
                    x = positions[index];
                    drawMainBgText(4, y, data_02116968, 2, (u16) x);
                    drawMainBgText(0xC, y, data_02116968, 2, (u16) (x + 0xA));
                }
            }
        } else {
            session->unk48 &= ~bit;
            if (*state != 2) {
                *state = 2;
                y      = index * 2 + 7;
                clearMainBgArea(4, y, 0x18, 2);
                x = positions[index];
                drawMainBgText(4, y, data_0211695c, 2, (u16) x);
                drawMainBgText(0xC, y, data_02116984, 2, (u16) (x + 0xA));
            }
        }
    } else {
        session->unk48 &= ~(1 << index);
        if (*state != 3) {
            *state = 3;
            y      = index * 2 + 7;
            clearMainBgArea(4, y, 0x18, 2);
            x = positions[index];
            drawMainBgText(4, y, data_0211695c, 2, (u16) x);
            drawMainBgText(0xC, y, data_02116984, 2, (u16) (x + 0xA));
        }
    }
}
