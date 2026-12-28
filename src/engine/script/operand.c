#include "engine/script/operand.h"
#include "battle/unit_panels.h"
#include "engine/data.h"
#include "engine/digimon/game_data.h"
#include "engine/palette/palette_fade.h"
#include "engine/script/cmd_core.h"
#include "engine/script/interpreter.h"
#include "engine/script/message.h"
#include "engine/sprite/sprite_create.h"
#include "engine/system/display_modes.h"
#include "engine/system/system.h"
#include "engine/text/text_args.h"
#include "engine/ui/buttons.h"
#include "engine/window/dialogue_window.h"
#include "field/actors/actor_commands.h"
#include "field/actors/actor_files.h"
#include "field/actors/actor_save_flash.h"
#include "field/actors/actor_tasks.h"
#include "field/map/map.h"
#include "field/map/map_character.h"
#include "field/map/map_files.h"
#include "field/map/map_state.h"
#include "menus/widgets/scroll_bar.h"

/* Command 0xF1: copies the position of getMainActor's actor into two local
 * variables. */
s32 cmdGetMainActorPosition(struct ScriptThread *thread) {
    s16 index;
    s16 varX;
    s16 varY;
    struct Actor *actor;

    index              = readOperand(thread);
    varX               = readOperand(thread);
    varY               = readOperand(thread);
    actor              = getMainActor(index);
    thread->vars[varX] = actor->x;
    thread->vars[varY] = actor->y;
    return 1;
}

/* Command 0xF2: the same with getSubActor's actor. */
s32 cmdGetSubActorPosition(struct ScriptThread *thread) {
    s16 index;
    s16 varX;
    s16 varY;
    struct Actor *actor;

    index              = readOperand(thread);
    varX               = readOperand(thread);
    varY               = readOperand(thread);
    actor              = getSubActor(index);
    thread->vars[varX] = actor->x;
    thread->vars[varY] = actor->y;
    return 1;
}

/* Command 0x100: copies unk1D of a Digimon record into a local variable. */
s32 cmdGetDigimonUnk1D(struct ScriptThread *thread) {
    s16 index;
    s16 var;

    index             = readOperand(thread);
    var               = readOperand(thread);
    thread->vars[var] = ((struct Digimon *) getDigimonAt(index))->unk1D;
    return 1;
}

/* Command 0x101: shows a message spoken by a Digimon, its name above it, in
 * the window of the message window task data_021e33d8, and sleeps until the
 * message ends. */
s32 cmdShowMainDigimonMessage(struct ScriptThread *thread) {
    s16 index;
    s16 text;
    struct Digimon *digimon;
    struct MessageWindowTask *messageWindow;
    struct MessageTask *task;

    task           = createTask(&runMainMessageTask, 0x107);
    messageWindow  = findTask(data_021e33d8);
    index          = readOperand(thread);
    text           = readOperand(thread);
    digimon        = getDigimonAt(index);
    task->nameText = index + MESSAGE_ID_DIGIMON_NAME;
    task->unk2A    = getSpeciesUnkC(digimon->species);
    task->state    = 0;
    task->wait     = 0;
    task->flags    = 0;
    task->text     = text;
    task->window   = messageWindow->window;
    task->unk30    = messageWindow->unk2E;
    task->unk64    = messageWindow->unk26;
    task->thread   = thread->index;
    suspendScriptThread(thread->index);
    return 0;
}

/* Command 0x102: the same in the window of data_021e33dc. */
s32 cmdShowSubDigimonMessage(struct ScriptThread *thread) {
    s16 index;
    s16 text;
    struct Digimon *digimon;
    struct MessageWindowTask *messageWindow;
    struct MessageTask *task;

    task           = createTask(&runSubMessageTask, 0x107);
    messageWindow  = findTask(data_021e33dc);
    index          = readOperand(thread);
    text           = readOperand(thread);
    digimon        = getDigimonAt(index);
    task->nameText = index + MESSAGE_ID_DIGIMON_NAME;
    task->unk2A    = getSpeciesUnkC(digimon->species);
    task->state    = 0;
    task->wait     = 0;
    task->flags    = 0;
    task->text     = text;
    task->window   = messageWindow->window;
    task->unk30    = messageWindow->unk2E;
    task->unk64    = messageWindow->unk26;
    task->thread   = thread->index;
    suspendScriptThread(thread->index);
    return 0;
}

