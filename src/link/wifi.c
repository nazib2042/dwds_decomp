#include "link/wifi.h"
#include "engine/data.h"
#include "engine/libs.h"
#include "farm/farm_task.h"
#include "link/link_start.h"
#include "link/sjis.h"
#include "link/wifi_matching.h"

/* The Wi-Fi library functions whose types the game's headers don't give.
 * match depends on their declarations, especially the u8 ids of DWC_SetRecvBuffer
 * and DWC_SetRecvTimeoutTime: they make mwcc convert i at each call. */
s32 DWC_GetNumConnectionHost(void);
s32 DWC_GetMyAID(void);
void DWC_SetUserRecvTimeoutCallback(void (*callback)(void));
void DWC_SetRecvBuffer(u8 id, void *data, u32 size);
void DWC_SetRecvTimeoutTime(u8 id, s32 timeout);

extern u8 data_02127df8[];
extern char *data_0213787c;
extern char *data_02137880;
extern char data_021378a8[];
extern char data_021378b4[];
extern u16 data_021378bc[];
extern char data_021378d4[];

/* The DS owner info OS_GetOwnerInfo fills: the owner's name and its length go
 * into the local link's beacon. */
struct OwnerInfo {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ u8 unk1;
    /* 0x02 */ u8 unk2;
    /* 0x03 */ u8 unk3;
    /* 0x04 */ u16 name[10];
    /* 0x18 */ u16 nameLength;
    /* 0x1A */ u16 unk1A[26];
    /* 0x4E */ u16 unk4E;
};

/* Sets the link's work, the block allocLinkWork allocates. */
void setLinkWork(void *work) {
    LINK_WORK = work;
}

/* The state of the link, which tickLinkStateMachine steps through. */
s32 getLinkState(void) {
    return LINK_STATE;
}

/* Sets the state of the link. */
void setLinkState(s32 state) {
    LINK_STATE = state;
}

/* Whether the link goes over Nintendo Wi-Fi Connection (1) or is local (0). */
s32 isWifiLink(void) {
    return LINK_OVER_WIFI;
}

/* Whether the link is local. */
s32 isLocalLink(void) {
    if (LINK_OVER_WIFI == 0) {
        return 1;
    }
    return 0;
}

/* Makes the link go over Nintendo Wi-Fi Connection. */
void useWifiLink() {
    LINK_OVER_WIFI = 1;
}

/* Makes the link local. */
void useLocalLink(void) {
    LINK_OVER_WIFI = 0;
}

/* The tgid of the local link (strongly inferred: it goes with the GGID to
 * tickLinkStateMachine's parent setup). */
u16 getTgid(void) {
    return getLinkWork()->tgid;
}

/* Takes a new tgid from WM_GetNextTgid. */
void updateTgid(void) {
    struct LinkWork *work = getLinkWork();

    work->tgid = WM_GetNextTgid();
}

/* The GGID of the local link (strongly inferred: tickLinkStateMachine hands it to the
 * parent setup with the beacon info). */
s32 getGgid(void) {
    return 0x400221;
}

/* The local link's unk774. */
s32 getSelectedParentIndex(void) {
    return getLinkWork()->unk774;
}

/* Sets the local link's unk774. */
void setSelectedParentIndex(s32 value) {
    getLinkWork()->unk774 = value;
}

/* The local link's unk770; link/exchange.c reads the packet of aid 1 when it is
 * 1, else that of aid 0. */
s32 getPartnerLinkAid(void) {
    return getLinkWork()->unk770;
}

/* Sets the local link's unk770. */
void setPartnerLinkAid(s32 value) {
    getLinkWork()->unk770 = value;
}

/* The index-th parent found by the scan. */
struct BssDesc *getScannedParent(s32 index) {
    return &getLinkWork()->parents[index];
}

/* Whether the scan found an index-th parent. */
BOOL hasScannedParent(s32 index) {
    if (getScannedParent(index)->length != 0) {
        return TRUE;
    }
    return FALSE;
}

/* Takes unk768, clearing it. */
s32 takeParentListChangedFlag(void) {
    s32 value = getLinkWork()->unk768;

    getLinkWork()->unk768 = 0;
    return value;
}

/* Sets the local link's unk768, which takeParentListChangedFlag takes. */
void setParentListChangedFlag(s32 value) {
    getLinkWork()->unk768 = value;
}

