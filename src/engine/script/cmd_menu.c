#include "engine/script/cmd_menu.h"
#include "engine/bg/bg_layers.h"
#include "engine/data.h"
#include "engine/script/cmd_core.h"
#include "engine/script/interpreter.h"
#include "engine/system/system.h"
#include "engine/text/font.h"
#include "engine/text/text_args.h"
#include "engine/text/text_banks.h"
#include "engine/text/window_text.h"
#include "engine/ui/digimon_list.h"
#include "engine/ui/gauge.h"
#include "engine/window/message_box.h"
#include "engine/window/window.h"
#include "farm/farm_groups.h"
#include "title/title_menu.h"

/* The task command 0x10E starts: asks a question with two answers
 * (openFarmMessage), puts 0 in global variable 26 for the first and 1 for the
 * second or a cancel (9999), then wakes its thread. */
void runTwoAnswerQuestionTask(void) {
    s32 answer;
    s32 flags;
    struct QuestionTask *task;

    task = (struct QuestionTask *) getCurrentTask();
    switch (task->state) {
        case 0:
            if (task->unk68 == 0) {
                flags = 0;
            } else {
                flags = 2;
            }
            openFarmMessage(task->text, task->unk66, -1, 0xC, 4, flags);
            task->state = 0x12C;
            return;
        case 0x12C:
            answer = getMessageWindowResult();
            switch (answer) {
                case -1:
                    return;
                case 0:
                    setScriptGlobal(SCRIPT_GLOBAL(26), 0);
                    task->state = 0x2710;
                    return;
                case 9999:
                case 1:
                    setScriptGlobal(SCRIPT_GLOBAL(26), 1);
                    task->state = 0x2710;
                    return;
            }
            break;
        case 0x2710:
            wakeScriptThread(task->thread);
            endTask(task);
            return;
    }
}

/* Command 0x10F: calls closeMessageWindow. */
s32 cmdCloseMessageWindow(struct ScriptThread *thread) {
    closeMessageWindow();
    return 1;
}

/* Command 0x110: opens the list menu (runListMenuTask) and sleeps until it
 * wakes the thread. */
s32 cmdOpenListMenu(struct ScriptThread *thread) {
    struct ListMenuTask *task;

    task         = createTask(&runListMenuTask, 0x107);
    task->state  = 0;
    task->thread = thread->index;
    suspendScriptThread(thread->index);
    setUiFlag(6);
    return 0;
}

/* The list menu of command 0x110: asks for one of the entries fillListMenuEntries
 * filled in and puts its id plus 1 in global variable 26, or 9999 on a cancel. */
