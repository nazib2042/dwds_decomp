#include "engine/script/message.h"
#include "engine/data.h"
#include "engine/digimon/game_data.h"
#include "engine/save/save_data.h"
#include "engine/script/cmd_core.h"
#include "engine/script/cmd_fade.h"
#include "engine/script/interpreter.h"
#include "engine/script/operand.h"
#include "engine/sprite/sprite.h"
#include "engine/sprite/sprite_create.h"
#include "engine/sprite/sprite_draw.h"
#include "engine/system/display_modes.h"
#include "engine/system/system.h"
#include "engine/text/text_banks.h"
#include "engine/text/text_labels.h"
#include "engine/text/window_text.h"
#include "engine/ui/gauge.h"
#include "engine/window/dialogue_window.h"
#include "engine/window/window.h"

/* func_0208ed28's task: prints a text in the main message window, places
 * its marker, name and icon and waits for the text to end. */
void func_0208ed28(void) {
    struct MessageTask *task;
    struct TextBox *box;
    struct Rect rect;
    s32 style;

    task = (struct MessageTask *) getCurrentTask();
    box  = findTask(data_021e33d8);
    if (box == NULL) {
        task->state = 0x2710;
    }
    switch (task->state) {
        case 0:
            func_020a77d0(&rect, task->unk30, task->unk64);
            func_020a8e3c(box->window, rect.x, rect.y);
            style         = (task->flags & 1) ? 6 : 2;
            task->printer = func_0209e9cc(func_0209d6f8(task->text), task->window, 5, 2, 0xF, 4, 2, style);
            data_021d8cbc = task->printer;
            func_0208ea60(task);
            func_0208e854(task);
            func_0208e660(task);
            task->state = 0x12C;
            return;
        case 0x12C:
            if (func_0209d8c8(task->printer) == 1) {
                return;
            }
            /* fall through */
        case 0x2710:
            wakeScriptThread((u8) task->thread);
            data_021d8cbc = 0;
            endTask(task);
            return;
    }
}

/* func_0208ebb4's task: prints a text in the sub message window, places its
 * marker, name and icon and waits for the text to end. */
void func_0208ebb4(void) {
    struct MessageTask *task;
    struct TextBox *box;
    struct Rect rect;
    s32 style;

    task = (struct MessageTask *) getCurrentTask();
    box  = findTask(data_021e33dc);
    if (box == NULL) {
        task->state = 0x2710;
    }
    switch (task->state) {
        case 0:
            func_020a76fc(&rect, task->unk30, task->unk64);
            func_020a8e3c(box->window, rect.x, rect.y);
            style         = (task->flags & 1) ? 6 : 2;
            task->printer = func_0209e9cc(func_0209d6f8(task->text), task->window, 5, 2, 0xF, 4, 2, style);
            data_021d8cc0 = task->printer;
            task->state++;
            return;
        case 1:
            func_0208e90c(task);
            func_0208e79c(task);
            func_0208e524(task);
            task->state = 0x12C;
            return;
        case 0x12C:
            if (func_0209d8c8(task->printer) == 1) {
                return;
            }
            /* fall through */
        case 0x2710:
            wakeScriptThread((u8) task->thread);
            data_021d8cc0 = 0;
            endTask(task);
            return;
    }
}