/* Sets the index-th of the local link's unk700 to 0xF0. */
void setScannedParentTimeout(s32 index) {
    getLinkWork()->unk700[index] = 0xF0;
}

/* Clears the index-th of the local link's unk700. */
void clearScannedParentTimeout(s32 index) {
    getLinkWork()->unk700[index] = 0;
}

/* Sets the index-th of the local link's unk700 to 0, returning 1 if it became 0
 * from 1, else 0. */
s32 decrementScannedParentTimeout(s32 index) {
    u16 count;

    count = getLinkWork()->unk700[index];
    if (count != 0) {
        count--;
        getLinkWork()->unk700[index] = count;
        if (count == 0) {
            return 1;
        }
    }
    return 0;
}

/* The game's own beacon info. */
struct LinkGameInfo *getLinkGameInfo(void) {
    return &getLinkWork()->gameInfo;
}

/* The packet to send this frame (tickLinkTransfer fills it). */
void *getSendPacket(void) {
    return getLinkWork()->sendPacket;
}

/* The packet last received from the DS with the id. */
void *getReceivedPacket(s32 aid) {
    return getLinkWork()->packets[aid];
}

/* The local link's unk708, 0 when there's no work. */
s32 isLinkTransferReady(void) {
    if (getLinkWork() == NULL) {
        return 0;
    }
    return getLinkWork()->unk708;
}

/* Sets the local link's unk708. */
void setLinkTransferReady(s32 value) {
    getLinkWork()->unk708 = value;
}

/* Whether the Wi-Fi link's unk8DC4 is 3. */
s32 isWifiSetupStatusError(void) {
    if (getWifiWork()->unk8DC4 == 3) {
        return 1;
    }
    return 0;
}

/* Calls getWifiWork; a tail call, so it may return the Wi-Fi work. */
void getWifiWorkPointer(void) {
    getWifiWork();
}

/* The user data of the Wi-Fi library (strongly inferred to be
 * DWCUserData). It is an s32 because link/wifi_matching.c keeps it in one. */
s32 getWifiUserDataAddress(void) {
    return (s32) getWifiWork()->userData;
}

/* The user data of the Wi-Fi library. */
void *getUserData(void) {
    return getWifiWork()->userData;
}

/* The Wi-Fi link's unk740. */
void *getWifiFriendListBuffer(void) {
    return getWifiWork()->unk740;
}

/* Makes the user data anew for the game code (DWC_CreateUserData, strongly
 * inferred to be DWC_CreateUserData). */
void createUserData(void) {
    DWC_CreateUserData(getUserData(), GAME_CODE);
}

/* Hands the user data to DWC_ClearDirtyFlag. */
void clearWifiUserDataDirtyFlag(void) {
    DWC_ClearDirtyFlag(getUserData());
}

/* Checks the user data: 1 when DWC_CheckUserData finds it isn't valid, 0 when
 * DWC_CheckValidConsole returns 1, else 2. */
s32 checkWifiUserDataValidity(void) {
    if (DWC_CheckUserData(getUserData()) == 0) {
        return 1;
    }
    if (DWC_CheckValidConsole(getUserData()) == 1) {
        return 0;
    }
    return 2;
}

/* The Wi-Fi link's index-th buffer of 0x7800 bytes. */
void *getWifiReceiveBuffer(s32 index) {
    return getWifiWork()->unk15C4[index];
}

/* The Wi-Fi link's unk800. */
void *getWifiInetControl(void) {
    return getWifiWork()->unk800;
}

/* The Wi-Fi link's unk80C. */
void *getWifiFriendMatchWork(void) {
    return getWifiWork()->unk80C;
}

/* The Wi-Fi link's unk8DC8, set by handleWifiServerUpdateResult. */
s32 isWifiServerUpdateDone(void) {
    return getWifiWork()->unk8DC8;
}

/* Sets the Wi-Fi link's unk8DC8. */
void setWifiServerUpdateDone(s32 value) {
    getWifiWork()->unk8DC8 = value;
}

/* The Wi-Fi link's unk8DCC. */
s32 isWifiConnectionEstablished(void) {
    return getWifiWork()->unk8DCC;
}

/* Sets the Wi-Fi link's unk8DCC. */
void setWifiConnectionEstablished(s32 value) {
    getWifiWork()->unk8DCC = value;
}

