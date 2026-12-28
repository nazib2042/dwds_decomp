#define LINK_SCREEN_SOURCE
#include "link/link_screen.h"
#include "engine/bg/bg_layers.h"
#include "engine/bg/bg_load.h"
#include "engine/bg/bg_screen_task.h"
#include "engine/data.h"
#include "engine/input/touch.h"
#include "engine/libs.h"
#include "engine/palette/palette_buffers.h"
#include "engine/save/progress.h"
#include "engine/save/save_data.h"
#include "engine/sprite/sprite.h"
#include "engine/sprite/sprite_create.h"
#include "engine/sprite/sprite_draw.h"
#include "engine/system/display.h"
#include "engine/system/display_modes.h"
#include "engine/system/system.h"
#include "engine/text/font.h"
#include "engine/text/text_args.h"
#include "engine/ui/buttons.h"
#include "engine/ui/digimon_list.h"
#include "engine/window/message_box.h"
#include "link/exchange.h"
#include "link/exchange_start.h"
#include "link/link_session.h"
#include "link/link_start.h"
#include "link/link_transfer.h"
#include "link/training_menu.h"
#include "link/wifi.h"
#include "nitro/g2.h"
#include "nitro/mi.h"
#include "nitro/mmap.h"
#include "nitro/pad.h"
#include "title/title_menu.h"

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

/* The save block as the link screen reads it, including the link records at
 * 0x5500 (data_021e0af8). */
struct LinkSaveView {
    /* 0x0000 */ u8 unk0[0x1E0];
    /* 0x01E0 */ s32 unk1E0;
    /* 0x01E4 */ struct PlayerName playerName;
    /* 0x01F0 */ u8 unk1F0[0x3C44];
    /* 0x3E34 */ u8 unk3E34;
    /* 0x3E35 */ u8 unk3E35[3];
    /* 0x3E38 */ s32 unk3E38;
    /* 0x3E3C */ u8 unk3E3C[0x16C4];
    /* 0x5500 */ struct LinkRecords linkRecords;
};

/* Runs the link session's state machine: the screens' setup, the partner
 * list, the exchange and its messages, save and end states. */