/* Places the speech balloon marker of the main message window. */
void func_0208ea60(struct MessageTask *task) {
    struct TextBox *box;
    struct Window *window;
    struct Rect rect;
    s16 x;
    s16 y;
    s16 top;
    s16 anim;

    box    = findTask(data_021e33d8);
    window = getWindow(task->window);
    if (box->sprites[0] != 0xFFFF) {
        freeMainSprite(box->sprites[0]);
        box->sprites[0] = 0xFFFF;
    }
    if (task->unk30 > 0xFFF0) {
        return;
    }
    /* match depends on the s32 cast: the original promoted the u16 sprite id
     * to int for the call. */
    func_020a77d0(&rect, (s32) task->unk30, task->unk64);
    x   = rect.x * 8;
    top = rect.y * 8;
    if (rect.height < top) {
        y    = window->y * 8;
        anim = 0;
    } else {
        y    = (window->y + 6) * 8;
        anim = 1;
    }
    if (rect.width - x < 0x40) {
        x = window->x * 8 + 0x29;
    } else if (rect.width - x > 0x77) {
        x = window->x * 8 + 0x6F;
    } else {
        x = rect.width - 8;
    }
    box->sprites[0] = createMainSprite(0x21D, x, y, 0xB, 0);
    setMainSpriteAnim(box->sprites[0], anim, -1);
    setMainSpriteBgPriority(box->sprites[0], 0);
    func_0203e878(box->sprites[0], 0x80);
}

/* Places the speech balloon marker of the sub message window. */
void func_0208e90c(struct MessageTask *task) {
    struct TextBox *box;
    struct Window *window;
    struct Rect rect;
    s16 x;
    s16 y;
    s16 top;
    s16 anim;

    box    = findTask(data_021e33dc);
    window = getWindow(task->window);
    if (box->sprites[0] != 0xFFFF) {
        freeSubSprite(box->sprites[0]);
        box->sprites[0] = 0xFFFF;
    }
    if (task->unk30 > 0xFFF0) {
        return;
    }
    /* match depends on the s32 cast: the original promoted the u16 sprite id
     * to int for the call. */
    func_020a76fc(&rect, (s32) task->unk30, task->unk64);
    x   = rect.x * 8;
    top = rect.y * 8;
    if (rect.height < top) {
        y    = window->y * 8;
        anim = 0;
    } else {
        y    = (window->y + 6) * 8;
        anim = 1;
    }
    if (rect.width - x < 0x40) {
        x = window->x * 8 + 0x29;
    } else if (rect.width - x > 0x77) {
        x = window->x * 8 + 0x6F;
    } else {
        x = rect.width - 8;
    }
    box->sprites[0] = createSubSprite(0x21D, x, y, 0xB, 0);
    setSubSpriteAnim(box->sprites[0], anim, -1);
    setSubSpriteBgPriority(box->sprites[0], 0);
    func_0203e848(box->sprites[0], 0x80);
}

/* Places the speaker's icon in the main message window. */
void func_0208e854(struct MessageTask *task) {
    struct TextBox *box;
    struct Window *window;

    box    = findTask(data_021e33d8);
    window = getWindow(task->window);
    if (box->sprites[2] != 0xFFF) {
        freeMainSprite(box->sprites[2]);
        box->sprites[2] = 0xFFFF;
    }
    if (task->unk2A == 0xFFFF) {
        return;
    }
    box->sprites[2] = createMainSprite(task->unk2A, (s16) ((window->x + 1) * 8), (s16) ((window->y + 2) * 8), 0xC, 0);
    setMainSpriteBgPriority(box->sprites[2], 0);
    func_0203e878(box->sprites[2], 0);
}

/* Places the speaker's icon in the sub message window. */
void func_0208e79c(struct MessageTask *task) {
    struct TextBox *box;
    struct Window *window;

    box    = findTask(data_021e33dc);
    window = getWindow(task->window);
    if (box->sprites[2] != 0xFFF) {
        freeSubSprite(box->sprites[2]);
        box->sprites[2] = 0xFFFF;
    }
    if (task->unk2A == 0xFFFF) {
        return;
    }
    box->sprites[2] = createSubSprite(task->unk2A, (s16) ((window->x + 1) * 8), (s16) ((window->y + 2) * 8), 0xC, 0);
    setSubSpriteBgPriority(box->sprites[2], 0);
    func_0203e848(box->sprites[2], 0);
}

