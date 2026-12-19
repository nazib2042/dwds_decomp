#include "menus/save/save_menu.h"
#include "engine/bg/bg_load.h"
#include "engine/bg/bg_screen.h"
#include "engine/bg/bg_screen_task.h"
#include "engine/data.h"
#include "engine/libs.h"
#include "engine/palette/palette_buffers.h"
#include "engine/palette/palette_fade.h"
#include "engine/save/progress.h"
#include "engine/save/save_data.h"
#include "engine/sprite/sprite_create.h"
#include "engine/system/display.h"
#include "engine/system/system.h"
#include "engine/text/expand_text.h"
#include "engine/text/print_text.h"
#include "engine/text/text_args.h"
#include "engine/text/text_banks.h"
#include "engine/text/text_object.h"
#include "engine/text/window_text.h"
#include "engine/ui/buttons.h"
#include "menus/widgets/menu_displays.h"

/* The parts of data_021e0bf8 and data_021de5f8 that the save menu reads;
 * data.h still declares those globals as s32. */
struct Data021e0bf8View {
    /* 0x00 */ u8 unk0[0xD0];
    /* 0xD0 */ u16 unkD0;
};

struct Data021de5f8View {
    /* 0x000 */ u8 unk0[0xE34];
    /* 0xE34 */ u8 unkE34;
};

/* match depends on: save_data.h declares state as s16, but the save menu reads
 * and writes it as a zero-extended u16, and keeps its two sprites in unk2C. */
struct SaveMenuUnmapped {
    /* 0x00 */ u8 unk0[0x1C];
    /* 0x1C */ u16 state;
    /* 0x1E */ u8 unk1E[0xE];
    /* 0x2C */ u32 sprite0; /* createMainSprite's, at (16, 168) */
    /* 0x30 */ u8 unk30[4];
    /* 0x34 */ u32 sprite1; /* createMainSprite's, at (164, 176) */
};
#define SAVE_MENU_UNMAPPED(menu) ((struct SaveMenuUnmapped *) (menu))

/* Frees the save menu's pictures, buttons, backgrounds and message, then
 * clears both screens. */
void freeSaveMenu(struct SaveMenu *menu) {
    struct SaveMenuWork *work;
    void *block;

    stopSubPaletteEffectsButFades(menu->unk50);
    stopMainPaletteEffectsButFades(menu->unk54);
    freeSubSprites();
    freeMainSprites();
    if (menu->buttons != -1) {
        closeButtonGroup(menu->buttons);
        menu->buttons = -1;
    }
    freeSaveMenuBgs(menu);
    work = menu->work;
    if (work->message.width != 0 && work->message.height != 0) {
        freeWindowImage(&work->message);
        func_02030f18(&menu->work->message, 0, sizeof(struct TextWindow));
    }
    func_02062b28();
    block = menu->work;
    heapFree(block);
    block = menu->choice;
    heapFree(block);
    clearSaveMenuScreens();
}

/* Whether the save menu is closed. */
u8 isSaveMenuClosed(void) {
    u8 closed;

    if (SAVE_MENU == NULL) {
        closed = TRUE;
    } else {
        closed = FALSE;
    }
    return closed;
}

/* Runs the save menu's task: its state machine. It opens the menu, waits for
 * the Yes/No choice, saves, redraws and closes the menu. */