void runLinkSession(void) {
    struct LinkSession *session;
    struct LinkSaveView *save;
    struct ScreenCopy copies[3];
    struct LinkPartnerRow *partner;
    s16 *choice;
    s32 flag;
    s32 result;

    session = (struct LinkSession *) getCurrentTask();
    save    = (struct LinkSaveView *) &data_021db5f8;
    emptyBgLinkHook();
    if (session->state >= 0x32) {
        if ((DISPLAY_FLAGS & 0x10) != 0) {
            DISPLAY_FLAGS &= ~0x10;
            session->unk78 = 1;
        }
    } else if ((DISPLAY_FLAGS & 0x10) != 0) {
        DISPLAY_FLAGS &= ~0x10;
    }
    if (session->state != 0x236e) {
        tickLinkStateMachine();
    }
    switch (session->state) {
        case 0:
            setMainBgOffset(0, 0, 0);
            setMainBgOffset(1, 0, 0);
            setMainBgOffset(2, 0, 0);
            setMainBgOffset(3, 0, 0);
            setSubBgOffset(0, 0, 0);
            setSubBgOffset(1, 0, 0);
            setSubBgOffset(2, 0, 0);
            setSubBgOffset(3, 0, 0);
            setSubWindowBackgrounds(2, 1);
            setMainWindowBackgrounds(2, 1);
            loadLinkScreenFonts();
            session->state++;
            break;
        case 1:
            showMainLinkIcon(0, 0);
            loadSubBgGraphicsDefault(&session->work->bgs[1], 0x72, 0, 0);
            loadMainBgGraphicsDefault(&session->work->bgs[0], 0x72, 0, 0);
            session->unk50 = startSubPaletteFlash(1, 0xC, 6, 1, 10000);
            session->unk54 = startSubPaletteFlash(0x11, 8, 6, 1, 10000);
            session->unk58 = startMainPaletteFlash(1, 0xC, 6, 1, 10000);
            session->unk5C = startMainPaletteFlash(0x11, 8, 6, 1, 10000);
            session->state = 0xA;
            break;
        case 0xA:
            stepLinkStartPrompt(session);
            break;
        case 0xB:
            session->state = *(u16 *) &session->unk34;
            session->step  = 0;
            session->unk36 = 0;
            break;
        case 0x13:
            session->state = 0x235a;
            session->step  = 0;
            session->unk36 = 0;
            session->unk3C = 0;
            break;
        case 0x14:
            stepLinkSaveAndLeavePrompt(session);
            break;
        case 0x15:
            session->state = 0x28;
            session->step  = 0;
            session->unk36 = 0;
            break;
        case 0x1d:
            session->state = 0x235a;
            session->step  = 0;
            session->unk36 = 0;
            session->unk3C = 0;
            break;
        case 0x28:
            session->state++;
            session->unk36 = 0;
            break;
        case 0x29:
            loadMainBgGraphicsEntry(&session->work->bgs[2], 0x71, 1, 0xA, 0, 0, 0, 1, 0x1F, 0x17, 0x20, 0x20);
            G2_SetBlendAlpha(2, 0x21, 8, 8);
            session->work->unk14C[0] = createMainSprite(0x3F7, 0x18, 0x20, 3, 0);
            addMainSpriteFlags(session->work->unk14C[0], 0x10);
            if (session->work->unk15C[0] == -1) {
                session->work->unk15C[0] = createMainSprite(0x3F0, 0xB0, 0x18, 0, 0);
            }
            switch (session->kind) {
                case LINK_KIND(LINK_TRADE):
                    setMainSpriteAnim(session->work->unk15C[0], 1, -1);
                    break;
                case LINK_KIND(LINK_TRAINING):
                    setMainSpriteAnim(session->work->unk15C[0], 2, -1);
                    break;
                case LINK_KIND(LINK_MATCHING):
                    setMainSpriteAnim(session->work->unk15C[0], 3, -1);
                    break;
                case LINK_KIND(LINK_BATTLE):
                    setMainSpriteAnim(session->work->unk15C[0], 0, -1);
                    break;
                case LINK_KIND(LINK_WIFI):
                    setMainSpriteAnim(session->work->unk15C[0], 5, -1);
                    break;
            }
            if (session->work->unk15C[1] == -1) {
                session->work->unk15C[1] = createMainSprite(0x40C, 0, 0xAC, 1, 0);
            }
            session->state = 0x32;
            session->unk36 = 0;
            break;
        case 0x236e:
            result = func_020b75f4();
            if (result != 1) {
                if (result == 9 || result == 10) {
                    freeLinkAndResetState();
                    session->state = 0x32;
                    session->unk36 = 0;
                }
            } else {
                session->state = 0x32;
                session->unk36 = 0;
            }
            break;
        case 0x32:
            clearDisplayFlag2();
            if (session->unk36++ > 0xF0 || readLinkState() == 1) {
                if (func_020b75e4() == 3) {
                    enterLinkShutdownState();
                    session->state = 0x236e;
                    session->unk36 = 0;
                } else {
                    dispatchLinkMode(2, 0);
                    session->unk36 = 0;
                }
                break;
            }
            if (readLinkState() == 0) {
                dispatchLinkMode(0, 0);
                session->state++;
                session->unk36 = 0;
            }
            break;
        case 0x33:
            if (session->unk78 != 0) {
                session->unk36 = 0;
                session->state = 0x2332;
                break;
            }
            if (readLinkState() == 1 || func_020b75e4() != 0) {
                dispatchLinkMode(2, 0);
                session->unk36 = 0;
                session->state = 0x32;
                break;
            }
            if (session->unk36++ >= 4) {
                session->state = 0x46;
                session->unk36 = 0;
            }
            break;
        case 0x3c:
            clearDisplayFlag2();
            if (session->unk78 != 0) {
                session->unk36 = 0;
                session->state = 0x2332;
                break;
            }
            if (session->unk36++ > 0xF0 || readLinkState() == 1) {
                if (func_020b75e4() == 3) {
                    enterLinkShutdownState();
                    session->state = 0x236e;
                    session->unk36 = 0;
                } else {
                    dispatchLinkMode(2, 0);
                    session->unk36 = 0;
                }
                break;
            }
            if (readLinkState() == 0) {
                dispatchLinkMode(0, 0);
                session->state++;
                session->unk36 = 0;
            }
            break;
        case 0x3d:
            if (session->unk78 != 0) {
                session->unk36 = 0;
                session->state = 0x2332;
                break;
            }
            if (readLinkState() == 1 || func_020b75e4() != 0) {
                dispatchLinkMode(2, 0);
                session->unk36 = 0;
                session->state = 0x3c;
                break;
            }
            if (session->unk36++ >= 4) {
                session->state = 0xB4;
                session->unk36 = 0;
            }
            break;
        case 0x46:
            if (session->unk36++ > 0x78) {
                dispatchLinkMode(2, 0);
                session->unk36 = 0;
                session->state = 0x32;
                break;
            }
            if (readLinkState() == 2) {
                clearMainSpriteFlags(session->work->unk14C[0], 0x10);
                switch (session->kind) {
                    case LINK_KIND(LINK_TRADE):
                        setMainSpriteAnim(session->work->unk14C[0], 0, -1);
                        break;
                    case LINK_KIND(LINK_TRAINING):
                        setMainSpriteAnim(session->work->unk14C[0], 3, -1);
                        break;
                    case LINK_KIND(LINK_MATCHING):
                        setMainSpriteAnim(session->work->unk14C[0], 2, -1);
                        break;
                    case LINK_KIND(LINK_BATTLE):
                        setMainSpriteAnim(session->work->unk14C[0], 1, -1);
                        break;
                    case LINK_KIND(LINK_WIFI):
                        setMainSpriteAnim(session->work->unk14C[0], 4, -1);
                        break;
                }
                dispatchLinkMode(5, 0);
                session->state++;
                session->unk36 = 0;
            }
            break;
        case 0x47:
            if (session->unk78 != 0) {
                session->unk36 = 0;
                session->state = 0x2332;
                break;
            }
            if (readLinkState() == 1 || func_020b75e4() != 0) {
                dispatchLinkMode(2, 0);
                session->unk36 = 0;
                session->state = 0x32;
                break;
            }
            if (session->unk36++ > 0x78) {
                dispatchLinkMode(2, 0);
                session->unk36 = 0;
                session->state = 0x32;
                break;
            }
            if (readLinkState() == 6) {
                openLinkList(session);
                if (session->work->unk14C[1] == -1) {
                    session->work->unk14C[1] = createMainSprite(0x3F6, 0xA8, 0x94, 4, 0);
                }
                session->state = 0x50;
                session->unk36 = 0;
                session->unk74 = 1;
            }
            break;
        case 0xB4:
            if (session->unk36++ > 0xF0) {
                dispatchLinkMode(2, 0);
                session->unk36 = 0;
                session->state = 0x3C;
                break;
            }
            if (readLinkState() == 2) {
                clearMainSpriteFlags(session->work->unk14C[0], 0x10);
                switch (session->kind) {
                    case LINK_KIND(LINK_TRADE):
                        setMainSpriteAnim(session->work->unk14C[0], 0, -1);
                        break;
                    case LINK_KIND(LINK_TRAINING):
                        setMainSpriteAnim(session->work->unk14C[0], 0, -1);
                        break;
                    case LINK_KIND(LINK_MATCHING):
                        setMainSpriteAnim(session->work->unk14C[0], 2, -1);
                        break;
                    case LINK_KIND(LINK_BATTLE):
                        setMainSpriteAnim(session->work->unk14C[0], 1, -1);
                        break;
                    case LINK_KIND(LINK_WIFI):
                        setMainSpriteAnim(session->work->unk14C[0], 4, -1);
                        break;
                }
                dispatchLinkMode(3, 0);
                session->state++;
                session->unk36 = 0;
            }
            break;
        case 0xB5:
            if (session->unk78 != 0) {
                session->unk36 = 0;
                session->state = 0x2332;
                break;
            }
            if (readLinkState() == 1 || func_020b75e4() != 0) {
                dispatchLinkMode(2, 0);
                session->unk36 = 0;
                session->state = 0x3C;
                break;
            }
            if (session->unk36++ > 0x78) {
                dispatchLinkMode(2, 0);
                session->unk36 = 0;
                session->state = 0x3C;
                break;
            }
            if (readLinkState() == 4) {
                session->state++;
                session->unk36 = 0;
            }
            break;
        case 0xB6:
            if (session->unk36++ < 0x20) {
                break;
            }
            session->state = 0x12C;
            session->unk36 = 0;
            session->unk74 = 1;
            break;
        case 0x50:
            if (session->unk78 != 0) {
                closeLinkList(session);
                session->unk36 = 0;
                session->state = 0x2332;
                break;
            }
            switch (getPartnerLinkAid()) {
                case 0:
                    if (readLinkState() == 6) {
                        drawLinkStatusRow(session, session->unk74);
                        session->unk74 = 0;
                    }
                    break;
                case 1:
                    break;
            }
            break;
        case 0x51:
            session->state = 0x5A;
            session->unk36 = 0;
            session->step  = 0;
            break;
        case 0x52:
            dispatchLinkMode(0xB, 0);
            session->state = 0x78;
            session->unk36 = 0;
            session->step  = 0;
            break;
        case 0x53:
            session->state = 0x2346;
            session->unk36 = 0;
            session->step  = 0;
            break;
        case 0x55:
            dispatchLinkMode(0xB, 0);
            session->state = 0x64;
            session->unk36 = 0;
            session->step  = 0;
            break;
        case 0x56:
            dispatchLinkMode(0xB, 0);
            session->state = 0x6E;
            session->unk36 = 0;
            session->step  = 0;
            break;
        case 0x57:
            freeMainSprite(session->work->unk14C[1]);
            session->work->unk14C[1] = -1;
            addMainSpriteFlags(session->work->unk14C[0], 0x10);
            session->state = 0x96;
            session->unk36 = 0;
            session->step  = 0;
            break;
        case 0x5a:
            if (readLinkState() == 6) {
                choice  = session->choice;
                partner = (struct LinkPartnerRow *) ((u8 *) getScannedParentBeacon(choice[0] - 1) + 4);
                memcpy(session->unk24, partner, 0x34);
                session->unk4C = ((struct LinkPartnerRow *) session->unk24)->unk19;
                clearMainBgArea(0, 0, 0x20, 0x18);
                dispatchLinkMode(6, choice[0] - 1);
                freeMainSprite(session->work->unk14C[1]);
                session->work->unk14C[1] = -1;
                session->unk74           = 1;
                session->state           = 0x12C;
            }
            break;
        case 0x78:
            freeMainSprite(session->work->unk14C[1]);
            session->work->unk14C[1] = -1;
            session->state++;
            session->unk36 = 0;
            break;
        case 0x79:
            switch (session->kind) {
                case LINK_KIND(LINK_TRADE):
                    session->state = 0xB4;
                    break;
                case LINK_KIND(LINK_TRAINING):
                    addMainSpriteFlags(session->work->unk14C[0], 0x10);
                    session->state = 0x82;
                    break;
                case LINK_KIND(LINK_MATCHING):
                    session->state = 0xB4;
                    break;
                case LINK_KIND(LINK_BATTLE):
                    session->state = 0xB4;
                    break;
                case LINK_KIND(LINK_WIFI):
                    session->state = 0xB4;
                    break;
            }
            session->unk36 = 0;
            session->unk74 = 1;
            break;
        case 0x64:
            freeMainSprite(session->work->unk14C[1]);
            session->work->unk14C[1] = -1;
            session->state++;
            session->unk36 = 0;
            break;
        case 0x65:
            session->state = 0x46;
            break;
        case 0x6e:
            session->state = 0x46;
            session->unk36 = 0;
            break;
        case 0x82:
            openTrainingChoicePrompt(session);
            session->state = 0x8C;
            break;
        case 0x8c:
            break;
        case 0x8d:
            if (session->unk4C == 0 && (countDigimonWithStatus2Or4() >= 1 || countKeptDigimon() >= 0x28)) {
                session->state = 0x96;
            } else {
                session->state = 0xB4;
            }
            break;
        case 0x95:
            session->state = 0xA0;
            break;
        case 0x96:
            openFarmMessage(0x99, 1, 8, 5, 5, 6);
            session->state++;
            break;
        case 0x97:
            if ((getPadPressed() & PAD_BUTTON_A) != 0 || getTouchPressed() != 0) {
                closeMessageWindow();
                session->state++;
            }
            break;
        case 0x98:
            session->state = 0xA0;
            session->unk36 = 0;
            session->step  = 0;
            break;
        case 0xA0:
            session->state = 0x46;
            break;
        case 0xaa:
            copies[0].bg        = 1;
            copies[0].unk2      = 0;
            copies[0].unk4      = 0;
            copies[0].x         = 0;
            copies[0].y         = 0;
            copies[0].srcX      = 0;
            copies[0].srcY      = 0;
            copies[0].width     = 0x20;
            copies[0].height    = 0x18;
            copies[0].src       = NULL;
            copies[0].srcWidth  = 0x20;
            copies[0].srcHeight = 0x20;
            copyMainBgScreenAndFlush((u8 *) &copies[0]);
            freeMainSprite(session->work->unk14C[0]);
            session->work->unk14C[0] = -1;
            if (session->work->unk15C[1] != -1) {
                freeMainSprite(session->work->unk15C[1]);
                session->work->unk15C[1] = -1;
            }
            session->state++;
            break;
        case 0xab:
            setTextArg(0, session->unk24);
            openFarmMessage(0x9A, 1, 8, 5, 5, 6);
            session->state++;
            break;
        case 0xac:
            if ((getPadPressed() & PAD_BUTTON_A) != 0 || getTouchPressed() != 0) {
                openFarmMessage(0x9B, 1, 8, 5, 5, 6);
                session->state++;
            }
            break;
        case 0xad:
            if ((getPadPressed() & PAD_BUTTON_A) != 0 || getTouchPressed() != 0) {
                closeMessageWindow();
                session->state++;
            }
            break;
        case 0xae:
            putMainBgGraphics(&session->work->bgs[2], 1, 0xA, 0, 0, 0, 1, 0x1F, 0x17, 0x20, 0x20);
            G2_SetBlendAlpha(2, 0x21, 8, 8);
            session->work->unk14C[0] = createMainSprite(0x3F7, 0x18, 0x20, 3, 0);
            addMainSpriteFlags(session->work->unk14C[0], 0x10);
            if (session->work->unk15C[1] == -1) {
                session->work->unk15C[1] = createMainSprite(0x40C, 0, 0xAC, 1, 0);
            }
            session->state = 0x140;
            break;
        case 0x12c:
            if (session->unk78 != 0) {
                closeLinkPrompt(session);
                session->unk36 = 0;
                session->state = 0x2332;
                break;
            }
            if (readLinkState() == 1) {
                session->unk36 = 0;
                session->state = 0x14A;
                addMainSpriteFlags(session->work->unk14C[0], 0x10);
                openFarmMessage(0xE8, 1, 8, 5, 5, 6);
                break;
            }
            switch (getPartnerLinkAid()) {
                case 0:
                    if (readLinkState() == 8) {
                        ((struct LinkPartnerRow *) session->unk20)->name   = save->playerName;
                        ((struct LinkPartnerRow *) session->unk20)->rank   = save->unk3E34;
                        ((struct LinkPartnerRow *) session->unk20)->score  = save->unk3E38;
                        ((struct LinkPartnerRow *) session->unk20)->wins   = save->linkRecords.linkWins;
                        ((struct LinkPartnerRow *) session->unk20)->losses = save->linkRecords.linkLosses;
                        ((struct LinkPartnerRow *) session->unk20)->visits = save->linkRecords.visits;
                        ((struct LinkPartnerRow *) session->unk20)->unk19  = 0;
                        ((struct LinkPartnerRow *) session->unk20)->unk1C  = save->unk1E0;
                        ((struct LinkPartnerRow *) session->unk20)->key    = session->work->unk168;
                        if (!isLinkTransferBusy()) {
                            startLinkTransfer((s32) session->unk20, 0x34, 1);
                        }
                        printLinkSystemText(session, session->unk74);
                        session->unk74 = 0;
                        if ((getPadPressed() & PAD_BUTTON_B) != 0 || isSpriteTapped((u16) session->work->unk15C[1]) != 0) {
                            session->state = 0x140;
                        }
                    } else if (readLinkState() == 9) {
                        session->state = 0x136;
                    }
                    break;
                case 1:
                    if (readLinkState() == 4) {
                        readSessionLinkPacket(session);
                        updateSessionBeacon(session, session->unk74);
                        session->unk74 = 0;
                        if ((getPadPressed() & PAD_BUTTON_B) != 0 || isSpriteTapped((u16) session->work->unk15C[1]) != 0) {
                            closeLinkPrompt(session);
                            session->state = 0x140;
                        }
                    }
                    break;
            }
            break;
        case 0x14a:
            if ((getPadPressed() & (PAD_BUTTON_A | PAD_BUTTON_B)) != 0 ||
                isSpriteTapped((u16) session->work->unk15C[1]) != 0) {
                closeMessageWindow();
                setMainSpriteFlags(session->work->unk14C[0], 1);
                session->unk36 = 0;
                session->state = 0x320;
            }
            break;
        case 0x136:
            flag = 0;
            switch (session->kind) {
                case LINK_KIND(LINK_TRADE):
                    session->state = 0x1F4;
                    flag           = 1;
                    break;
                case LINK_KIND(LINK_TRAINING):
                    if (session->unk4C == 1 && hasDigimonRecordUnk10C(session->unk24->unk1C) == 0) {
                        session->state = 0xAA;
                    } else {
                        session->state = 0x1F4;
                        flag           = 1;
                    }
                    break;
                case LINK_KIND(LINK_MATCHING):
                    session->state = 0x258;
                    flag           = 1;
                    break;
                case LINK_KIND(LINK_BATTLE):
                    session->state = 0x1F4;
                    flag           = 1;
                    break;
                case LINK_KIND(LINK_WIFI):
                    session->state = 0x2BC;
                    flag           = 1;
                    break;
            }
            if (flag != 0) {
                switch (getPartnerLinkAid()) {
                    case 0:
                        break;
                    case 1:
                        dispatchLinkMode(4, 0);
                        break;
                }
            }
            session->unk36 = 0;
            break;
        case 0x140:
            switch (getPartnerLinkAid()) {
                case 0:
                    break;
                case 1:
                    if (session->unk4A == 1) {
                        dispatchLinkMode(0xB, 0);
                    }
                    break;
            }
            session->unk36 = 0;
            session->state = 0x320;
            break;
        case 0x1f4:
            session->unk74 = 1;
            freeLinkSessionResources();
            session->state = 0x1FE;
            break;
        case 0x1fe:
            if (readLinkState() == 1 || session->unk78 != 0) {
                session->state = 0x233c;
            } else if (getPartnerLinkAid() != 0 && countLinkedConsoles() == 1) {
                session->state = 0x233c;
            }
            break;
        case 0x208:
            session->unk74 = 1;
            freeLinkSessionResources();
            session->state = 0x212;
            break;
        case 0x212:
            break;
        case 0x21c:
            session->unk74 = 1;
            freeLinkSessionResources();
            session->state = 0x226;
            break;
        case 0x226:
            break;
        case 0x320:
            if (session->unk36++ < 8) {
                break;
            }
            if (getPartnerLinkAid() == 0) {
                clearMainBgArea(8, 0x10, 0x16, 2);
                drawMainBgText(8, 0x10, getMenuHelpText(0x48), 0, session->work->unk178);
            }
            session->unk74 = 1;
            session->state++;
            session->unk36 = 0;
            break;
        case 0x321:
            result = getPartnerLinkAid();
            switch (result) {
                case 0:
                    session->unk36 = 0;
                    session->state = 0x32;
                    break;
                case 1:
                    session->unk36 = 0;
                    session->state = 0x32;
            }
            break;
        case 0x258:
            stepBattleLinkExchange(session);
            break;
        case 0x259:
            session->state = 0x208;
            session->unk36 = 0;
            session->step  = 0;
            break;
        case 0x261:
            session->state = 0x2332;
            session->unk36 = 0;
            session->step  = 0;
            break;
        case 0x2bc:
            copies[1].bg        = 1;
            copies[1].unk2      = 0;
            copies[1].unk4      = 0;
            copies[1].x         = 0;
            copies[1].y         = 0;
            copies[1].srcX      = 0;
            copies[1].srcY      = 0;
            copies[1].width     = 0x20;
            copies[1].height    = 0x18;
            copies[1].src       = NULL;
            copies[1].srcWidth  = 0x20;
            copies[1].srcHeight = 0x20;
            copyMainBgScreenAndFlush((u8 *) &copies[1]);
            freeMainSprite(session->work->unk14C[0]);
            session->work->unk14C[0] = -1;
            if (session->work->unk15C[1] != -1) {
                freeMainSprite(session->work->unk15C[1]);
                session->work->unk15C[1] = -1;
            }
            session->state++;
            break;
        case 0x2bd:
            if (addWifiFriendByKey((s32) data_021db618, (s32) ((struct LinkPartnerRow *) session->unk24)->key,
                                   (s32) (((struct LinkPartnerRow *) session->unk24)->key >> 32)) == 3) {
                addWifiFriendData((struct WifiData *) data_021db618, session->unk24->unk20);
            }
            /* match depends on loading the key's high word directly: reading it
             * through the 64-bit field makes mwcc use r4 instead of r3. */
            copyExchangePartnerRow((struct WifiData *) data_021db618, (s32) ((struct LinkPartnerRow *) session->unk24)->key,
                                   (s32) * (s32 *) ((u8 *) session->unk24 + 0x30),
                                   (s32) ((struct LinkPartnerRow *) session->unk24)->friendData.bytes, session->unk24);
            setTextArg(0, session->unk24);
            openFarmMessage(0xAA, 1, 8, 5, 5, 6);
            session->state++;
            break;
        case 0x2be:
            if ((getPadPressed() & PAD_BUTTON_A) != 0 || getTouchPressed() != 0) {
                openFarmMessage(0x95, 1, 8, 5, 5, 6);
                session->state++;
            }
            break;
        case 0x2bf:
            runSaveWriter();
            requestSaveWriter1And3();
            session->state++;
            break;
        case 0x2c0:
            if (runSaveWriter() != 1) {
                session->state = 0x2C6;
                break;
            }
            if (isSaveWriterIdle() == 0) {
                break;
            }
            openFarmMessage(0x96, 1, 8, 5, 5, 6);
            session->state++;
            break;
        case 0x2c1:
            if ((getPadPressed() & PAD_BUTTON_A) != 0 || getTouchPressed() != 0) {
                closeMessageWindow();
                session->state++;
            }
            break;
        case 0x2c2:
            session->state = 0x21C;
            break;
        case 0x2c6:
            openFarmMessage(0x97, 1, 8, 5, 5, 6);
            session->state++;
            break;
        case 0x2c7:
            break;
        case 0x2c8:
            session->state = 0x21C;
            break;
        case 0x2332:
            copies[2].bg        = 1;
            copies[2].unk2      = 0;
            copies[2].unk4      = 0;
            copies[2].x         = 0;
            copies[2].y         = 0;
            copies[2].srcX      = 0;
            copies[2].srcY      = 0;
            copies[2].width     = 0x20;
            copies[2].height    = 0x18;
            copies[2].src       = NULL;
            copies[2].srcWidth  = 0x20;
            copies[2].srcHeight = 0x20;
            copyMainBgScreenAndFlush((u8 *) &copies[2]);
            freeMainSprite(session->work->unk14C[0]);
            session->work->unk14C[0] = -1;
            if (session->work->unk15C[1] != -1) {
                freeMainSprite(session->work->unk15C[1]);
                session->work->unk15C[1] = -1;
            }
            session->state++;
            break;
        case 0x2333:
            openFarmMessage(0x81, 1, 8, 5, 5, 6);
            dispatchLinkMode(2, 0);
            session->unk3C = 0;
            session->state++;
            break;
        case 0x2334:
            if ((getPadPressed() & PAD_BUTTON_A) != 0 || getTouchPressed() != 0) {
                closeMessageWindow();
                freeLinkSessionResources();
                setLinkSessionResultCode(3);
                session->state = 0x2364;
            }
            break;
        case 0x233c:
            session->state++;
            break;
        case 0x233d:
            setLinkSessionResultCode(3);
            dispatchLinkMode(2, 0);
            session->unk3C = 0;
            session->state = 0x2364;
            break;
        case 0x2346:
            freeLinkSessionResources();
            session->state++;
            break;
        case 0x2347:
            setLinkSessionResultCode(2);
            dispatchLinkMode(2, 0);
            session->unk3C = 0;
            session->state = 0x2364;
            break;
        case 0x235a:
            freeLinkSessionResources();
            setLinkSessionResultCode(2);
            session->state = 0x2364;
            break;
        case 0x2364:
            break;
        case 0x270f:
            if (readLinkState() == 0) {
                endTask(session);
            }
            break;
    }
    updateLocalLinkIcons();
}

