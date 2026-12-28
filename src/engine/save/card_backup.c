#define CARD_BACKUP_SOURCE
#include "engine/save/card_backup.h"
#include "engine/bg/bg_layers.h"
#include "engine/data.h"
#include "engine/libs.h"
#include "engine/palette/palette_buffers.h"
#include "engine/palette/palette_fade.h"
#include "engine/palette/palette_upload.h"
#include "engine/system/display.h"
#include "engine/system/display_modes.h"
#include "engine/system/system.h"
#include "engine/text/font.h"
#include "engine/ui/gauge.h"
#include "engine/window/message_box.h"
#include "link/wifi_matching.h"
#include "menus/quests/quest_list.h"
#include "title/title_menu.h"

/* Starts reading size bytes of the EEPROM at offset into buffer; 4 if the
 * backup is no EEPROM. */
s32 readEeprom(s32 offset, s32 buffer, s32 size) {
    if ((u8) CARD_GetCurrentBackupType() != CARD_BACKUP_EEPROM) {
        return 4;
    }
    getCardLockId();
    CARD_LockBackup();
    CARDi_RequestStreamCommand(offset, buffer, size, 0, 0, 1, CARD_REQ_READ_BACKUP, 1, CARD_REQUEST_MODE_RECV);
    return 0;
}

/* Starts writing size bytes of buffer to the EEPROM at offset; 4 if the
 * backup is no EEPROM. */
s32 writeEeprom(s32 offset, s32 buffer, s32 size) {
    if ((u8) CARD_GetCurrentBackupType() != CARD_BACKUP_EEPROM) {
        return 4;
    }
    getCardLockId();
    CARD_LockBackup();
    CARDi_RequestStreamCommand(buffer, offset, size, 0, 0, 1, CARD_REQ_PROGRAM_BACKUP, 10, CARD_REQUEST_MODE_SEND_VERIFY);
    return 0;
}

/* Starts reading size bytes of the flash memory at offset into buffer; 5 if
 * the backup is no flash memory. */
s32 readFlash(s32 offset, s32 buffer, s32 size) {
    if ((u8) CARD_GetCurrentBackupType() != CARD_BACKUP_FLASH) {
        return 5;
    }
    getCardLockId();
    CARD_LockBackup();
    CARDi_RequestStreamCommand(offset, buffer, size, 0, 0, 1, CARD_REQ_READ_BACKUP, 1, CARD_REQUEST_MODE_RECV);
    return 0;
}

/* Starts writing size bytes of buffer to the flash memory at offset; 5 if
 * the backup is no flash memory. */
s32 writeFlash(s32 offset, s32 buffer, s32 size) {
    if ((u8) CARD_GetCurrentBackupType() != CARD_BACKUP_FLASH) {
        return 5;
    }
    getCardLockId();
    CARD_LockBackup();
    CARDi_RequestStreamCommand(buffer, offset, size, 0, 0, 1, CARD_REQ_WRITE_BACKUP, 10, CARD_REQUEST_MODE_SEND_VERIFY);
    return 0;
}

/* Writes a signature, cut to 7 characters, into the 8 bytes at 0x10 of the
 * save. */
void writeSaveSignature(s32 save, u8 *signature) {
    s32 length;

    length = strlen(signature);
    MI_CpuFill8(save + 0x10, 0, 8);
    if ((u32) length > 7U) {
        strncpy(save + 0x10, signature, 7);
        return;
    }
    strcpy(save + 0x10, signature);
}

/* Opens the backup of the given type and save block: starts the card, checks
 * the type, and picks the EEPROM or flash reads and writes; 1 ok, 0 failed. */
s32 openBackup(s32 type, s32 *save) {
    s32 result;

    CARD_BACKUP.unk2C = *(struct CardBackupHeader *) &save[4];
    if (CARD_IsAvailable() == 0) {
        CARD_Init();
    }
    if (takeCardLock() == 0) {
        CARD_BACKUP.state  = -1;
        CARD_BACKUP.result = 1;
        return 0;
    }
    CARD_LockBackup((u16) CARD_BACKUP.lockId);
    CARD_BACKUP.unkC = type;
    result           = CARD_IdentifyBackup(type);
    if (result == 0) {
        CARD_BACKUP.state  = -1;
        CARD_BACKUP.result = 2;
        CARD_BACKUP.unk8   = CARD_GetResultCode();
    } else {
        CARD_BACKUP.state  = 1;
        CARD_BACKUP.result = 0;
        switch (CARD_BACKUP.unkC) {
            case 0x901:
            case 0xD01:
            case 0x1001:
                CARD_BACKUP.request = readEeprom;
                CARD_BACKUP.write   = writeEeprom;
                break;
            case 0x1202:
                CARD_BACKUP.request = readFlash;
                CARD_BACKUP.write   = writeFlash;
                break;
            /* match depends on: case 0 sharing the default arm keeps the
             * comparison of the backup type against 0. */
            case 0:
            default:
                CARD_BACKUP.request = NULL;
                CARD_BACKUP.write   = NULL;
                break;
        }
    }
    CARD_UnlockBackup((u16) CARD_BACKUP.lockId);
    return result;
}

