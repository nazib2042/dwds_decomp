#define LINK_WIFI_MATCHING_SCREEN_SOURCE
#include "link/wifi_matching_screen.h"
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
#include "engine/system/display.h"
#include "engine/system/system.h"
#include "engine/text/text_args.h"
#include "engine/text/text_banks.h"
#include "engine/ui/buttons.h"
#include "engine/ui/digimon_list.h"
#include "engine/window/message_box.h"
#include "farm/farm_groups.h"
#include "farm/farm_task.h"
#include "link/link_start.h"
#include "link/wifi.h"
#include "link/wifi_connect.h"
#include "link/wifi_matching.h"
#include "nitro/g2.h"
#include "title/title_menu.h"

/* The friend data createWifiExchangeToken returns, copied into the session's profile. */
struct FriendData {
    u8 bytes[12];
};

/* DWC_CheckHasProfile is a Wi-Fi library function without a header declaration. */
s32 DWC_CheckHasProfile();
void stepWifiMatchingMessageAndSave(struct WifiMatching *matching);
void stepWifiMatchingSetupAndError(struct WifiMatching *matching);
void stepWifiMatchingConfirmation(struct WifiMatching *matching);

/* The Wi-Fi matching session's task: steps its backgrounds, fonts, Wi-Fi
 * setup and its sub-state machines, and ends the task at the end. */
