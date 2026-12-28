#ifndef ENGINE_SCRIPT_INTERPRETER_H
#define ENGINE_SCRIPT_INTERPRETER_H

/* The script interpreter: its threads, its task and the event scripts' table.
 * From findDigimonFarmIndex on, the field's popup of runEggMenuTask. */

#include "engine/data.h"
#include "types.h"

extern s32 data_021d8c90;
extern s8 data_021d8c94;
extern s8 data_021d8c9c;
extern s8 data_021d8ca0;
extern s8 data_021d8ca4;
extern u8 data_021d8ca8;
extern s8 data_021d8cb0;
extern s16 SCRIPT_SAVED_BGM;
extern s32 SCRIPT_TASK;
extern s32 data_021da400;
extern u16 data_021d8cb8;
extern s32 data_021d8cbc;
extern s32 data_021d8cc0;
extern s32 data_021d8ccc[4];
extern s32 data_021d8cdc[8];
extern s32 (*SCRIPT_COMMANDS[])(struct ScriptThread *);
extern s8 data_021d8c98;
extern s8 data_021d8cac;
extern s16 SCRIPT_GLOBALS[SCRIPT_GLOBAL_COUNT];
extern struct ScriptThread SCRIPT_THREADS[SCRIPT_THREAD_COUNT];
extern s16 data_02116bcc[16][2];

/* An operand that names global variable n. */
#define SCRIPT_GLOBAL(n) (SCRIPT_GLOBAL_VAR_FIRST + (n))

/* The interpreter's task, tickScripts, whose id is SCRIPT_TASK. */
struct ScriptTask {
    /* 0x00 */ struct Task task;
    /* 0x1C */ s32 state; /* 0x12C running, 0x1F4 paused */
    /* 0x20 */ s16 unk20;
    /* 0x22 */ s16 unk22;
};

/* runEggMenuTask's popup on the field, whose id is data_021da400. */
struct FieldPopupTask {
    /* 0x00 */ struct Task task;
    /* 0x1C */ s16 state;
    /* 0x1E */ s16 wait;
    /* 0x20 */ s8 unk20;
    /* 0x21 */ s8 palette; /* of its graphics (loadSubFontFileSlot) */
    /* 0x22 */ s8 unk22;
    /* 0x23 */ u8 unk23; /* passed to createLoopingMainSprite for its sprites */
    /* 0x24 */ u16 egg;
    /* 0x26 */ s8 font;    /* releaseGfxSlot's */
    /* 0x27 */ s8 page;    /* the 16 eggs shown start at page * 16 */
    /* 0x28 */ u8 window;  /* closeWindow's */
    /* 0x2C */ s32 buttons; /* closeButtonGroup's */
    /* 0x30 */ s16 sprites[16]; /* actor indexes, -1 where none */
    /* 0x50 */ s16 selected; /* the cell selected, or -1..-4 for the buttons */
};

void setScriptGlobal(s32 var, s16 value);
void endScriptThread(u8 index);
u8 startScriptThread(u16 *pc, s32 first);
/* Returns the new thread's index as an int: startEventScript, above it in the
 * source, masks the result to a u8 as for an implicit declaration. */
s32 startEventScriptFrom(s32 script, s32 first);
void resumeScripts(void);
void pauseScripts(void);
void tickScripts(void);
void initScripts(void);
s32 findDigimonFarmIndex(s32 id);
void getOtherDsDigimonStatus(s32 id);
void clearPopupSpriteCells(u8 window, s16 *sprites);
void closeEggPopup(void);
BOOL isEggPopupOpen(void);
void eggMenuButtonCallback(s16 touched, s16 cursor, struct ButtonGroup *group);
void layoutEggPage(u8 window, s8 page, s16 *sprites);
void runEggMenuTask(void);
struct ScriptThread *getScriptThread(u32 index);
s32 getEventScriptOffset(s32 index);
s32 findEventScript(s32 offset);
u8 startEventScript(s32 script);

#endif /* ENGINE_SCRIPT_INTERPRETER_H */
