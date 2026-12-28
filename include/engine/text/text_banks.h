#ifndef ENGINE_TEXT_TEXT_BANKS_H
#define ENGINE_TEXT_TEXT_BANKS_H

/* Texts: the in-ROM name tables, the help banks of /dat/msg loaded one at a
 * time (loadTextBank), and the texts drawn as sprites. */

#include "engine/data.h"
#include "types.h"

extern s32 data_02110974[];
extern s32 data_0211cbd0[];
extern void *data_021374e8[];
extern u16 data_021da418;
extern void *data_021da41c;
extern s32 data_0210b388[];
extern s32 data_0210cce0[];
extern s32 data_0210d3cc[];
extern s32 data_0210dbd8[];
extern s32 data_0210f82c[];
extern s32 data_02117c40[];
extern s32 data_0211809c[];
extern s32 data_0211a688[];
extern s32 data_0211f4e0[];
extern s32 data_02118a78[];
extern s32 data_0211738c[];

/* The window picture task closeTextPictureTask frees: its window, image and sprite
 * and its two other owned things. */
struct TextPictureTask {
    struct Task task;
    u8 unk1C[0x10];
    /* 0x2C */ u16 flags;
    u8 unk2E[4];
    /* 0x32 */ s16 x;
    /* 0x34 */ s16 y;
    /* 0x36 */ u8 window;
    u8 unk37;
    /* 0x38 */ struct WindowImage image;
    /* 0x60 */ u16 sprite; /* 0xFFFF for none */
    u8 unk62[6];
    /* 0x68 */ s32 buttons; /* a button group's task id */
    /* 0x6C */ void *unk6C; /* a heap block */
};

/* A text drawn as sprites, a task of its own. */
struct SpriteText {
    struct Task task;
    u8 unk1C[0xA];
    /* 0x26 */ u16 tiles;   /* given back on its end */
    /* 0x28 */ u16 unk28;
    /* 0x2A */ u16 unk2A;
    /* 0x2C */ s16 unk2C;
    /* 0x2E */ u16 count;   /* of its sprites */
    /* 0x30 */ union Fixed16 x;
    /* 0x34 */ union Fixed16 y;
    /* 0x38 */ struct SpriteTextSprite *sprites;
    /* 0x3C */ s16 unk3C;
};

/* One of a sprite text's sprites, 12 bytes each: its offset from its text's
 * position and its OAM entry. attr.attr[3] is 0xFFFF when it is not drawn. */
struct SpriteTextSprite {
    /* 0x0 */ s16 x;
    /* 0x2 */ s16 y;
    /* 0x4 */ union OamAttr attr;
};

u16 *formatNumber(s32 value, s32 digits, u16 *buffer, s32 flags);
void *getFarmEventDescription(s32 index);
void *getFarmGoodsHelp(s32 index);
void *getAbilityHelp(s32 index);
void *getAbilityName(s32 index);
void *getSkillHelp(s32 index);
void *getSkillName(s32 index);
void *getSpeciesShortName(s16 index);
void *getTableString(s32 *table, s32 index);
void *getFarmNameById(s32 id);
void *getItemHelp(s32 item);
void *getTextBankText(s32 index);
s32 loadTextBank(s32 bank);
void *getDigimonName(s32 id);
BOOL isTaskRunning(s32 id);
s16 getSpriteTextUnk3C(s32 id);
void freeSubSpriteText(s32 id);
void freeMainSpriteText(s32 id);
void drawSubSpriteText(void);
void setSpriteTextPosition(s32 id, union Fixed16 x, union Fixed16 y);
void *getDigimonRecordName(s16 id);
void *getCharacterName(s16 index);
void *getFormattedSkillHelpText(s32 index, void *text0, void *text1, void *text2);
u16 *copyText(const u16 *src, u16 *dst);
void *getItemName(s32 id);
void freeTextBank(void);
void *getFarmEventName();
void *getSpeciesName();
void *getFarmGoodsDescription(s32 value);
u8 *getFarmGoodsName(s32 value);

#endif /* ENGINE_TEXT_TEXT_BANKS_H */