void runWifiMatching(void) {
    struct WifiMatching *matching;

    matching = (struct WifiMatching *) getCurrentTask();
    tickLinkStateMachine();
    updateWifiLinkIcons();
    /* match depends on the empty cases 0x64, 0x65, 0x2365 and the
     * jump-table cases 0x2374-0x2377 and 0x2379-0x2381: they give the
     * switch its original case tree and default jump-table targets. */
    switch (matching->unk28) {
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
            loadWifiMatchingFonts();
            loadSubBgGraphicsDefault(&matching->work->bgs[1], 0x72, 0, 0);
            loadMainBgGraphicsDefault(&matching->work->bgs[0], 0x72, 0, 0);
            matching->unk3C[0] = startSubPaletteFlash(1, 0xC, 6, 1, 0x2710);
            matching->unk3C[1] = startSubPaletteFlash(0x11, 8, 6, 1, 0x2710);
            matching->unk44[0] = startMainPaletteFlash(1, 0xC, 6, 1, 0x2710);
            matching->unk44[1] = startMainPaletteFlash(0x11, 8, 6, 1, 0x2710);
            matching->unk28++;
            break;
        case 1:
            showWifiLinkIcon(0, 0);
            matching->unk28 = 0x14;
            break;
        case 0x14:
            clearDisplayFlag4();
            clearDisplayFlag2();
            stepWifiMatchingConfirmation(matching);
            break;
        case 0x15:
            clearDisplayFlag4();
            clearDisplayFlag2();
            matching->unk28 = 0x28;
            matching->state = 0;
            matching->wait  = 0;
            matching->unk32 = 0;
            break;
        case 0x16:
            clearDisplayFlag4();
            clearDisplayFlag2();
            matching->unk28 = 0x2382;
            setWifiMatchingResult(2);
            matching->state = 0;
            matching->wait  = 0;
            matching->unk32 = 0;
            break;
        case 0x1D:
            clearDisplayFlag4();
            clearDisplayFlag2();
            matching->unk28 = 0x2382;
            setWifiMatchingResult(2);
            matching->state = 0;
            matching->wait  = 0;
            matching->unk32 = 0;
            break;
        case 0x28:
            clearDisplayFlag4();
            clearDisplayFlag2();
            openFarmMessage(0xC6, 1, 8, 0xA, 0xF, 4);
            matching->unk28++;
            break;
        case 0x29: {
            s32 answer = getMessageWindowResult();
            if (answer == 0) {
                matching->unk28 = 0x32;
                closeMessageWindow();
                return;
            } else if (answer == 1) {
                matching->unk28 = 0x2382;
                closeMessageWindow();
                setWifiMatchingResult(2);
                return;
            }
            break;
        }
        case 0x32:
            clearDisplayFlag4();
            clearDisplayFlag2();
            stepWifiMatchingSetupAndError(matching);
            break;
        case 0x33:
            matching->unk28 = 0x3C;
            matching->state = 0;
            matching->wait  = 0;
            matching->unk32 = 0;
            break;
        case 0x34:
            matching->unk28 = 0x2382;
            matching->state = 0;
            matching->wait  = 0;
            matching->unk32 = 0;
            setWifiMatchingResult(2);
            break;
        case 0x35:
            matching->unk28 = 0x3C;
            matching->state = 0x14;
            matching->wait  = 0;
            matching->unk32 = 0;
            break;
        case 0x3C:
            clearDisplayFlag4();
            clearDisplayFlag2();
            stepWifiMatchingMessageAndSave(matching);
            break;
        case 0x3D:
            matching->unk28 = 0x46;
            matching->state = 0;
            matching->wait  = 0;
            matching->unk32 = 0;
            break;
        case 0x3E:
            matching->unk28 = 0x270F;
            matching->state = 0;
            matching->wait  = 0;
            matching->unk32 = 0;
            break;
        case 0x45:
            matching->unk28 = 0x2328;
            matching->state = 0;
            matching->wait  = 0;
            matching->unk32 = 0;
            setWifiMatchingResult(3);
            break;
        case 0x46:
            stepWifiMatchingMatchFlow(matching);
            break;
        case 0x47:
            matching->unk28 = 0x235A;
            matching->state = 0;
            matching->wait  = 0;
            matching->unk32 = 0;
            matching->unk6F = 1;
            setWifiMatchingResult(1);
            break;
        case 0x48:
            matching->unk28 = 0x270F;
            matching->state = 0;
            matching->wait  = 0;
            matching->unk32 = 0;
            setWifiMatchingResult(2);
            break;
        case 0x49:
            matching->unk28 = 0x3C;
            matching->state = 1;
            matching->wait  = 0;
            matching->unk32 = 0;
            setWifiMatchingResult(2);
            break;
        case 0x4F:
            matching->unk28 = 0x2328;
            matching->state = 0;
            matching->wait  = 0;
            matching->unk32 = 0;
            setWifiMatchingResult(3);
            break;
        case 0x64:
        case 0x65:
            return;
        case 0x2328:
            showWifiError((struct WifiConnect *) matching);
            break;
        case 0x2329:
            matching->unk28 = 0x2332;
            matching->state = 0;
            matching->wait  = 0;
            matching->unk32 = 0;
            setWifiMatchingResult(3);
            break;
        case 0x2332:
            openFarmMessage(0xC3, 1, 8, 0xA, 0xF, 6);
            syncWifiSaveAndDispatch(2, 0);
            matching->unk28++;
            break;
        case 0x2333:
            if (readLinkState() != 0) {
                return;
            }
            if (matching->unk38 == 0) {
                copyRosterFriendRow((struct WifiData *) data_021db618, (s32) matching->partner->friendData, matching->partner);
            }
            openFarmMessage(0xC4, 1, 8, 0xA, 0xF, 6);
            matching->unk28++;
            break;
        case 0x2334:
            if ((getPadPressed() & 1) == 0 && getTouchPressed() == 0) {
                return;
            }
            closeMessageWindow();
            matching->unk28 = 0x235A;
            break;
        case 0x235A:
            openFarmMessage(0x95, 1, 8, 0xA, 0xF, 6);
            matching->unk28++;
            matching->wait = 0;
            break;
        case 0x235B:
            if (matching->wait++ < 0xC) {
                return;
            }
            runSaveWriter();
            requestSaveWriter1And3();
            matching->unk28++;
            matching->wait = 0;
            break;
        case 0x235C:
            if ((u32) (runSaveWriter() + 1) <= 1) {
                closeMessageWindow();
                matching->unk28 = 0x2364;
                return;
            }
            if (isSaveWriterIdle() == 0) {
                return;
            }
            openFarmMessage(0x96, 1, 8, 0xA, 0xF, 6);
            matching->unk28++;
            break;
        case 0x235D:
            if ((getPadPressed() & 1) == 0 && getTouchPressed() == 0) {
                return;
            }
            closeMessageWindow();
            matching->unk28++;
            break;
        case 0x235E:
            freeWifiMatching();
            matching->unk28++;
            break;
        case 0x235F:
            endTask(matching);
            break;
        case 0x2364:
            openFarmMessage(0x97, 1, 8, 0xA, 0xF, 0x806);
            matching->unk28++;
            break;
        case 0x2365:
            return;
        case 0x2382:
            if (readLinkState() != 0) {
                return;
            }
            freeWifiMatching();
            matching->unk28++;
            break;
        case 0x2383:
            endTask(matching);
            break;
        case 0x270F:
            if (readLinkState() != 0) {
                return;
            }
            if (matching->unk38 == 0) {
                copyRosterFriendRow((struct WifiData *) data_021db618, (s32) matching->partner->friendData, matching->partner);
            }
            matching->unk28 = 0x236E;
            break;
        case 0x236E:
            openFarmMessage(0x95, 1, 8, 0xA, 0xF, 6);
            matching->unk28++;
            matching->wait = 0;
            break;
        case 0x236F:
            if (matching->wait++ < 0xC) {
                return;
            }
            runSaveWriter();
            requestSaveWriter1And3();
            matching->unk28++;
            matching->wait = 0;
            break;
        case 0x2370:
            if ((u32) (runSaveWriter() + 1) <= 1) {
                closeMessageWindow();
                matching->unk28 = 0x2378;
                return;
            }
            if (isSaveWriterIdle() == 0) {
                return;
            }
            openFarmMessage(0x96, 1, 8, 0xA, 0xF, 6);
            matching->unk28++;
            break;
        case 0x2371:
            if ((getPadPressed() & 1) == 0 && getTouchPressed() == 0) {
                return;
            }
            closeMessageWindow();
            matching->unk28++;
            break;
        case 0x2372:
            freeWifiMatching();
            matching->unk28++;
            break;
        case 0x2373:
            endTask(matching);
            break;
        case 0x2374:
            break;
        case 0x2375:
            break;
        case 0x2376:
            break;
        case 0x2377:
            break;
        case 0x2379:
            break;
        case 0x237a:
            break;
        case 0x237b:
            break;
        case 0x237c:
            break;
        case 0x237d:
            break;
        case 0x237e:
            break;
        case 0x237f:
            break;
        case 0x2380:
            break;
        case 0x2381:
            break;
        case 0x2378:
            openFarmMessage(0x97, 1, 8, 0xA, 0xF, 0x806);
            matching->unk28++;
            break;
    }
}

