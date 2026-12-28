#ifndef ENGINE_SCRIPT_CMD_SCREEN_H
#define ENGINE_SCRIPT_CMD_SCREEN_H

/* The script engine's screen commands: palette fades of the threads' slots
 * and of the screens, background scrolls, the name entry, programs, the
 * party and touch jumps, and the story flags. */

#include "engine/data.h"
#include "types.h"

extern void (*data_021366a4[])(void);
extern s32 (*data_021366b8[])(void);
extern void (*data_02136684[])(void);
extern s32 (*data_02136694[])(void);

struct ScriptThread;

s32 cmdClearEventChainAtFlag59(struct ScriptThread *thread);
s32 cmdResetGame(struct ScriptThread *thread);
s32 cmdSuspend(struct ScriptThread *thread);
s32 cmdStoreFirstSetEventFlag(struct ScriptThread *thread);
s32 cmdAddNameEntryDigimonUnk70(struct ScriptThread *thread);
s32 cmdOpenNameEntryKind4(struct ScriptThread *thread);
s32 cmdEnterFarmGroupName(struct ScriptThread *thread);
s32 cmdAdvanceDayAndResetFarm(struct ScriptThread *thread);
void runFadeScreenProgramTask(void);
void updateScreenProgramTask(void);
s32 cmdRunScreenProgram(struct ScriptThread *thread);
s32 cmdWakeParent(struct ScriptThread *thread);
s32 cmdLoadMainScreenBgLayer(struct ScriptThread *thread);
s32 cmdLoadSubScreenBgLayer(struct ScriptThread *thread);
s32 cmdStartNameEntryFlow(struct ScriptThread *thread);
s32 cmdEnterDigimonName(struct ScriptThread *thread);
s32 cmdEnterPlayerName(struct ScriptThread *thread);
s32 cmdSetEventFlagAndRecord(struct ScriptThread *thread);
s32 cmdJumpUnlessStageCount(struct ScriptThread *thread);
s32 cmdJumpUnlessPartyHasSpecies(struct ScriptThread *thread);
s32 cmdJumpUnlessTouchedIn(struct ScriptThread *thread);
s32 cmdAddSpeciesCountAndSetFlag(struct ScriptThread *thread);
s32 cmdFadeMainScreenOut(struct ScriptThread *thread);
s32 cmdFadeSubScreenOut(struct ScriptThread *thread);
s32 cmdFadeMainScreenIn(struct ScriptThread *thread);
s32 cmdFadeSubScreenIn(struct ScriptThread *thread);
s32 cmdSetSubBgScroll(struct ScriptThread *thread);
s32 cmdSetMainBgScroll(struct ScriptThread *thread);
void runSubScreenSlotFadeOutTask(void);
void runMainScreenSlotFadeOutTask(void);
s32 cmdFadeSubScreenSlotOut(struct ScriptThread *thread);
s32 cmdFadeMainScreenSlotOut(struct ScriptThread *thread);
void runSubScreenSlotFadeInTask(void);
void runMainScreenSlotFadeInTask(void);
s32 cmdFadeSubScreenSlotIn(struct ScriptThread *thread);
s32 cmdFadeMainScreenSlotIn(struct ScriptThread *thread);
s32 cmdJumpUnlessButtonOrTappedSprite(struct ScriptThread *thread);
s32 cmdScrollSubBg(struct ScriptThread *thread);
s32 cmdScrollMainBg(struct ScriptThread *thread);
s32 cmdJumpUnlessSoftReset(struct ScriptThread *thread);

#endif /* ENGINE_SCRIPT_CMD_SCREEN_H */