/* Fills the link beacon with the session's kind and its own row, and redraws
 * the prompt's message when the status changes. */
void updateSessionBeacon(struct LinkSession *session, s32 reset) {
    struct LinkSaveView *save;
    struct LinkBeaconData *data;
    struct LinkPartnerRow *row;
    s32 *state;
    u16 *p8;
    s8 *p4;

    session->unk4A = 0;
    save           = (struct LinkSaveView *) &data_021db5f8;
    if (reset != 0) {
        /* match depends on these pointer locals and the while (1) block: they
         * keep the global address loads inside the branch while preventing
         * mwcc from folding the stores into the argument setup (r6/r7). */
        p8 = &data_021b77c8;
        p4 = &data_021b77c4;
        while (1) {
            *p8 = 0;
            *p4 = -1;
            clearMainBgArea(4, 9, 0x18, 6);
            break;
        }
    }
    data            = getLocalBeacon();
    row             = &data->row;
    data->kind      = session->kind;
    row->name       = save->playerName;
    row->rank       = save->unk3E34;
    row->score      = save->unk3E38;
    row->wins       = save->linkRecords.linkWins;
    row->losses     = save->linkRecords.linkLosses;
    row->visits     = save->linkRecords.visits;
    row->unk19      = session->unk4C;
    row->unk1C      = save->unk1E0;
    row->friendData = *(struct FriendData *) session->unk20->unk20;
    row->key        = session->work->unk168;
    /* match depends on calling the getLinkedConsoleBitmap wrapper: wifi.h declares it
     * void, but it tail-calls func_020b7604 and returns its u16 result. */
    session->unk4A = ((u16(*)(void)) getLinkedConsoleBitmap)();
    if (session->unk4A == 1) {
        if (session->unk4A != data_021b77c8) {
            closeLinkPrompt(session);
            clearMainBgArea(0, 0xC, 0x20, 6);
            if (session->kind == LINK_KIND(LINK_WIFI)) {
                drawMainBgTextWithFlags(8, 0x10, getMenuHelpText(0x40), 0, session->work->unk178, 0);
            } else {
                drawMainBgTextWithFlags(8, 0x10, getMenuHelpText(0x2C), 0, session->work->unk178, 0);
            }
            data_021b77c8 = session->unk4A;
        }
    } else if (session->unk4A != data_021b77c8) {
        clearMainBgArea(7, 0x10, 0x14, 2);
        if (session->kind == LINK_KIND(LINK_WIFI)) {
            drawMainBgTextWithFlags(4, 0xC, getMenuHelpText(0x41), 0, session->work->unk178, 0);
            drawMainBgTextWidth(7, 0x10, getMenuHelpText(0x42), 0, session->work->unk17A[4], 0, 0x10);
            drawMainBgTextWidth(0x12, 0x10, getMenuHelpText(0x43), 0, session->work->unk17A[5], 0, 0x10);
        } else {
            drawMainBgTextWithFlags(4, 0xC, getMenuHelpText(0x2D), 0, session->work->unk178, 0);
            drawMainBgTextWithFlags(7, 0x10, getMenuHelpText(0x2E), 0, session->work->unk17A[4], 0);
            drawMainBgTextWithFlags(0x12, 0x10, getMenuHelpText(0x2F), 0, session->work->unk17A[5], 0);
        }
        data_021b77c8 = session->unk4A;
    }
    /* match depends on the state pointer being held in one local: mwcc loads
     * its address once before the kind's jump table. */
    state = (s32 *) &data_021b77c4;
    switch (session->kind) {
        case LINK_KIND(LINK_TRADE):
            drawTradePartnerRow(session, 0, state);
            break;
        case LINK_KIND(LINK_TRAINING):
            drawTrainingPartnerRow(session, 0, state);
            break;
        case LINK_KIND(LINK_MATCHING):
            drawMatchingPartnerRow(session, 0, state);
            break;
        case LINK_KIND(LINK_BATTLE):
            drawBattlePartnerRow(session, 0, state);
            break;
        case LINK_KIND(LINK_WIFI):
            drawWifiPartnerRow(session, 0, state);
            break;
    }
}