/* The Wi-Fi matching session's confirmation prompt state machine. */
void stepWifiMatchingConfirmation(struct WifiMatching *matching) {
    switch (matching->state) {
        case 0:
            openFarmMessage(0x94, 1, 8, 0xA, 0xF, 4);
            matching->state++;
            matching->wait  = 0;
            matching->unk32 = 0;
            break;
        case 1: {
            s32 answer = getMessageWindowResult();
            if (answer == 0) {
                matching->state = 0xA;
                matching->wait  = 0;
                matching->unk32 = 0;
                openFarmMessage(0x95, 1, 8, 0xA, 0xF, 6);
            } else if (answer == 1) {
                matching->state = 0x270F;
                matching->wait  = 0;
                matching->unk32 = 0;
                closeMessageWindow();
                setWifiMatchingResult(2);
            }
            break;
        }
        case 0xA:
            runSaveWriter();
            requestSaveWriter1And3();
            matching->state++;
            break;
        case 0xB:
            if ((u32) (runSaveWriter() + 1) <= 1) {
                closeMessageWindow();
                matching->state = 0x2328;
                break;
            }
            if (isSaveWriterIdle() == 0) {
                break;
            }
            openFarmMessage(0x96, 1, 8, 0xA, 0xF, 6);
            matching->state++;
            break;
        case 0xC:
            if ((getPadPressed() & 1) == 0 && getTouchPressed() == 0) {
                break;
            }
            closeMessageWindow();
            matching->state++;
            break;
        case 0xD:
            matching->unk28++;
            break;
        case 0x2328:
            openFarmMessage(0x97, 1, 8, 0xA, 0xF, 0x806);
            matching->state++;
            break;
        case 0x2329:
            break;
        case 0x232A:
            matching->unk28 += 9;
            break;
        case 0x270F:
            matching->unk28 += 2;
            break;
    }
}

/* The Wi-Fi matching session's setup and error state machine. */
void stepWifiMatchingSetupAndError(struct WifiMatching *matching) {
    switch (matching->state) {
        case 0:
            if (matching->wait++ > 0x78) {
                syncWifiSaveAndDispatch(2, 0);
                matching->wait = 0;
            }
            if (readLinkState() != 0) {
                break;
            }
            syncWifiSaveAndDispatch(1, 0);
            matching->state++;
            matching->wait = 0;
            break;
        case 1:
            matching->state = 0xA;
            matching->wait  = 0;
            break;
        case 0xA:
            if (isWifiSetupStatusError() != 0) {
                matching->state = 0x14;
                break;
            }
            MI_CpuCopy8(data_021db618, (void *) getWifiUserDataAddress(), sizeof(struct WifiData));
            matching->state++;
            break;
        case 0xB:
            switch (checkWifiUserDataValidity()) {
                case 2:
                    matching->state = 0x12C;
                    break;
                case 0:
                    if (DWC_CheckHasProfile(data_021db618) == 0) {
                        matching->state = 0xD2;
                    } else {
                        matching->state = 0x64;
                    }
                    break;
                case 1:
                    matching->state = 0xC8;
                    break;
            }
            break;
        case 0x14:
            openFarmMessage(0xB1, 1, 8, 0xA, 0xF, 0x806);
            matching->state++;
            break;
        case 0x15:
            if ((getPadPressed() & 1) == 0 && getTouchPressed() == 0) {
                break;
            }
            matching->state = 0x270F;
            closeMessageWindow();
            break;
        case 0x64: {
            struct WifiData *wifi                                = (struct WifiData *) data_021db618;
            *(struct FriendData *) matching->profile->friendData = *(struct FriendData *) createWifiExchangeToken(wifi);
            *(s64 *) matching->profile->unk28                    = DWC_CreateFriendKey(wifi);
            matching->unk28++;
            break;
        }
        case 0xC8:
            openFarmMessage(0xB2, 1, 8, 0xA, 0xF, 0x804);
            matching->unk70 = 1;
            matching->state++;
            break;
        case 0xC9: {
            s32 answer = getMessageWindowResult();
            if (answer == 0) {
                matching->state = 0x1F4;
                closeMessageWindow();
            } else if (answer == 1) {
                matching->state = 0x270F;
                closeMessageWindow();
            }
            break;
        }
        case 0xD2:
            openFarmMessage(0xB2, 1, 8, 0xA, 0xF, 0x804);
            matching->unk70 = 1;
            matching->state++;
            break;
        case 0xD3: {
            s32 answer = getMessageWindowResult();
            if (answer == 0) {
                matching->state++;
                closeMessageWindow();
            } else if (answer == 1) {
                matching->state = 0x270F;
                closeMessageWindow();
            }
            break;
        }
        case 0xD4: {
            struct WifiData *wifi                                = (struct WifiData *) data_021db618;
            *(struct FriendData *) matching->profile->friendData = *(struct FriendData *) createWifiExchangeToken(wifi);
            *(s64 *) matching->profile->unk28                    = DWC_CreateFriendKey(wifi);
            matching->unk28 += 3;
            break;
        }
        case 0x12C:
            openFarmMessage(0xB3, 1, 8, 0xA, 0xF, 0x806);
            matching->unk70 = 1;
            matching->state++;
            break;
        case 0x12D:
            if ((getPadPressed() & 1) == 0 && getTouchPressed() == 0) {
                break;
            }
            matching->state++;
            closeMessageWindow();
            break;
        case 0x12E:
            openFarmMessage(0xB4, 1, 8, 0xA, 0xF, 0x804);
            matching->state++;
            break;
        case 0x12F: {
            s32 answer = getMessageWindowResult();
            if (answer == 0) {
                matching->state++;
                closeMessageWindow();
            } else if (answer == 1) {
                matching->state = 0x270F;
                closeMessageWindow();
            }
            break;
        }
        case 0x130:
            openFarmMessage(0xB5, 1, 8, 0xA, 0xF, 0x804);
            matching->state++;
            break;
        case 0x131: {
            s32 answer = getMessageWindowResult();
            if (answer == 0) {
                s32 i;
                /* match depends on the do-while loop: with the file's
                 * opt_propagation off, a for loop gets a pre-loop check. */
                i = 0;
                do {
                    deleteFriend((struct WifiData *) data_021db618, 0);
                    removeFriendRosterRow(0);
                    i++;
                } while (i < WIFI_FRIEND_COUNT);
                MI_CpuCopy8(data_021db618, (void *) getWifiUserDataAddress(), sizeof(struct WifiData));
                matching->state = 0x1F4;
                closeMessageWindow();
            } else if (answer == 1) {
                matching->state = 0x270F;
                closeMessageWindow();
            }
            break;
        }
        /* match depends on the empty cases 0x132-0x136: they size the
         * switch's jump table to the original's entries. */
        case 0x132:
        case 0x133:
        case 0x134:
        case 0x135:
        case 0x136:
            break;
        case 0x1F4:
            createUserData();
            matching->state++;
            break;
        case 0x1F5: {
            struct WifiData *wifi                                = (struct WifiData *) data_021db618;
            *(struct FriendData *) matching->profile->friendData = *(struct FriendData *) createWifiExchangeToken(wifi);
            *(s64 *) matching->profile->unk28                    = DWC_CreateFriendKey(wifi);
            matching->unk28++;
            break;
        }
        case 0x270F:
            syncWifiSaveAndDispatch(2, 0);
            matching->unk28 += 2;
            break;
    }
}