/* Draws the speaker's name and its sprite in the main message window. */
void func_0208e660(struct MessageTask *task) {
    struct TextBox *box;
    struct Window *window;
    void *text;

    box    = findTask(data_021e33d8);
    window = getWindow(task->window);
    if (box->spriteText != 0) {
        freeMainSprite(box->sprites[1]);
        func_0209d954(box->spriteText);
        box->sprites[1] = 0xFFFF;
        box->spriteText = 0;
    }
    if (task->nameText == 0xFFFF) {
        return;
    }
    /* match depends on the s16 cast: the id is sign-extended after the
     * unsigned 0xFFFF check. */
    text            = getMessageText((s16) task->nameText);
    box->spriteText = func_0209df00(text, (s16) ((window->x + 3) * 8 - 8), (s16) (window->y * 8), 0xD, 1, 0, 1, 0);
    box->sprites[1] = createMainSprite(0x21D, (s16) ((window->x + 2) * 8 - 8), (s16) (window->y * 8 - 2), 0xB, 0);
    setMainSpriteAnim(box->sprites[1], 2, -1);
    setMainSpriteBgPriority(box->sprites[1], 0);
    func_0203e878(box->sprites[1], 0x7E);
}

/* Draws the speaker's name and its sprite in the sub message window. */
void func_0208e524(struct MessageTask *task) {
    struct TextBox *box;
    struct Window *window;
    void *text;

    box    = findTask(data_021e33dc);
    window = getWindow(task->window);
    if (box->spriteText != 0) {
        freeSubSprite(box->sprites[1]);
        func_0209d900(box->spriteText);
        box->sprites[1] = 0xFFFF;
        box->spriteText = 0;
    }
    if (task->nameText == 0xFFFF) {
        return;
    }
    /* match depends on the s16 cast: the id is sign-extended after the
     * unsigned 0xFFFF check. */
    text            = getMessageText((s16) task->nameText);
    box->spriteText = func_0209dbc8(text, (s16) ((window->x + 3) * 8 - 8), (s16) (window->y * 8), 0xD, 1, 0, 1, 0);
    box->sprites[1] = createSubSprite(0x21D, (s16) ((window->x + 2) * 8 - 8), (s16) (window->y * 8 - 2), 0xB, 0);
    setSubSpriteAnim(box->sprites[1], 2, -1);
    setSubSpriteBgPriority(box->sprites[1], 0);
    func_0203e848(box->sprites[1], 0x7E);
}

/* The text of a message id (see MESSAGE_ID_*). */
void *getMessageText(s32 id) {
    if (id < MESSAGE_ID_SECOND_TABLE) {
        return getSpeciesShortName(id);
    }
    if (id < MESSAGE_ID_PLAYER_NAME) {
        return getCharacterName(id - MESSAGE_ID_SECOND_TABLE);
    }
    if (id < MESSAGE_ID_DIGIMON_NAME) {
        return &PLAYER_NAME;
    }
    if (id >= MESSAGE_ID_ADDRESS) {
        return (void *) id;
    }
    return func_0209d41c(id - MESSAGE_ID_DIGIMON_NAME);
}

/* Shows a message spoken by a Digimon in the main message window, unless
 * flag 0x3F3 is set. */
s32 func_0208e3b0(struct ScriptThread *thread) {
    s16 text;
    s16 digimon;
    struct Digimon *speaker;
    struct MessageWindowTask *window;
    struct MessageTask *task;

    text    = readOperand(thread);
    digimon = readOperand(thread);
    if (getGameFlag(0x3F3) != 0) {
        return 1;
    }
    task           = createTask(&func_0208ed28, 0x107);
    window         = findTask(data_021e33d8);
    speaker        = getDigimonAt(digimon - SCRIPT_DIGIMON_FIRST);
    task->state    = 0;
    task->wait     = 0;
    task->flags    = 1;
    task->text     = text;
    task->nameText = digimon - SCRIPT_DIGIMON_FIRST + MESSAGE_ID_DIGIMON_NAME;
    task->unk2A    = func_020a31c4(speaker->species);
    task->window   = window->window;
    task->unk30    = window->unk2E;
    task->unk64    = window->unk26;
    task->thread   = thread->index;
    suspendScriptThread(thread->index);
    return 0;
}