/* Shows or draws the link's four-hole status row for the session's mode. */
void drawLinkStatusRow(struct LinkSession *session, s32 reset) {
    s32 i;

    if (reset != 0) {
        for (i = 0; i < 4; i++) {
            data_021b77e8[i] = -1;
        }
    }
    takeParentListChangedFlag();
    clearMainBgArea(0, 0x10, 0x20, 2);
    if (session->kind == LINK_KIND(LINK_WIFI)) {
        drawMainBgTextWithFlags(8, 0x10, getMenuHelpText(0x3F), 0, session->work->unk178, 0);
    } else {
        drawMainBgTextWithFlags(0xA, 0x10, getMenuHelpText(0x2B), 0, session->work->unk178, 0);
    }
    session->unk40 = 4;
    for (i = 0; i < session->unk40; i++) {
        switch (session->kind) {
            case LINK_KIND(LINK_TRADE):
                drawTradeStatusRow(session, i, &data_021b77e8[i]);
                break;
            case LINK_KIND(LINK_TRAINING):
                drawTrainingStatusRow(session, i, &data_021b77e8[i]);
                break;
            case LINK_KIND(LINK_MATCHING):
                drawMatchingStatusRow(session, i, &data_021b77e8[i]);
                break;
            case LINK_KIND(LINK_BATTLE):
                drawBattleStatusRow(session, i, &data_021b77e8[i]);
                break;
            case LINK_KIND(LINK_WIFI):
                drawExchangeFriendRow(session, i, &data_021b77e8[i]);
                break;
        }
    }
}