/* The Wi-Fi matching session's message and save state machine. */
void stepWifiMatchingMessageAndSave(struct WifiMatching *matching) {
    switch (matching->state) {
        case 0:
            openFarmMessage(0xC5, 1, 8, 0xA, 0xF, 0x806);
            matching->state++;
            break;
        case 1:
            if (matching->unk32++ > 0x1C20 || readLinkState() == 1) {
                matching->unk6E = 0;
                matching->unk32 = 0;
                matching->wait  = 0;
                matching->state = 0x270F;
                break;
            }
            if (readLinkState() != 0xA) {
                break;
            }
            syncWifiSaveAndDispatch(8, 0);
            matching->state++;
            matching->wait  = 0;
            matching->unk32 = 0;
            break;
        case 2:
            if (matching->unk32++ > 0x3840 || readLinkState() == 1) {
                matching->unk6E = 0;
                matching->unk32 = 0;
                matching->wait  = 0;
                closeMessageWindow();
                matching->state = 0x270F;
                break;
            }
            if (readLinkState() != 0xD) {
                break;
            }
            if (hasPendingWifiUserDataChanges() != 0) {
                clearWifiUserDataDirtyFlag();
                MI_CpuCopy8((void *) getWifiUserDataAddress(), data_021db618, sizeof(struct WifiData));
                requestSaveWriter1And3();
                matching->state = 0x190;
                break;
            }
            matching->state = 0xA;
            matching->wait  = 0;
            matching->unk32 = 0;
            break;
        case 0x14:
            openFarmMessage(0xC5, 1, 8, 0xA, 0xF, 0x806);
            matching->state++;
            break;
        case 0x15:
            if (matching->unk32++ > 0x1C20 || readLinkState() == 1) {
                matching->unk6E = 0;
                matching->unk32 = 0;
                matching->wait  = 0;
                matching->state = 0x270F;
                break;
            }
            if (readLinkState() != 0xA) {
                break;
            }
            syncWifiSaveAndDispatch(8, 0);
            matching->state++;
            matching->wait  = 0;
            matching->unk32 = 0;
            break;
        case 0x16:
            if (matching->unk32++ > 0x3840 || readLinkState() == 1) {
                matching->unk6E = 0;
                matching->unk32 = 0;
                matching->wait  = 0;
                closeMessageWindow();
                matching->state = 0x270F;
                break;
            }
            if (readLinkState() != 0xD) {
                break;
            }
            clearWifiUserDataDirtyFlag();
            MI_CpuCopy8((void *) getWifiUserDataAddress(), data_021db618, sizeof(struct WifiData));
            requestSaveWriter1And3();
            matching->state = 0x190;
            break;
        case 0xA:
            closeMessageWindow();
            matching->state++;
            break;
        case 0xB:
            matching->unk28++;
            break;
        case 0x190:
            if (runSaveWriter() == 0) {
                matching->state = 0x24B8;
                break;
            }
            if (isSaveWriterIdle() == 0) {
                break;
            }
            closeMessageWindow();
            matching->state++;
            break;
        case 0x191:
            if (matching->unk70) {
                openFarmMessage(0xC2, 1, 8, 0xA, 0xF, 0x806);
                matching->unk70 = 0;
                matching->state++;
            } else {
                matching->state = 0xA;
            }
            /* fall through */
        case 0x192:
            if ((getPadPressed() & 1) == 0 && getTouchPressed() == 0) {
                break;
            }
            matching->state++;
            closeMessageWindow();
            break;
        case 0x193:
            matching->state = 0xA;
            break;
        case 0x24B8:
            closeMessageWindow();
            matching->state++;
            break;
        case 0x24B9:
            syncWifiSaveAndDispatch(2, 0);
            matching->unk28 += 2;
            break;
        case 0x270F:
            matching->unk28 += 9;
            break;
    }
}

/* The Wi-Fi matching session's states: sets up the screen, sends the music
 * and the profile, waits for the other DS's answers and the link to finish,
 * and shows the matched or failed message. */
