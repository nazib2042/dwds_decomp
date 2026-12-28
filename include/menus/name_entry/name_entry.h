#ifndef MENUS_NAME_ENTRY_NAME_ENTRY_H
#define MENUS_NAME_ENTRY_NAME_ENTRY_H

/* The name entry screen: a keyboard of three pages on the touch screen, which
 * the script commands open to name the player or a Digimon (engine/palette/palette_buffers.c). */

#include "engine/data.h"
#include "types.h"

extern u32 data_02135fe4[3];
extern u16 data_02135ff0[12];
extern u16 data_02136008[12];
extern struct TouchRect data_02136020[11];
extern struct TouchRect data_02136078[11];
extern struct TouchRect data_021360d0[12];
extern struct TouchRect data_02136130[13];
extern struct TouchRect data_02136198[13];
extern struct TouchRect data_02136200[13];
extern struct TouchRect data_02136268[13];
extern u16 data_021362d0[66];
extern u16 data_02136354[66];
extern u16 data_021363d8[66];
extern struct NameEntrySprite data_02136474[17];

/* The states of tickNameEntry, the name entry's task. */
enum NameEntryState {
    NAME_ENTRY_OPEN,    /* initNameEntryLayout */
    NAME_ENTRY_STATE_1, /* finishNameEntrySetup */
    NAME_ENTRY_INPUT,   /* handleNameEntryInput */
    NAME_ENTRY_CONFIRM, /* handleNameEntryConfirm */
    NAME_ENTRY_MESSAGE, /* handleNameEntryMessage */
    NAME_ENTRY_CLOSE,   /* finishNameEntry */
    NAME_ENTRY_CLOSED
};

/* The name entry's task. */
struct NameEntry {
    /* 0x00 */ struct Task task;
    /* 0x1C */ u8 unk1C; /* bit 0: on the sub screen */
    /* 0x1D */ u8 state; /* enum NameEntryState */
    /* 0x1E */ u8 unk1E[3];
    /* 0x21 */ u8 unk21; /* the mode: 0 the player's name, 1 an own Digimon's, 2 a
                          * Digimon's from a script variable, 3 and 4 from scripts */
    /* 0x22 */ u8 unk22;
    /* 0x23 */ u8 unk23[2]; /* unk23[0] from the script; unk23[1] is the graphics slot */
    /* 0x25 */ u8 unk25;   /* a window */
    /* 0x26 */ u8 unk26;   /* a window */
    /* 0x27 */ s8 unk27;   /* a graphics slot */
    /* 0x28 */ s8 unk28;   /* a graphics slot */
    /* 0x29 */ u8 unk29;   /* the keyboard page */
    /* 0x2A */ u8 unk2A;   /* the length of the name */
    /* 0x2B */ u8 unk2B;   /* the position in the name being edited */
    /* 0x2C */ u8 maxLength;
    /* 0x2D */ u8 unk2D;   /* the keyboard column */
    /* 0x2E */ u8 unk2E;   /* the keyboard row */
    /* 0x30 */ u16 unk30[20]; /* sprite handles: 0 the cursor, 1 to 4 the arrow and
                               * OK keys, 8 to 19 the name's characters */
    /* 0x58 */ u16 *name;
    /* 0x5C */ u16 nameBuf[14];
    /* 0x78 */ s32 unk78; /* the countdown of the open state */
};

void finishNameEntry(struct NameEntry *entry);
void handleNameEntryMessage(struct NameEntry *entry);
void handleNameEntryConfirm(struct NameEntry *entry);
s32 findNameEntrySpecialCode(struct NameEntry *entry);
void handleNameEntryInput(struct NameEntry *entry);
void finishNameEntrySetup(struct NameEntry *entry);
void initNameEntryLayout(struct NameEntry *entry);
void drawNameEntryKeyboard(struct NameEntry *entry);
void drawNameEntryName(struct NameEntry *entry);
void drawNameEntryPromptText(struct NameEntry *entry);
void tickNameEntry(void);

#endif /* MENUS_NAME_ENTRY_NAME_ENTRY_H */