/* The value of an operand: a local or global variable's for an operand in
 * their ranges (SCRIPT_*_VAR_*), else the operand itself. */
s16 resolveOperand(struct ScriptThread *thread, s16 value) {
    if (value <= SCRIPT_LOCAL_VAR_LAST) {
        value = thread->vars[value - SCRIPT_LOCAL_VAR_FIRST];
    } else if (value <= SCRIPT_GLOBAL_VAR_LAST) {
        value = SCRIPT_GLOBALS[value - SCRIPT_GLOBAL_VAR_FIRST];
    }
    return value;
}

/* The next operand of the thread's script, at its program counter, as a local
 * or global variable's value (SCRIPT_*_VAR_*), else itself; advances the
 * program counter past it. */
s16 readOperand(struct ScriptThread *thread) {
    s16 value = *thread->pc;

    if (value <= SCRIPT_LOCAL_VAR_LAST) {
        value = thread->vars[value - SCRIPT_LOCAL_VAR_FIRST];
    } else if (value <= SCRIPT_GLOBAL_VAR_LAST) {
        value = SCRIPT_GLOBALS[value - SCRIPT_GLOBAL_VAR_FIRST];
    }
    thread->pc++;
    return value;
}

/* The 32-bit word of the thread's script at index offset into it, without
 * advancing the program counter. */
s32 peekScriptWord(struct ScriptThread *thread, s32 index) {
    u16 *pc = thread->pc;

    return *(pc + index) + (*(pc + index + 1) << 16);
}

/* The next 32-bit word of the thread's script; advances the program counter
 * past the word. */
s32 readScriptWord(struct ScriptThread *thread) {
    u16 *pc   = thread->pc;
    s32 value = pc[0] + (pc[1] << 16);

    thread->pc = pc + 2;
    return value;
}

/* Command 0xC8: reloads the field (runFieldReloadTask) and ends the thread's frame. */
s32 cmdReloadField(struct ScriptThread *thread) {
    struct StateTask *task;

    task        = createTask(&runFieldReloadTask, 0x107);
    task->state = 0;
    task->wait  = 0;
    return 0;
}

/* Reloads the field: fades both screens out, ends the map, its actors and
 * the sprites, pauses the scripts, loads the map, script and farm overlays
 * again, starts the map, fades in, resumes the scripts and sets global 9. */
