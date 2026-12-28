#ifndef LINK_LINK_SESSION_H
#define LINK_LINK_SESSION_H

/* The link session: the task that connects two DS for a trade, training, a
 * matching, a battle or a Wi-Fi trade, and what other code asks of it. */

#include "engine/data.h"
#include "types.h"

/* What a link session connects for (startLinkSessionWithSavePrompt's mode). */
enum LinkMode {
    LINK_TRADE,
    LINK_TRAINING,
    LINK_MATCHING,
    LINK_BATTLE,
    LINK_WIFI
};

/* The session's kind as it keeps it: 0x08080801 plus its LinkMode. */
#define LINK_KIND(mode) (0x08080801 + (mode))

/* The state that ends a link session. */
#define LINK_STATE_END 9999

/* One of the link session's 0x34-byte blocks. */
struct LinkBlock {
    /* 0x00 */ u8 unk0[0x1C];
    /* 0x1C */ s32 unk1C; /* the session's at 0x24 is put in a lent Digimon's unk10C */
    /* 0x20 */ u8 unk20[0x14];
};

/* The link session's work block, 0x188 bytes. */
struct LinkSessionWork {
    /* 0x000 */ u8 unk0[0x100];
    /* 0x100 */ struct BgGraphics bgs[3];
    /* 0x148 */ s32 cursorSprite; /* the two-button prompt's, or -1 */
    /* 0x14C */ s32 unk14C[2]; /* or -1 */
    /* 0x154 */ s32 sprites[2]; /* or -1 */
    /* 0x15C */ s32 unk15C[2]; /* or -1 */
    /* 0x164 */ s32 unk164; /* a sprite (0x3F8) beside the list, or -1 */
    /* 0x168 */ s64 unk168; /* getWifiFriendKey's */
    /* 0x170 */ u8 unk170[8];
    /* 0x178 */ u16 unk178; /* shown with system text 0x3D */
    /* 0x17A */ s16 unk17A[6]; /* allocMainVram's */
    /* 0x186 */ u16 unk186;
};

/* The link session, a task made by startLinkSessionWithoutSavePrompt. */
struct LinkSession {
    /* 0x00 */ struct Task task;
    /* 0x1C */ struct LinkSessionWork *work;
    /* 0x20 */ struct LinkBlock *unk20;
    /* 0x24 */ struct LinkBlock *unk24;
    /* 0x28 */ s16 *choice; /* a two-button prompt's: the button picked, then the one before */
    /* 0x2C */ s32 buttons; /* a button group's task id, or -1 */
    /* 0x30 */ u16 state;
    /* 0x32 */ u16 step; /* within some states */
    /* 0x34 */ s16 unk34;
    /* 0x36 */ s16 unk36;
    /* 0x38 */ s32 unk38; /* set by setLinkSessionResultCode */
    /* 0x3C */ s32 unk3C; /* when set, ending the session calls dispatchLinkMode(2, 0) */
    /* 0x40 */ s32 unk40;
    /* 0x44 */ s32 kind; /* LINK_KIND of its mode */
    /* 0x48 */ u16 unk48;
    /* 0x4A */ u16 unk4A;
    /* 0x4C */ u8 unk4C;
    /* 0x4D */ u8 unk4D[3];
    /* 0x50 */ s32 unk50;
    /* 0x54 */ s32 unk54;
    /* 0x58 */ s32 unk58;
    /* 0x5C */ s32 unk5C;
    /* 0x60 */ s32 unk60[3]; /* set together by setLinkSessionExchangeBuffers */
    /* 0x6C */ s32 unk6C;
    /* 0x70 */ s32 unk70;
    /* 0x74 */ s32 unk74;
    /* 0x78 */ s32 unk78;
};

/* The two-button prompt's buttons: x, y, width and height each, read as a
 * flat array. */
extern s16 LINK_PROMPT_RECTS[];

/* The list's five buttons on the link screen: x, y, width and height each,
 * read as a flat array. */
extern s16 data_021357ac[];
/* The link level icons on the main screen and the sub screen, or -1. */
extern s32 MAIN_LINK_ICON;
extern s32 SUB_LINK_ICON;

extern struct LinkSession *LINK_SESSION;
extern s32 LINK_SESSION_TASK_ID; /* the link session's task id */

void setLinkSessionExchangeBuffers(s32 a, s32 b, s32 c);
void setLinkSessionResultCode(s32 value);
void clearLinkSessionResultCode(void);
s32 getLinkSessionResultCode(void);
u8 isLinkSessionEnded(void);
BOOL isMatchingLinkSessionReady(void);
struct LinkBlock *getPartnerRow(void);
s32 getPartnerSaveId(void);
void onLinkSessionEnd(void);
s32 getTradeBlockReason(s32 digimon);
void endLinkSession(void);
s32 getLinkSessionOutcome(void);
void freeLinkSessionResources(void);
void startLinkSessionWithoutSavePrompt(s32 mode);

#endif /* LINK_LINK_SESSION_H */