void runListMenuTask(void) {
    struct ListMenuTask *task;
    struct WindowParams params;
    struct Window *window;
    u16 pressed;
    u16 repeat;
    s16 cursor;

    task = (struct ListMenuTask *) getCurrentTask();
    switch (task->state) {
        case 0:
            setSubWindowBackgrounds(0, 1);
            fillListMenuEntries(task);
            loadSubFontEntry(2, -1, -1);
            loadSubFontEntry(0, -1, -1);
            task->unk64     = loadSubFontFileBgA(0x74, -1, 0xC);
            params.flags    = 0xD;
            params.x        = 0;
            params.y        = 0x14;
            params.gfxSlot  = task->unk64;
            params.unk8     = 0x20;
            params.unkA     = 0;
            params.width    = 0x20;
            params.height   = 0x18;
            params.unk10    = 0;
            params.unk12    = 0;
            params.unk14    = 0x4C;
            params.unk16    = 0xFFFF;
            params.unk18    = 0xFFFF;
            params.callback = NULL;
            task->unk8C     = createWindow(&params);
            getWindow(task->unk8C);
            playSound(0x2A);
            setWindowRedrawRectWithSize(task->unk8C, 0, 0, 0, 2);
            task->state++;
            return;
        case 1:
            if (hasWindowFlag200(task->unk8C) != FALSE) {
                return;
            }
            window = getWindow(task->unk8C);
            window->sprites[0] =
                createLoopingMainSprite(0x1EF, (s16) (window->x * 8 + 0x38), (s16) (window->y * 8 + 0x48), 0, 0, 0, 0, 0);
            window->sprites[1] =
                createLoopingMainSprite(0x1EF, (s16) (window->x * 8 + 0xB8), (s16) (window->y * 8 + 0x48), 0, 0, 0, 0, 1);
            window->sprites[2] = createLoopingMainSprite(0x40C, 0, 0xC0, 1, 0, 0, 0, 0);
            window->sprites[4] = createLoopingMainSprite(0x3F9, 0x80, 0x178, 2, 0, 0, 0, 0);
            window->sprites[3] =
                createLoopingMainSprite((u16) (0x3FB + task->entries[task->unk66]), 0x50, 0x28, 7, 0, 1, 0, 0);
            showListMenuEntry(task->unk8C, task->entries[task->unk66]);
            task->state = 0x12C;
            return;
        case 0x12C:
            window  = getWindow(task->unk8C);
            repeat  = getPadRepeat();
            pressed = getPadPressed();
            cursor  = task->unk66;
            if ((repeat & 0x20) || isSpriteTapped(window->sprites[0])) {
                task->unk66--;
                if (task->unk66 < 0) {
                    task->unk66 = task->count - 1;
                }
            } else if ((repeat & 0x10) || isSpriteTapped(window->sprites[1])) {
                task->unk66++;
                if (task->unk66 >= task->count) {
                    task->unk66 = 0;
                }
            } else if ((pressed & 2) || isSpriteTapped(window->sprites[2])) {
                playSound(3);
                setScriptGlobal(SCRIPT_GLOBAL(26), 9999);
                task->state = 0x2710;
            } else if ((pressed & 1) || isSpriteTapped(window->sprites[3])) {
                playSound(1);
                setScriptGlobal(SCRIPT_GLOBAL(26), task->entries[task->unk66] + 1);
                setGameFlag(task->entries[task->unk66] + 0x220);
                task->state = 0x2710;
            }
            if (cursor != task->unk66) {
                playSound(0xD);
                showListMenuEntry(task->unk8C, task->entries[task->unk66]);
            }
            return;
        case 0x2710:
            closeWindowAndClear(&task->unk8C);
            releaseSubGfxSlotsWithFile(2);
            releaseSubGfxSlotsWithFile(0);
            releaseGfxSlot(task->unk64);
            if (task->thread != -1) {
                wakeScriptThread((u8) task->thread);
            }
            endTask(task);
            clearUiFlag(6);
            return;
    }
}

/* Fills the list menu with the entries 0-16 whose event flag (0x20C on) is
 * set; entry 16 also needs one of the flags 0x27F, 0x286 and 0x204. */
void fillListMenuEntries(struct ListMenuTask *task) {
    s32 i;
    s32 count;

    count = 0;
    for (i = 0; i < LIST_MENU_ENTRY_COUNT; i++) {
        if ((i != 16 || getGameFlag(0x27F) || getGameFlag(0x286) || getGameFlag(0x204)) && getGameFlag(i + 0x20C)) {
            task->entries[count++] = i;
        }
    }
    task->unk66 = 0;
    task->count = count;
}

/* Sets the list menu's shown entry: its sprite, its text and where its
 * sprite goes. */
void showListMenuEntry(s8 window, s32 index) {
    struct Window *windowPtr;
    u16 text[0x20];
    u8 id;

    id        = window;
    windowPtr = getWindow(id);
    freeSubSprite(windowPtr->sprites[3]);
    windowPtr->sprites[3] = createLoopingMainSprite((u16) (0x3FB + index), 0x50, 0x28, 7, 0, 0, 0, 0);
    copyText(getTableString(data_0210b014, data_02116b58[index]), text);
    drawWindowTextBg2(id, 9, 2, 0xE, 2, text, 0, 0xD, 3, 2, 4);
    drawWindowTextBg2(id, 6, 0x15, 0x18, 2, getFarmText(0xCB), 0x1C, 0xE, 4, 0, 4);
    if (getGameFlag(index + 0x220) != 0) {
        setSubSpritePos(windowPtr->sprites[4], 0x80, 0x178);
    } else {
        setSubSpritePos(windowPtr->sprites[4], 0x80, 0x78);
    }
}