void runFieldReloadTask(void) {
    s32 wait;
    struct StateTask *task;

    task = (struct StateTask *) getCurrentTask();
    wait = task->wait;
    if (wait > 0) {
        task->wait = wait - 1;
        return;
    }
    switch (task->state) {
        case 0:
            fadeOutMainPalette(0, 0x100, 0, 0, 4);
            fadeOutMainPalette(0x900, 0x100, 0, 0, 4);
            fadeOutMainPalette(0xA00, 0x800, 0, 0, 4);
            fadeOutSubPalette(0, 0x100, 0, 0, 4);
            fadeOutSubPalette(0x900, 0x100, 0, 0, 4);
            fadeOutSubPalette(0xA00, 0x800, 0, 0, 4);
            task->wait  = 0x20;
            task->state = task->state + 1;
            return;
        case 1:
            saveSubMapState();
            saveSubActors();
            task->state = task->state + 1;
            return;
        case 2:
            freeMainSprites();
            freeSubSprites();
            endSubActorTask();
            stopSubMapSpriteTask();
            stopSubMapTask();
            task->state = task->state + 1;
            return;
        case 3:
            pauseScripts();
            openFieldMenu();
            task->state = 0x12C;
            return;
        case 0x12C:
            if (isFieldMenuOpen() == 0) {
                task->state = 0x2710;
            }
            return;
        case 0x2710:
            loadOverlay(2);
            loadOverlay(1);
            loadOverlay(4);
            task->state = task->state + 1;
            return;
        case 0x2711:
            restoreSubMap();
            fadeInMainPalette(0, 0x100, 0, 0, 4);
            fadeInMainPalette(0x900, 0x100, 0, 0, 4);
            fadeInMainPalette(0xA00, 0x800, 0, 0, 4);
            fadeInSubPalette(0, 0x100, 0, 0, 4);
            fadeInSubPalette(0x900, 0x100, 0, 0, 4);
            fadeInSubPalette(0xA00, 0x800, 0, 0, 4);
            task->wait  = 0x20;
            task->state = task->state + 1;
            return;
        case 0x2712:
            resumeScripts();
            startSubMapScrollEffects();
            setScriptGlobal(SCRIPT_GLOBAL(9), 1);
            endTask(task);
            return;
    }
}

/* Command 0xCA: sets the battle mode and argument by setShopModeAndArg, and
 * script globals 9 (to 0x13) and 27 (to 2). */
s32 cmdSetShopMode(struct ScriptThread *thread) {
    s16 mode;
    s16 arg;

    mode = readOperand(thread);
    arg  = readOperand(thread);
    setShopModeAndArg(mode, arg);
    setScriptGlobal(SCRIPT_GLOBAL(9), 0x13);
    setScriptGlobal(SCRIPT_GLOBAL(27), 2);
    return 0;
}

/* Command 0x124: starts shopOpenTask's task. */
s32 cmdOpenShop(struct ScriptThread *thread) {
    struct StateTask *task;

    task        = createTask(&shopOpenTask, 0x117);
    task->state = 0;
    task->wait  = 0;
    return 1;
}

/* Command 0xCB: the main screen's version of cmdBeginSubScreenEvent: clears its map
 * flag, sets event flags 0x3F8, 0x3F9, 0x3ED and 0x3F3, and while event flag
 * 0x3F6 is set rewinds past the command; otherwise marks the main screen's
 * actor 0, freezes actors 1 to 3, initializes the text arguments and ends
 * the command. */
s32 cmdBeginMainScreenEvent(struct ScriptThread *thread) {
    clearMainMapFlag();
    setGameFlag(0x3F8);
    setGameFlag(0x3F9);
    setGameFlag(0x3ED);
    setGameFlag(0x3F3);
    if (getGameFlag(0x3F6) != 0) {
        thread->pc--;
        return 0;
    }
    enableMainActorFlag20000(0);
    freezeMainActor(1);
    freezeMainActor(2);
    freezeMainActor(3);
    clearTextArgs();
    return 1;
}

/* Command 0xCC: the sub screen's version of cmdBeginMainScreenEvent: clears its map
 * flag and sets event flag 0x5F, sets event flags 0x3F8, 0x3F9, 0x3ED and
 * 0x3F3, and while event flag 0x3F6 is set rewinds past the command;
 * otherwise marks the sub screen's actor 0, freezes actors 1 to 3,
 * initializes the text arguments and ends the command. */
s32 cmdBeginSubScreenEvent(struct ScriptThread *thread) {
    clearSubMapFlag();
    setGameFlag(0x3F8);
    setGameFlag(0x3F9);
    setGameFlag(0x3ED);
    setGameFlag(0x3F3);
    if (getGameFlag(0x3F6) != 0) {
        thread->pc--;
        return 0;
    }
    enableSubActorFlag20000(0);
    freezeSubActor(1);
    freezeSubActor(2);
    freezeSubActor(3);
    clearTextArgs();
    return 1;
}
