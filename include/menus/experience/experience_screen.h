#ifndef MENUS_EXPERIENCE_EXPERIENCE_SCREEN_H
#define MENUS_EXPERIENCE_EXPERIENCE_SCREEN_H

/* The screen of the experience gained ("Check experience gained") and the
 * system texts of data_02119350. */

#include "engine/data.h"
#include "types.h"

extern s32 data_02119350[];

/* The task of the experience screen (runExperienceScreen), as far as the code in C
 * reads it. */
struct ExpScreen {
    /* 0x00 */ struct Task task;
    /* 0x1C */ s32 state;
    /* 0x20 */ struct Digimon *digimon; /* set by openExperienceScreen */
    /* 0x24 */ s8 gfxSlots[3];
    /* 0x27 */ u8 unk27;
    /* 0x28 */ u16 unk28;     /* freed with popMainVramToMark */
    /* 0x2A */ u16 unk2A;     /* freed with popSubVramToMark */
    /* 0x2C */ u8 windows[5];
    /* 0x31 */ s8 unk31;      /* freed with stopMainPaletteEffectsButFades */
    /* 0x32 */ s8 unk32;      /* freed with stopSubPaletteEffectsButFades */
};

void *getSystemText(s16 index);
BOOL isExperienceScreenOpen(void);
void fillExperienceWindows(u8 windowA, u8 windowB, u8 windowC, struct Digimon *digimon);
void drawExperienceStatus(u8 windowA, u8 windowB, struct Digimon *digimon);
void runExperienceScreen(void);
void closeExperienceScreen(void);

#endif /* MENUS_EXPERIENCE_EXPERIENCE_SCREEN_H */