/* Runs the active backup request state machine for state 3 (runBackupRead)
 * or 4 (runBackupWrite); any other active state fails with result 11. */
void runBackupRequest(void) {
    if (CARD_BACKUP.state <= 2) {
        return;
    }
    switch (CARD_BACKUP.state) {
        case 3:
            runBackupRead();
            return;
        case 4:
            runBackupWrite();
            return;
        default:
            CARD_BACKUP.state  = -1;
            CARD_BACKUP.result = 11;
            return;
    }
}

/* The backup's page size (CARD_GetBackupSectorSize), once it is ready. */
s32 getBackupPageSize(void) {
    if (CARD_BACKUP.state != 1) {
        return 0;
    }
    return CARD_GetBackupSectorSize();
}

/* Sets the backup's buffer and chunk stride, checks them against the card's
 * size and page size, and counts the chunks; 1 done, 0 not ready or invalid. */
s32 setBackupChunkLayout(u32 buffer, u32 stride) {
    u32 pageSize;
    u32 total;
    u32 pages;
    u32 totalPages;

    if (CARD_BACKUP.state != 1) {
        return 0;
    }
    total    = CARD_GetBackupTotalSize();
    pageSize = CARD_GetBackupSectorSize();
    if ((buffer & 3) != 0) {
        CARD_BACKUP.state  = -1;
        CARD_BACKUP.result = 3;
        return 0;
    }
    if ((stride & (pageSize - 1)) != 0) {
        CARD_BACKUP.state  = -1;
        CARD_BACKUP.result = 3;
        return 0;
    }
    CARD_BACKUP.buffer = buffer;
    CARD_BACKUP.stride = stride;
    pages              = stride / pageSize;
    totalPages         = total / pageSize;
    if (pages > totalPages) {
        CARD_BACKUP.state  = -1;
        CARD_BACKUP.result = 8;
        return 0;
    }
    CARD_BACKUP.chunkCount = totalPages / pages;
    CARD_BACKUP.state      = 2;
    CARD_BACKUP.result     = 0;
    return 1;
}

/* The last request's result. */
s32 getBackupResult(void) {
    return CARD_BACKUP.result;
}

/* Settles the backup's result: results 1 to 5 clear it to idle and results 6
 * and 7 finish it; returns the state. */
s32 settleBackupResult(void) {
    /* match depends on: case 0 and cases 8 to 11 share the default arm, which
     * keeps the 0-11 jump table. */
    switch (CARD_BACKUP.result) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            CARD_BACKUP.state  = 0;
            CARD_BACKUP.result = 0;
            break;
        case 6:
        case 7:
            CARD_BACKUP.state  = 2;
            CARD_BACKUP.result = 0;
            break;
        case 0:
        case 8:
        case 9:
        case 10:
        case 11:
        default:
            break;
    }
    return CARD_BACKUP.state;
}

/* Whether the backup's requests are done. */
s32 isBackupDone(void) {
    if (CARD_BACKUP.state == 2) {
        return 1;
    }
    return 0;
}

/* Starts reading size bytes of a backup slot into dst: 1 started, 0 if the
 * backup is not done. */
s32 startBackupRead(void *dst, s32 size) {
    if (CARD_BACKUP.state != 2) {
        return 0;
    }
    CARD_BACKUP.unk24 = (s32) dst;
    CARD_BACKUP.unk28 = size;
    CARD_BACKUP.state = 3;
    CARD_BACKUP.unk4C = 2;
    CARD_BACKUP.unk50 = 0;
    MIi_CpuClear32(0, (void *) CARD_BACKUP.buffer, CARD_BACKUP.stride);
    return 1;
}

/* Starts writing size bytes of src to a backup slot: 1 started, 0 if the
 * backup is not done. */