/* The Wi-Fi link's unk8DD0, set by handleWifiServerUpdateResult. */
s32 getWifiServerUpdateResult(void) {
    return getWifiWork()->unk8DD0;
}

/* Sets the Wi-Fi link's unk8DD0. */
void setWifiServerUpdateResult(s32 value) {
    getWifiWork()->unk8DD0 = value;
}

/* Sets the Wi-Fi link's unk8DD4. */
void setWifiLoginResult(s32 value) {
    getWifiWork()->unk8DD4 = value;
}

/* 1 when the Wi-Fi link's unk8DD0 is set, else what DWC_CheckDirtyFlag says of the
 * user data. */
s32 hasPendingWifiUserDataChanges(void) {
    if (getWifiServerUpdateResult() != 0) {
        return 1;
    }
    return DWC_CheckDirtyFlag(getUserData());
}

/* The allocator allocLinkWork hands the Wi-Fi library (DWC_SetMemFunc): a
 * zeroed block, with the interrupts off. The kind of block is ignored. */
void *allocWifiBlock(s32 kind, u32 size, s32 align) {
    s32 saved;
    void *block;

    saved = OS_DisableInterrupts();
    block = heapAllocZeroed(size, align);
    OS_RestoreInterrupts(saved);
    return block;
}

/* Frees a block of the Wi-Fi library's heap, with the library's interrupts
 * off. */
void freeWifiBlock(s32 kind, void *block, u32 size) {
    s32 saved;

    if (block == NULL) {
        return;
    }
    saved = OS_DisableInterrupts();
    heapFreeBlock(block);
    OS_RestoreInterrupts(saved);
}

/* Allocates the work of the link: the small one for a local link, or the
 * Wi-Fi one, which also hands the library its allocator. */
void allocLinkWork(void) {
    void *work;

    if (isLocalLink()) {
        work = allocWifiBlock(6, sizeof(struct LinkWork), 32);
    } else {
        work = allocWifiBlock(6, sizeof(struct WifiWork), 32);
        DWC_SetMemFunc(allocWifiBlock, &freeWifiBlock);
    }
    setLinkWork(work);
}

/* Frees the link's work. */
void freeLinkWork(void) {
    freeWifiBlock(6, getLinkWork(), 0);
    setLinkWork(0);
}

/* Empty. */
void onWmIndication(void) {}

/* Empty: the callback tickLinkStateMachine hands the parent setup. */
void onWmGameInfoSet(void) {}

/* Calls func_020b6c30. */
void shutdownLocalWirelessLink(void) {
    func_020b6c30();
}

/* Matches desc against the scanned parents: adds it to an empty slot when its
 * byte 0x65 is clear, or removes the matching parent otherwise. match depends
 * on the declaration order of add, found, i and empty, on building add from 1
 * and `>= 1`, and on BssDesc's u32 field making the struct copy use words. */
void matchScannedParent(struct BssDesc *desc) {
    s32 add;
    s32 found;
    s32 i;
    s32 empty;
    u8 *descBytes;
    u8 *parentBytes;

    descBytes = (u8 *) desc;
    add       = 1;
    found     = 1;
    empty     = -1;
    if (descBytes[0x65] >= 1) {
        add = 0;
    }
    for (i = 0; i < 4; i++) {
        if (getScannedParent(i)->length != 0) {
            parentBytes = (u8 *) getScannedParent(i) + 4;
            if (parentBytes[0] == descBytes[4] && parentBytes[1] == descBytes[5] && parentBytes[2] == descBytes[6] &&
                parentBytes[3] == descBytes[7] && parentBytes[4] == descBytes[8] && parentBytes[5] == descBytes[9]) {
                if (add != 0) {
                    setScannedParentTimeout(i);
                } else {
                    clearScannedParentTimeout(i);
                    getScannedParent(i)->length = 0;
                    setParentListChangedFlag(1);
                }
                found = 0;
                break;
            }
        } else if (empty == -1) {
            empty = i;
        }
    }
    if (add != 1) {
        return;
    }
    if (found != 1) {
        return;
    }
    if (empty == -1) {
        return;
    }
    *getScannedParent(empty) = *desc;
    func_020b75e0(desc);
    setScannedParentTimeout(empty);
    setParentListChangedFlag(1);
}

