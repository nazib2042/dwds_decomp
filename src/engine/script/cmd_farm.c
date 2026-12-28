#include "engine/script/cmd_farm.h"
#include "engine/data.h"
#include "engine/digimon/game_data.h"
#include "engine/script/cmd_battle.h"
#include "engine/script/cmd_core.h"
#include "engine/script/interpreter.h"
#include "engine/script/operand.h"
#include "engine/sprite/sprite.h"
#include "engine/sprite/sprite_create.h"
#include "engine/system/system.h"
#include "engine/text/text_banks.h"
#include "engine/ui/digimon_list.h"
#include "engine/ui/gauge.h"
#include "engine/window/choice_dialog.h"
#include "engine/window/window.h"
#include "engine/window/window_draw.h"
#include "farm/data.h"
#include "farm/farm_groups.h"
#include "farm/farm_queries.h"
#include "farm/farm_screen.h"
#include "farm/farm_task.h"
#include "farm/farms.h"
#include "field/actors/actor_save_flash.h"

/* Command 0xBA: moves the thread's sprites by an offset. */
s32 cmdMoveThreadSprites(struct ScriptThread *thread) {
    s16 dx = readOperand(thread);
    s16 dy = readOperand(thread);
    struct Sprite *sprite;

    if (thread->mainSprite != 0xFFFF) {
        sprite = getMainSprite(thread->mainSprite);
        setMainSpritePos(thread->mainSprite, sprite->x + dx, sprite->y + dy);
    }
    if (thread->subSprite != 0xFFFF) {
        sprite = getSubSprite(thread->subSprite);
        setSubSpritePos(thread->subSprite, sprite->x + dx, sprite->y + dy);
    }
    return 1;
}

/* Command 0xBB: frees the thread's sprites. The sub screen's is freed by the
 * main sprite's index, as in the original. */
s32 cmdFreeThreadSprites(struct ScriptThread *thread) {
    if (thread->mainSprite != 0xFFFF) {
        freeMainSprite(thread->mainSprite);
        thread->mainSprite = 0xFFFF;
    }
    if (thread->subSprite != 0xFFFF) {
        freeSubSprite(thread->mainSprite);
        thread->subSprite = 0xFFFF;
    }
    return 1;
}

/* Command 0xBC: starts a curve move of the thread's sprite from 4 points and
 * flags read from operands (flags 0x100 and 0x200 add the sprite's position
 * to a point pair), then marks the thread's curve active. */
s32 cmdStartSpriteCurveMove(struct ScriptThread *thread) {
    s16 points[10];
    struct Sprite *sprite;
    s32 flags;

    points[2] = readOperand(thread);
    points[3] = readOperand(thread);
    points[4] = readOperand(thread);
    points[5] = readOperand(thread);
    flags     = readOperand(thread);
    if (thread->mainSprite != 0xFFFF) {
        sprite = getMainSprite(thread->mainSprite);
    }
    if (thread->subSprite != 0xFFFF) {
        sprite = getSubSprite(thread->subSprite);
    }
    points[0] = sprite->x;
    points[1] = sprite->y;
    if (flags & 0x100) {
        points[2] += sprite->x;
        points[3] += sprite->y;
    }
    if (flags & 0x200) {
        points[4] += sprite->x;
        points[5] += sprite->y;
    }
    initCurve(flags & 0xFF, points, &thread->curve);
    thread->flags |= 8;
    return 0;
}

/* Command 0xBD: sets the animation of the thread's sprites to the operand. */
s32 cmdSetThreadSpriteAnim(struct ScriptThread *thread) {
    u16 anim = readOperand(thread);

    if (thread->mainSprite != 0xFFFF) {
        setMainSpriteAnim(thread->mainSprite, anim, -1);
    }
    if (thread->subSprite != 0xFFFF) {
        setSubSpriteAnim(thread->subSprite, anim, -1);
    }
    return 1;
}

/* Command 0xBE: waits while the thread has a main sprite. Both tests read
 * mainSprite in the original; the second was probably meant for subSprite. */
