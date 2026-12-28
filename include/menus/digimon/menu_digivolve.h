#ifndef MENUS_DIGIMON_MENU_DIGIVOLVE_H
#define MENUS_DIGIMON_MENU_DIGIVOLVE_H

/* The start of the conversion scene (startConvert), and the digivolution
 * scene the Digimon menu starts (startMenuDigivolve and startMenuDigivolveWithUnk50) with its
 * task. */

#include "engine/data.h"
#include "types.h"

extern struct MenuDigivolveTask *MENU_DIGIVOLVE_TASK;

#define MENU_DIGIVOLVE_TASK_PRIORITY 0x120

/* The scene's task (tickMenuDigivolve) when the Digimon menu starts it. */
struct MenuDigivolveTask {
    /* 0x00 */ struct Task task;
    /* 0x1C */ u16 unk1C;
    /* 0x1E */ s16 unk1E;
    /* 0x20 */ s16 unk20;
    /* 0x22 */ u16 unk22;
    /* 0x24 */ u16 unk24;
    /* 0x26 */ u16 unk26; /* from the target's stage */
    /* 0x28 */ s32 unk28; /* getSpeciesFormNumber's, of the species */
    /* 0x2C */ s32 unk2C; /* and of the target */
    /* 0x30 */ s32 species;
    /* 0x34 */ s32 target; /* the species it digivolves into */
    /* 0x38 */ u8 unk38[8];
    /* 0x40 */ void *chr0;
    /* 0x44 */ void *chr1;
    /* 0x48 */ s32 caption0;
    /* 0x4C */ s32 caption1;
    /* 0x50 */ u8 unk50;
};

extern u16 data_0210ad80[5];
extern u16 data_0210ad8c[5];
extern u16 data_0210ad98[5];

void *buildConvertCaption(s32 index, s32 species);
void startConvert(s32 species);
u8 isMenuDigivolveDone(void);
void tickMenuDigivolve(void);

#endif /* MENUS_DIGIMON_MENU_DIGIVOLVE_H */