void stepWifiMatchingMatchFlow(struct WifiMatching *matching) {
    u16 *buffer;

    switch (matching->state) {
        case 0:
            putMainBgGraphics(&matching->work->bgs[2], 1, 3, 0, 0, 0, 1, 0x1F, 0x16, 0x20, 0x20);
            G2_SetBlendAlpha(2, 0x21, 8, 8);
            if (matching->work->sprites[4] == -1) {
                matching->work->sprites[4] = createMainSprite(0x3F0, 0xB0, 0x18, 3, 0);
            }
            setMainSpriteAnim(matching->work->sprites[4], 3, -1);
            if (matching->work->sprites[5] == -1) {
                matching->work->sprites[5] = createMainSprite(0x414, 0x28, 0, 4, 0);
            }
            if (matching->work->sprites[2] == -1) {
                matching->work->sprites[2] = createMainSprite(0x40C, 0, 0xAC, 0, 0);
            }
            matching->state++;
            matching->wait  = 0;
            matching->unk32 = 0;
            break;
        case 1:
            if (matching->wait++ < 0x40) {
                return;
            }
            clearMainBgArea(1, 0x10, 0x1E, 2);
            createWifiMatchingButtons(matching);
            matching->state = 10;
            matching->wait  = 0;
            matching->unk32 = 0;
            break;
        case 10:
            if (readLinkState() != 1) {
                return;
            }
            freeWifiMatchingButtons(matching);
            matching->wait  = 0;
            matching->unk32 = 0;
            matching->state = 0x270F;
            break;
        case 11:
            matching->state = 0x14;
            matching->wait  = 0;
            break;
        case 12:
            clearWifiMatchingScreen(matching);
            matching->state = 0x64;
            break;
        case 0x64:
            openFarmMessage(0xC7, 1, 8, 0xA, 0xF, 4);
            matching->state++;
            break;
        case 0x65: {
            s32 answer = getMessageWindowResult();
            if (answer == 0) {
                matching->state = 0x2328;
                openFarmMessage(0xC3, 1, 8, 0xA, 0xF, 6);
            } else if (answer == 1) {
                matching->state = 0;
                closeMessageWindow();
            }
            break;
        }
        case 20:
            drawMainBgTextWithFlags(8, 0x10, (u16 *) getMenuHelpText(0x2C), 0, matching->unk68, 0);
            matching->state++;
            matching->wait  = 0;
            matching->unk32 = 0;
            break;
        case 21:
            if (matching->wait++ < 0xB4) {
                return;
            }
            if (matching->unk38 == 0) {
                syncWifiSaveAndDispatch(0xA, 0);
            } else if (matching->unk38 == 1) {
                syncWifiSaveAndDispatch(9, 0);
            }
            matching->state++;
            matching->wait  = 0;
            matching->unk32 = 0;
            break;
        case 22:
            if (readLinkState() == 1) {
                matching->unk6E = 0;
                matching->unk32 = 0;
                matching->wait  = 0;
                matching->state = 0x270F;
                return;
            }
            if (readLinkState() == 0xE) {
                matching->unk32 = 0;
                matching->wait  = 0;
                matching->state++;
            }
            break;
        case 23:
            if (readLinkState() == 1) {
                matching->unk32 = 0;
                matching->wait  = 0;
                matching->state = 0x270F;
                return;
            }
            if (readLinkState() == 0xE) {
                if ((getPadPressed() & 2) != 0 || isSpriteTapped((u16) matching->work->sprites[2]) != 0) {
                    matching->state = 0x1F40;
                }
                return;
            }
            if (readLinkState() == 0xF) {
                matching->unk32 = 0;
                matching->wait  = 0;
                matching->state++;
            }
            break;
        case 24:
            if (matching->work->sprites[2] == -1) {
                freeMainSprite(matching->work->sprites[2]);
                matching->work->sprites[2] = -1;
            }
            matching->state = 0x1E;
            break;
        case 30:
            setReceiveBuffer(matching->partner, 0x34);
            matching->state++;
            matching->unk32 = 0;
            matching->wait  = 0;
            break;
        case 31:
            if (readLinkState() == 1) {
                matching->unk32 = 0;
                matching->wait  = 0;
                matching->state = 0x270F;
                closeMessageWindow();
                return;
            }
            if (matching->wait++ < 0x80) {
                return;
            }
            matching->state++;
            matching->unk32 = 0;
            matching->wait  = 0;
            break;
        case 32:
            *(struct PlayerName *) matching->profile = PLAYER_NAME;
            matching->profile->visits                = data_021e0af8.visits;
            matching->profile->score                 = SAVE->unk3E38;
            matching->profile->rank                  = SAVE->unk3E34;
            matching->profile->unk18                 = SAVE->unk1E0;
            matching->profile->magic                 = 0x8080;
            sendWifiReliableData((s32) matching->profile, 0x34);
            if (matching->work->sprites[2] != -1) {
                freeMainSprite(matching->work->sprites[2]);
                matching->work->sprites[2] = -1;
            }
            matching->state++;
            matching->unk32 = 0;
            matching->wait  = 0;
            break;
        case 33:
            if (readLinkState() == 1) {
                matching->unk6E = 0;
                matching->unk32 = 0;
                matching->wait  = 0;
                matching->state = 0x270F;
                return;
            }
            if (matching->unk32++ > 0x1C20) {
                matching->unk6E = 1;
                matching->unk32 = 0;
                matching->wait  = 0;
                matching->state = 0x270F;
                return;
            }
            if (takeSendCompleteFlag() != 0) {
                matching->state++;
                matching->unk32 = 0;
                matching->wait  = 0;
            }
            break;
        case 34:
            if (readLinkState() == 1) {
                matching->unk6E = 0;
                matching->unk32 = 0;
                matching->wait  = 0;
                matching->state = 0x270F;
                return;
            }
            if (matching->unk32++ > 0x1C20) {
                matching->unk6E = 1;
                matching->unk32 = 0;
                matching->wait  = 0;
                matching->state = 0x270F;
                return;
            }
            if (consumeReceivedData() != 0) {
                matching->state++;
                matching->unk32 = 0;
                matching->wait  = 0;
                matching->unk30 = 0;
            }
            break;
        case 35:
            drawMatchedPartnerProfile(matching);
            if (matching->unk30 != 2) {
                return;
            }
            matching->state++;
            matching->unk32 = 0;
            matching->wait  = 0;
            matching->unk30 = 0;
            break;
        case 36:
            matching->unk32 = 0;
            matching->wait  = 0;
            matching->state = 0x28;
            break;
        case 40:
            if (readLinkState() == 1) {
                matching->unk32 = 0;
                matching->wait  = 0;
                matching->state = 0x270F;
                return;
            }
            if ((getPadPressed() & 1) == 0 && getTouchPressed() == 0) {
                if (matching->wait++ <= 0x1E0) {
                    return;
                }
            }
            clearMainBgArea(1, 0x10, 0x1E, 2);
            drawMainBgTextWithFlags(8, 0x10, (u16 *) getMenuHelpText(0x48), 0, matching->unk68, 0);
            matching->profile->magic = 0x8081;
            sendWifiReliableData((s32) matching->profile, 0x34);
            matching->state++;
            matching->unk32 = 0;
            matching->wait  = 0;
            break;
        case 41:
            if (readLinkState() == 1) {
                matching->unk6E = 0;
                matching->unk32 = 0;
                matching->wait  = 0;
                matching->state = 0x270F;
                return;
            }
            if (matching->unk32++ > 0x1C20) {
                matching->unk6E = 1;
                matching->unk32 = 0;
                matching->wait  = 0;
                matching->state = 0x270F;
                return;
            }
            if (takeSendCompleteFlag() != 0) {
                matching->state++;
                matching->unk32 = 0;
                matching->wait  = 0;
            }
            break;
        case 42:
            if (readLinkState() == 1) {
                matching->unk6E = 0;
                matching->unk32 = 0;
                matching->wait  = 0;
                matching->state = 0x270F;
                return;
            }
            if (matching->unk32++ > 0x1C20) {
                matching->unk6E = 1;
                matching->unk32 = 0;
                matching->wait  = 0;
                matching->state = 0x270F;
                return;
            }
            if (matching->partner->magic != 0x8081) {
                return;
            }
            matching->state++;
            matching->unk32 = 0;
            matching->wait  = 0;
            setReceiveBuffer(NULL, 0);
            consumeReceivedData();
            break;
        case 43:
            clearMainBgArea(1, 0x10, 0x1E, 2);
            matching->state++;
            matching->unk32 = 0;
            matching->wait  = 0;
            break;
        case 44:
            clearWifiMatchingScreen(matching);
            matching->state++;
            matching->unk32 = 0;
            matching->wait  = 0;
            break;
        case 45:
            matching->state = 0x32;
            matching->unk32 = 0;
            matching->wait  = 0;
            break;
        case 50:
            setTextArg(0, matching->partner);
            setTextArg(1, getTamerRankName(matching->partner->rank));
            buffer = (u16 *) allocVramTransferData(0xE);
            formatNumber(matching->partner->score, 6, buffer, 0);
            setTextArg(2, buffer);
            buffer = (u16 *) allocVramTransferData(8);
            formatNumber(matching->partner->visits, 3, buffer, 0);
            setTextArg(3, buffer);
            openFarmMessage(0xA7, 1, 8, 0xA, 0xF, 0x806);
            setReceiveBuffer(matching->recvData, matching->dataSize);
            matching->state++;
            matching->unk32 = 0;
            matching->wait  = 0;
            break;
        case 51:
            if (readLinkState() == 1) {
                matching->unk32 = 0;
                matching->wait  = 0;
                matching->state = 0x270F;
                closeMessageWindow();
                return;
            }
            if (matching->wait++ < 0x80) {
                return;
            }
            matching->state++;
            matching->unk32 = 0;
            matching->wait  = 0;
            break;
        case 52:
            sendWifiReliableData((s32) matching->sendData, matching->dataSize);
            matching->state++;
            matching->unk32 = 0;
            matching->wait  = 0;
            break;
        case 53:
            if (readLinkState() == 1) {
                matching->unk6E = 0;
                matching->unk32 = 0;
                matching->wait  = 0;
                matching->state = 0x270F;
                return;
            }
            if (matching->unk32++ > 0x1C20) {
                matching->unk6E = 1;
                matching->unk32 = 0;
                matching->wait  = 0;
                matching->state = 0x270F;
                return;
            }
            if (takeSendCompleteFlag() != 0) {
                matching->state++;
                matching->unk32 = 0;
                matching->wait  = 0;
            }
            break;
        case 54:
            if (readLinkState() == 1) {
                matching->unk6E = 0;
                matching->unk32 = 0;
                matching->wait  = 0;
                matching->state = 0x270F;
                return;
            }
            if (matching->unk32++ > 0x1C20) {
                matching->unk6E = 1;
                matching->unk32 = 0;
                matching->wait  = 0;
                matching->state = 0x270F;
                return;
            }
            if (consumeReceivedData() != 0) {
                setReceiveBuffer(NULL, 0);
                matching->state++;
                matching->unk32 = 0;
                matching->wait  = 0;
            }
            break;
        case 55:
            if (matching->wait++ < 0xF0) {
                return;
            }
            matching->state = 0x3C;
            matching->unk32 = 0;
            matching->wait  = 0;
            break;
        case 60:
            setReceiveBuffer(matching->partner, 0x34);
            matching->state++;
            matching->unk32 = 0;
            matching->wait  = 0;
            break;
        case 61:
            if (readLinkState() == 1) {
                matching->unk6E = 0;
                matching->unk32 = 0;
                matching->wait  = 0;
                matching->state = 0x270F;
                closeMessageWindow();
                return;
            }
            if (matching->wait++ < 0xF0) {
                return;
            }
            matching->state++;
            matching->unk32 = 0;
            matching->wait  = 0;
            break;
        case 62:
            *(struct PlayerName *) matching->profile = PLAYER_NAME;
            matching->profile->visits                = data_021e0af8.visits;
            matching->profile->score                 = SAVE->unk3E38;
            matching->profile->rank                  = SAVE->unk3E34;
            matching->profile->unk18                 = SAVE->unk1E0;
            matching->profile->magic                 = 0x8082;
            sendWifiReliableData((s32) matching->profile, 0x34);
            matching->state++;
            matching->unk32 = 0;
            matching->wait  = 0;
            break;
        case 63:
            if (readLinkState() == 1) {
                matching->unk6E = 0;
                matching->unk32 = 0;
                matching->wait  = 0;
                matching->state = 0x270F;
                return;
            }
            if (matching->unk32++ > 0x1C20) {
                matching->unk6E = 1;
                matching->unk32 = 0;
                matching->wait  = 0;
                matching->state = 0x270F;
                return;
            }
            if (takeSendCompleteFlag() != 0) {
                matching->state++;
                matching->unk32 = 0;
                matching->wait  = 0;
            }
            break;
        case 64:
            if (readLinkState() == 1) {
                matching->unk6E = 0;
                matching->unk32 = 0;
                matching->wait  = 0;
                matching->state = 0x270F;
                return;
            }
            if (matching->unk32++ > 0x1C20) {
                matching->unk6E = 1;
                matching->unk32 = 0;
                matching->wait  = 0;
                matching->state = 0x270F;
                return;
            }
            if (matching->partner->magic != 0x8082) {
                return;
            }
            matching->state++;
            matching->unk32 = 0;
            matching->wait  = 0;
            setReceiveBuffer(NULL, 0);
            break;
        case 65:
            matching->state = 0xC8;
            matching->unk32 = 0;
            matching->wait  = 0;
            break;
        case 0xC8:
            closeMessageWindow();
            matching->state++;
            break;
        case 0xC9:
            openFarmMessage(0xC3, 1, 8, 0xA, 0xF, 6);
            syncWifiSaveAndDispatch(2, 0);
            matching->state++;
            break;
        case 0xCA:
            if (readLinkState() != 0) {
                return;
            }
            if (matching->unk38 == 0) {
                copyRosterFriendRow((struct WifiData *) data_021db618, (s32) matching->partner->friendData, matching->partner);
            }
            openFarmMessage(0xC4, 1, 8, 0xA, 0xF, 6);
            matching->state++;
            matching->wait = 0;
            break;
        case 0xCB:
            if (matching->wait++ <= 0x78) {
                return;
            }
            closeMessageWindow();
            matching->state++;
            matching->wait = 0;
            break;
        case 0xCC:
            setTextArg(0, matching->partner);
            setTextArg(1, getTamerRankName(matching->partner->rank));
            buffer = (u16 *) allocVramTransferData(0xE);
            formatNumber(matching->partner->score, 6, buffer, 0);
            setTextArg(2, buffer);
            buffer = (u16 *) allocVramTransferData(8);
            formatNumber(matching->partner->visits, 3, buffer, 0);
            setTextArg(3, buffer);
            openFarmMessage(0xA8, 1, 8, 0xA, 0xF, 0x806);
            matching->state++;
            break;
        case 0xCD:
            if ((getPadPressed() & 1) != 0 || getTouchPressed() != 0) {
                matching->state++;
                closeMessageWindow();
            }
            break;
        case 0xCE:
            setTextArg(0, matching->partner);
            openFarmMessage(0xA9, 1, 8, 0xA, 0xF, 6);
            matching->state++;
            break;
        case 0xCF:
            if ((getPadPressed() & 1) != 0 || getTouchPressed() != 0) {
                matching->state++;
                closeMessageWindow();
            }
            break;
        case 0xD0:
            matching->unk28++;
            break;
        case 0x1F40:
            syncWifiSaveAndDispatch(0xB, 0);
            matching->state++;
            break;
        case 0x1F41:
            clearWifiMatchingScreen(matching);
            matching->state++;
            break;
        case 0x1F42:
            drawMainBgTextWithFlags(8, 0x10, (u16 *) getMenuHelpText(0x48), 0, matching->unk68, 0);
            matching->unk28 += 3;
            break;
        case 0x2328:
            syncWifiSaveAndDispatch(0xB, 0);
            matching->state++;
            break;
        case 0x2329:
            if (readLinkState() != 0xA) {
                return;
            }
            syncWifiSaveAndDispatch(2, 0);
            matching->state++;
            break;
        case 0x232A:
            openFarmMessage(0xC4, 1, 8, 0xA, 0xF, 6);
            matching->state++;
            break;
        case 0x232B:
            if ((getPadPressed() & 1) != 0 || getTouchPressed() != 0) {
                closeMessageWindow();
                matching->state++;
            }
            break;
        case 0x232C:
            matching->unk28 += 2;
            break;
        case 0x270F:
            matching->state++;
            break;
        case 0x2710:
            clearWifiMatchingScreen(matching);
            matching->state++;
            break;
        case 0x2711:
            matching->unk28 += 9;
            break;
    }
}

