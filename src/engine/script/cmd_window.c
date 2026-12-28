#include "engine/script/cmd_window.h"
#include "engine/data.h"
#include "engine/palette/palette_buffers.h"
#include "engine/palette/palette_fade.h"
#include "engine/script/cmd_core.h"
#include "engine/script/cmd_screen.h"
#include "engine/script/interpreter.h"
#include "engine/script/operand.h"
#include "engine/system/system.h"
#include "engine/text/font.h"
#include "engine/window/window.h"
#include "field/event_scripts/event_scripts.h"
#include "nitro/g2.h"
#include "title/title_menu.h"

/* The task of command 0x11A: slides in the window of data_021d8cb0. */
void slideInMainScreenWindowTask(void) {
    slideInWindowTask((struct WindowSlideTask *) getCurrentTask(), (u8 *) &data_021d8cb0);
}

/* The task of command 0x11B: slides in the window of data_021d8c9c. */
void slideInSubScreenWindowTask(void) {
    slideInWindowTask((struct WindowSlideTask *) getCurrentTask(), (u8 *) &data_021d8c9c);
}

/* The task that slides the window of windowIndex in and wakes its script
 * thread when it is in place. */
void slideInWindowTask(struct WindowSlideTask *task, u8 *windowIndex) {
    struct Window *window;

    window = getWindow(*windowIndex);
    switch (task->state) {
        case 500:
            setWindowRedrawRect(*windowIndex, 0, 0);
            task->state = 10000;
            return;
        case 600:
            setWindowRedrawRect(*windowIndex, 0, -0x18);
            task->state++;
            return;
        case 601:
            setWindowRedrawRectWithSize(*windowIndex, 0, 0, 0, 4);
            task->state++;
            return;
        case 602:
            if (hasWindowFlag200(*windowIndex) == 0) {
                task->state = 10000;
            }
            return;
        case 700:
            setWindowRedrawRect(*windowIndex, 0, 0);
            if (window->flags & 1) {
                G2S_SetBlendAlpha(1, 0x3E, 0xA, 0x14);
            } else {
                G2_SetBlendAlpha(1, 0x3E, 0xA, 0x14);
            }
            task->state = 10000;
            return;
        case 800:
            setWindowRedrawRect(*windowIndex, 0, 0);
            task->state = 10000;
            return;
        case 10000:
            wakeScriptThread(task->thread);
            endTask(task);
            return;
    }
}

/* The two commands below slide the window out (mode 0-3), if there is one, and
 * sleep until it is gone. */
/* Command 0x11C: the window of data_021d8cb0. */
s32 cmdSlideOutMainScreenWindow(struct ScriptThread *thread) {
    s16 mode = readOperand(thread);
    struct WindowSlideTask *task;

    if (data_021d8cb0 != -1) {
        task = createTask(slideOutMainScreenWindowTask, 0x107);
        if (mode == 0) {
            task->state = 500;
        }
        if (mode == 1) {
            task->state = 600;
        }
        if (mode == 2) {
            task->state = 700;
        }
        if (mode == 3) {
            task->state = 800;
        }
        task->thread = thread->index;
        suspendScriptThread(thread->index);
        return 0;
    }
    return 1;
}

/* Command 0x11D: the window of data_021d8c9c. */
s32 cmdSlideOutSubScreenWindow(struct ScriptThread *thread) {
    s16 mode = readOperand(thread);
    struct WindowSlideTask *task;

    if (data_021d8c9c != -1) {
        task = createTask(slideOutSubScreenWindowTask, 0x107);
        if (mode == 0) {
            task->state = 500;
        }
        if (mode == 1) {
            task->state = 600;
        }
        if (mode == 2) {
            task->state = 700;
        }
        if (mode == 3) {
            task->state = 800;
        }
        task->thread = thread->index;
        suspendScriptThread(thread->index);
        return 0;
    }
    return 1;
}

/* Command 0x11C's task: slides out the window of data_021d8cb0. */
void slideOutMainScreenWindowTask(void) {
    slideOutWindowTask((struct WindowSlideTask *) getCurrentTask(), (u8 *) &data_021d8cb0, &data_021d8c94);
}

/* Command 0x11D's task: slides out the window of data_021d8c9c. */
void slideOutSubScreenWindowTask(void) {
    slideOutWindowTask((struct WindowSlideTask *) getCurrentTask(), (u8 *) &data_021d8c9c, (s8 *) &data_021d8c90);
}

/* The task that slides the window of windowIndex out and frees its graphics
 * and window when it has gone. */
void slideOutWindowTask(struct WindowSlideTask *task, u8 *windowIndex, s8 *gfxSlot) {
    getWindow(*windowIndex);
    switch (task->state) {
        case 500:
            setWindowRedrawRect(*windowIndex, 0, 0x18);
            task->state = 10000;
            return;
        case 600:
            setWindowRedrawRect(*windowIndex, 0, 0);
            task->state++;
            return;
        case 601:
            setWindowRedrawRectWithSize(*windowIndex, 0, 0x18, 0, 4);
            task->state++;
            return;
        case 602:
            if (hasWindowFlag200(*windowIndex) == 0) {
                task->state = 10000;
            }
            return;
        case 700:
            setWindowRedrawRect(*windowIndex, 0, 0x18);
            task->state = 10000;
            return;
        case 800:
            setWindowRedrawRect(*windowIndex, 0, 0x18);
            task->state = 10000;
            return;
        case 10000:
            releaseGfxSlot(*gfxSlot);
            closeWindow((u8) *windowIndex);
            *gfxSlot            = -1;
            *(s8 *) windowIndex = -1;
            task->state++;
            return;
        case 10001:
            wakeScriptThread(task->thread);
            endTask(task);
            return;
    }
}

