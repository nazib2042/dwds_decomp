#include "engine/script/cmd_choice.h"
#include "engine/data.h"
#include "engine/script/cmd_core.h"
#include "engine/script/cmd_gamestate.h"
#include "engine/script/cmd_window.h"
#include "engine/script/interpreter.h"
#include "engine/script/operand.h"
#include "engine/sprite/sprite_create.h"
#include "engine/system/display.h"
#include "engine/system/system.h"
#include "engine/text/font.h"
#include "engine/text/text_args.h"
#include "engine/text/text_banks.h"
#include "engine/text/window_text.h"
#include "engine/ui/buttons.h"
#include "engine/ui/digimon_list.h"
#include "engine/ui/gauge.h"
#include "engine/window/window.h"
#include "engine/window/window_draw.h"
#include "field/actors/actor_commands.h"
#include "field/event_scripts/event_scripts.h"
#include "menus/experience/experience_screen.h"
#include "title/title_menu.h"

/* One entry of data_02116b7c, 0x10 bytes: the layout of a choice menu and
 * the sprite and text it shows. */
struct ChoiceEntry {
    /* 0x0 */ s8 x; /* default menu x from command 0x125 */
    /* 0x1 */ s8 y; /* default menu y */
    /* 0x2 */ s8 rectX;
    /* 0x3 */ s8 rectY;
    /* 0x4 */ s8 width; /* choices' width, in tiles */
    /* 0x5 */ s8 height; /* choices' height, in tiles */
    /* 0x6 */ s8 textX;
    /* 0x7 */ s8 textY;
    /* 0x8 */ s8 textWidth;
    /* 0x9 */ s8 textHeight;
    /* 0xA */ u8 color;
    /* 0xB */ u8 unkB;
    /* 0xC */ s16 gfxFile; /* loadSubFontFileSlot's */
    /* 0xE */ s16 textBank; /* loadTextBank's, -1 for the other texts */
};

/* Command 0xCD: clears event flags 0x3F8, 0x3F9 and 0x3ED and calls
 * clearMainActorFlag20000 and unfreezeMainActor on the actors 0-3. */
s32 cmdUnfreezeMainActors(struct ScriptThread *thread) {
    clearGameFlag(0x3F8);
    clearGameFlag(0x3F9);
    clearGameFlag(0x3ED);
    clearMainActorFlag20000(0);
    unfreezeMainActor(1);
    unfreezeMainActor(2);
    unfreezeMainActor(3);
    return 1;
}

/* Command 0xCE: the same with clearSubActorFlag20000 and unfreezeSubActor. */
s32 cmdUnfreezeSubActors(struct ScriptThread *thread) {
    clearGameFlag(0x3F8);
    clearGameFlag(0x3F9);
    clearGameFlag(0x3ED);
    clearSubActorFlag20000(0);
    unfreezeSubActor(1);
    unfreezeSubActor(2);
    unfreezeSubActor(3);
    return 1;
}

/* Command 0x107: goes on if data_021de5f8's byte at 0xE34 is at least the
 * operand, and jumps ahead otherwise. */
s32 cmdJumpUnlessSaveRankAtLeast(struct ScriptThread *thread) {
    if ((s32) SAVE->unk3E34 >= resolveOperand(thread, thread->pc[1])) {
        thread->pc += 2;
    } else {
        thread->pc += *thread->pc;
    }
    return 1;
}

/* Jumps to the event script at the offset in the three halfwords ahead, or
 * skips them, depending on a game flag's state. */
s32 cmdJumpIfGameFlagState(struct ScriptThread *thread) {
    s32 operand = thread->pc[2];

    if (getGameFlag((s16) (operand & 0x7FFF)) != (operand << 1) >> 16) {
        thread->pc += 3;
    } else {
        thread->pc = (u16 *) ((u8 *) &EVENT_SCRIPTS + (thread->pc[0] + (thread->pc[1] << 16)));
    }
    return 1;
}

/* Command 0x12D: goes on at an offset of the event scripts if two operands
 * are equal. */
s32 cmdJumpIfOperandsEqual(struct ScriptThread *thread) {
    s32 offset;
    s16 a;

    offset = readScriptWord(thread);
    a      = readOperand(thread);
    if (a == readOperand(thread)) {
        jumpToScriptOffset(thread, offset);
    }
    return 1;
}
/* Command 0x125: starts the choice menu, with the entry's default x and y
 * when its operands are -1, and suspends the thread until the menu wakes it. */
s32 cmdStartChoiceMenu(struct ScriptThread *thread) {
    /* match depends on the declaration order and on casting the third operand
     * to u16 before the s16 index. */
    struct ChoiceMenuTask *menu;
    s16 x;
    s16 y;
    s16 index;
    struct ChoiceEntry *entry;

    setGameFlag(0x3F3);
    if (getGameFlag(0x3F6) != 0) {
        thread->pc--;
        return 0;
    }
    x     = readOperand(thread);
    y     = readOperand(thread);
    index = (u16) readOperand(thread);
    if (CHOICE_MENU_TASK != 0) {
        return 1;
    }
    entry            = (struct ChoiceEntry *) &data_02116b7c[index * 0x10];
    menu             = (struct ChoiceMenuTask *) createTask(runChoiceMenuTask, 0x107);
    CHOICE_MENU_TASK = getTaskId(menu);
    if (x == -1) {
        x = entry->x;
    }
    if (y == -1) {
        y = entry->y;
    }
    menu->state  = 0;
    menu->unk68  = x;
    menu->unk6A  = y;
    menu->unk6C  = index;
    menu->thread = thread->index;
    suspendScriptThread(thread->index);
    return 0;
}