/* Forgets the parents the scan found. */
void clearScannedParents(void) {
    s32 i;

    i = 0;
    do {
        getScannedParent(i)->length = 0;
        clearScannedParentTimeout(i);
        i += 1;
    } while (i < 4);
    setParentListChangedFlag(1);
}

/* The Wi-Fi library's callback that raises takeSendCompleteFlag's flag (registered by
 * handleWifiLoginResult). */
void onWifiUserSend(void) {
    raiseSendCompleteFlag();
}

/* The link's receive callback: copies the received data. */
void onWifiUserReceive(s32 error, void *data, u32 size) {
    copyReceivedData(data, size);
}

/* Empty: a callback handleWifiLoginResult registers with DWC_SetConnectionClosedCallback. */
void onWifiConnectionClosed(void) {}

/* A callback of DWC_UpdateServersAsync, registered by handleWifiLoginResult: calls
 * removeFriendRosterRow. */
void onWifiFriendRosterUpdate(void) {
    removeFriendRosterRow();
}

/* A callback of DWC_UpdateServersAsync: on success, keeps the value in unk8DD0 and sets
 * unk8DC8. */
void handleWifiServerUpdateResult(s32 error, s32 value) {
    if (error != 0) {
        return;
    }
    setWifiServerUpdateResult(value);
    setWifiServerUpdateDone(1);
}

/* On success, keeps the value in unk8DD4 and registers the Wi-Fi library's
 * callbacks. */
void handleWifiLoginResult(s32 error, s32 value) {
    if (error != 0) {
        return;
    }
    setWifiLoginResult(value);
    DWC_SetConnectionClosedCallback(&onWifiConnectionClosed, 0);
    DWC_UpdateServersAsync(0, &handleWifiServerUpdateResult, 0, 0, 0, &onWifiFriendRosterUpdate, 0);
    DWC_SetUserSendCallback(&onWifiUserSend);
    DWC_SetUserRecvCallback(&onWifiUserReceive);
}

/* Calls DWC_CloseConnectionHard and then forceWifiMatchingTimeout. */
void handleWifiRecvTimeout(void) {
    DWC_CloseConnectionHard();
    forceWifiMatchingTimeout();
}

/* Starts the Wi-Fi library's transfers and registers each user's data file.
 * match depends on declaring j before i: it gives j r7 and i r6. */
void startWifiLibraryTransfers(s32 error, void *data) {
    s32 j;
    s32 i;

    if (error != 0) {
        return;
    }
    if (data != NULL) {
        return;
    }
    DWC_SetUserRecvTimeoutCallback(handleWifiRecvTimeout);
    j = 0;
    for (i = 0; i < DWC_GetNumConnectionHost(); i++) {
        if (i != DWC_GetMyAID()) {
            DWC_SetRecvBuffer(i, getWifiReceiveBuffer(j), 0x7800);
            DWC_SetRecvTimeoutTime(i, 0xEA60);
            j++;
        }
    }
    setWifiConnectionEstablished(1);
}

/* The Wi-Fi link's state machine: starts and stops the local and Wi-Fi links
 * and steps the Wi-Fi library through its connection. */