/* Prints system text 0x3D with the session's unk178, when show is set. */
void printLinkSystemText(struct LinkSession *session, s32 show) {
    if (show == 0) {
        return;
    }
    clearMainBgArea(0, 0x10, 0x20, 2);
    drawMainBgText(8, 0x10, getMenuHelpText(0x3D), 0, (s32) session->work->unk178);
}

/* Reads the received link packet and copies its data into the block its type
 * names; returns the packet's type. */
u8 readSessionLinkPacket(struct LinkSession *session) {
    struct LinkPacket *packet;

    getSendPacket();
    packet = getReceivedPacket(getPartnerLinkAid() == 1);
    /* match depends on the default arm being first: mwcc predicates its store
     * into the case 5 fallthrough. */
    switch (packet->type) {
        default:
            session->unk70 = 0;
            break;
        case 5:
            memcpy((u8 *) &session->unk70 + packet->offset, packet->data, packet->size);
            break;
        case 4:
            memcpy((u8 *) session->unk60[1] + packet->offset, packet->data, packet->size);
            break;
        case 1:
            memcpy((u8 *) session->unk24 + packet->offset, packet->data, packet->size);
            break;
    }
    return packet->type;
}

/* Clears both screens' backgrounds, sprites and blending. */
void clearLinkScreens(void) {
    MI_CpuClearFast((void *) HW_BG_VRAM, HW_BG_VRAM_SIZE);
    MI_CpuClearFast((void *) HW_OBJ_VRAM, HW_OBJ_VRAM_SIZE);
    MI_CpuClearFast((void *) HW_OAM, HW_OAM_SIZE);
    GX_ResetBankForBG();
    GX_ResetBankForOBJ();
    GX_ResetBankForBGExtPltt();
    GX_ResetBankForOBJExtPltt();
    MI_CpuClearFast((void *) HW_DB_BG_VRAM, HW_DB_BG_VRAM_SIZE);
    MI_CpuClearFast((void *) HW_DB_OBJ_VRAM, HW_DB_OBJ_VRAM_SIZE);
    MI_CpuClearFast((void *) HW_DB_OAM, HW_OAM_SIZE);
    GX_ResetBankForSubBG();
    GX_ResetBankForSubOBJ();
    GX_ResetBankForSubBGExtPltt();
    GX_ResetBankForSubOBJExtPltt();
    G2_BlendNone();
    G2S_BlendNone();
}

