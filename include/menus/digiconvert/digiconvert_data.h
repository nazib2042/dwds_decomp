#ifndef MENUS_DIGICONVERT_DIGICONVERT_DATA_H
#define MENUS_DIGICONVERT_DIGICONVERT_DATA_H

/* The Digiconvert screen ("Use scan data and Digiconvert ...?", system text
 * 0x17): its task and work block, and the lists of species it shows. */

#include "engine/data.h"
#include "types.h"

/* The Digiconvert screen's work block: its backgrounds, the species ids in
 * five orders and a copy of each species' data. */
struct DigiconvertWork {
    /* 0x0000 */ struct BgGraphics bg02[2]; /* m_bg02 (bg file 0xF), loaded twice */
    /* 0x0030 */ u8 unk30[0x30];
    /* 0x0060 */ struct BgGraphics kaiten;  /* m_kaiten (bg file 0xE) */
    /* 0x0078 */ void *names;               /* the species' names, collectSpeciesShortNames's */
    /* 0x007C */ u16 *list;                 /* the order shown, one of lists */
    /* 0x0080 */ u8 nameRows[0x140];        /* createTextList's, for the names */
    /* 0x01C0 */ u16 lists[5][SPECIES_COUNT];
    /* 0x1264 */ u16 *scanTexts[8];         /* each row's scan data, as "999%" */
    /* 0x1284 */ s16 scanRows[8];
    /* 0x1294 */ u8 scanRowsList[0x140];    /* createTextList's, for the scan data */
    /* 0x13D4 */ struct TextWindow message;
    /* 0x13FC */ u8 unk13FC[0x180];
    /* 0x157C */ struct SpeciesData species[SPECIES_COUNT];
};

/* The 16-byte block the task's order points to: the rotating background's
 * scroll and centre, its angle, and which of the work's lists is shown. */
struct DigiconvertOrder {
    /* 0x0 */ s16 scrollX;
    /* 0x2 */ s16 scrollY;
    /* 0x4 */ s16 centerX;
    /* 0x6 */ s16 centerY;
    /* 0x8 */ s16 angle;
    /* 0xA */ s16 unkA;
    /* 0xC */ s16 order; /* -1 to 3: which of the work's lists is shown */
    /* 0xE */ u8 unkE[2];
};

/* The 12-byte block the task's unk34 points to: the direction (0 none, 1 or
 * 2) the pad is turning the dial in. */
struct DigiconvertDialTouch {
    /* 0x0 */ u8 unk0[8];
    /* 0x8 */ s16 unk8;
    /* 0xA */ u8 unkA[2];
};

/* Which rows of the list are shown, 8 at a time. */
struct DigiconvertScroll {
    /* 0x0 */ s16 unk0;
    /* 0x2 */ s16 top;    /* the first row shown */
    /* 0x4 */ s16 unk4;
    /* 0x6 */ s16 maxTop; /* the species listed, less the rows */
    /* 0x8 */ s16 unk8;
    /* 0xA */ s16 rows;
};

/* The Digiconvert screen's task, DIGICONVERT (openDigiconvert makes it). */
struct Digiconvert {
    /* 0x00 */ struct Task task;
    /* 0x1C */ u16 state;
    /* 0x1E */ u8 unk1E[2];
    /* 0x20 */ s32 species; /* the one picked, -1 for none */
    /* 0x24 */ struct Digimon *converted; /* the Digimon the conversion made */
    /* 0x28 */ struct DigiconvertWork *work;
    /* 0x2C */ struct DigiconvertOrder *order;
    /* 0x30 */ struct DigiconvertScroll *scroll;
    /* 0x34 */ struct DigiconvertDialTouch *unk34;
    /* 0x38 */ s32 scrollBar;
    /* 0x3C */ s32 buttons;
    /* 0x40 */ s32 unk40;         /* openDial's */
    /* 0x44 */ s32 choiceButtons; /* the prompt's two (data_02116880) */
    /* 0x48 */ s32 nameList;
    /* 0x4C */ s32 scanList;
    /* 0x50 */ s32 arrowButtons; /* data_02116890 */
    /* 0x54 */ u32 unk54; /* a main sprite (kind 0x1F7) */
    /* 0x58 */ u32 unk58; /* a main sprite (kind 0x3E0) */
    /* 0x5C */ u32 unk5C;
    /* 0x60 */ u32 scrollBarSprite;
    /* 0x64 */ u32 arrowSprites[2];
    /* 0x6C */ u8 unk6C[8];
    /* 0x74 */ u32 previewSprite;
    /* 0x78 */ u32 previewSprites[4];
    /* 0x88 */ u32 unk88;
    /* 0x8C */ u32 unk8C;
    /* 0x90 */ u8 unk90[4];
    /* 0x94 */ u8 windows[5];
    /* 0x99 */ u8 unk99;
    /* 0x9A */ s16 previewX;
    /* 0x9C */ s16 previewY;
    /* 0x9E */ u8 unk9E; /* set by markConvertPreviewChanged */
    /* 0x9F */ u8 unk9F;
    /* 0xA0 */ s32 unkA0; /* freed by stopSubPaletteEffectsButFades */
    /* 0xA4 */ s32 unkA4; /* freed by stopMainPaletteEffectsButFades */
};

struct ButtonGroup;

extern struct Digiconvert *DIGICONVERT;
/* The rects of the prompt's two buttons and of the two arrows: x, y, width
 * and height, read as a flat array (i * 4 + n). */
extern s16 data_02116880[];
extern s16 data_02116890[];
extern s16 data_021168e0[];

struct SpeciesData *getDigiconvertSpecies(s32 index);
void updateConvertPreview(struct Digiconvert *digiconvert);
void markConvertPreviewChanged(void);
void handleConvertListRows(s16 button, s16 cursor, struct ButtonGroup *group);
void updateConvertPreviewStatus(struct Digiconvert *digiconvert);
void clearSpeciesList(u16 *list);
void freeDigiconvertChoice(struct Digiconvert *digiconvert);
void loadDigiconvertSpecies(struct Digiconvert *digiconvert);
void sortConvertListByScan(u16 *list);
void sortConvertListByIcon(u16 *list);
void fillConvertListByGameOrder(u16 *list);
void fillConvertListById(u16 *list);
s16 countListedSpecies(void);
void makeScanTexts(u16 **texts, u16 *list, s32 top);
void onDigiconvertChoice(s16 button, s16 cursor, struct ButtonGroup *group);
void createDigiconvertChoice(struct Digiconvert *digiconvert);

#endif /* MENUS_DIGICONVERT_DIGICONVERT_DATA_H */
