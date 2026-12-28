#ifndef MENUS_WIDGETS_TEXT_LIST_H
#define MENUS_WIDGETS_TEXT_LIST_H

/* The text lists: 4 slots of tasks, each drawing rows of text into a window's
 * images. */

#include "engine/data.h"
#include "types.h"

extern s32 TEXT_LIST_IDS[];
extern s16 data_021b53dc[8];
extern s16 data_021b53ec[8];
extern s16 *data_021b53fc[8];
extern u16 data_021167d4[];

#define TEXT_LIST_COUNT 4
#define TEXT_LIST_ROWS 8

/* A text list's states. */
#define TEXT_LIST_ACTIVE 0
#define TEXT_LIST_PAUSED 1

/* What createTextList makes a text list of. */
struct TextListParams {
    void *unk0;
    void *unk4;
    u8 unk8;
    u8 unk9;
    s16 unkA;
    u16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    void *unk14;
    u16 unk18;
    u16 unk1A;
    s16 unk1C;
    void *unk20;
    u8 unk24;
    u8 unk25[TEXT_LIST_ROWS];
};

/* A text list's task (tickTextList), created by createTextList. */
struct TextListTask {
    /* 0x00 */ struct Task task;
    /* 0x1C */ u16 state;
    /* 0x1E */ u8 unk1E;
    /* 0x1F */ u8 unk1F;
    /* 0x20 */ s16 unk20;
    /* 0x22 */ u16 unk22;
    /* 0x24 */ s32 unk24;
    /* 0x28 */ s32 unk28;
    /* 0x2C */ s16 unk2C;
    /* 0x2E */ s16 imageCount;
    /* 0x30 */ s16 unk30;
    /* 0x34 */ s32 unk34;
    /* 0x38 */ u16 unk38;
    /* 0x3A */ u16 unk3A;
    /* 0x3C */ s16 position;
    /* 0x3E */ s16 drawnPosition; /* the position it was last drawn at */
    /* 0x40 */ s16 unk40;
    /* 0x44 */ struct WindowImage *images;
    /* 0x48 */ u8 unk48;
    /* 0x49 */ u8 redraw;
    /* 0x4A */ u8 unk4A[TEXT_LIST_ROWS];
};

struct TextListTask *findTextList(s32 id);
void redrawTextList(s32 id);
void closeTextList(s32 id);
void clearTextKindFlag(s32 kind);
void setTextKindFlag(s32 kind);
s32 advanceTextListPreset(s32 index);
void setTextListRowData(s32 id, s32 value);
void setTextListPos(s32 id, s16 position);
void setTextListRowFlag(s32 id, s32 row, s8 value);
void drawTextList(struct TextListTask *task);
void freeTextListImages(struct TextListTask *task);
void tickTextList(void);
void initTextLists(void);
void setTextListPreset(s32 index, s16 *value, s16 x, s16 y);
s32 createTextList(struct TextListParams *params);
s8 countTextLengthUpTo16(u16 *text);
s8 findTextTerminator(u16 *text);

#endif /* MENUS_WIDGETS_TEXT_LIST_H */