s32 startBackupWrite(void *src, s32 size) {
    if (CARD_BACKUP.state != 2) {
        return 0;
    }
    CARD_BACKUP.unk24 = (s32) src;
    CARD_BACKUP.state = 4;
    CARD_BACKUP.unk28 = size;
    CARD_BACKUP.unk4C = 7;
    CARD_BACKUP.unk50 = 0;
    MIi_CpuClear32(0, (void *) CARD_BACKUP.buffer, CARD_BACKUP.stride);
    MIi_CpuCopy32(CARD_BACKUP.unk24, CARD_BACKUP.buffer, size);
    return 1;
}

/* Fills the backup buffer with 0xFF and starts writing it; 0 if the backup is
 * not done, 1 started. */
s32 startBackupFill(void) {
    if (CARD_BACKUP.state != 2) {
        return 0;
    }
    CARD_BACKUP.state = 4;
    CARD_BACKUP.unk4C = 10;
    CARD_BACKUP.unk50 = 0;
    MIi_CpuClear32(-1, (void *) CARD_BACKUP.buffer, CARD_BACKUP.stride);
    return 1;
}

/* Whether the backup's requests are done or have failed. */
s32 isBackupFinished(void) {
    s32 state = CARD_BACKUP.state;

    if (state == 2) {
        return 1;
    }
    return state == -1;
}

/* Resets the backup state for a fresh request. */
void resetBackupState(void) {
    CARD_BACKUP.state   = 0;
    CARD_BACKUP.result  = 0;
    CARD_BACKUP.unk8    = 0;
    CARD_BACKUP.unkC    = 0;
    CARD_BACKUP.lockId  = 0;
    CARD_BACKUP.request = NULL;
    CARD_BACKUP.write   = NULL;
    CARD_BACKUP.buffer  = 0;
    CARD_BACKUP.stride  = 0;
    CARD_BACKUP.unk24   = 0;
    CARD_BACKUP.unk28   = 0;
    CARD_BACKUP.unk38   = -1;
    CARD_BACKUP.unk4C   = 0;
    CARD_BACKUP.unk50   = 0;
}

/* Takes a new lock id for the card (OS_GetLockID); 0 if there is none to
 * take. */
s32 takeCardLock(void) {
    s32 lockId;

    releaseCardLock();
    lockId = OS_GetLockID();
    if (lockId == -3) {
        CARD_BACKUP.lockId = 0;
        return 0;
    }
    CARD_BACKUP.lockId = lockId;
    return 1;
}

/* Gives back the card's lock id, if it has one. */
void releaseCardLock(void) {
    if ((CARD_BACKUP.lockId != -3) && (CARD_BACKUP.lockId != 0)) {
        OS_ReleaseLockID((u16) CARD_BACKUP.lockId);
    }
    CARD_BACKUP.lockId = 0;
}

/* The card's lock id. */
u16 getCardLockId(void) {
    return (u16) CARD_BACKUP.lockId;
}

/* Whether the card's request is done (CARD_TryWaitBackupAsync); if so, keeps CARD_GetResultCode's and unlocks the card. */
s32 finishCardBackupRequest(void) {
    s32 done;

    done = CARD_TryWaitBackupAsync();
    if (done != 0) {
        CARD_BACKUP.unk8 = CARD_GetResultCode();
        CARD_UnlockBackup((u16) CARD_BACKUP.lockId);
    }
    return done;
}

/* Fails the backup request with state -1: result 0xA after result 4,
 * otherwise result 0xB. */
void failBackupRequest(void) {
    CARD_BACKUP.state = -1;
    /* match depends on: the other result values share the default arm, which
     * keeps the 0-5 jump table. */
    switch (CARD_BACKUP.result) {
        case 4:
            CARD_BACKUP.result = 0xA;
            break;
        case 0:
        case 1:
        case 2:
        case 3:
        case 5:
        default:
            CARD_BACKUP.result = 0xB;
            break;
    }
}

/* Runs the backup's read state machine: checks a slot's header, reads its
 * chunks, verifies its SHA1 digest and copies it to the caller. */