/* Loads the link screen's fonts. */
void loadLinkScreenFonts(void) {
    loadSubFontEntry(2, 0, 0xF);
    loadSubFontEntry(1, 1, 0xF);
    loadSubFontEntry(4, 2, 0xF);
    loadSubFontEntry(5, 3, 0xF);
    loadSubFontEntry(3, 4, 0xF);
    loadMainFontEntry(2, 5, 0xE);
    loadMainFontEntry(0, 7, 0xF);
}

/* Frees the link screen's fonts. */
void freeLinkScreenFonts(void) {
    releaseSubGfxSlotsWithFile(2);
    releaseSubGfxSlotsWithFile(1);
    releaseSubGfxSlotsWithFile(4);
    releaseSubGfxSlotsWithFile(5);
    releaseSubGfxSlotsWithFile(3);
    releaseMainGfxSlotsWithFile(2);
    releaseMainGfxSlotsWithFile(1);
    releaseMainGfxSlotsWithFile(0);
}

/* Shows the link level icon on the sub screen, at the top right corner. */
void showSubLinkIcon(s32 palette, u16 unk12) {
    if (SUB_LINK_ICON == -1) {
        SUB_LINK_ICON = createMainSprite(0x3F2, 0xF0, 0, palette, unk12);
        setMainSpriteBgPriority(SUB_LINK_ICON, 0);
        setMainSpriteUnk1D(SUB_LINK_ICON, 0);
    } else {
        freeMainSprite(SUB_LINK_ICON);
        SUB_LINK_ICON = createMainSprite(0x3F2, 0xF0, 0, palette, unk12);
        setMainSpriteBgPriority(SUB_LINK_ICON, 0);
        setMainSpriteUnk1D(SUB_LINK_ICON, 0);
    }
}