void runSaveMenu(void) {
    struct SaveMenu *menu;
    /* match depends on playTime being a function-wide local: copied before the
     * other fields, it gives the copy its register allocation. */
    s32 playTime;

    menu        = (struct SaveMenu *) getCurrentTask();
    menu->unk58 = runSaveWriter();
    if ((menu->unk58 == 0 || menu->unk58 == -1) && SAVE_MENU_UNMAPPED(menu)->state == 0x3F3) {
        func_0208786c();
        func_020878d4();
        func_020e2310(0, &PLAY_TIME, 8);
        PLAY_TIME.area                  = 0xFFFF;
        SAVE_MENU_UNMAPPED(menu)->state = 0x270F;
    }
    switch (SAVE_MENU_UNMAPPED(menu)->state) {
        case 0:
            func_02062b48();
            SAVE_MENU_UNMAPPED(menu)->sprite0 = createMainSprite(0x1F7, 0x10, 0xA8, 0xF, 0);
            SAVE_MENU_UNMAPPED(menu)->sprite1 = createMainSprite(0x229, 0xA4, 0xB0, 0xE, 0);
            func_02063564(menu);
            func_0206323c(menu);
            printPlayTime(menu);
            fadeInMainPalette(0, 0x100, 0, 0, 4);
            fadeInMainPalette(0x900, 0x100, 0, 0, 4);
            fadeInMainPalette(0xA00, 0x7FD, 0, 0, 4);
            fadeInSubPalette(0, 0x100, 0, 0, 4);
            fadeInSubPalette(0x900, 0x100, 0, 0, 4);
            fadeInSubPalette(0xA00, 0x7FD, 0, 0, 4);
            SAVE_MENU_UNMAPPED(menu)->state++;
            break;
        case 1:
            if (isMainPaletteEffectRunning(-1) != 1) {
                SAVE_MENU_UNMAPPED(menu)->state++;
            }
            break;
        case 2:
            createSaveChoiceButtons(menu);
            drawSaveChoiceFrame(menu);
            SAVE_MENU_UNMAPPED(menu)->state = 0xA;
            break;
        case 0xA:
            /* Waits for the Yes/No callback to change the state. */
            break;
        case 0x3F2:
            closeBackButton();
            func_0206267c();
            playTime       = SAVE->playTime;
            PLAY_TIME.area = ((struct Data021e0bf8View *) &data_021e0bf8)->unkD0;
            PLAY_TIME.rank = ((struct Data021de5f8View *) &data_021de5f8)->unkE34;
            PLAY_TIME.time = playTime;
            SAVE_MENU_UNMAPPED(menu)->state++;
            break;
        case 0x3F3:
            if (isSaveWriterIdle() != 0) {
                SAVE_MENU_UNMAPPED(menu)->state++;
            }
            break;
        case 0x3F4:
            func_0206323c(menu);
            printPlayTime(menu);
            func_02062908(menu, 2);
            SAVE_MENU_UNMAPPED(menu)->state++;
            break;
        case 0x3F5:
            if ((getPadPressed() & 1) != 0) {
                playSound(1);
                closeBackButton();
                SAVE_MENU_UNMAPPED(menu)->state = 0x2332;
                return;
            }
            if ((getPadPressed() & 2) != 0 || func_020419c0(0x10, 0xA8, 0x30, 0x10) != 0) {
                playSound(3);
                SAVE_MENU_UNMAPPED(menu)->state = 0x2332;
            }
            break;
        case 0x2332:
            SAVE_MENU_UNMAPPED(menu)->state = 0x384;
            break;
        case 0x270F:
            if (menu->unk58 == 0) {
                func_02087884();
                func_020878ec();
                func_02062908(menu, 3);
                SAVE_MENU_UNMAPPED(menu)->state++;
            } else if (menu->unk58 == -1) {
                func_0208786c();
                func_020878d4();
                func_02062908(menu, 5);
                SAVE_MENU_UNMAPPED(menu)->state = 0x2719;
            }
            break;
        case 0x2710:
            if ((getPadPressed() & 1) != 0) {
                playSound(1);
                closeBackButton();
                SAVE_MENU_UNMAPPED(menu)->state = 0x2332;
                return;
            }
            if ((getPadPressed() & 2) != 0 || func_020419c0(0x10, 0xA8, 0x30, 0x10) != 0) {
                playSound(3);
                SAVE_MENU_UNMAPPED(menu)->state = 0x2332;
            }
            break;
        case 0x2719:
            func_0208786c();
            func_020878d4();
            break;
        case 0x384:
            fadeOutMainPalette(0, 0x100, 0, 0, 4);
            fadeOutMainPalette(0x900, 0x100, 0, 0, 4);
            fadeOutMainPalette(0xA00, 0x7FD, 0, 0, 4);
            fadeOutSubPalette(0, 0x100, 0, 0, 4);
            fadeOutSubPalette(0x900, 0x100, 0, 0, 4);
            fadeOutSubPalette(0xA00, 0x7FD, 0, 0, 4);
            SAVE_MENU_UNMAPPED(menu)->state++;
            break;
        case 0x385:
            if (isMainPaletteEffectRunning(-1) != 1) {
                SAVE_MENU_UNMAPPED(menu)->state++;
            }
            break;
        case 0x386:
            freeSaveMenu(menu);
            SAVE_MENU_UNMAPPED(menu)->state++;
            break;
        case 0x387:
            endTask(menu);
            SAVE_MENU = NULL;
            break;
    }
}

