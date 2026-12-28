#include "link/link_session.h"
#include "engine/bg/bg_layers.h"
#include "engine/bg/bg_screen_task.h"
#include "engine/data.h"
#include "engine/debug/debug_print.h"
#include "engine/libs.h"
#include "engine/palette/palette_buffers.h"
#include "engine/save/progress.h"
#include "engine/sprite/sprite_create.h"
#include "engine/system/display.h"
#include "engine/system/display_modes.h"
#include "engine/system/system.h"
#include "field/actors/actor_create.h"
#include "field/actors/actor_tasks.h"
#include "link/link_screen.h"
#include "link/link_start.h"
#include "link/wifi.h"

/* The first 12 bytes of data_021e5d00, a friend's data (strongly inferred to
 * be NitroDWC's DWCFriendData): startLinkSessionWithoutSavePrompt copies them into the link
 * session's unk20 block. */
struct FriendData {
    u8 bytes[12];
};

/* Starts the link session: makes its task, allocates its blocks and sets up
 * its state. */
void startLinkSessionWithoutSavePrompt(s32 mode) {
    struct LinkSession *session;
    u8 *block;

    closeDebugPrint();
    stopDebugPrint();
    setupDisplayModeScreens(9);
    session              = (struct LinkSession *) createTask(runLinkSession, 0x103);
    session->task.onEnd  = onLinkSessionEnd;
    LINK_SESSION_TASK_ID = getTaskId(session);
    LINK_SESSION         = session;
    session->work        = heapAlloc(sizeof(struct LinkSessionWork), 4);
    memset(session->work, 0, sizeof(struct LinkSessionWork));
    session->unk20 = heapAlloc(sizeof(struct LinkBlock), 4);
    memset(session->unk20, 0, sizeof(struct LinkBlock));
    session->unk24 = heapAlloc(sizeof(struct LinkBlock), 4);
    memset(session->unk24, 0, sizeof(struct LinkBlock));
    session->choice  = heapAlloc(4, 4);
    block            = (u8 *) session->choice;
    block[0]         = 0;
    block[1]         = 0;
    block[2]         = 0;
    block[3]         = 0;
    session->buttons = -1;
    session->state   = 0;
    session->step    = 0;
    session->unk34   = 0x28;
    session->unk36   = 0;
    setLinkSessionResultCode(1);
    session->unk40 = 0;
    session->unk48 = 0;
    session->unk4A = 0;
    session->unk4C = 0;
    session->unk74 = 0;
    session->unk78 = 0;
    switch (mode) {
        case LINK_TRADE:
            session->kind = LINK_KIND(LINK_TRADE);
            break;
        case LINK_TRAINING:
            session->kind = LINK_KIND(LINK_TRAINING);
            break;
        case LINK_MATCHING:
            session->kind = LINK_KIND(LINK_MATCHING);
            break;
        case LINK_BATTLE:
            session->kind = LINK_KIND(LINK_BATTLE);
            break;
        case LINK_WIFI:
            session->kind = LINK_KIND(LINK_WIFI);
            break;
    }
    session->work->cursorSprite = -1;
    session->work->unk14C[0]    = -1;
    session->work->unk14C[1]    = -1;
    session->work->sprites[0]   = -1;
    session->work->sprites[1]   = -1;
    session->work->unk15C[0]    = -1;
    session->work->unk15C[1]    = -1;
    session->work->unk164       = -1;
    session->work->unk178       = allocMainVram(2, 0x40);
    session->work->unk17A[0]    = allocMainVram(2, 0x2C);
    session->work->unk17A[1]    = allocMainVram(2, 0x2C);
    session->work->unk17A[2]    = allocMainVram(2, 0x2C);
    session->work->unk17A[3]    = allocMainVram(2, 0x2C);
    session->work->unk17A[4]    = allocMainVram(2, 0x20);
    session->work->unk17A[5]    = allocMainVram(2, 0x20);
    session->unk3C              = 1;
    session->unk60[0]           = 0;
    session->unk60[1]           = 0;
    session->unk60[2]           = 0;
    session->unk6C              = 0;
    session->unk70              = 0;
    /* match depends on copying the 12 bytes as a struct: it gives the
     * original's two-byte copy loop. */
    *(struct FriendData *) session->unk20->unk20 = *(struct FriendData *) createWifiExchangeToken(data_021db618);
    session->work->unk168                        = getWifiFriendKey(data_021db618);
}

/* The link session's onEnd: frees its four blocks. */
void onLinkSessionEnd(void) {
    struct LinkSession *session;
    void *block;

    session = (struct LinkSession *) getCurrentTask();
    block   = session->work;
    heapFree(block);
    session->work = NULL;
    block         = session->unk20;
    heapFree(block);
    session->unk20 = NULL;
    block          = session->unk24;
    heapFree(block);
    session->unk24 = NULL;
    block          = session->choice;
    heapFree(block);
    session->choice      = NULL;
    LINK_SESSION_TASK_ID = -1;
    LINK_SESSION         = NULL;
    setDisplayFlag2();
}

/* Ends the link session, if there is one. */
void endLinkSession(void) {
    struct LinkSession *session;

    if (LINK_SESSION == NULL) {
        return;
    }
    session = findTask(LINK_SESSION_TASK_ID);
    if (session->unk3C != 0) {
        dispatchLinkMode(2, 0);
    }
    session->state = LINK_STATE_END;
}