/* Shows the link level icon on the main screen, at the top right corner,
 * freeing the other one first. */
void showMainLinkIcon(s32 palette, u16 unk12) {
    s32 sprite;

    if (MAIN_LINK_ICON == -1) {
        sprite         = createSubSprite(0x3F2, 0xF0, 0, palette, unk12);
        MAIN_LINK_ICON = sprite;
        setSubSpriteBgPriority(sprite, 0);
        setSubSpriteUnk1D(MAIN_LINK_ICON, 0);
        return;
    }
    freeSubSprite(SUB_LINK_ICON);
    sprite         = createSubSprite(0x3F2, 0xF0, 0, palette, unk12);
    MAIN_LINK_ICON = sprite;
    setSubSpriteBgPriority(sprite, 0);
    setSubSpriteUnk1D(MAIN_LINK_ICON, 0);
}

/* Frees the sub screen's link level icon. */
s32 freeSubLinkIcon(void) {
    if (SUB_LINK_ICON == -1) {
        return SUB_LINK_ICON;
    }
    freeMainSprite();
    SUB_LINK_ICON = -1;
    return (s32) &SUB_LINK_ICON;
}

/* Frees the main screen's link level icon. */
s32 freeMainLinkIcon(void) {
    if (MAIN_LINK_ICON == -1) {
        return MAIN_LINK_ICON;
    }
    freeSubSprite();
    MAIN_LINK_ICON = -1;
    return (s32) &MAIN_LINK_ICON;
}