/* Sets up the save menu's backgrounds, palette effects, message and background
 * offsets. */
void func_02063564(struct SaveMenu *menu) {
    func_02042a6c(&menu->work->bgs[0], 0xF, 0, 0);
    func_0204252c(&menu->work->bgs[0], 0, 0xE, 0, 0, 0, 0, 0x20, 0x20, 0x20, 0x20);
    menu->unk50 = func_02083e78(2, 0xE, 6, 1, 10000);
    menu->unk54 = func_02083ea8(0xE2, 0xE, 6, 1, 10000);
    func_02042918(&menu->work->bgs[2], 0x61, 1, 6, 0, 0, 0x20, 0, 0x20, 0x18, 0x40, 0x40);
    func_02042668(&menu->work->bgs[3], 0x5E, 2, 3, 3, 0x10, 1, 0xB, 0x1A, 4, 0x40, 0x20, (s32) (s16) (menu->chars[5] + 1));
    func_02042aa8(&menu->work->bgs[1], 4, 2, 2);
    if (PLAY_TIME.area == 0xFFFF) {
        func_02062908(menu, 0);
    } else {
        func_02062908(menu, 4);
    }
    setMainBgOffset(0, 0, 0);
    setMainBgOffset(1, 0, 0);
    setMainBgOffset(2, 0, 0);
    setMainBgOffset(3, 0, 0);
    setSubBgOffset(0, 0, 0);
    setSubBgOffset(1, 0, 0);
    setSubBgOffset(2, 0, 0);
    setSubBgOffset(3, 0, 0);
}

/* Draws the save menu's tamer information: the player name (or a placeholder
 * when there is no area), the rank and area texts and their message. */
void func_0206323c(struct SaveMenu *menu) {
    struct TextWindow window;
    u16 *text;
    void *format;

    func_020a5848();
    if (PLAY_TIME.area != 0xFFFF) {
        window.unk4   = 2;
        window.unkA   = menu->chars[1];
        window.font   = 2;
        window.width  = 5;
        window.height = 2;
        window.unk1C  = allocVramTransferData(0x140);
        window.unk20  = allocVramTransferData(0x14);
        window.flags  = 0;
        func_020a6b10(&window);
        func_020a5338(&window, &PLAYER_NAME, 0, 0x270F);
        func_020a5d1c(0x17, 7, &window);
        if (window.width != 0 && window.height != 0) {
            freeWindowImage(&window);
            CLEAR(&window, sizeof(window));
        }
        setTextArg(0, getTamerRankName(PLAY_TIME.rank));
        setTextArg(1, func_0209fc30(PLAY_TIME.area));
    } else {
        text    = (u16 *) allocVramTransferData(0x12);
        text[0] = text[1] = text[2] = text[3] = text[4] = 0x18;
        text[5]                                         = 0xFFFF;
        window.unk4                                     = 2;
        window.unkA                                     = menu->chars[1];
        window.font                                     = 2;
        window.width                                    = 5;
        window.height                                   = 2;
        window.unk1C                                    = allocVramTransferData(0x140);
        window.unk20                                    = allocVramTransferData(0x14);
        window.flags                                    = 0;
        func_020a6b10(&window);
        func_020a5338(&window, text, 0, 0x270F);
        func_020a5d1c(0x17, 7, &window);
        if (window.width != 0 && window.height != 0) {
            freeWindowImage(&window);
            CLEAR(&window, sizeof(window));
        }
        text[0] = text[1] = text[2] = text[3] = text[4] = text[5] = text[6] = text[7] = 0x18;
        text[8]                                                                       = 0xFFFF;
        setTextArg(0, text);
        setTextArg(1, text);
    }
    format        = func_0209cd08(0x4A);
    format        = func_0209e344(format);
    window.unk4   = 2;
    window.unkA   = menu->chars[2];
    window.font   = 2;
    window.width  = 0x13;
    window.height = 6;
    window.unk1C  = allocVramTransferData(0xE40);
    window.unk20  = allocVramTransferData(0xE4);
    window.flags  = 0;
    func_020a6b10(&window);
    func_020a5338(&window, format, 0, 0x270F);
    func_020a5d1c(0xA, 0xA, &window);
    if (window.width != 0 && window.height != 0) {
        freeWindowImage(&window);
        CLEAR(&window, sizeof(window));
    }
    func_020a5830();
}

