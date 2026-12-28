#include "farm/event_script.h"
#include "engine/bg/bg_layers.h"
#include "engine/data.h"
#include "engine/digimon/game_data.h"
#include "engine/script/cmd_core.h"
#include "engine/script/interpreter.h"
#include "engine/sprite/sprite.h"
#include "engine/sprite/sprite_create.h"
#include "engine/system/system.h"
#include "engine/text/text_banks.h"
#include "engine/text/window_text.h"
#include "engine/ui/buttons.h"
#include "engine/window/window.h"
#include "farm/data.h"
#include "farm/events.h"
#include "farm/farm_screen.h"
#include "farm/farm_task.h"
#include "farm/goods_placing.h"
#include "field/actors/actor_walk.h"
#include "nitro/pad.h"

/* Starts script 0x1B5 with its first two variables set to x and y. */
void startEventScript1B5(s16 x, s16 y) {
    s32 thread = startEventScript(0x1B5);

    setScriptThreadVar(thread, 0, x);
    setScriptThreadVar(thread, 1, y);
    setScriptThreadVar(thread, 2, 10);
    setScriptThreadVar(thread, 3, 0);
    setScriptThreadVar(thread, 4, 60);
    setScriptThreadVar(thread, 5, 540);
}

/* Shows value as script 0x1B3's number at x and y: a script for each digit
 * and one for its sign at the left. */
void drawScriptNumber(s16 value, s16 x, s16 y) {
    /* match depends on the declaration order: it gives the original's
     * register allocation. */
    s16 shown;
    s32 digits;
    s32 count;
    s32 xOffset;
    s32 delay;
    s32 width;
    s32 lastDelay;
    s32 thread;
    s32 digit;

    if (value < 0) {
        shown = -value;
    } else {
        shown = value;
    }
    if (value > 9999) {
        shown = 9999;
    }
    if (shown > 999) {
        digits = 4;
    } else if (shown > 99) {
        digits = 3;
    } else if (shown > 9) {
        digits = 2;
    } else {
        digits = 1;
    }
    width   = (digits + 1) * 11 / 2;
    count   = 0;
    xOffset = 0;
    delay   = 0;
    while (1) {
        thread = startEventScript(0x1b3);
        setScriptThreadVar(thread, 0, x - xOffset + width);
        setScriptThreadVar(thread, 1, y);
        digit = shown % 10;
        setScriptThreadVar(thread, 2, digit);
        setScriptThreadVar(thread, 3, delay);
        setScriptThreadVar(thread, 4, 60 - delay);
        setScriptThreadVar(thread, 5, 0x11c);
        shown /= 10;
        if (shown == 0) {
            break;
        }
        xOffset += 11;
        delay += 10;
        count++;
    }
    thread = startEventScript(0x1b3);
    setScriptThreadVar(thread, 0, x - (count + 1) * 11 + width);
    setScriptThreadVar(thread, 1, y);
    if (value < 0) {
        setScriptThreadVar(thread, 2, 11);
    } else {
        setScriptThreadVar(thread, 2, 10);
    }
    lastDelay = (count + 1) * 10;
    setScriptThreadVar(thread, 3, lastDelay);
    setScriptThreadVar(thread, 4, 60 - lastDelay);
    setScriptThreadVar(thread, 5, 0x11c);
}

/* The event menu's button callback: picks the farm's digimon for the event
 * into data_021e5ca8, the one picked on the farm map with A or the one
 * touched, if the event's unk0 keeps its unk72 within 100; 9999 cancels. */
void onFarmEventDigimonButton(s16 touched, s16 selected, struct ButtonGroup *group) {
    struct FarmTask *task;
    struct Task02290df8 *menu;
    struct FarmEventData *event;
    struct Digimon *digimon;
    u16 pressed;

    task    = findTask(FARM_TASK_ID);
    pressed = getPadPressed();
    if (pressed & PAD_BUTTON_B) {
        playSound(3);
        data_021e5ca8 = 9999;
    } else if ((pressed & PAD_BUTTON_A) && task->picked != -1) {
        menu    = findTask(data_021e5cb4);
        event   = (struct FarmEventData *) &FARM_EVENTS[menu->event];
        digimon = getDigimon(data_ov005_022a1d9c[task->picked]);
        if (event->unk0 + digimon->unk72 <= 100) {
            playSound(1);
            data_021e5ca8 = task->picked;
        } else {
            playSound(4);
        }
    } else if (takeButtonGroupTap(data_021e5cac) == 1) {
        if (touched == 0) {
            data_021e5ca8 = 9999;
        } else if (touched < 9) {
            menu    = findTask(data_021e5cb4);
            event   = (struct FarmEventData *) &FARM_EVENTS[menu->event];
            digimon = getDigimon(data_ov005_022a1d9c[touched - 1]);
            if (event->unk0 + digimon->unk72 <= 100) {
                data_021e5ca8 = touched - 1;
            } else {
                playSound(4);
            }
        }
    }
    if (touched == -1) {
        handleFarmScreenInput(task, 0x100);
    }
    if (data_021e5ca8 == -1) {
        return;
    }
    if (task->picked == -1) {
        return;
    }
    resumeSubActorWander(FARM_DIGIMON_ACTORS[task->picked]);
    task->picked = -1;
}