void runLinkStateMachine(s32 mode, s32 value) {
    struct OwnerInfo info;
    struct WifiWork *work;
    void *buffer;

    if (getLinkState() == 1 && isWifiLink() != 0 && getWifiWork()->errorCode != 0) {
        getWifiWork()->errorCode = 0;
        DWC_ClearError();
    }
    switch (mode) {
        /* match depends on this order of the case labels: it gives the
         * original's layout of the handlers. */
        case 0:
            useLocalLink();
            allocLinkWork();
            updateTgid();
            OS_GetOwnerInfo(&info);
            getLinkWork()->gameInfo.unk14 = (u8) info.nameLength;
            convertUnicodeStringToSjis((char *) getLinkWork()->gameInfo.unk0, info.name, info.nameLength);
            func_020b7180();
            WM_SetIndCallback(onWmIndication);
            func_020b7614(0x400221);
            setLinkState(2);
            return;
        case 2:
            if (isLocalLink() != 0) {
                func_020b6c30();
            } else if (isWifiConnectionEstablished() != 0) {
                setWifiConnectionEstablished(0);
                DWC_ShutdownFriendsMatch();
            }
            setLinkState(16);
            return;
        case 3:
            setPartnerLinkAid(1);
            setLinkState(3);
            return;
        case 4:
            setLinkState(9);
            return;
        case 5:
            clearScannedParents();
            setPartnerLinkAid(0);
            setLinkState(5);
            return;
        case 6:
            setSelectedParentIndex(value);
            setLinkState(7);
            return;
        case 11:
            if (isLocalLink() != 0) {
                /* match depends on case 6 before cases 1 and 4: it gives the
                 * original's layout of the handlers. */
                switch (getLinkState()) {
                    case 6:
                        func_020b7e68();
                        setLinkState(2);
                        return;
                    case 1:
                    case 4:
                        shutdownLocalWirelessLink();
                        setLinkState(2);
                        return;
                }
            } else {
                switch (getLinkState()) {
                    case 13:
                        DWC_ShutdownFriendsMatch();
                        DWC_ProcessInet();
                        setLinkState(10);
                        return;
                    case 14:
                        DWC_ShutdownFriendsMatch();
                        setLinkState(10);
                        return;
                }
            }
            return;
        case 1:
            /* match depends on passing the argument 1, though useWifiLink
             * ignores it. */
            useWifiLink(1);
            allocLinkWork();
            setWifiServerUpdateDone(0);
            setWifiConnectionEstablished(0);
            work = getWifiWork();
            getWifiWorkPointer();
            work->unk8DC4 = func_020ff70c();
            setLinkState(10);
            return;
        case 7:
            DWC_ProcessInet();
            DWC_SetAuthServer(2);
            buffer = heapAllocZeroed(0x40000, 0x20);
            switch (isDisplayReady()) {
                case 0:
                    DWC_StartUtility(buffer, 0, 0x10);
                    break;
                case 1:
                    DWC_StartUtility(buffer, 1, 0x20);
                    break;
                case 2:
                    DWC_StartUtility(buffer, 2, 0);
                    break;
                case 3:
                    DWC_StartUtility(buffer, 3, 0);
                    break;
                case 4:
                    DWC_StartUtility(buffer, 4, 0);
                    break;
                case 5:
                    DWC_StartUtility(buffer, 5, 0);
                    break;
            }
            heapFreeBlock(buffer);
            return;
        case 8:
            DWC_InitInet(getWifiInetControl());
            DWC_SetAuthServer(2);
            DWC_ConnectInetAsync();
            setLinkState(11);
            return;
        case 9:
            func_020f8924(0, data_0213787c, data_02137880);
            DWC_ConnectToAnybodyAsync(2, data_021378d4, startWifiLibraryTransfers, 0, 0, 0);
            setLinkState(14);
            return;
        case 10:
            DWC_ConnectToFriendsAsync(0, 0, 2, 0, startWifiLibraryTransfers, 0, 0, 0);
            setLinkState(14);
            return;
    }
}

/* The state of the link. */
s32 readLinkState(void) {
    return getLinkState();
}

/* Frees the link's work and puts the link in state 0. */
void freeLinkAndResetState(void) {
    freeLinkWork();
    setLinkState(0);
}

/* Puts the link in state 0. */
void resetLinkState(void) {
    setLinkState(0);
}

/* Calls func_020b6d70 and puts the link in state 0x10. */
void enterLinkShutdownState(void) {
    func_020b6d70();
    setLinkState(0x10);
}

/* Finishes the local transfer when the link's state is 5: copies the received
 * packets of the two DS onto the send packet's block, then sets the send
 * packet's state byte. */
void finishLocalPacketTransfer(void) {
    u16 i;
    void *packet;
    u8 *dest;

    if (getLinkState() == 0) {
        return;
    }
    if (isLocalLink() == 0) {
        return;
    }
    if (func_020b75f4() == 5) {
        if (func_020b6d98(getSendPacket()) != 0) {
            for (i = 0; i < 2; i++) {
                packet = getReceivedPacket(i);
                dest   = (u8 *) func_020b6e14(i);
                if (dest != NULL) {
                    MI_CpuCopy8(dest, packet, 0x48);
                }
            }
            setLinkTransferReady(1);
            ((u8 *) getSendPacket())[0] = getLinkState();
            return;
        }
        setLinkTransferReady(0);
        return;
    }
    setLinkTransferReady(1);
}