/* Shows the link level (0 to 3) of getLinkSignalLevel on the icons. */
void updateLocalLinkIcons(void) {
    s32 level;

    switch (getLinkSignalLevel()) {
        default:
        case 0:
            level = 0;
            break;
        case 1:
            level = 1;
            break;
        case 2:
            level = 2;
            break;
        case 3:
            level = 3;
            break;
    }
    if (SUB_LINK_ICON != -1) {
        setMainSpriteAnim(SUB_LINK_ICON, level, -1);
    }
    if (MAIN_LINK_ICON != -1) {
        setSubSpriteAnim(MAIN_LINK_ICON, level, -1);
    }
}

/* Opens the link screen's list: its cursor, its sprite and its five
 * buttons. */
void openLinkList(struct LinkSession *session) {
    s32 i;

    if (session->buttons != -1) {
        return;
    }
    if (session->work->cursorSprite == -1) {
        session->work->cursorSprite = createMainSprite(0x40E, data_021357ac[0], data_021357ac[1], 2, 0);
    }
    if (session->work->unk164 == -1) {
        session->work->unk164 = createMainSprite(0x3F8, 0x20, 0xAC, 1, 0);
    }
    session->buttons = createButtonGroup(0, session->choice[0], onLinkListButton);
    for (i = 0; i < 5; i++) {
        addRectButton(data_021357ac[i * 4], data_021357ac[i * 4 + 1], data_021357ac[i * 4 + 2], data_021357ac[i * 4 + 3], 0,
                      session->buttons);
    }
    findTask(session->buttons);
    setMainSpritePos(session->work->cursorSprite, data_021357ac[session->choice[0] * 4],
                     data_021357ac[session->choice[0] * 4 + 1]);
}

/* Closes the link screen's list: its buttons, its cursor and its sprite. */
void closeLinkList(struct LinkSession *session) {
    s32 buttons = session->buttons;

    if (buttons != -1 && buttons != -1) {
        closeButtonGroup(buttons);
        session->buttons = -1;
    }
    if (session->work->cursorSprite != -1) {
        freeMainSprite(session->work->cursorSprite);
        session->work->cursorSprite = -1;
    }
    if (session->work->unk164 != -1) {
        freeMainSprite(session->work->unk164);
        session->work->unk164 = -1;
    }
}

/* The link list's touch buttons callback: moves the cursor to the touched
 * button and takes the list's action on A, a tap, B or its two sprites. */
void onLinkListButton(s16 touched, s16 cursor, struct ButtonGroup *group) {
    s32 id;
    struct LinkSession *session;
    struct LinkPartnerRow *row;
    s32 changed;

    session = findTask(LINK_SESSION_TASK_ID);
    id      = getTaskId(group);
    changed = 0;
    if (touched != -1) {
        if (session->choice[0] != touched) {
            session->choice[1] = session->choice[0];
            session->choice[0] = touched;
            changed            = 1;
        }
    }
    if (changed != 0) {
        setMainSpritePos(session->work->cursorSprite, data_021357ac[session->choice[0] * 4],
                         data_021357ac[session->choice[0] * 4 + 1]);
    }
    if (readLinkState() != 6) {
        return;
    }
    if (session->choice[0] > 0) {
        row = &((struct LinkBeaconData *) getScannedParentBeacon(session->choice[0] - 1))->row;
    }
    if ((getPadPressed() & PAD_BUTTON_A) != 0 || takeButtonGroupTap(id) != 0) {
        if (session->choice[0] > 0 && hasScannedParent(session->choice[0] - 1) != 0) {
            if (session->kind == LINK_KIND(LINK_TRAINING) && row->unk19 == 0 &&
                (countDigimonWithStatus2Or4() >= 1 || countKeptDigimon() >= 0x28)) {
                closeLinkList(session);
                session->state += 7;
                return;
            }
            if ((session->unk48 & (1 << (session->choice[0] - 1))) != 0) {
                closeLinkList(session);
                session->state += 1;
            }
            return;
        }
        if (session->choice[0] != 0) {
            return;
        }
        closeLinkList(session);
        session->state += 2;
        return;
    }
    if ((getPadPressed() & PAD_BUTTON_B) != 0 || isSpriteTapped((u16) session->work->unk15C[1]) != 0) {
        closeLinkList(session);
        session->state += 3;
        return;
    }
    if ((getPadPressed() & PAD_BUTTON_X) != 0 || isSpriteTapped((u16) session->work->unk164) != 0) {
        closeLinkList(session);
        session->state += 5;
        return;
    }
    if (session->unk36++ < 0xF0) {
        return;
    }
    closeLinkList(session);
    session->state += 6;
}
