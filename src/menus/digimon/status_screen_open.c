#include "menus/digimon/status_screen_open.h"
#include "battle/characters/chr.h"
#include "battle/characters/chr_system.h"
#include "engine/bg/bg_layers.h"
#include "engine/data.h"
#include "engine/input/touch.h"
#include "engine/libs.h"
#include "engine/palette/palette_fade.h"
#include "engine/sprite/sprite.h"
#include "engine/sprite/sprite_create.h"
#include "engine/system/display.h"
#include "engine/system/display_modes.h"
#include "engine/system/system.h"
#include "engine/text/print_text.h"
#include "engine/text/text_args.h"
#include "engine/text/text_banks.h"
#include "engine/text/text_object.h"
#include "engine/text/window_text.h"
#include "engine/ui/buttons.h"
#include "engine/ui/digimon_list.h"
#include "engine/window/message_box.h"
#include "engine/window/window.h"
#include "engine/window/window_draw.h"
#include "menus/digimon/data.h"
#include "menus/digimon/learn_trait_menu.h"
#include "menus/digimon/learn_trait_menu_open.h"
#include "menus/digimon/status_screen.h"
#include "menus/digimon/status_screen_pages.h"
#include "menus/widgets/menu_displays.h"
#include "menus/widgets/skill_displays.h"
#include "menus/widgets/window_anim.h"
#include "nitro/pad.h"
#include "title/title_menu.h"

/* The trait learning menu's buttons' callback: moves the list's cursor to
 * the button and shows the trait it would replace. */
void func_ov006_0228e6c4(s16 touched, s16 cursor, struct ButtonGroup *group) {
    /* match depends on the declaration order: it gives the original's
     * registers. */
    s32 taskId;
    s32 changed;
    struct LearnTraitMenu *menu = LEARN_TRAIT_MENU;

    taskId  = getTaskId(group);
    changed = 0;
    getTouchX();
    getTouchY();
    if (touched != -1) {
        if (menu->list->cursor != touched) {
            menu->list->cursor = touched;
            changed            = 1;
        }
    }
    if (changed == 1) {
        func_020846bc(0x37, 5, 0);
        func_020846bc((s16) (menu->list->cursor + 0x37), 1, 8);
        switch (menu->list->cursor) {
            case 0:
                func_02053868(0, menu->digimon->abilities[0], menu->digimon->unk2C[0]);
                break;
            case 1:
                func_02053868(0, menu->digimon->abilities[1], menu->digimon->unk2C[1]);
                break;
            case 2:
                func_02053868(0, menu->digimon->abilities[2], menu->digimon->unk2C[2]);
                break;
            case 3:
                func_02053868(0, menu->digimon->abilities[3], menu->digimon->unk2C[3]);
                break;
            case 4:
                func_02053868(0, menu->id, -1);
                break;
        }
    }
    if ((getPadPressed() & PAD_BUTTON_A) != 0 || takeButtonGroupTap(taskId) != 0) {
        switch (menu->list->cursor) {
            case 0:
                if (menu->digimon->abilities[0] != -1) {
                    func_ov006_0228e9bc(menu);
                    menu->state = 0x44C;
                    closeBackButton();
                }
                break;
            case 1:
                if (menu->digimon->abilities[1] != -1) {
                    func_ov006_0228e9bc(menu);
                    menu->state = 0x44C;
                    closeBackButton();
                }
                break;
            case 2:
                if (menu->digimon->abilities[2] != -1) {
                    func_ov006_0228e9bc(menu);
                    menu->state = 0x44C;
                    closeBackButton();
                }
                break;
            case 3:
                if (menu->digimon->abilities[3] != -1) {
                    func_ov006_0228e9bc(menu);
                    menu->state = 0x44C;
                    closeBackButton();
                }
                break;
            case 4:
                break;
        }
    }
}

/* Asks FARM_TEXTS's 0x74, "Unable to learn more traits. Delete a
 * trait?". */
void func_ov006_0228e690(void) {
    openFarmMessage(0x74, 1, 8, 0xB, 0xD, 4);
}

/* Asks 0x75, "Unable to learn <trait>. Is this OK?", of the trait offered. */
void func_ov006_0228e648(struct LearnTraitMenu *menu) {
    setTextArg(0, getAbilityName(menu->id));
    openFarmMessage(0x75, 1, 8, 0xB, 0xD, 4);
}

/* Asks 0x76, "Delete <slot's trait> and learn <trait>?", of the slot the
 * cursor is on. */
void func_ov006_0228e5d8(struct LearnTraitMenu *menu) {
    setTextArg(0, getAbilityName(menu->id));
    setTextArg(1, getAbilityName(menu->digimon->abilities[menu->list->cursor]));
    openFarmMessage(0x76, 1, 8, 0xB, 0xD, 4);
}

/* Asks 0x77, "Cancel learning <trait>?". */
void func_ov006_0228e590(struct LearnTraitMenu *menu) {
    setTextArg(0, getAbilityName(menu->id));
    openFarmMessage(0x77, 1, 8, 0xB, 0xD, 4);
}

/* Once the message window has an answer, closes it and goes on to the state
 * for the first choice or for the second. */
void func_ov006_0228e550(struct LearnTraitMenu *menu, s16 state0, s16 state1) {
    switch (func_020ac6b8()) {
        case 0:
            func_020ac6f8();
            menu->state = state0;
            break;
        case 1:
            func_020ac6f8();
            menu->state = state1;
            break;
    }
}

/* Clears the ability display's area of a window and, for a valid ability,
 * draws its name as text at x, y on the window's background, using tiles as
 * its tile base. */