/* Clears the Wi-Fi matching screen's background 1 and frees its four
 * sprites. */
void clearWifiMatchingScreen(struct WifiMatching *matching) {
    struct ScreenCopy copy;

    copy.bg        = 1;
    copy.unk2      = 0;
    copy.unk4      = 3;
    copy.x         = 0;
    copy.y         = 0;
    copy.srcX      = 0;
    copy.srcY      = 0;
    copy.width     = 0x1F;
    copy.height    = 0x17;
    copy.src       = NULL;
    copy.srcWidth  = 0x20;
    copy.srcHeight = 0x20;
    copyMainBgScreenAndFlush((u8 *) &copy);
    clearMainBgArea(0, 0, 0x20, 0x17);
    if (matching->work->sprites[4] != -1) {
        freeMainSprite(matching->work->sprites[4]);
        matching->work->sprites[4] = -1;
    }
    if (matching->work->sprites[5] != -1) {
        freeMainSprite(matching->work->sprites[5]);
        matching->work->sprites[5] = -1;
    }
    if (matching->work->sprites[2] != -1) {
        freeMainSprite(matching->work->sprites[2]);
        matching->work->sprites[2] = -1;
    }
    if (matching->work->sprites[3] != -1) {
        freeMainSprite(matching->work->sprites[3]);
        matching->work->sprites[3] = -1;
    }
}

