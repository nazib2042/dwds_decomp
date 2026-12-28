#include "engine/save/save_data.h"
#include "engine/bg/bg_load.h"
#include "engine/bg/bg_screen.h"
#include "engine/bg/bg_screen_task.h"
#include "engine/data.h"
#include "engine/libs.h"
#include "engine/palette/palette_upload.h"
#include "engine/save/card_backup.h"
#include "engine/save/progress.h"
#include "engine/system/display.h"
#include "engine/system/system.h"
#include "engine/text/font.h"
#include "engine/text/print_text.h"
#include "engine/text/text_args.h"
#include "engine/text/text_object.h"
#include "engine/text/window_text.h"
#include "engine/ui/buttons.h"
#include "menus/save/save_menu.h"
#include "menus/widgets/menu_displays.h"
#include "menus/widgets/text_list.h"
#include "nitro/g2.h"
#include "nitro/mi.h"
#include "nitro/mmap.h"

/* Clears the Yes/No window's tiles (clearMainBgArea). */
void clearSaveChoiceWindow(void) {
    clearMainBgArea(3, 0x10, 0x1A, 4);
}

/* Makes the Yes/No window's two buttons, the cursor on No. */
void createSaveChoiceButtons(struct SaveMenu *menu) {
    s32 i;

    *menu->choice = 1;
    menu->buttons = createButtonGroup(0x20, *menu->choice, saveChoiceButtonCallback);
    for (i = 0; i < 2; i++) {
        addRectButton(SAVE_CHOICE_RECTS[i * 4], SAVE_CHOICE_RECTS[i * 4 + 1], SAVE_CHOICE_RECTS[i * 4 + 2],
                      SAVE_CHOICE_RECTS[i * 4 + 3], 0, menu->buttons);
    }
}

/* The Yes/No prompt's callback: moves its cursor, draws the choice's frame
 * and, on A or a tapped button, confirms the choice or cancels on B. */
void saveChoiceButtonCallback(s32 touched, s32 selected, struct ButtonGroup *group) {
    s32 id;
    struct SaveMenu *menu;
    s32 changed;

    menu    = findTask(SAVE_MENU_TASK_ID);
    id      = getTaskId(group);
    changed = 0;
    if (touched != -1 && *menu->choice != touched) {
        *menu->choice = touched;
        changed       = 1;
    }
    if (changed == 1) {
        drawSaveChoiceFrame(menu);
    }
    if ((getPadPressed() & 1) != 0 && getTouchHeld() == 0) {
        closeBackButton();
        if (menu->buttons != -1) {
            closeButtonGroup(menu->buttons);
            menu->buttons = -1;
        }
        clearSaveChoiceWindow();
        if (*menu->choice == 0) {
            playSound(1);
            drawSaveSlotMessage(menu, 1);
            menu->state = 0x3F2;
            return;
        }
        playSound(3);
        menu->state = 0x2332;
        return;
    }
    if (takeButtonGroupTap(id) != 0) {
        closeBackButton();
        if (menu->buttons != -1) {
            closeButtonGroup(menu->buttons);
            menu->buttons = -1;
        }
        clearSaveChoiceWindow();
        if (*menu->choice == 0) {
            playSound(1);
            drawSaveSlotMessage(menu, 1);
            menu->state = 0x3F2;
            return;
        }
        playSound(3);
        menu->state = 0x2332;
        return;
    }
    if ((getPadPressed() & 2) != 0 || isTapInRect(0x10, 0xA8, 0x30, 0x10) != 0) {
        playSound(3);
        menu->state = 0x2332;
    }
}

/* Frees the backgrounds' files. */
void freeSaveMenuBgs(struct SaveMenu *menu) {
    freeBgGraphics(&menu->work->bgs[0]);
    freeBgGraphics(&menu->work->bgs[2]);
    freeBgGraphics(&menu->work->bgs[1]);
    freeBgGraphics(&menu->work->bgs[3]);
}