/* The task of command 0x121: loads graphics file id and makes the window of
 * data_021d8cb0. */
s32 cmdCreateMainScreenWindow(struct ScriptThread *thread) {
    s32 id;
    struct WindowParams params;

    id = readOperand(thread);
    setMainWindowBackgrounds(1, 0);
    if (data_021d8c94 != -1) {
        releaseGfxSlot(data_021d8c94);
    }
    if (data_021d8cb0 != -1) {
        closeWindow((u8) data_021d8cb0);
    }
    data_021d8c94   = loadMainFontFileSlot(id, -1, 9);
    params.flags    = 2;
    params.x        = 0;
    params.y        = 0x18;
    params.gfxSlot  = data_021d8c94;
    params.unk8     = 0x20;
    params.unkA     = 0;
    params.width    = 0x20;
    params.height   = 0x18;
    params.unk10    = 0;
    params.unk12    = 0;
    params.unk14    = -1;
    params.unk16    = -1;
    params.unk18    = -1;
    params.callback = NULL;
    data_021d8cb0   = createWindow(&params);
    return 1;
}

/* The task of command 0x120: loads graphics file id and makes the window of
 * data_021d8c9c. */
s32 cmdCreateSubScreenWindow(struct ScriptThread *thread) {
    s32 id;
    struct WindowParams params;

    id = readOperand(thread);
    setSubWindowBackgrounds(1, 0);
    if (*(s8 *) &data_021d8c90 != -1) {
        releaseGfxSlot(*(s8 *) &data_021d8c90);
    }
    if (data_021d8c9c != -1) {
        closeWindow((u8) data_021d8c9c);
    }
    *(s8 *) &data_021d8c90 = loadSubFontFileSlot(id, -1, 9);
    params.flags           = 3;
    params.x               = 0;
    params.y               = 0x18;
    params.gfxSlot         = *(s8 *) &data_021d8c90;
    params.unk8            = 0x20;
    params.unkA            = 0;
    params.width           = 0x20;
    params.height          = 0x18;
    params.unk10           = 0;
    params.unk12           = 0;
    params.unk14           = -1;
    params.unk16           = -1;
    params.unk18           = -1;
    params.callback        = NULL;
    data_021d8c9c          = createWindow(&params);
    return 1;
}

/* The two commands below free the entry held in data_021d8c98 / data_021d8cac
 * and create a new one from five operands. The operands are named after the
 * fields startPaletteFlash stores them in; unk4 sets the entry's kind (by sign and
 * +-10000) and scales the value it stores at 0x4. */
/* Command 0x120: the entry of data_021d8c98 (startMainPaletteFlash). */
s32 cmdStartMainPaletteFlash(struct ScriptThread *thread) {
    s16 unk8  = readOperand(thread);
    s16 unkA  = readOperand(thread);
    s16 unk1  = readOperand(thread);
    s16 unk10 = readOperand(thread);
    s16 unk4  = readOperand(thread);

    if (data_021d8c98 != -1) {
        stopMainPaletteEffects(data_021d8c98);
    }
    data_021d8c98 = startMainPaletteFlash(unk8, unkA, unk1, unk10, unk4);
    return 1;
}

/* Command 0x121: the entry of data_021d8cac (startSubPaletteFlash). */
s32 cmdStartSubPaletteFlash(struct ScriptThread *thread) {
    s16 unk8  = readOperand(thread);
    s16 unkA  = readOperand(thread);
    s16 unk1  = readOperand(thread);
    s16 unk10 = readOperand(thread);
    s16 unk4  = readOperand(thread);

    if (data_021d8cac != -1) {
        stopSubPaletteEffects(data_021d8cac);
    }
    data_021d8cac = startSubPaletteFlash(unk8, unkA, unk1, unk10, unk4);
    return 1;
}

/* Command 0x122: frees the entry of data_021d8c98, if there is one. */
s32 cmdStopMainPaletteFlash(struct ScriptThread *thread) {
    if (data_021d8c98 != -1) {
        stopMainPaletteEffects(data_021d8c98);
    }
    data_021d8c98 = -1;
    return 1;
}

/* Command 0x123: frees the entry of data_021d8cac, if there is one. */
s32 cmdStopSubPaletteFlash(struct ScriptThread *thread) {
    if (data_021d8cac != -1) {
        stopSubPaletteEffects(data_021d8cac);
    }
    data_021d8cac = -1;
    return 1;
}

/* Makes thread go on at offset into the script file. */
void jumpToScriptOffset(struct ScriptThread *thread, s32 offset) {
    /* An integer sum: as pointer arithmetic, mwcc would add the base first. */
    thread->pc = (u16 *) (offset + (u32) &EVENT_SCRIPTS);
}

/* Command 0x132: runs program number of data_02136684 and data_02136694. */
s32 cmdRunFadeScreenProgram(struct ScriptThread *thread) {
    s16 number               = readOperand(thread);
    struct ProgramTask *task = createTask(runFadeScreenProgramTask, 0x107);

    task->state = 0;
    task->wait  = 0;
    task->index = number;
    return 0;
}
