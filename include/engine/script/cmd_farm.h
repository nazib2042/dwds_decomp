#ifndef ENGINE_SCRIPT_CMD_FARM_H
#define ENGINE_SCRIPT_CMD_FARM_H

/* The script engine's commands on the thread's sprites, the choice task, the
 * farm screen and saveSubActors's module. */

#include "engine/data.h"
#include "types.h"

/* runTwoTextChoiceTask's task: a choice between two texts of a bank. */
struct ChoiceTask {
    /* 0x00 */ struct Task task;
    /* 0x1C */ s32 state;
    /* 0x20 */ s32 wait;
    /* 0x24 */ s16 bank; /* loadTextBank's */
    /* 0x26 */ s16 text;
    /* 0x28 */ s16 text2;
    /* 0x2A */ u16 kind; /* openChoiceDialog's first argument */
    /* 0x2C */ s16 thread;
};

s32 cmdStopMainActorPaletteFlash(struct ScriptThread *thread);
s32 cmdStartSubActorPaletteFlashChecked(struct ScriptThread *thread);
s32 cmdOpenFarmScreen(struct ScriptThread *thread);
s32 cmdChooseFromDigimonText(struct ScriptThread *thread);
s32 cmdChooseFromTextPair(struct ScriptThread *thread);
s32 cmdSetThreadSpriteAnim(struct ScriptThread *thread);
s32 cmdStartSpriteCurveMove(struct ScriptThread *thread);
s32 cmdStartMainActorPaletteFlashFixed(struct ScriptThread *thread);
s32 cmdNoopD9(struct ScriptThread *thread);
s32 cmdNoopD8(struct ScriptThread *thread);
s32 cmdWaitForMainSpriteGone(struct ScriptThread *thread);
s32 cmdReturnToField(struct ScriptThread *thread);
void runTwoTextChoiceTask(void);
s32 cmdStartMainActorPaletteFlash(struct ScriptThread *thread);
s32 cmdCreateFarm(struct ScriptThread *thread);
s32 cmdReleaseThreadSprites(struct ScriptThread *thread);
s32 cmdFreeThreadSprites(struct ScriptThread *thread);
s32 cmdStopSubActorPaletteFlashChecked(struct ScriptThread *thread);
s32 cmdStartSubActorPaletteFlashFixed(struct ScriptThread *thread);
s32 cmdSetFarmScreenSpriteAnim(struct ScriptThread *thread);
s32 cmdCloseFarmScreen(struct ScriptThread *thread);
s32 cmdMoveThreadSprites(struct ScriptThread *thread);

#endif /* ENGINE_SCRIPT_CMD_FARM_H */
