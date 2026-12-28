#ifndef FARM_EVENT_SCRIPT_H
#define FARM_EVENT_SCRIPT_H

/* Starting the farm's event scripts and running the event menu's cursor and
 * buttons. */

#include "engine/data.h"
#include "types.h"

struct ButtonGroup;

/* The task tickFarmEventMenuTask runs, as far as event_script.c reads it: the
 * list of events a farm's goods can trigger and the event picked from it. */
struct Task02290df8 {
    /* 0x00 */ struct Task task;
    /* 0x1C */ s16 state;
    /* 0x1E */ s16 wait;
    /* 0x20 */ u16 unk20;
    /* 0x22 */ u8 unk22[0x2E];
    /* 0x50 */ s16 scroll;     /* the event in the first row */
    /* 0x52 */ s16 cursor;     /* the row of the cursor */
    /* 0x54 */ s16 count;      /* the number of events */
    /* 0x56 */ u16 entries[8]; /* indexes of FARM_EVENTS */
    /* 0x66 */ u16 event;      /* the event picked */
    /* 0x68 */ u16 slot;       /* a slot of FARM_DIGIMON_ACTORS */
    /* 0x6A */ u8 buttons[7];  /* indexes of data_021e5cac: 0 cancels, 1 and 2
                               * scroll, and 3 to 6 are the rows */
    /* 0x71 */ u8 unk71[9];
    /* 0x7A */ u16 sprites[4]; /* the rows' event sprites */
    /* 0x82 */ u16 upSprite;   /* the scroll up arrow */
    /* 0x84 */ u16 downSprite; /* the scroll down arrow */
    /* 0x86 */ s16 cursorSprite;
    /* 0x88 */ u8 window; /* the list's window */
};

extern s16 data_021e5ca8; /* the event menu's result: -1 for none, 9999 cancels */

void drawEventListCursorRow(u8 window, s16 text, s16 row, s16 sprite);
void onFarmEventListButton(s16 touched, s16 selected, struct ButtonGroup *group);
void onFarmEventDigimonButton(s16 touched, s16 selected, struct ButtonGroup *group);
void drawScriptNumber(s16 value, s16 x, s16 y);
void startEventScript1B5(s16 x, s16 y);

/* Called here but not declared in their modules' headers yet. */
void setGroupButtonSprite(s32 index, u16 sprite, s32 id);
void handleFarmScreenInput(struct FarmTask *task, s32 flags);

#endif /* FARM_EVENT_SCRIPT_H */