/* The choice menu's task: its states set up and close its window, then show
 * its choices and put the one picked in global 0x23. */
void runChoiceMenuTask(void) {
    /* match depends on the declaration order: it gives the original's
     * registers (menu r5, entry r4, window r8, text r6). */
    struct ChoiceMenuTask *menu;
    struct ChoiceEntry *entry;
    s32 i;
    struct Window *window;
    u16 *text;
    struct WindowParams params;
    struct Rect rect;

    menu  = (struct ChoiceMenuTask *) getCurrentTask();
    entry = (struct ChoiceEntry *) &data_02116b7c[menu->unk6C * 0x10];
    switch (menu->state) {
        case 0:
            setSubWindowBackgrounds(1, 0);
            loadSubFontEntry(2, -1, 0xF);
            menu->unk75     = loadSubFontFileSlot(entry->gfxFile, -1, 0xE);
            params.flags    = 3;
            params.x        = menu->unk68;
            params.y        = menu->unk6A - 0x18;
            params.gfxSlot  = menu->unk75;
            params.unk8     = entry->rectX;
            params.unkA     = entry->rectY;
            params.width    = entry->width;
            params.height   = entry->height;
            params.unk10    = 0;
            params.unk12    = 0;
            params.unk14    = 0xFFFF;
            params.unk16    = params.width * params.height;
            params.unk18    = 0xFFFF;
            params.callback = NULL;
            menu->window    = createWindow(&params);
            setWindowRedrawRectWithSize(menu->window, menu->unk68, menu->unk6A, 0, 3);
            menu->state++;
            return;
        case 1:
            if (hasWindowFlag200(menu->window) != FALSE) {
                return;
            }
            wakeScriptThread((u8) menu->thread);
            menu->state = 0x12C;
            return;
        case 0x12C:
            return;
        case 0x1F4:
            window      = getWindow(menu->window);
            rect.x      = entry->rectX;
            rect.y      = entry->rectY;
            rect.width  = entry->width;
            rect.height = entry->height;
            drawWindowFrame20(menu->window, menu->unk75, rect, 0, 0);
            if (entry->textBank != -1) {
                loadTextBank(entry->textBank);
                text = getTextBankText(menu->kind);
                freeTextBank();
            } else {
                text = getSystemText(menu->kind);
            }
            menu->count = countTextLines(text);
            drawWindowTextBg3(menu->window, entry->textX, entry->textY, entry->textWidth, entry->textHeight, text, 0, 0xE,
                              entry->color, 2, 0);
            if ((menu->unk6E & 1) == 0) {
                menu->sprite  = createLoopingMainSprite(0x1E5, (s16) ((window->x + entry->textX) * 8 + 2),
                                                        (s16) ((window->y + entry->textY + menu->unk66) * 8), 0, 0, 0, 0, 0);
                menu->buttons = createButtonGroup(0, menu->unk66, choiceMenuButtonCallback);
                for (i = 0; i < menu->count; i++) {
                    addRectButton((s16) (window->x * 8), (s16) ((window->y + entry->textY + i * 2) * 8),
                                  (s16) (entry->width * 8), 0x10, 0, menu->buttons);
                }
            } else {
                menu->sprite  = createLoopingMainSprite(0x1DB, (s16) ((window->x + window->width / 2) * 8),
                                                        (s16) ((window->y + window->height - 1) * 8), 0, 0, 0, 0, 1);
                menu->buttons = createButtonGroup(0, menu->unk66, choiceMenuButtonCallbackFirstChoice);
                addRectButton((s16) (window->x * 8), (s16) (window->y * 8), (s16) (entry->width * 8),
                              (s16) (entry->height * 8), 0, menu->buttons);
            }
            menu->choice = -1;
            menu->state  = 0x258;
            return;
        case 0x258:
            if (menu->choice == -1) {
                return;
            }
            setScriptGlobal(0xFFFF8023, menu->choice);
            closeButtonGroup(menu->buttons);
            freeSubSprite(menu->sprite);
            menu->state = 0x2BC;
            return;
        case 0x2BC:
            wakeScriptThread((u8) menu->thread);
            menu->state = 0x12C;
            return;
        case 0x2710:
            setWindowRedrawRectWithSize(menu->window, menu->unk68, menu->unk6A - 0x18, 0, 3);
            menu->state++;
            return;
        case 0x2711:
            if (hasWindowFlag200(menu->window) != FALSE) {
                return;
            }
            closeWindow(menu->window);
            releaseSubGfxSlotsWithFile(2);
            releaseGfxSlot(menu->unk75);
            wakeScriptThread((u8) menu->thread);
            endTask(menu);
            CHOICE_MENU_TASK = 0;
            return;
    }
}