/* match depends on opt_propagation off and the partner local: together they
 * keep the partner load at its statement, as the original's register order
 * shows. */
#pragma opt_propagation off

/* Draws the matched partner's profile, waiting for the text and the window
 * before showing its numbers, then sends it back. */
void drawMatchedPartnerProfile(struct WifiMatching *matching) {
    u16 *buffer;
    struct WifiPlayer *partner;

    if (matching->unk30 == 0) {
        matching->unk30++;
        clearMainBgArea(1, 0x10, 0x1E, 2);
        drawMainBgTextWidth(1, 0x10, getMenuHelpText(0x45), 0, matching->unk68, 4, 0x1E);
    }
    if (matching->partner->visits == -1) {
        return;
    }
    if (matching->partner->score == -1) {
        return;
    }
    if (matching->partner->rank == 0xFF) {
        return;
    }
    if (matching->partner->unk18 == -1) {
        return;
    }
    if (matching->unk30 != 1) {
        return;
    }
    matching->unk30++;
    if (matching->work->sprites[3] == -1) {
        matching->work->sprites[3] = createMainSprite(0x3F7, 0x18, 0x20, 2, 0);
    }
    setMainSpriteAnim(matching->work->sprites[3], 2, -1);
    matching->partner->unkA = 0xFFFF;
    partner                 = matching->partner;
    drawMainBgTextWidth(4, 7, partner, 2, matching->unk60, 0, 5);
    buffer = (u16 *) allocVramTransferData(0x40);
    formatNumber(matching->partner->visits, 3, buffer, 0);
    *(struct PlayerName *) (buffer + 3) = *(struct PlayerName *) getMenuHelpText(0x3B);
    drawMainBgTextWidth(0xC, 7, buffer, 2, matching->unk62, 0, 8);
    buffer = (u16 *) allocVramTransferData(0xE);
    formatNumber(matching->partner->score, 6, buffer, 0);
    drawMainBgTextWidth(0x16, 7, buffer, 2, matching->unk64, 8, 6);
}

