#ifndef ENGINE_SAVE_CARD_BACKUP_H
#define ENGINE_SAVE_CARD_BACKUP_H

/* The quest screens (runQuestScreen, opened from the field menu, and the quest
 * list) and the DS card's backup memory, which the save is read from and
 * written to. */

#include "engine/data.h"
#include "types.h"

/* The UI flags (getUiFlag) of the open quest screen and quest list. */
#define UI_FLAG_QUEST_SCREEN 0x10
#define UI_FLAG_QUEST_LIST 0x11

/* What CARD_GetCurrentBackupType says the backup memory is, as NitroSDK numbers it. */
#define CARD_BACKUP_EEPROM 1
#define CARD_BACKUP_FLASH 2

/* NitroSDK's request types and modes, as CARDi_RequestStreamCommand takes them. */
#define CARD_REQ_READ_BACKUP 6
#define CARD_REQ_WRITE_BACKUP 7
#define CARD_REQ_PROGRAM_BACKUP 8
#define CARD_REQUEST_MODE_RECV 0
#define CARD_REQUEST_MODE_SEND_VERIFY 2

/* The two words at 0x10 and 0x14 of the save, copied into each backup slot's
 * header and checked when a slot is read. */
struct CardBackupHeader {
    s32 words[2];
};

/* A SHA1 digest, as DGT_Hash1GetDigest_R writes it. */
struct Sha1Digest {
    u32 words[4];
};

/* The state of the reads and writes of the backup memory. */
struct CardBackup {
    /* 0x00 */ s32 state;  /* 1 ready, 2 done, -1 failed */
    /* 0x04 */ s32 result; /* the last request's, 0 for success */
    /* 0x08 */ s32 unk8;   /* CARD_GetResultCode's */
    /* 0x0C */ s32 unkC;   /* the backup type passed to openBackup */
    /* 0x10 */ s32 lockId; /* from OS_GetLockID, 0 for none */
    /* 0x14 */ s32 (*request)(s32 offset, s32 buffer, s32 size);
    /* 0x18 */ s32 (*write)(s32 offset, s32 buffer, s32 size);
    /* 0x1C */ s32 buffer;
    /* 0x20 */ s32 stride; /* the offset of a chunk is its index times this */
    /* 0x24 */ s32 unk24;  /* a read's destination or a write's source */
    /* 0x28 */ s32 unk28;  /* its size */
    /* 0x2C */ struct CardBackupHeader unk2C; /* from the save's 0x10, compared by runBackupRead */
    /* 0x34 */ u32 chunkCount;
    /* 0x38 */ s32 unk38;
    /* 0x3C */ u32 chunk; /* the next one */
    /* 0x40 */ s32 unk40;
    /* 0x44 */ s32 unk44;
    /* 0x48 */ s32 offset;
    /* 0x4C */ s32 unk4C;
    /* 0x50 */ s32 unk50;
    /* 0x54 */ u8 sha1Context[0x58];  /* SHA1 context (DGT_Hash1Reset, DGT_Hash1SetSource, DGT_Hash1GetDigest_R) */
    /* 0xAC */ struct Sha1Digest sha1Digest;
};

/* The quest screen, a task. */
struct QuestScreen {
    /* 0x00 */ struct Task task;
    /* 0x1C */ s16 state;
    /* 0x1E */ s16 unk1E;
    /* 0x20 */ u8 unk20[4];
    /* 0x24 */ u8 unk24; /* characters on background 3, freed by popMainVramToMark */
    /* 0x25 */ u8 unk25; /* freed by popSubVramToMark */
    /* 0x26 */ u8 unk26; /* freed by stopMainPaletteEffects */
    /* 0x27 */ u8 unk27; /* freed by stopSubPaletteEffects */
};

/* The quest list, a task. */
struct QuestList {
    /* 0x00 */ struct Task task;
    /* 0x1C */ s16 state;
    /* 0x1E */ s16 unk1E;
    /* 0x20 */ s8 unk20;
    /* 0x21 */ s8 unk21;
    /* 0x22 */ s8 unk22;
    /* 0x23 */ s8 fonts[2]; /* font slots, freed by releaseGfxSlot */
    /* 0x25 */ s8 windows[3];
    /* 0x28 */ s16 unk28;
    /* 0x2A */ s16 unk2A;
    /* 0x2C */ s16 unk2C;
    /* 0x2E */ s16 unk2E;
    /* 0x30 */ u8 unk30; /* 0xFF for none; else stopSubPaletteEffects is called */
    /* 0x31 */ s8 quests[0x3D];
    /* 0x6E */ s16 unk6E;
    /* 0x70 */ s32 buttons;
};

extern struct CardBackup CARD_BACKUP;
extern s32 QUEST_SCREEN_TASK_ID; /* the quest screen's task id, 0 for none */
extern s32 QUEST_LIST_TASK_ID; /* the quest list's task id, 0 for none */

s32 isBackupUnk38MinusOne(void);
s32 requestNextBackupChunk(void);
void startBackupRequests(void);
s32 finishCardBackupRequest(void);
u16 getCardLockId(void);
void releaseCardLock(void);
s32 takeCardLock(void);
s32 isBackupDone(void);
s32 getBackupResult(void);
s32 getBackupPageSize(void);
void closeQuestScreen(void);
void openQuestList(s8 unk21, s8 unk22);
#ifdef CARD_BACKUP_SOURCE
void runQuestScreen(void);
#else
s32 runQuestScreen();
#endif
void openQuestScreen(void);
void writeSaveSignature(s32 save, u8 *signature);
s32 isQuestScreenOpen(void);
s32 isBackupFinished(void);
s32 writeFlash(s32 offset, s32 buffer, s32 size);
s32 readFlash(s32 offset, s32 buffer, s32 size);
s32 writeEeprom(s32 offset, s32 buffer, s32 size);
s32 readEeprom(s32 offset, s32 buffer, s32 size);
#ifdef CARD_BACKUP_SOURCE
s32 openBackup(s32 type, s32 *save);
s32 setBackupChunkLayout(u32 buffer, u32 stride);
#else
s32 openBackup();
s32 setBackupChunkLayout();
#endif
void runBackupRequest(void);
s32 settleBackupResult(void);
s32 startBackupRead(void *dst, s32 size);
s32 startBackupWrite(void *src, s32 size);
s32 startBackupFill(void);
void resetBackupState(void);
void failBackupRequest(void);
void runBackupWrite(void);
void runBackupRead(void);

#endif /* ENGINE_SAVE_CARD_BACKUP_H */
