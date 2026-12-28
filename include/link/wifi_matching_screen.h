#ifndef LINK_WIFI_MATCHING_SCREEN_H
#define LINK_WIFI_MATCHING_SCREEN_H

/* The Wi-Fi matching session's screen ("Searching for player"). */

#include "engine/data.h"
#include "types.h"

extern s16 data_021357d8[]; /* the Wi-Fi matching screen's sprite positions */

#ifdef LINK_WIFI_MATCHING_SCREEN_SOURCE
/* The work block of a Wi-Fi matching session, 0x60 bytes: its backgrounds
 * and its six main screen sprites, -1 for none. */
struct WifiMatchingWork {
    /* 0x00 */ struct BgGraphics bgs[3];
    /* 0x48 */ s32 sprites[6];
};

/* The player profile the matching session sends and receives, 0x34 bytes:
 * the player's name, the link counts and rank, the friend data and a magic
 * number at the end. */
struct WifiPlayer {
    /* 0x00 */ u16 name[5]; /* the player's name */
    /* 0x0A */ u16 unkA;    /* the name's 0xFFFF end */
    /* 0x0C */ s32 visits; /* the save's visits, from LinkRecords */
    /* 0x10 */ s32 score;  /* the save's unk3E38 */
    /* 0x14 */ u8 rank;    /* the save's unk3E34 */
    /* 0x15 */ u8 unk15[3];
    /* 0x18 */ s32 unk18; /* the save's unk1E0 */
    /* 0x1C */ u8 friendData[0x0C]; /* for copyRosterFriendRow */
    /* 0x28 */ u8 unk28[8];
    /* 0x30 */ u16 magic; /* 0x8080, 0x8081 or 0x8082 */
    /* 0x32 */ u16 unk32;
};

/* The Wi-Fi matching session, a task (runWifiMatching), as far as the code
 * in C reads it. */
struct WifiMatching {
    /* 0x00 */ struct Task task;
    /* 0x1C */ struct WifiMatchingWork *work;
    /* 0x20 */ s16 *choice; /* a two-button prompt's: the button picked, then the one before */
    /* 0x24 */ s32 buttons; /* a button group's task id, or -1 */
    /* 0x28 */ u16 unk28;
    /* 0x2A */ u16 state;
    /* 0x2C */ u16 unk2C;
    /* 0x2E */ s16 wait;
    /* 0x30 */ s16 unk30;
    /* 0x32 */ s16 unk32; /* set to 0x1C20 by forceWifiMatchingTimeout */
    /* 0x34 */ s32 unk34;
    /* 0x38 */ u8 unk38;
    /* 0x39 */ u8 unk39[3];
    /* 0x3C */ s32 unk3C[2]; /* freed by stopSubPaletteEffectsButFades */
    /* 0x44 */ s32 unk44[2]; /* freed by stopMainPaletteEffectsButFades */
    /* 0x4C */ struct WifiPlayer *profile; /* the player's profile, sent with the packets */
    /* 0x50 */ struct WifiPlayer *partner; /* the partner's profile, received */
    /* 0x54 */ u8 *sendData; /* the data sendWifiReliableData sends in states 52 */
    /* 0x58 */ void *recvData; /* the data setReceiveBuffer receives in states 50 and 60 */
    /* 0x5C */ u32 dataSize; /* the size of sendData and recvData */
    /* 0x60 */ u16 unk60; /* allocMainVram's */
    /* 0x62 */ u16 unk62;
    /* 0x64 */ u16 unk64;
    /* 0x66 */ u16 unk66;
    /* 0x68 */ u16 unk68;
    /* 0x6A */ u16 unk6A;
    /* 0x6C */ u16 unk6C;
    /* 0x6E */ u8 unk6E;
    /* 0x6F */ u8 unk6F;
    /* 0x70 */ u8 unk70;
};
#else
/* The Wi-Fi matching session's work block, only the part read in C. */
struct WifiMatchingWork {
    /* 0x00 */ struct BgGraphics bgs[3];
    /* 0x48 */ s32 unk48; /* a sub screen sprite, freed with the buttons */
    /* 0x4C */ u8 unk4C[4];
    /* 0x50 */ s32 sprites[4]; /* sub screen sprites, or -1 */
};

/* The Wi-Fi matching session, a task (runWifiMatching), only the part read in
 * C. */
struct WifiMatching {
    /* 0x00 */ struct Task task;
    /* 0x1C */ struct WifiMatchingWork *work;
    /* 0x20 */ u8 unk20[4];
    /* 0x24 */ s32 buttons; /* a button group's task id, or -1 */
    /* 0x28 */ u8 unk28[0xA];
    /* 0x32 */ s16 unk32; /* set to 0x1C20 by forceWifiMatchingTimeout */
    /* 0x34 */ s32 unk34;
    /* 0x38 */ u8 unk38[4];
    /* 0x3C */ s32 unk3C[2]; /* freed by stopSubPaletteEffectsButFades */
    /* 0x44 */ s32 unk44[2]; /* freed by stopMainPaletteEffectsButFades */
    /* 0x4C */ u8 unk4C[0x23];
    /* 0x6F */ u8 unk6F;
};
#endif

extern struct WifiMatching *WIFI_MATCHING;
extern s32 WIFI_MATCHING_TASK_ID; /* the Wi-Fi matching session's task id */
void runWifiMatching(void);

#ifdef LINK_WIFI_MATCHING_SCREEN_SOURCE
void stepWifiMatchingMatchFlow(struct WifiMatching *matching);
void drawMatchedPartnerProfile(struct WifiMatching *matching);
void createWifiMatchingButtons(struct WifiMatching *matching);
void freeWifiMatchingButtons(struct WifiMatching *matching);
void onWifiMatchingChoiceButton(s32 touched, s32 cursor, struct ButtonGroup *group);
void clearWifiMatchingScreen(struct WifiMatching *matching);
#else
void freeWifiMatchingButtons(struct WifiMatching *matching);
void clearWifiMatchingScreen(struct WifiMatching *matching);
#endif

#endif /* LINK_WIFI_MATCHING_SCREEN_H */