/* Steps the link's state through the local and Wi-Fi link libraries. */
void tickLinkStateMachine(void) {
    s32 i;
    s32 value;

    if (getLinkState() == 0) {
        return;
    }
    if (isLocalLink() != 0) {
        /* match depends on these case labels' order: cases 9 and 10 before 7
         * give the original's layout. */
        switch (func_020b75f4()) {
            case 9:
            case 10:
                shutdownLocalWirelessLink();
                setLinkState(1);
                break;
            case 7:
                value = func_020b72e8();
                updateTgid();
                func_020b6f68(4, getTgid(), value);
                break;
        }
    }
    /* match depends on this order of the case labels: it gives the original's
     * layout of the handlers. */
    switch (getLinkState()) {
        case 3:
            if (func_020b75f4() == 1) {
                func_020b750c();
                setLinkState(4);
            }
            break;
        case 4:
            getLinkGameInfo()->unk15 = (u8) (MATH_CountPopulation(func_020b7604()) - 1);
            WM_SetGameInfo(onWmGameInfoSet, getLinkGameInfo(), sizeof(struct LinkGameInfo), getGgid(), getTgid(), 1);
            break;
        case 5:
            if (func_020b75f4() == 1) {
                func_020b81c8(matchScannedParent, data_02127df8, 0);
                setLinkState(6);
            }
            break;
        case 6:
            for (i = 0; i < 4; i++) {
                if (decrementScannedParentTimeout(i) == 1) {
                    getScannedParent(i)->length = 0;
                    setParentListChangedFlag(1);
                }
            }
            break;
        case 7:
            if (func_020b75f4() == 2) {
                func_020b7e68();
            } else if (func_020b75f4() == 1) {
                func_020b6e34(5, getScannedParent(getSelectedParentIndex()));
                setLinkState(8);
            }
            break;
        case 8:
            if (((u8 *) getReceivedPacket(0))[0] == 9) {
                setLinkState(9);
            }
            break;
        case 16:
            if (isLocalLink() != 0) {
                if (func_020b75f4() == 1) {
                    func_020b6bd8();
                    freeLinkWork();
                    setLinkState(0);
                }
                break;
            }
            if (DWC_CleanupInetAsync() != 0) {
                freeLinkWork();
                setLinkState(0);
                return;
            }
            break;
        case 11:
            DWC_DebugConnectInetExAsync();
            if (DWC_DebugConnectInetAsync() == 0) {
                break;
            }
            if (DWC_GetLastError(0) != 0) {
                break;
            }
            DWC_InitFriendsMatch(getWifiFriendMatchWork(), getUserData(), 0x2A63, data_021378a8, data_021378b4, 0x7800, 0x7800,
                                 getWifiFriendListBuffer(), 0x10);
            DWC_LoginAsync(data_021378bc, 0, handleWifiLoginResult, 0);
            setLinkState(12);
            break;
        case 12:
            DWC_ProcessFriendsMatch();
            if (isWifiServerUpdateDone() != 0) {
                setLinkState(13);
            }
            break;
        case 13:
            DWC_ProcessFriendsMatch();
            break;
        case 14:
            DWC_ProcessFriendsMatch();
            if (isWifiConnectionEstablished() != 0) {
                setLinkState(15);
            }
            break;
        case 15:
            DWC_ProcessFriendsMatch();
            break;
    }
    if (isWifiLink() != 0) {
        if (DWC_GetLastErrorEx(&getWifiWork()->errorCode, getWifiWork()->unk8DDC) != 0) {
            setLinkState(1);
        }
    }
}

/* The Wi-Fi error code (0 in a local link), positive. */
s32 getWifiErrorCode(void) {
    if (isLocalLink() != 0) {
        return 0;
    }
    return 0 - getWifiWork()->errorCode;
}

/* Sorts the Wi-Fi error code into the kinds of error the game tells apart,
 * 1 for any other. */