/* The event list's button callback: scrolls it and picks its event into
 * data_021e5ca8 (9999 cancels), recreating the rows' sprites and the arrows
 * and drawing the cursor's row and event's info when either changes. */
void onFarmEventListButton(s16 touched, s16 selected, struct ButtonGroup *group) {
    /* match depends on the declaration order and the order of the sum in the
     * down check: they give the original's registers and add. */
    s16 oldCursor;
    s16 oldScroll;
    s16 changed;
    s32 i;
    struct Task02290df8 *task;
    u16 pressed;
    u16 repeat;

    findTask(FARM_TASK_ID);
    task      = findTask(data_021e5cb4);
    pressed   = getPadPressed();
    repeat    = getPadRepeat();
    oldScroll = task->scroll;
    oldCursor = task->cursor;
    changed   = 0;
    if (pressed & PAD_BUTTON_B) {
        playSound(3);
        data_021e5ca8 = 9999;
    } else if ((pressed & PAD_BUTTON_A) || takeButtonGroupTap(data_021e5cac) == 1) {
        playSound(1);
        if (!(pressed & PAD_BUTTON_A)) {
            selected = touched;
        }
        switch (selected) {
            case 0:
                data_021e5ca8 = 9999;
                break;
            case 1:
                if (task->scroll > 0) {
                    changed = -1;
                }
                break;
            case 2:
                if (task->scroll + 4 < task->count) {
                    changed++;
                }
                break;
            case 3:
            case 4:
            case 5:
            case 6:
                data_021e5ca8 = task->entries[task->scroll + (selected - 3)];
                break;
        }
    } else if (repeat & PAD_KEY_UP) {
        if (task->cursor == 0 && task->scroll > 0) {
            changed--;
        } else if (task->cursor > 0) {
            task->cursor--;
        }
    } else if (repeat & PAD_KEY_DOWN) {
        if (task->cursor == 3 && task->scroll < task->count - 4) {
            changed++;
        } else if (task->cursor < 3) {
            if (task->cursor + task->scroll < task->count - 1) {
                task->cursor++;
            }
        }
    } else {
        task->cursor = selected - 3;
    }
    if (changed != 0) {
        task->scroll += changed;
        for (i = 0; i < 4; i++) {
            freeSubSprite(task->sprites[i]);
            task->sprites[i] =
                createSubSprite((u16) (task->entries[task->scroll + i] + 0x18F), 0xE8, (s16) (0x34 + i * 0x20), (u16) i, 0);
            setGroupButtonSprite(task->buttons[i + 3], task->sprites[i], data_021e5cac);
        }
    }
    if (task->scroll > 0) {
        setSubSpritePos(task->upSprite, 0xF0, 0x10);
    } else {
        setSubSpritePos(task->upSprite, 0xF0, 0x3F8);
    }
    if (task->scroll + 4 < task->count) {
        setSubSpritePos(task->downSprite, 0xF0, 0xA8);
    } else {
        setSubSpritePos(task->downSprite, 0xF0, 0x490);
    }
    if (oldScroll != task->scroll) {
        playSound(0);
    }
    if (oldScroll == task->scroll && oldCursor == task->cursor) {
        return;
    }
    drawEventListCursorRow(task->window, task->entries[task->scroll + task->cursor], task->cursor, task->cursorSprite);
    drawFarmEventInfo(task->entries[task->scroll + task->cursor]);
}

/* Puts a menu's cursor on row: the window beside the row, showing the entry's
 * text of data_0211809c, and the cursor's sprite. */
void drawEventListCursorRow(u8 window, s16 text, s16 row, s16 sprite) {
    s32 y = row * 32 + 0x30;

    setWindowRedrawRect(window, 0x13, y / 8);
    drawWindowText(window, 0, 0, 8, 2, getFarmEventName(text), 0, 2, 0x80);
    setSubSpritePos(sprite, 0xE8, y);
}