/* Frees what the link session owns, if there is one. */
void freeLinkSessionResources(void) {
    struct LinkSession *session;

    if (LINK_SESSION == NULL) {
        return;
    }
    session = (struct LinkSession *) findTask(LINK_SESSION_TASK_ID);
    if (session->buttons != -1) {
        closeButtonGroup(session->buttons);
        session->buttons = -1;
    }
    freeMainLinkIcon();
    freeMainSprites();
    freeSubSprites();
    deleteMainActors();
    deleteSubActors();
    endMainActorTask();
    endSubActorTask();
    freeBgGraphics(&session->work->bgs[1]);
    freeBgGraphics(&session->work->bgs[0]);
    freeBgGraphics(&session->work->bgs[2]);
    stopSubPaletteEffectsButFades(session->unk50);
    stopSubPaletteEffectsButFades(session->unk54);
    stopMainPaletteEffectsButFades(session->unk58);
    stopMainPaletteEffectsButFades(session->unk5C);
    freeLinkScreenFonts();
    clearLinkScreens();
}

/* A code for what the link session has come to, or 0. */
s32 getLinkSessionOutcome(void) {
    struct LinkSession *session;

    session = (struct LinkSession *) findTask(LINK_SESSION_TASK_ID);
    if (LINK_SESSION != NULL) {
        switch (session->kind) {
            case LINK_KIND(LINK_TRADE):
                if (session->state == 0x1FE && readLinkState() == 9) {
                    return 1;
                }
                break;
            case LINK_KIND(LINK_TRAINING):
                if (session->state == 0x1FE && readLinkState() == 9) {
                    if (session->unk4C == 0) {
                        return 2;
                    }
                    return 3;
                }
                break;
            case LINK_KIND(LINK_MATCHING):
                if (session->state == 0x212) {
                    return 4;
                }
                break;
            case LINK_KIND(LINK_BATTLE):
                if (session->state == 0x1FE && readLinkState() == 9) {
                    return 5;
                }
                break;
            case LINK_KIND(LINK_WIFI):
                if (session->state == 0x226) {
                    return 6;
                }
                break;
        }
    }
    return 0;
}

/* Whether a matching session is in its state 0x1FE or 0x212. */
BOOL isMatchingLinkSessionReady(void) {
    u16 state;
    struct LinkSession *session;

    session = findTask(LINK_SESSION_TASK_ID);
    if ((LINK_SESSION != NULL) && ((state = session->state, (state == 0x1FE)) || (state == 0x212)) &&
        (session->kind == LINK_KIND(LINK_MATCHING))) {
        return TRUE;
    }
    return FALSE;
}

/* Whether there is no link session. */
u8 isLinkSessionEnded(void) {
    u8 ended;

    if (LINK_SESSION == NULL) {
        ended = TRUE;
    } else {
        ended = FALSE;
    }
    return ended;
}

/* The link session's unk38, or 0 with no session. */
s32 getLinkSessionResultCode(void) {
    struct LinkSession *session;

    session = findTask(LINK_SESSION_TASK_ID);
    if (session != NULL) {
        return session->unk38;
    }
    return 0;
}

/* Clears the link session's unk38. */
void clearLinkSessionResultCode(void) {
    setLinkSessionResultCode(0);
}

/* Sets the link session's unk38. */
void setLinkSessionResultCode(s32 value) {
    struct LinkSession *session;

    session = findTask(LINK_SESSION_TASK_ID);
    if (session != NULL) {
        session->unk38 = value;
    }
}

/* Gives the link session three values, if all are set. */
void setLinkSessionExchangeBuffers(s32 a, s32 b, s32 c) {
    struct LinkSession *session;

    if (LINK_SESSION == NULL) {
        return;
    }
    if (a == 0) {
        return;
    }
    if (b == 0) {
        return;
    }
    if (c == 0) {
        return;
    }
    session           = findTask(LINK_SESSION_TASK_ID);
    session->unk60[0] = a;
    session->unk60[1] = b;
    session->unk60[2] = c;
}

/* Why a Digimon cannot be traded, from getTradeBlockMask's flags: 0 it can,
 * 2 to 5 a reason, -1 no session. */
s32 getTradeBlockReason(s32 digimon) {
    s32 flags;
    struct LinkSession *session;

    if (LINK_SESSION == NULL) {
        return -1;
    }
    session = findTask(LINK_SESSION_TASK_ID);
    if (session->unk24 == NULL) {
        return -1;
    }
    flags = getTradeBlockMask(digimon);
    if (flags != 0) {
        if (flags & 0x10) {
            return 2;
        }
        if (flags & 0x20) {
            return 3;
        }
        if (flags & 8) {
            return 4;
        }
        if (flags & 2) {
            return 5;
        }
        if (flags & 4) {
            return 5;
        }
    }
    return 0;
}

/* The unk1C of the link session's unk24 block, or 0. */
s32 getPartnerSaveId(void) {
    struct LinkSession *session;

    if (LINK_SESSION == NULL) {
        return 0;
    }
    if (LINK_SESSION->unk24 == NULL) {
        return 0;
    }
    session = findTask(LINK_SESSION_TASK_ID);
    return session->unk24->unk1C;
}

/* The link session's unk24 block, or NULL. */
struct LinkBlock *getPartnerRow(void) {
    if (LINK_SESSION == NULL) {
        return NULL;
    }
    if (LINK_SESSION->unk24 == NULL) {
        return NULL;
    }
    return ((struct LinkSession *) findTask(LINK_SESSION_TASK_ID))->unk24;
}
