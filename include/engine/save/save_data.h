#ifndef ENGINE_SAVE_SAVE_DATA_H
#define ENGINE_SAVE_SAVE_DATA_H

/* Saving the game: the requests to write the save to the card, the task that
 * saves from a script, and the save menu's Yes/No window. */

#include "engine/data.h"
#include "types.h"

struct ButtonGroup;

/* The bytes of the save that are written to the card. */
#define SAVE_SIZE 0x7DC0

/* What the save writer (runSaveWriter) has to do: four kinds of request, each
 * with its count of tries, and the copy of the save it writes. */
struct SaveWriter {
    /* 0x0 */ u16 state;      /* 0 idle, 1 writing, 9999 failed */
    /* 0x2 */ u8 unk2[2];
    /* 0x4 */ u8 requests[4]; /* set by requestSaveWriter0, requestSaveWriter1And3 and requestSaveWriter2 */
    /* 0x8 */ u8 tries[4];
    /* 0xC */ void *buffer;   /* SAVE_SIZE rounded up to the card's pages */
};

/* The task that saves the game for a script (startSaveTask makes it). */
struct SaveTask {
    /* 0x00 */ struct Task task;
    /* 0x1C */ u16 state;
};

/* The save menu's work block: its backgrounds and its message. */
struct SaveMenuWork {
    /* 0x00 */ struct BgGraphics bgs[4];
    /* 0x60 */ struct TextWindow message;
};

/* The save menu, a task (openSaveMenu makes it, runSaveMenu runs it). */
struct SaveMenu {
    /* 0x00 */ struct Task task;
    /* 0x1C */ s16 state;
    /* 0x1E */ u8 unk1E[2];
    /* 0x20 */ struct SaveMenuWork *work;
    /* 0x24 */ s16 *choice; /* the Yes/No window's, in a 4-byte block */
    /* 0x28 */ s32 buttons; /* the Yes/No window's */
    /* 0x2C */ u8 unk2C[0xC];
    /* 0x38 */ s16 chars[6]; /* allocMainVram's, for 0x80, 10, 0xE4, 16, 0x80 and 0x80 tiles */
    /* 0x44 */ s32 hours;    /* the play time shown */
    /* 0x48 */ s32 minutes;
    /* 0x4C */ s32 seconds;
    /* 0x50 */ s32 unk50; /* freed by stopSubPaletteEffectsButFades */
    /* 0x54 */ s32 unk54; /* freed by stopMainPaletteEffectsButFades */
    /* 0x58 */ s32 unk58;
};

extern struct SaveWriter SAVE_WRITER;
extern s32 SAVE_TASK_RESULT; /* the save task's result: 1 saved, -1 failed */
extern struct Task *SAVE_TASK;
extern struct SaveMenu *SAVE_MENU;
extern s32 SAVE_MENU_TASK_ID; /* the save menu's task id */
/* The Yes/No buttons' rects: x, y, width and height, read as a flat array. */
extern s16 SAVE_CHOICE_RECTS[];
extern u16 data_0211692c[];
extern u16 data_02116920[];
extern u16 data_02116938[];

void requestSaveWriter2(void);
void requestSaveWriter0(void);
u8 getSaveTaskResult(void);
void emptySaveTaskHook();
void onSaveTaskEnd(void);
void clearSaveBgStrip(void);
void freeSaveMenuFonts(void);
void loadSaveMenuFonts(void);
void clearSaveMenuScreens(void);
void clearSaveChoiceWindow(void);
void drawSaveSlotMessage(struct SaveMenu *menu, s32 index);
void runSaveTask(void);
s32 runSaveWriter(void);
void startSaveTask(struct ScriptThread *thread);
void freeSaveMenuBgs(struct SaveMenu *menu);
BOOL isSaveWriterIdle(void);
void resetSaveWriter(void);
void requestSaveWriter1And3(void);
void saveChoiceButtonCallback(s32 touched, s32 selected, struct ButtonGroup *group);
void createSaveChoiceButtons(struct SaveMenu *menu);

#define data_021db7f8 (*(s32 *) ((u8 *) &data_021db5f8 + 0x200))
#define data_021de5f8 (*(s32 *) ((u8 *) &data_021db5f8 + 0x3000))
#define data_021df5f8 (*(s32 *) ((u8 *) &data_021db5f8 + 0x4000))
#define data_021df9f8 (*(s32 *) ((u8 *) &data_021db5f8 + 0x4400))
extern struct EventScriptState data_021e0bf8;
extern struct PlayerName PLAYER_NAME;
extern u8 data_02135714;

#ifdef FARM_SCREEN_SOURCE
extern struct SaveData data_021db5f8;
#else
extern s32 data_021db5f8;
#endif

#endif /* ENGINE_SAVE_SAVE_DATA_H */