void func_ov006_0228e418(struct TextWindow *text, s16 ability, u8 window, s16 x, s16 y, u16 tiles, u16 bg, u16 flags) {
    void *name;

    if (text->width != 0 && text->height != 0) {
        freeWindowImage(text);
        func_02030f18(text, 0, sizeof(struct TextWindow));
    }
    getWindow(window);
    func_020a8a98(window, x, y, 8, 2, 0);
    if (ability == -1) {
        redrawWindow(window);
    }
    if (ability == -1) {
        name = NULL;
    } else {
        name = getAbilityName(ability);
    }
    if (name == NULL) {
        return;
    }
    func_020a5848();
    text->unk4   = bg;
    text->unkA   = tiles + 1;
    text->font   = 2;
    text->width  = 8;
    text->height = 2;
    text->unk1C  = allocVramTransferData(0x200);
    text->unk20  = allocVramTransferData(0x20);
    text->flags  = flags;
    func_020a6b10(text);
    func_020a5338(text, name, 0, 0x270F);
    func_020a5bbc(text, x, y, window);
    func_020a5830();
}

/* Frees the status screen's text windows, displays, sprites, backgrounds and
 * windows. */
void func_ov006_0228e290(struct StatusScreen *screen) {
    func_ov006_0228caf4();
    func_ov006_0228ca14();
    if (screen->work->text[0].width != 0 && screen->work->text[0].height != 0) {
        freeWindowImage(&screen->work->text[0]);
        func_02030f18(&screen->work->text[0], 0, sizeof(struct TextWindow));
    }
    if (screen->work->text[1].width != 0 && screen->work->text[1].height != 0) {
        freeWindowImage(&screen->work->text[1]);
        func_02030f18(&screen->work->text[1], 0, sizeof(struct TextWindow));
    }
    unloadStatusScreenFonts();
    func_ov006_0228c308(screen);
    freeMainSprites();
    freeSubSprites();
    removeAllMainBattleChrs();
    removeAllSubBattleChrs();
    endBattleChrs();
    freeStatusScreenBgs(screen);
    func_ov006_0228cd80();
    if (screen->windows[0] != 0xFF) {
        closeWindow(screen->windows[0]);
        screen->windows[0] = 0xFF;
    }
    if (screen->windows[1] != 0xFF) {
        closeWindow(screen->windows[1]);
        screen->windows[1] = 0xFF;
    }
    if (screen->windows[2] != 0xFF) {
        closeWindow(screen->windows[2]);
        screen->windows[2] = 0xFF;
    }
    if (screen->windows[3] != 0xFF) {
        closeWindow(screen->windows[3]);
        screen->windows[3] = 0xFF;
    }
    if (screen->windows[4] != 0xFF) {
        closeWindow(screen->windows[4]);
        screen->windows[4] = 0xFF;
    }
    if (screen->windows[5] != 0xFF) {
        closeWindow(screen->windows[5]);
        screen->windows[5] = 0xFF;
    }
    if (screen->windows[6] != 0xFF) {
        closeWindow(screen->windows[6]);
        screen->windows[6] = 0xFF;
    }
    if (screen->windows[7] != 0xFF) {
        closeWindow(screen->windows[7]);
        screen->windows[7] = 0xFF;
    }
    if (screen->windows[8] != 0xFF) {
        closeWindow(screen->windows[8]);
        screen->windows[8] = 0xFF;
    }
    unloadMainWindowFrame();
    unloadSubWindowFrame();
}

/* Opens the status screen of a species and sets up its windows and sprites. */
void openStatusScreen(s32 species) {
    struct StatusScreen *screen;

    func_020a3454(9);
    initSubBattleChrs(0);
    screen                = createTask(tickStatusScreen, 0x11A);
    STATUS_SCREEN_TASK_ID = getTaskId(screen);
    STATUS_SCREEN         = screen;
    screen->task.onEnd    = onStatusScreenEnd;
    screen->work          = heapAlloc(0x1D0, 4);
    func_02030f18(screen->work, 0, 0x1D0);
    screen->species    = species;
    screen->state      = 0;
    screen->flags      = 0;
    screen->windows[0] = 0xFF;
    screen->windows[2] = 0xFF;
    screen->windows[1] = 0xFF;
    screen->windows[3] = 0xFF;
    screen->windows[5] = 0xFF;
    screen->windows[4] = 0xFF;
    screen->windows[6] = 0xFF;
    screen->windows[7] = 0xFF;
    screen->windows[8] = 0xFF;
    screen->buttons    = -1;
    screen->unk4C      = 0;
    loadStatusScreenBgs();
    func_ov006_0228ce30(screen);
    func_020aa340(2, 1);
    func_020aa308(2, 1);
    loadStatusScreenFonts();
    /* match depends on calling the frame loads as void: their prototypes'
     * s32 return gives the last sprite call's stack argument a callee-saved
     * register instead of r0. */
    ((void (*)(s8, s32)) loadMainWindowFrameInSlot)(1, 2);
    ((void (*)(s8, s32)) loadSubWindowFrameInSlot)(0, 2);
    screen->windows[0] = createMenuWindow(0xA, 1, 0, 0);
    screen->unk24      = createSubSprite(0x3A9, 0, 0, 0xF, 0);
    screen->unk20      = createMainSprite(0x1F7, 0x10, 0xA8, 0xF, 0);
    screen->unk28      = createMainSprite(0x222, 0xA4, 0xB0, 0xF, 0);
}

/* The status screen's onEnd: frees its work and forgets its task. */
void onStatusScreenEnd(void) {
    struct StatusScreen *screen = (struct StatusScreen *) getCurrentTask();

    heapFree(screen->work);
    STATUS_SCREEN_TASK_ID = -1;
    STATUS_SCREEN         = NULL;
}

/* Whether the status screen has closed. */
u8 isStatusScreenClosed(void) {
    return STATUS_SCREEN == NULL;
}
