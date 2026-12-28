#ifndef ENDING_STAFF_ROLL_H
#define ENDING_STAFF_ROLL_H

/* The staff roll: a text task that shows /dat/msg/staff.sdb, and two picture
 * tasks. */

#include "engine/data.h"
#include "types.h"

extern s32 data_021f5c7c;
extern s32 data_021f5c80;

/* The state that ends a staff roll task. */
#define STAFF_ROLL_END 10000

/* The staff roll's text task, runStaffRollText. */
struct StaffRoll {
    /* 0x00 */ struct Task task;
    /* 0x1C */ s16 state;
    /* 0x1E */ s16 wait;
    /* 0x20 */ u8 unk20[2];
    /* 0x22 */ s16 unk22;
    /* 0x24 */ s16 unk24;
    /* 0x26 */ s16 unk26;
    /* 0x28 */ s8 unk28;  /* loadSubFontFileSlot's, freed by releaseFontSlot */
    /* 0x29 */ u8 unk29;
    /* 0x2A */ u16 unk2A; /* loadSubBgLayer's, freed by popSubVramToMark */
    /* 0x2C */ s8 unk2C;  /* startSubPaletteFlash's, freed by stopSubPaletteEffectsButFades */
    /* 0x2D */ u8 window; /* createWindow's */
};

/* One of the staff roll's lines: the text of the staff roll, how many frames
 * it holds and its flags. */
struct StaffRollLine {
    /* 0x00 */ s16 text;
    /* 0x02 */ s16 frames;
    /* 0x04 */ u16 flags;
};

extern struct StaffRollLine data_021282c0[];

/* One of the staff roll's picture tasks, runStaffRollFirstPictureTask and runStaffRollSecondPictureTask. */
struct StaffRollPictures {
    /* 0x00 */ struct Task task;
    /* 0x1C */ s16 state; /* STAFF_ROLL_END ends it */
    /* 0x1E */ s16 wait;
    /* 0x20 */ u8 unk20[4];
    /* 0x24 */ u16 unk24; /* loadMainBgLayer's */
    /* 0x26 */ u16 unk26; /* loadMainBgLayer's, freed by popMainVramToMark */
    /* 0x28 */ u16 unk28; /* loadMainBgLayer's */
    /* 0x2A */ s8 unk2A;  /* startMainPaletteFlash's, freed by stopMainPaletteEffectsButFades */
    u8 unk2B;
    /* 0x2C */ u16 sprites[4]; /* runStaffRollSecondPictureTask's, freed by freeMainSprite */
    /* 0x34 */ u8 unk34[0xC];
    /* 0x40 */ s32 otherId; /* runStaffRollFirstPictureTask's: the task id of runStaffRollSecondPictureTask */
};

s32 isStaffRollTextRunning(void);
s32 isStaffRollDone(void);
void startStaffRoll(void);
void requestStaffRollPicturesEnd(s32 id);
void runStaffRollText(void);
s32 startStaffRollText(void);
void endStaffRollPictures(void);
void runStaffRollFirstPictureTask(void);
void runStaffRollSecondPictureTask(void);
s32 startStaffRollPictures(void);
void endStaffRollText(void);

#endif /* ENDING_STAFF_ROLL_H */