s32 cmdWaitForMainSpriteGone(struct ScriptThread *thread) {
    if (thread->mainSprite != 0xFFFF || thread->mainSprite != 0xFFFF) {
        thread->pc -= 1;
        return 0;
    }
    return 1;
}

/* Command 0xBF: lets go of the thread's sprites without freeing them. */
s32 cmdReleaseThreadSprites(struct ScriptThread *thread) {
    thread->mainSprite = 0xFFFF;
    thread->subSprite  = 0xFFFF;
    return 1;
}

/* Command 0x106: starts runTwoTextChoiceTask's choice task with the bank
 * `unk1D * 6 + 0x23 + operand / 10` of the Digimon of the first operand,
 * reads the text, second text and kind operands, and suspends the thread. */
s32 cmdChooseFromDigimonText(struct ScriptThread *thread) {
    struct ChoiceTask *task;
    s16 index;
    s16 value;

    task         = (struct ChoiceTask *) createTask(runTwoTextChoiceTask, 0x107);
    task->state  = 0;
    index        = readOperand(thread);
    value        = readOperand(thread);
    task->bank   = ((struct Digimon *) getDigimonAt(index))->unk1D * 6 + 0x23 + value / 10;
    task->text   = readOperand(thread);
    task->text2  = readOperand(thread);
    task->kind   = readOperand(thread);
    task->thread = thread->index;
    suspendScriptThread((u8) thread->index);
    return 0;
}

/* Command 0xC1: sets game flag 0x3F3, and while game flag 0x3F6 is set
 * rewinds past the command; otherwise starts runTwoTextChoiceTask's choice task
 * with the four operand fields and suspends the thread. */
s32 cmdChooseFromTextPair(struct ScriptThread *thread) {
    struct ChoiceTask *task;

    setGameFlag(0x3F3);
    if (getGameFlag(0x3F6) != 0) {
        thread->pc -= 1;
        return 0;
    }
    task         = (struct ChoiceTask *) createTask(runTwoTextChoiceTask, 0x107);
    task->state  = 0;
    task->bank   = readOperand(thread);
    task->text   = readOperand(thread);
    task->text2  = readOperand(thread);
    task->kind   = readOperand(thread);
    task->thread = thread->index;
    suspendScriptThread((u8) thread->index);
    return 0;
}

/* Commands 0xC1's and 0x106's task: opens openChoiceDialog's choice with two
 * texts, then puts the choice into global variable 10 and wakes its
 * thread. */
void runTwoTextChoiceTask(void) {
    s16 choice;
    void *text;
    struct ChoiceTask *task;

    task = (struct ChoiceTask *) getCurrentTask();
    switch (task->state) {
        case 0:
            loadTextBank(task->bank);
            text = getTextBankText(task->text);
            openChoiceDialog(task->kind, text, getTextBankText(task->text2));
            task->state = task->state + 1;
            return;
        case 1:
            choice = data_021e33d0;
            if (choice == 0) {
                return;
            }
            if ((s32) choice > 0) {
                choice -= 1;
            }
            setScriptGlobal(SCRIPT_GLOBAL(10), choice);
            wakeScriptThread(task->thread);
            freeTextBank();
            endTask(task);
            return;
    }
}

/* Command 0xD6: opens the farm screen of the first operand's group, or with
 * -1 picks one of the farms: the only one, a random farm holding Digimon
 * (drawn again if it is data_ov005_022a1d2c), or a random one of all farms
 * (likewise); then sleeps the thread for 4 frames. */
s32 cmdOpenFarmScreen(struct ScriptThread *thread) {
    s32 farmId;
    s32 ids[4];
    s32 count;
    s32 i;
    s32 found;

    farmId = readOperand(thread);
    if (farmId == -1) {
        count = countFarms();
        if (count == 0) {
            farmId = 0;
        } else if (count < 2) {
            farmId = getFarmIdAt(0);
        } else {
            found = 0;
            for (i = 0; i < count; i++) {
                farmId = getFarmIdAt((s8) i);
                if (countFarmDigimon(farmId) > 0) {
                    ids[found] = farmId;
                    found++;
                }
            }
            if (found > 0) {
                farmId = ids[getRandom(found)];
                if (farmId == data_ov005_022a1d2c) {
                    farmId = ids[getRandom(found)];
                }
            } else {
                farmId = getFarmIdAt((s8) getRandom(count));
                if (farmId == data_ov005_022a1d2c) {
                    farmId = getFarmIdAt((s8) getRandom(count));
                }
            }
        }
    } else {
        farmId = getFarmId((s8) farmId);
    }
    openFarmScreen(farmId);
    sleepScriptThread(thread->index, 4);
    return 0;
}