void runBackupRead(void) {
    s32 i;
    s32 match;
    s32 *buffer;
    u32 stride;
    u32 offset;
    u32 remainder;
    s32 result;

    switch (CARD_BACKUP.unk4C) {
        case 2:
            if (CARD_BACKUP.unk38 != -1) {
                CARD_BACKUP.unk4C = 5;
                return;
            }
            startBackupRequests();
            return;
        case 3:
            if (CARD_BACKUP.unk8 == 0) {
                buffer = (s32 *) CARD_BACKUP.buffer;
                match  = 1;
                /* match depends on: pointer arithmetic before the constant
                 * keeps 0x10 as the load's offset. */
                for (i = 0; i < 2; i++) {
                    if (*(buffer + i + 4) != CARD_BACKUP.unk2C.words[i]) {
                        match = 0;
                        break;
                    }
                }
                if (match != 0) {
                    if (CARD_BACKUP.unk44 < buffer[6]) {
                        CARD_BACKUP.unk40 = CARD_BACKUP.chunk - 1;
                        CARD_BACKUP.unk44 = buffer[6];
                    }
                }
                /* match depends on: the explicit case 1 leaves the final
                 * compare of the dispatch. */
                switch (requestNextBackupChunk()) {
                    case -1:
                        CARD_BACKUP.state  = -1;
                        CARD_BACKUP.result = 9;
                        return;
                    case 0:
                        if (CARD_BACKUP.unk40 > -1) {
                            CARD_BACKUP.unk4C = 2;
                            CARD_BACKUP.unk38 = CARD_BACKUP.unk44;
                        } else {
                            CARD_BACKUP.state  = -1;
                            CARD_BACKUP.result = 6;
                        }
                        return;
                    case 1:
                        return;
                }
            } else {
                failBackupRequest();
            }
            break;
        case 5:
            stride             = CARD_BACKUP.stride;
            remainder          = CARD_BACKUP.unk38 % CARD_BACKUP.chunkCount;
            offset             = remainder * stride;
            result             = CARD_BACKUP.request(offset, CARD_BACKUP.buffer, stride);
            CARD_BACKUP.result = result;
            if (result != 0) {
                CARD_BACKUP.state = -1;
                CARD_BACKUP.unk4C = 0;
            } else {
                CARD_BACKUP.unk4C = 1;
                CARD_BACKUP.unk50 = 6;
            }
            break;
        case 6:
            if (CARD_BACKUP.unk8 == 0) {
                buffer                 = (s32 *) CARD_BACKUP.buffer;
                match                  = 0;
                CARD_BACKUP.sha1Digest = *(struct Sha1Digest *) buffer;
                for (i = 0; i < 4; i++) {
                    buffer[i] = 0;
                }
                DGT_Hash1Reset(CARD_BACKUP.sha1Context);
                DGT_Hash1SetSource(CARD_BACKUP.sha1Context, CARD_BACKUP.buffer, CARD_BACKUP.unk28);
                DGT_Hash1GetDigest_R(buffer, CARD_BACKUP.sha1Context);
                for (i = 0; i < 4; i++) {
                    if (buffer[i] != CARD_BACKUP.sha1Digest.words[i]) {
                        match = 1;
                        break;
                    }
                }
                if (match != 0) {
                    CARD_BACKUP.state  = -1;
                    CARD_BACKUP.result = 7;
                } else {
                    MIi_CpuCopy32(CARD_BACKUP.buffer, CARD_BACKUP.unk24, CARD_BACKUP.unk28);
                    CARD_BACKUP.state  = 2;
                    CARD_BACKUP.result = 0;
                }
            } else {
                failBackupRequest();
            }
            CARD_BACKUP.unk4C = 0;
            CARD_BACKUP.unk50 = 0;
            CARD_BACKUP.unk24 = 0;
            CARD_BACKUP.unk28 = 0;
            break;
        case 1:
            if (finishCardBackupRequest() != 0) {
                CARD_BACKUP.unk4C = CARD_BACKUP.unk50;
            }
            break;
    }
}

/* Runs the backup's write state machine: writes chunks, hashes a save slot
 * and writes it, or finishes the request. */