/* Clears both screens' backgrounds, sprites and blending. */
void clearSaveMenuScreens(void) {
    MI_CpuClearFast((void *) HW_BG_VRAM, HW_BG_VRAM_SIZE);
    MI_CpuClearFast((void *) HW_OBJ_VRAM, HW_OBJ_VRAM_SIZE);
    MI_CpuClearFast((void *) HW_OAM, HW_OAM_SIZE);
    GX_ResetBankForBG();
    GX_ResetBankForOBJ();
    GX_ResetBankForBGExtPltt();
    GX_ResetBankForOBJExtPltt();
    G2_BlendNone();
    MI_CpuClearFast((void *) HW_DB_BG_VRAM, HW_DB_BG_VRAM_SIZE);
    MI_CpuClearFast((void *) HW_DB_OBJ_VRAM, HW_DB_OBJ_VRAM_SIZE);
    MI_CpuClearFast((void *) HW_DB_OAM, HW_OAM_SIZE);
    GX_ResetBankForSubBG();
    GX_ResetBankForSubOBJ();
    GX_ResetBankForSubBGExtPltt();
    GX_ResetBankForSubOBJExtPltt();
    G2S_BlendNone();
}

/* Loads the save menu's fonts. */
void loadSaveMenuFonts(void) {
    loadMainFontEntry(0, 3, 1);
    loadMainFontEntry(2, 2, 0);
}

/* Frees the save menu's fonts. */
void freeSaveMenuFonts(void) {
    releaseMainGfxSlotsWithFile(0);
    releaseMainGfxSlotsWithFile(2);
}

/* Clears a 32 by 2 tile strip of background 2. */
void clearSaveBgStrip(void) {
    struct ScreenCopy copy;

    copy.bg        = 2;
    copy.unk2      = 0;
    copy.unk4      = 0;
    copy.x         = 0;
    copy.y         = 2;
    copy.srcX      = 0;
    copy.srcY      = 0;
    copy.width     = 0x20;
    copy.height    = 2;
    copy.src       = NULL;
    copy.srcWidth  = 0x20;
    copy.srcHeight = 0x20;
    copyMainBgScreenAndFlush((u8 *) &copy);
}

/* Draws the save slot index's text and coordinates in the save menu's
 * message window. */
void drawSaveSlotMessage(struct SaveMenu *menu, s32 index) {
    u16 texts[6];
    s16 xs[6];
    s16 ys[6];
    struct TextWindow *text;
    void *message;
    u16 id;

    texts[0] = data_0211692c[0];
    texts[1] = data_0211692c[1];
    texts[2] = data_0211692c[2];
    texts[3] = data_0211692c[3];
    texts[4] = data_0211692c[4];
    texts[5] = data_0211692c[5];
    xs[0]    = data_02116920[0];
    xs[1]    = data_02116920[1];
    xs[2]    = data_02116920[2];
    xs[3]    = data_02116920[3];
    xs[4]    = data_02116920[4];
    xs[5]    = data_02116920[5];
    ys[0]    = data_02116938[0];
    ys[1]    = data_02116938[1];
    ys[2]    = data_02116938[2];
    ys[3]    = data_02116938[3];
    ys[4]    = data_02116938[4];
    ys[5]    = data_02116938[5];
    clearSaveBgStrip();
    id      = texts[index];
    message = getMenuHelpText(id);
    findTextTerminator(message);
    if (menu->work->message.width != 0 && menu->work->message.height != 0) {
        freeWindowImage(&menu->work->message);
        memset(&menu->work->message, 0, sizeof(struct TextWindow));
    }
    text         = &menu->work->message;
    text->unk4   = 2;
    text->unkA   = menu->chars[4];
    text->font   = 0;
    text->width  = 0x1C;
    text->height = id == 0x29 || id == 0x2A ? 4 : 2;
    text->unk1C  = allocVramTransferData(text->width * text->height * 32);
    text->unk20  = allocVramTransferData(text->width * text->height * 2);
    text->flags  = 0;
    initTextCanvas(text);
    printTextToCanvas(text, message, 0, 0x270F);
    drawWindowImage(xs[index], ys[index], text);
}