/* Shows a message spoken by a Digimon in the sub message window, unless
 * flag 0x3F3 is set. */
s32 func_0208e2d8(struct ScriptThread *thread) {
    s16 text;
    s16 digimon;
    struct Digimon *speaker;
    struct MessageWindowTask *window;
    struct MessageTask *task;

    text    = readOperand(thread);
    digimon = readOperand(thread);
    if (getGameFlag(0x3F3) != 0) {
        return 1;
    }
    task           = createTask(&func_0208ebb4, 0x107);
    window         = findTask(data_021e33dc);
    speaker        = getDigimonAt(digimon - SCRIPT_DIGIMON_FIRST);
    task->state    = 0;
    task->wait     = 0;
    task->flags    = 1;
    task->text     = text;
    task->nameText = digimon - SCRIPT_DIGIMON_FIRST + MESSAGE_ID_DIGIMON_NAME;
    task->unk2A    = func_020a31c4(speaker->species);
    task->window   = window->window;
    task->unk30    = window->unk2E;
    task->unk64    = window->unk26;
    task->thread   = thread->index;
    suspendScriptThread(thread->index);
    return 0;
}

/* Command 0xED: shows a message spoken by a Digimon in the first message
 * window, unless one is showing there, and sets event flag 0x3F2. */
s32 func_0208e260(struct ScriptThread *thread) {
    s16 digimon;
    s16 text;
    struct Digimon *speaker;

    digimon = readOperand(thread);
    text    = readOperand(thread);
    if (!(data_021d8cb8 & 1)) {
        data_021d8cb8 |= 1;
        speaker = getDigimonAt(digimon - SCRIPT_DIGIMON_FIRST);
        func_0208f068(thread, (s16) (speaker->unk1D + 8), text);
        setGameFlag(0x3F2);
    }
    return 0;
}

/* Command 0xEE: the same in the second message window. */
s32 func_0208e1e8(struct ScriptThread *thread) {
    s16 digimon;
    s16 text;
    struct Digimon *speaker;

    digimon = readOperand(thread);
    text    = readOperand(thread);
    if (!(data_021d8cb8 & 2)) {
        data_021d8cb8 |= 2;
        speaker = getDigimonAt(digimon - SCRIPT_DIGIMON_FIRST);
        func_0208f068(thread, (s16) (speaker->unk1D + 8), text);
        setGameFlag(0x3F2);
    }
    return 0;
}

/* Shows a message spoken by a Digimon in the second message window, unless
 * flag 0x3F3 is set. */
s32 func_0208e158(struct ScriptThread *thread) {
    s16 digimon;
    s16 text;
    struct Digimon *speaker;

    digimon = readOperand(thread);
    text    = readOperand(thread);
    if (getGameFlag(0x3F3) != 0) {
        return 1;
    }
    if (!(data_021d8cb8 & 1)) {
        data_021d8cb8 |= 1;
        speaker = getDigimonAt(digimon - SCRIPT_DIGIMON_FIRST);
        func_0208f068(thread, (s16) (speaker->unk1D + 0x1A), text);
        setGameFlag(0x3F6);
    }
    return 0;
}

/* Shows a message spoken by a Digimon in the first message window, unless
 * flag 0x3F3 is set. */
s32 func_0208e0c8(struct ScriptThread *thread) {
    s16 digimon;
    s16 text;
    struct Digimon *speaker;

    digimon = readOperand(thread);
    text    = readOperand(thread);
    if (getGameFlag(0x3F3) != 0) {
        return 1;
    }
    if (!(data_021d8cb8 & 2)) {
        data_021d8cb8 |= 2;
        speaker = getDigimonAt(digimon - SCRIPT_DIGIMON_FIRST);
        func_0208f068(thread, (s16) (speaker->unk1D + 0x1A), text);
        setGameFlag(0x3F6);
    }
    return 0;
}