/* Command 0xD7: while event flag 0x66 is set, sets flag 0x61 and waits; then
 * calls closeFarmScreen and sleeps for 16 frames. */
s32 cmdCloseFarmScreen(struct ScriptThread *thread) {
    if (getGameFlag(0x66) != 0) {
        setGameFlag(0x61);
        thread->pc -= 1;
        return 0;
    }
    closeFarmScreen();
    sleepScriptThread(thread->index, 16);
    return 0;
}

/* Command 0xD8: does nothing. */
s32 cmdNoopD8(struct ScriptThread *thread) {
    return 1;
}

/* Command 0xD9: does nothing. */
s32 cmdNoopD9(struct ScriptThread *thread) {
    return 1;
}

/* Command 0x135: plays an animation on the first sprite of the farm screen's
 * window. */
s32 cmdSetFarmScreenSpriteAnim(struct ScriptThread *thread) {
    s16 anim                  = readOperand(thread);
    struct FarmScreen *screen = getFarmScreen();

    if (screen == NULL) {
        return 1;
    }
    setMainSpriteAnim(((struct Window *) getWindow(screen->window))->sprites[0], anim, -1);
    return 1;
}

/* Command 0x141: createFarm with the operand as the kind. */
s32 cmdCreateFarm(struct ScriptThread *thread) {
    createFarm((s8) readOperand(thread));
    return 1;
}

/* Command 0xDA: startMainActorFlash with the operand and 0x421. */
s32 cmdStartMainActorPaletteFlashFixed(struct ScriptThread *thread) {
    startMainActorFlash(readOperand(thread), 0x421);
    return 1;
}

/* Command 0xDB: startSubActorFlash with the operand and 0x421, unless event flag
 * 1001 is set. */
s32 cmdStartSubActorPaletteFlashFixed(struct ScriptThread *thread) {
    s16 value = readOperand(thread);

    if (getGameFlag(1001) == 0) {
        startSubActorFlash(value, 0x421);
    }
    return 1;
}

/* Command 0xDC: reads an operand, drops it and calls clearMainActorFlash. */
s32 cmdStopMainActorPaletteFlash(struct ScriptThread *thread) {
    readOperand(thread);
    clearMainActorFlash();
    return 1;
}

/* Command 0xDD: clearSubActorFlash with the operand, unless event flag 1001 is
 * set. */
s32 cmdStopSubActorPaletteFlashChecked(struct ScriptThread *thread) {
    s16 value = readOperand(thread);

    if (getGameFlag(1001) == 0) {
        clearSubActorFlash(value);
    }
    return 1;
}

/* Command 0xDE: startMainActorFlash with two operands. */
s32 cmdStartMainActorPaletteFlash(struct ScriptThread *thread) {
    s16 value;

    value = readOperand(thread);
    startMainActorFlash(value, (u16) readOperand(thread));
    return 1;
}

/* Command 0xDF: calls startSubActorFlash with the two operands, unless event flag
 * 0x3E9 is set. */
s32 cmdStartSubActorPaletteFlashChecked(struct ScriptThread *thread) {
    s16 value;
    s16 arg;

    value = readOperand(thread);
    arg   = readOperand(thread);
    if (getGameFlag(0x3E9) == 0) {
        startSubActorFlash(value, (u16) arg);
    }
    return 1;
}

/* Command 0xE1: returns to the field (runReturnToFieldTask) and ends the thread's
 * frame. */
s32 cmdReturnToField(struct ScriptThread *thread) {
    struct StateTask *task;

    task        = createTask(&runReturnToFieldTask, 0x107);
    task->state = 0;
    task->wait  = 0;
    return 0;
}
