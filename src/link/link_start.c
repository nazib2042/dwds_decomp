#include "link/link_start.h"
#include "engine/bg/bg_layers.h"
#include "engine/bg/bg_load.h"
#include "engine/bg/bg_screen_task.h"
#include "engine/data.h"
#include "engine/debug/debug_print.h"
#include "engine/input/touch.h"
#include "engine/libs.h"
#include "engine/palette/palette_buffers.h"
#include "engine/palette/palette_fade.h"
#include "engine/save/save_data.h"
#include "engine/sprite/sprite_create.h"
#include "engine/system/display_modes.h"
#include "engine/system/system.h"
#include "engine/text/font.h"
#include "engine/ui/digimon_list.h"
#include "engine/window/message_box.h"
#include "link/link_screen.h"
#include "link/link_session.h"
#include "link/wifi.h"
#include "link/wifi_friend_roster.h"
#include "link/wifi_friend_roster_data.h"

/* The friend data createWifiExchangeToken returns, copied into a link session's block. */
struct FriendData {
    u8 bytes[12];
};

/* One of the friend roster's text rows in the save: six halfwords, its
 * characters with 0xFFFF at the end. */
struct FriendTextRow {
    u16 text[6];
};

/* The save block's view of the friend roster's 16 text rows at offset 0x120. */
struct SaveFriendRows {
    u8 unk0[0x120];
    struct FriendTextRow rows[16];
};

/* Frees the program 104 task's pictures, backgrounds, sprites and fonts. */
void freeProgram104(struct Program104 *task) {
    stopSubPaletteEffectsButFades(task->unk24);
    stopMainPaletteEffectsButFades(task->unk28);
    freeBgGraphics(&task->work->bgs[0]);
    freeBgGraphics(&task->work->bgs[1]);
    freeMainSprites();
    freeSubSprites();
    clearWifiMenuScreens();
}

/* Whether script program 104 has ended. */
u8 isProgram104Ended(void) {
    u8 ended;

    if (PROGRAM_104 == NULL) {
        ended = TRUE;
    } else {
        ended = FALSE;
    }
    return ended;
}

/* Runs script program 104, which saves the game: it fades in the save screen,
 * asks for a name, waits on the save writer, then fades out and tears it down. */
void runProgram104(void) {
    struct Program104 *task = (struct Program104 *) getCurrentTask();
    s32 result;

    switch (task->state) {
        case 0:
            loadSubBgGraphicsDefault(task->work, 0xF, 3, 0);
            loadMainBgGraphicsDefault(&task->work->bgs[1], 0xF, 3, 0);
            fadeInMainPalette(0, 0x100, 0, 0, 4);
            fadeInMainPalette(0x900, 0x100, 0, 0, 4);
            fadeInMainPalette(0xA00, 0x7FD, 0, 0, 4);
            fadeInSubPalette(0, 0x100, 0, 0, 4);
            fadeInSubPalette(0x900, 0x100, 0, 0, 4);
            fadeInSubPalette(0xA00, 0x7FD, 0, 0, 4);
            task->state++;
            break;
        case 1:
            if (isMainPaletteEffectRunning(-1) == 1) {
                return;
            }
            task->unk24 = startSubPaletteFlash(2, 0xE, 6, 1, 10000);
            task->unk28 = startMainPaletteFlash(2, 0xE, 6, 1, 10000);
            task->state++;
            break;
        case 2:
            setNameEntry(3, 1, 0xC, &task->work->unk30);
            setNameEntryFlag();
            setNameEntryValues(2, 1);
            task->state++;
            break;
        case 3:
            startNameEntryScriptTask();
            task->state++;
            break;
        case 4:
            task->state = 0xA;
            break;
        case 10:
            if (isNameEntryArg2Two() != 0) {
                task->state++;
            }
            break;
        case 11:
            task->state++;
            break;
        case 12:
            loadSubFontEntry(2, 1, 0xF);
            task->state++;
            break;
        case 13:
            openFarmMessage(0x95, 1, 0, 9, 5, 2);
            task->state++;
            task->unk22 = 0;
            break;
        case 14:
            if (task->unk22++ <= 0x10) {
                return;
            }
            runSaveWriter();
            requestSaveWriter1And3();
            task->state++;
            task->unk22 = 0;
            break;
        case 15:
            result = runSaveWriter();
            if (result == 0 || result == -1) {
                closeMessageWindow();
                task->state = 0x2332;
                break;
            }
            if (isSaveWriterIdle() == 0) {
                return;
            }
            openFarmMessage(0x96, 1, 0, 9, 5, 2);
            task->state++;
            break;
        case 16:
            if ((getPadPressed() & 1) != 0 || getTouchPressed() != 0) {
                closeMessageWindow();
                task->state++;
            }
            break;
        /* match depends on case 17 and 0x2334 staying separate: the original
         * emits the same cleanup twice. */
        case 17:
            releaseMainGfxSlotsWithFile(2);
            task->state = 0x384;
            break;
        case 0x2332:
            openFarmMessage(0x97, 1, 0, 9, 5, 0x802);
            task->state++;
            break;
        case 0x2333:
            break;
        case 0x2334:
            releaseMainGfxSlotsWithFile(2);
            task->state = 0x384;
            return;
        case 0x384:
            fadeOutMainPalette(0, 0x100, 0, 0, 4);
            fadeOutMainPalette(0x900, 0x100, 0, 0, 4);
            fadeOutMainPalette(0xA00, 0x7FD, 0, 0, 4);
            fadeOutSubPalette(0, 0x100, 0, 0, 4);
            fadeOutSubPalette(0x900, 0x100, 0, 0, 4);
            fadeOutSubPalette(0xA00, 0x7FD, 0, 0, 4);
            task->state++;
            break;
        case 0x385:
            if (isMainPaletteEffectRunning(-1) == 1) {
                return;
            }
            freeProgram104(task);
            task->state++;
            break;
        case 0x386:
            endTask(task);
            break;
    }
}