/* The play time, PLAY_TIME, in ticks of 1/64 s; also as hours, minutes
 * and seconds into any of the three that is not NULL. */
s32 getPlayTime(s32 *hours, s32 *minutes, s32 *seconds) {
    s32 time = PLAY_TIME.time;

    if (seconds != NULL) {
        *seconds = time % (60 * PLAY_TIME_TICKS) / PLAY_TIME_TICKS;
    }
    if (minutes != NULL) {
        *minutes = time % (60 * 60 * PLAY_TIME_TICKS) / (60 * PLAY_TIME_TICKS);
    }
    if (hours != NULL) {
        *hours = time / (60 * 60 * PLAY_TIME_TICKS);
    }
    return time;
}

/* Prints the play time on the save menu when it has changed. */
void printPlayTime(struct SaveMenu *menu) {
    s32 hours;
    s32 minutes;
    s32 seconds;
    struct TextWindow window;
    u16 *buf;
    void *text;

    getPlayTime(&hours, &minutes, &seconds);
    if (menu->hours == hours && menu->minutes == minutes && menu->seconds == seconds) {
        return;
    }
    menu->hours   = hours;
    menu->minutes = minutes;
    menu->seconds = seconds;
    func_020a5848();
    buf = (u16 *) allocVramTransferData(6);
    formatNumber(hours, 2, buf, 1);
    setTextArg(0, buf);
    buf = (u16 *) allocVramTransferData(6);
    formatNumber(minutes, 2, buf, 1);
    setTextArg(1, buf);
    buf = (u16 *) allocVramTransferData(6);
    formatNumber(seconds, 2, buf, 1);
    setTextArg(2, buf);
    text          = func_0209cd08(0x4B);
    text          = func_0209e344(text);
    window.unk4   = 2;
    window.unkA   = menu->chars[3];
    window.width  = 8;
    window.font   = 2;
    window.height = 2;
    window.unk1C  = allocVramTransferData(0x200);
    window.unk20  = allocVramTransferData(0x20);
    window.flags  = 2;
    func_020a6b10(&window);
    func_020a5338(&window, text, 0, 0x270F);
    func_020a5d1c(0x15, 0xE, &window);
    if (window.width != 0 && window.height != 0) {
        freeWindowImage(&window);
        CLEAR(&window, sizeof(window));
    }
    func_020a5830();
}

/* Draws the Yes/No window's frame with the cursor on Yes or on No. */
void drawSaveChoiceFrame(struct SaveMenu *menu) {
    if (*menu->choice == 0) {
        func_020422ac(&menu->work->bgs[3], 2, 3, 3, 0x10, 1, 0xB, 0x1A, 4, 0x40, 0x20, (s32) (s16) (menu->chars[5] + 1));
        return;
    }
    func_020422ac(&menu->work->bgs[3], 2, 3, 3, 0x10, 1, 0x10, 0x1A, 4, 0x40, 0x20, (s32) (s16) (menu->chars[5] + 1));
}