void runBackupWrite(void) {
    s32 *buffer;
    u32 stride;
    u32 offset;
    u32 remainder;
    s32 result;
    s32 i;

    switch (CARD_BACKUP.unk4C) {
        case 10:
            stride             = CARD_BACKUP.stride;
            remainder          = CARD_BACKUP.unk38 % CARD_BACKUP.chunkCount;
            offset             = remainder * stride;
            result             = CARD_BACKUP.write(offset, CARD_BACKUP.buffer, stride);
            CARD_BACKUP.result = result;
            if (result != 0) {
                CARD_BACKUP.state = -1;
                CARD_BACKUP.unk4C = 0;
            } else {
                CARD_BACKUP.unk4C = 1;
                CARD_BACKUP.unk50 = 9;
            }
            if (CARD_BACKUP.unk38 > -1) {
                CARD_BACKUP.unk38--;
            }
            break;
        case 7:
        case 8:
            buffer = (s32 *) CARD_BACKUP.buffer;
            if (CARD_BACKUP.unk38 == -1) {
                CARD_BACKUP.unk38 = buffer[6];
            } else {
                CARD_BACKUP.unk38++;
                buffer[6] = CARD_BACKUP.unk38;
            }
            remainder = CARD_BACKUP.unk38 % CARD_BACKUP.chunkCount;
            offset    = remainder * CARD_BACKUP.stride;
            for (i = 0; i < 4; i++) {
                buffer[i] = 0;
            }
            DGT_Hash1Reset(CARD_BACKUP.sha1Context);
            DGT_Hash1SetSource(CARD_BACKUP.sha1Context, CARD_BACKUP.buffer, CARD_BACKUP.unk28);
            DGT_Hash1GetDigest_R(buffer, CARD_BACKUP.sha1Context);
            result             = CARD_BACKUP.write(offset, CARD_BACKUP.buffer, CARD_BACKUP.stride);
            CARD_BACKUP.result = result;
            if (result != 0) {
                CARD_BACKUP.state = -1;
                CARD_BACKUP.unk4C = 0;
            } else {
                CARD_BACKUP.unk4C = 1;
                CARD_BACKUP.unk50 = 9;
            }
            break;
        case 9:
            /* match depends on: the switch keeps the failure call out of the
             * predicated stores the if form would fold it into. */
            switch (CARD_BACKUP.unk8) {
                case 0:
                    CARD_BACKUP.state  = 2;
                    CARD_BACKUP.result = 0;
                    break;
                default:
                    failBackupRequest();
                    break;
            }
            CARD_BACKUP.unk4C = 0;
            CARD_BACKUP.unk50 = 0;
            CARD_BACKUP.unk24 = 0;
            CARD_BACKUP.unk28 = 0;
            break;
        case 1:
            if (finishCardBackupRequest() != 0) {
                CARD_BACKUP.unk4C = CARD_BACKUP.unk50;
            }
            break;
    }
}

/* Starts the backup's requests from the first chunk. */
void startBackupRequests(void) {
    CARD_BACKUP.chunk = 0;
    CARD_BACKUP.unk40 = -1;
    CARD_BACKUP.unk44 = -1;
    requestNextBackupChunk();
}

/* Requests the next chunk: 1 started, -1 failed, 0 none left. */
s32 requestNextBackupChunk(void) {
    s32 offset;
    s32 result;
    s32 started;

    if (CARD_BACKUP.chunk < CARD_BACKUP.chunkCount) {
        offset             = CARD_BACKUP.chunk * CARD_BACKUP.stride;
        CARD_BACKUP.offset = offset;
        CARD_BACKUP.chunk  = CARD_BACKUP.chunk + 1;
        result             = CARD_BACKUP.request(offset, CARD_BACKUP.buffer, 0x20);
        CARD_BACKUP.result = result;
        if (result != 0) {
            started           = -1;
            CARD_BACKUP.state = -1;
        } else {
            started           = 1;
            CARD_BACKUP.unk4C = 1;
            CARD_BACKUP.unk50 = 3;
        }
        return started;
    }
    return 0;
}

/* Whether the backup's unk38 is -1. */
s32 isBackupUnk38MinusOne(void) {
    if (CARD_BACKUP.unk38 == -1) {
        return 1;
    }
    return 0;
}

/* Opens the quest screen. */
void openQuestScreen(void) {
    struct QuestScreen *screen;

    screen               = createTask(&runQuestScreen, 0x114);
    QUEST_SCREEN_TASK_ID = getTaskId(screen);
    screen->state        = 0;
    screen->unk1E        = 0;
    setUiFlag(UI_FLAG_QUEST_SCREEN);
}

/* Runs the quest screen task: loads its fonts and backgrounds, fades them in,
 * waits for the quest list to close, fades them out and closes them. */