/* Reads up to 12 halfword digits from a name's text as a base-10 number, ten
 * to the eleventh power per place: each digit is stored as 1 to 10, and a
 * 0xFFFF or an out-of-range code ends the number. */
s64 parseFriendCodeText(u16 *name) {
    u64 total = 0;
    u64 place = 100000000000ULL;
    s32 i;
    u16 code;

    for (i = 0; i < 12; i++) {
        code = name[i];
        if (code == 0xFFFF) {
            break;
        }
        if (code < 1) {
            break;
        }
        if (code > 10) {
            break;
        }
        /* match depends on place being multiplied before code - 1: it gives
         * the original's register order. */
        total += place * (u64) (code - 1);
        place = _ll_udiv(place, 10);
    }
    return total;
}

/* Gives the save's Wi-Fi user data the 64-bit key from parseFriendCodeText, and
 * returns what addWifiFriendByKey says of it. */
s32 registerFriendFromCodeText(u16 *name) {
    s64 key;

    key = parseFriendCodeText(name);
    return addWifiFriendByKey((s32) data_021db618, (s32) key, (s32) (key >> 32));
}

/* Clears the friend roster's text rows from index on after a friend is
 * deleted: it marks the first row empty and carries the rows' first five
 * halfwords on, ending each with 0xFFFF. */
void removeFriendRosterRow(s32 index) {
    s32 i;

    ((struct FriendTextRow *) data_021db718)[index].text[0] = 0xFFFF;
    for (i = index; i < 15; i++) {
        MI_CpuCopy8(&((struct FriendTextRow *) data_021db718)[i + 1], &((struct FriendTextRow *) data_021db718)[i],
                    sizeof(u16) * 5);
        ((struct SaveFriendRows *) &data_021db5f8)->rows[i].text[5] = 0xFFFF;
    }
    /* Row 15's first halfword, at save offset 0x120 + 15 * 12. */
    ((u16 *) &data_021db5f8)[0xEA] = 0xFFFF;
}

/* Calls runLinkStateMachine. */
void dispatchLinkMode(s32 mode, s32 unk) {
    runLinkStateMachine(mode, unk);
}

/* Resets the link session's globals and its icon sprites' slots. */
void resetLinkGlobals(void) {
    LINK_SESSION_TASK_ID = -1;
    LINK_SESSION         = NULL;
    SUB_LINK_ICON        = -1;
    MAIN_LINK_ICON       = -1;
}

/* Starts a link session (startLinkSessionWithoutSavePrompt's twin with a different starting
 * screen): makes its task, allocates its blocks and sets up its state. */
void startLinkSessionWithSavePrompt(s32 mode) {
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
    session->unk34   = 0x14;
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
    session->work->cursorSprite                  = -1;
    session->work->unk14C[0]                     = -1;
    session->work->unk14C[1]                     = -1;
    session->work->sprites[0]                    = -1;
    session->work->sprites[1]                    = -1;
    session->work->unk15C[0]                     = -1;
    session->work->unk15C[1]                     = -1;
    session->work->unk164                        = -1;
    session->work->unk178                        = allocMainVram(2, 0x40);
    session->work->unk17A[0]                     = allocMainVram(2, 0x2C);
    session->work->unk17A[1]                     = allocMainVram(2, 0x2C);
    session->work->unk17A[2]                     = allocMainVram(2, 0x2C);
    session->work->unk17A[3]                     = allocMainVram(2, 0x2C);
    session->work->unk17A[4]                     = allocMainVram(2, 0x20);
    session->work->unk17A[5]                     = allocMainVram(2, 0x20);
    session->unk3C                               = 0;
    session->unk60[0]                            = 0;
    session->unk60[1]                            = 0;
    session->unk60[2]                            = 0;
    session->unk6C                               = 0;
    session->unk70                               = 0;
    *(struct FriendData *) session->unk20->unk20 = *(struct FriendData *) createWifiExchangeToken(data_021db618);
    session->work->unk168                        = getWifiFriendKey(data_021db618);
}