/* Creates the matching session's cursor sprite and its button group. */
void createWifiMatchingButtons(struct WifiMatching *matching) {
    if (matching->buttons != -1) {
        return;
    }
    clearMainBgArea(4, 7, 0x18, 8);
    if (matching->work->sprites[0] == -1) {
        matching->work->sprites[0] = createMainSprite(0x41C, data_021357d8[0], data_021357d8[1], 1, 0);
        setMainSpriteAnim(matching->work->sprites[0], 0, -1);
    }
    matching->choice[1] = 0;
    matching->choice[0] = matching->choice[1];
    /* match depends on the void pointer cast: mwcc 1.2 crashes when the
     * callback is passed to the unprototyped createButtonGroup directly. */
    matching->buttons = createButtonGroup(0, matching->choice[0], (void *) onWifiMatchingChoiceButton);
    addSpriteButton(matching->work->sprites[0], 0, matching->buttons);
    findTask(matching->buttons);
    setMainSpriteAnim(matching->work->sprites[matching->choice[0]], matching->choice[0] * 2 + 1, -1);
}

/* Frees the Wi-Fi matching screen's buttons and the sprite that goes with
 * them. */
void freeWifiMatchingButtons(struct WifiMatching *matching) {
    s32 buttons;

    buttons = matching->buttons;
    if (buttons != -1) {
        if (buttons != -1) {
            closeButtonGroup(buttons);
            matching->buttons = -1;
        }
    }
    if (matching->work->sprites[0] == -1) {
        return;
    }
    freeMainSprite(matching->work->sprites[0]);
    matching->work->sprites[0] = -1;
}

/* The matching choice's buttons' callback: moves the cursor and its sprite,
 * picks a choice, or goes back to the previous screen. */
void onWifiMatchingChoiceButton(s32 touched, s32 cursor, struct ButtonGroup *group) {
    s32 id;
    struct WifiMatching *matching;
    s32 changed;

    matching = findTask(WIFI_MATCHING_TASK_ID);
    id       = getTaskId(group);
    changed  = 0;
    getTouchX();
    getTouchY();
    if (touched != -1 && matching->choice[0] != touched) {
        if (touched < 2) {
            matching->choice[1] = matching->choice[0];
            matching->choice[0] = touched;
        } else {
            if (touched >= 2) {
                matching->choice[1] = matching->choice[0];
                matching->choice[0] = 0;
            }
            setButtonGroupCursor(matching->choice[0], id);
        }
        changed = 1;
    }
    if (changed != 0) {
        setMainSpriteAnim(matching->work->sprites[0], 0, -1);
        setMainSpriteAnim(matching->work->sprites[matching->choice[0]], matching->choice[0] * 2 + 1, -1);
    }
    if ((getPadPressed() & 1) != 0 || takeButtonGroupTap(id) != 0) {
        switch (matching->choice[0]) {
            case 0:
                freeWifiMatchingButtons(matching);
                matching->unk38 = 0;
                matching->state++;
                return;
            case 1:
                freeWifiMatchingButtons(matching);
                matching->unk38 = 1;
                matching->state++;
                return;
        }
        return;
    }
    if ((getPadPressed() & 2) != 0 || isSpriteTapped((u16) matching->work->sprites[2]) != 0) {
        freeWifiMatchingButtons(matching);
        matching->state += 2;
    }
}