void runQuestScreen(void) {
    struct QuestScreen *screen;
    struct BgGraphics gfx;

    screen = (struct QuestScreen *) getCurrentTask();
    if (screen->unk1E != 0) {
        screen->unk1E--;
        return;
    }
    switch (screen->state) {
        case 0:
            clearMainScreenPalettesAndGraphics();
            clearSubScreenPalettesAndGraphics();
            lockMainPalettes();
            lockSubPalettes();
            setupDisplayModeScreens(5);
            setMainWindowBackgrounds(1, 2);
            setSubWindowBackgrounds(1, 2);
            loadMainFontEntry(1, -1, 0xF);
            loadMainFontEntry(2, -1, 0xF);
            loadSubFontEntry(1, -1, 0xF);
            loadSubFontEntry(2, -1, 0xF);
            loadBgGraphicsEntry(0x62, (s32 *) &gfx);
            screen->unk24 = loadMainBgLayer(&gfx, 3, 0xFFFF, 0, 0, 0, 0x20, 0x18, 0, 0);
            screen->unk25 = loadSubBgLayer(&gfx, 3, 0xFFFF, 0, 0, 0, 0x20, 0x18, 0, 0);
            screen->unk26 = startMainPaletteFlash(2, 0xE, 6, 1, 10000);
            screen->unk27 = startSubPaletteFlash(2, 0xE, 6, 1, 10000);
            screen->state++;
            break;
        case 1:
            openQuestList(2, 0);
            screen->unk1E = 2;
            screen->state++;
            break;
        case 2:
            unlockMainPalettes();
            unlockSubPalettes();
            fadeInMainPalette(0, 0x100, 0, 0, 4);
            fadeInMainPalette(0x900, 0x100, 0, 0, 4);
            fadeInMainPalette(0xA00, 0x300, 0, 0, 4);
            fadeInSubPalette(0, 0x100, 0, 0, 4);
            fadeInSubPalette(0x900, 0x100, 0, 0, 4);
            fadeInSubPalette(0xA00, 0x300, 0, 0, 4);
            screen->state++;
            break;
        case 3:
            if (isMainPaletteEffectRunning(-1) != 0) {
                return;
            }
            if (isSubPaletteEffectRunning(-1) != 0) {
                return;
            }
            resumeQuestList();
            screen->state = 500;
            break;
        case 500:
            if (isQuestListInteractive() == 0) {
                screen->state = 10000;
            }
            break;
        case 10000:
            fadeOutMainPalette(0, 0x100, 0, 0, 4);
            fadeOutMainPalette(0x900, 0x100, 0, 0, 4);
            fadeOutMainPalette(0xA00, 0x300, 0, 0, 4);
            fadeOutSubPalette(0, 0x100, 0, 0, 4);
            fadeOutSubPalette(0x900, 0x100, 0, 0, 4);
            fadeOutSubPalette(0xA00, 0x300, 0, 0, 4);
            screen->state++;
            break;
        case 10001:
            if (isMainPaletteEffectRunning(-1) != 0) {
                return;
            }
            if (isSubPaletteEffectRunning(-1) != 0) {
                return;
            }
            closeQuestWindow();
            closeQuestList();
            closeQuestScreen();
            break;
    }
}

/* Whether the quest screen is open. */
s32 isQuestScreenOpen(void) {
    if (getUiFlag(UI_FLAG_QUEST_SCREEN) != 0) {
        return 1;
    }
    return 0;
}

/* Closes the quest screen: its palettes, fonts and characters. */
void closeQuestScreen(void) {
    struct QuestScreen *screen;

    screen = findTask(QUEST_SCREEN_TASK_ID);
    stopMainPaletteEffects(screen->unk26);
    stopSubPaletteEffects(screen->unk27);
    releaseMainGfxSlotsWithFile(1);
    releaseMainGfxSlotsWithFile(2);
    releaseSubGfxSlotsWithFile(1);
    releaseSubGfxSlotsWithFile(2);
    popMainVramToMark(3, screen->unk24);
    popSubVramToMark(3, screen->unk25);
    endTask(screen);
    clearMainScreenPalettesAndGraphics();
    clearSubScreenPalettesAndGraphics();
    QUEST_SCREEN_TASK_ID = 0;
    clearUiFlag(UI_FLAG_QUEST_SCREEN);
}

/* Opens the quest list. */
void openQuestList(s8 unk21, s8 unk22) {
    struct QuestList *list;

    list               = createTask(&runQuestList, 0x115);
    QUEST_LIST_TASK_ID = getTaskId(list);
    list->state        = 0;
    list->unk1E        = 0;
    list->unk21        = unk21;
    list->unk22        = unk22;
    setUiFlag(UI_FLAG_QUEST_LIST);
}