/* Starts the task that saves the game for a script. */
void startSaveTask(struct ScriptThread *thread) {
    struct SaveTask *task;

    clearDisplayFlag2();
    task             = createTask(&runSaveTask, 0x123);
    SAVE_TASK        = &task->task;
    task->task.onEnd = onSaveTaskEnd;
    task->state      = 0;
    SAVE_TASK_RESULT = 0;
}

/* The save task's onEnd. */
void onSaveTaskEnd(void) {
    getCurrentTask();
    SAVE_TASK = NULL;
    setDisplayFlag2();
}

/* Does nothing. */
void emptySaveTaskHook(void) {}

/* The save task's result: 2 saved, 3 failed, else whether it has ended. */
u8 getSaveTaskResult(void) {
    u8 ended;

    if (SAVE_TASK_RESULT == 1) {
        return 2;
    }
    if (SAVE_TASK_RESULT == -1) {
        return 3;
    }
    if (SAVE_TASK == NULL) {
        ended = TRUE;
    } else {
        ended = FALSE;
    }
    return ended;
}

/* The task that saves the game for a script: writes the save, then waits for
 * the writer to finish before going on and ending. */
void runSaveTask(void) {
    struct SaveTask *task = (struct SaveTask *) getCurrentTask();
    s32 result;

    switch (task->state) {
        case 0:
            task->state = 10;
            break;
        case 10:
            runSaveWriter();
            requestSaveWriter0();
            task->state++;
            break;
        case 11:
            result = runSaveWriter();
            if (result != 1) {
                if (result == 0) {
                    SAVE_TASK_RESULT = 1;
                } else if (result == -1) {
                    SAVE_TASK_RESULT = -1;
                }
                MIi_CpuClear32(0, &PLAY_TIME, 8);
                PLAY_TIME.area = 0xFFFF;
                task->state    = 0x384;
                break;
            }
            if (isSaveWriterIdle() != 0) {
                s32 playTime = SAVE->playTime;

                PLAY_TIME.area = data_021e0bf8.eventScript;
                PLAY_TIME.rank = SAVE->unk3E34;
                PLAY_TIME.time = playTime;
                task->state    = 0x384;
            }
            break;
        case 0x384:
            emptySaveTaskHook();
            task->state++;
            break;
        case 0x385:
            endTask(task);
            break;
    }
}

/* Resets the save writer and gives a new game's save its header ("DSDIGI",
 * data_02135714). */
void resetSaveWriter(void) {
    /* The writer is cleared a word at a time. */
    s32 *words = (s32 *) &SAVE_WRITER;

    words[0] = 0;
    words[1] = 0;
    words[2] = 0;
    words[3] = 0;
    writeSaveSignature((s32) &data_021db5f8, &data_02135714);
    resetBackupState();
}

/* Asks the save writer for request 1, and request 3 when isBackupUnk38MinusOne says so. */
void requestSaveWriter1And3(void) {
    struct SaveWriter *writer = &SAVE_WRITER;

    writer->requests[1] = 1;
    if (isBackupUnk38MinusOne() != 0) {
        writer->requests[3] = 1;
    }
    clearDisplayFlag4();
    clearDisplayFlag2();
}

/* Asks the save writer for request 0. */
void requestSaveWriter0(void) {
    SAVE_WRITER.requests[0] = 1;
    clearDisplayFlag4();
    clearDisplayFlag2();
}

/* Asks the save writer for request 2. */
void requestSaveWriter2(void) {
    SAVE_WRITER.requests[2] = 1;
    clearDisplayFlag4();
    clearDisplayFlag2();
}

/* Whether the save writer has nothing to do. */
BOOL isSaveWriterIdle(void) {
    struct SaveWriter *writer = &SAVE_WRITER;

    if (writer->state != 0 || writer->requests[0] != 0 || writer->requests[1] != 0 || writer->requests[2] != 0 ||
        writer->requests[3] != 0) {
        return FALSE;
    }
    return TRUE;
}