s32 getWifiErrorKind(void) {
    s32 code;

    code = 0 - getWifiWork()->errorCode;
    if (code == 0x4E8C) {
        return 2;
    }
    if (code == 0x4E8E) {
        return 3;
    }
    if ((code == 0xC79B) || ((code >= 0xC79C) && (code <= 0xC79E)) || ((code >= 0xC7A0) && (code <= 0xC7FE)) ||
        ((code >= 0xC864) && (code <= 0xC866)) || ((code >= 0xC867) && (code <= 0xC8C6))) {
        return 4;
    }
    if (((code >= 0xCB20) && (code <= 0xCB23)) || ((code >= 0xCB84) && (code <= 0xCB87)) ||
        ((code >= 0xCBE8) && (code <= 0xCBEB))) {
        return 5;
    }
    if (code == 0xC79F) {
        return 6;
    }
    if ((code >= 0xC350) && (code <= 0xC3B3)) {
        return 7;
    }
    if ((code == 0x4E85) || ((code >= 0x59D8) && (code <= 0x5DBF))) {
        return 8;
    }
    if ((code >= 0xC800) && (code <= 0xC863)) {
        return 9;
    }
    if ((code >= 0xEA60) && (code <= 0x1869F)) {
        return 0xA;
    }
    return 1;
}

/* 0 while the link is in state 0, else what WM_GetLinkLevel (local) or
 * DWC_GetLinkLevel (Wi-Fi) returns. */
s32 getLinkSignalLevel(void) {
    if (getLinkState() == 0) {
        return 0;
    }
    if (isLocalLink() != 0) {
        return WM_GetLinkLevel();
    }
    return DWC_GetLinkLevel();
}

/* func_020b7604's bitmap of the DS linked. */
void getLinkedConsoleBitmap(void) {
    func_020b7604();
}

/* How many DS are linked: the bits of func_020b7604's bitmap
 * (MATH_CountPopulation counts them). */
s32 countLinkedConsoles(void) {
    return MATH_CountPopulation(func_020b7604());
}

/* The unk18 of the beacon info of the index-th parent found. */
void *getScannedParentBeacon(s32 index) {
    return ((struct LinkGameInfo *) getScannedParent(index)->userGameInfo)->unk18;
}

/* The unk18 of the game's own beacon info. */
void *getLocalBeacon(void) {
    return getLinkGameInfo()->unk18;
}

/* Hands the two values to DWC_SendReliableBitmap with DWC_GetAIDBitmap's result. */
void sendWifiReliableData(s32 unk1, s32 unk2) {
    DWC_SendReliableBitmap(DWC_GetAIDBitmap(), unk1, unk2);
}

/* Fills data_021e5d00 from the user data (DWC_CreateExchangeToken), making the user data
 * first if it isn't valid. */
s32 *createWifiExchangeToken(void *userData) {
    if (DWC_CheckUserData(userData) == 0) {
        DWC_CreateUserData(userData, GAME_CODE);
        DWC_ClearDirtyFlag(userData);
    }
    DWC_CreateExchangeToken(userData, &data_021e5d00);
    return &data_021e5d00;
}

/* Copies the empty slot found for friendData, or returns 1 if a slot matches
 * friendData and 2 if none is free. */
s32 addWifiFriendData(struct WifiData *wifi, void *friendData) {
    s32 freeIndex;
    s32 i;
    u8 *friend;

    freeIndex = -1;
    i         = 0;
    friend    = wifi->friends[0];
    while (i < WIFI_FRIEND_COUNT) {
        if (DWC_IsValidFriendData(friend) != 0) {
            if (DWC_IsEqualFriendData(friendData, friend) != 0) {
                return 1;
            }
        } else if (freeIndex == -1) {
            freeIndex = i;
        }
        i++;
        friend += sizeof(wifi->friends[0]);
    }
    if (freeIndex == -1) {
        return 2;
    }
    MI_CpuCopy8(friendData, wifi->friends[freeIndex], sizeof(wifi->friends[0]));
    return 0;
}

/* Hands the user data to DWC_CreateFriendKey, making it first if it isn't valid,
 * and returns its result. */
s64 getWifiFriendKey(void *userData) {
    if (DWC_CheckUserData(userData) == 0) {
        DWC_CreateUserData(userData, GAME_CODE);
        DWC_ClearDirtyFlag(userData);
    }
    return DWC_CreateFriendKey(userData);
}

/* 3 when DWC_CheckFriendKey fails; else fills data_021e5d00 with DWC_CreateFriendKeyToken and
 * hands it to addWifiFriendData. */
s32 addWifiFriendByKey(s32 unk0, s32 unk1, s32 unk2) {
    if (DWC_CheckFriendKey() == 0) {
        return 3;
    }
    DWC_CreateFriendKeyToken(&data_021e5d00, unk1, unk2);
    return addWifiFriendData((struct WifiData *) unk0, &data_021e5d00);
}
