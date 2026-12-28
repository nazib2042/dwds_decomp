#include "title/title_menu.h"
#include "engine/bg/bg_layers.h"
#include "engine/bg/bg_screen.h"
#include "engine/data.h"
#include "engine/libs.h"
#include "engine/palette/palette_buffers.h"
#include "engine/palette/palette_fade.h"
#include "engine/palette/palette_upload.h"
#include "engine/save/game_state.h"
#include "engine/save/save_data.h"
#include "engine/script/cmd_core.h"
#include "engine/script/interpreter.h"
#include "engine/system/display.h"
#include "engine/system/system.h"
#include "engine/text/font.h"
#include "engine/text/print_text.h"
#include "engine/text/text_banks.h"
#include "engine/text/window_text.h"
#include "engine/ui/buttons.h"
#include "engine/ui/gauge.h"
#include "engine/window/choice_dialog.h"
#include "engine/window/dialogue_window.h"
#include "engine/window/message_box.h"
#include "engine/window/window.h"
#include "engine/window/window_draw.h"
#include "farm/farm_groups.h"
#include "field/actors/actor_create_sub.h"
#include "field/actors/actor_facing.h"
#include "field/actors/actor_files.h"
#include "field/actors/actor_tasks.h"
#include "nitro/pad.h"

#define REG_DB_BLDCNT 0x04001050 /* the sub screen's blending */

#define UI_FLAG_TITLE_MENU 3
#define FLAG_UNK400 0x400 /* set when the title menu closes */
#define CHOICE_NONE -1
#define CHOICE_CANCELLED 99
#define PALETTES_TITLE 0xA00 /* the palettes of the title menu's choices */
#define PALETTE_COLORS 0x10
#define BRIGHTNESS_DARK -0xF
#define SPRITE_OFF_SCREEN 999 /* x and y that put a sprite off screen */
#define SE_CHOOSE 1 /* playSound's sounds */
#define SE_CANCEL 3

/* The title menu's task: sets up its window and page, runs the page's touch
 * buttons, starts a new game or the name entry, and fades out and closes.
 * match depends on calling testDigimonListWindowTap without its header: that header
 * declares it void, but the original tests the isRectTapped result it leaves
 * in r0. */
void runTitleMenu(void) {
    struct TitleMenu *menu;
    struct Window *window;
    struct WindowParams params;
    struct Actor *actor;

    menu = (struct TitleMenu *) getCurrentTask();
    if (menu->wait != 0) {
        menu->wait--;
        return;
    }
    switch (menu->state) {
        case 0:
            startSubActorTask();
            setSubWindowBackgrounds(0, 1);
            menu->buttons = 0;
            menu->window  = 0xFF;
            menu->unk40   = getScriptGlobal(SCRIPT_GLOBAL(27));
            if (getGameFlag(0x407) != 0) {
                menu->unk28 = 1;
            } else {
                menu->unk28 = 0;
            }
            menu->unk29 = 0;
            menu->unk2A = 0;
            loadSubFontEntry(0, -1, 0xF);
            menu->gfxSlot   = loadSubFontFileSlot(0xA7, -1, 0xB);
            params.flags    = 1;
            params.x        = 0;
            params.y        = 0x2D;
            params.gfxSlot  = menu->gfxSlot;
            params.unk8     = 0;
            params.unkA     = 0;
            params.width    = 0x20;
            params.height   = 0xA;
            params.unk10    = 0;
            params.unk12    = 0;
            params.unk14    = 0xC0;
            params.unk16    = 0xFFFF;
            params.unk18    = 0xFFFF;
            params.callback = NULL;
            menu->window    = createWindow(&params);
            setWindowRedrawRectWithSize(menu->window, 0, 0xD, 0, 2);
            shiftSubPalette(0, 0x90, BRIGHTNESS_DARK);
            markSubPalettesDirty();
            menu->state++;
            break;
        case 1:
            if (hasWindowFlag200(menu->window) != 0) {
                return;
            }
            createWindowSprite(0x42E, SPRITE_OFF_SCREEN, SPRITE_OFF_SCREEN, 0, 0, 0x40, 1, 0, menu->window, 0);
            createWindowSprite(0x3F5, SPRITE_OFF_SCREEN, SPRITE_OFF_SCREEN, 1, 0, 0x3F, 1, 0, menu->window, 1);
            createWindowSprite(0x21A, SPRITE_OFF_SCREEN, SPRITE_OFF_SCREEN, 2, 0, 0x3F, 1, 0, menu->window, 2);
            menu->state = 0x1F4;
            break;
        case 0x1F4:
            fillWindowMap24(menu->window, -1, -1, -1, -1, 0xFFFF);
            window = getWindow(menu->window);
            drawWindowText(menu->window, 6, 1, 0x14, 8, getTableString(data_0211738c, 0x11), 0, 0, 4);
            menu->buttons = createButtonGroup(0, menu->unk28, handleTitleMenuThreeChoicePage);
            menu->buttonIds[0] =
                addRectButton((s16) (window->x * 8 + 0x30), (s16) (window->y * 8 + 8), 0xA0, 0x10, 0, menu->buttons);
            menu->buttonIds[1] =
                addRectButton((s16) (window->x * 8 + 0x30), (s16) (window->y * 8 + 0x18), 0xA0, 0x10, 0, menu->buttons);
            menu->buttonIds[2] =
                addRectButton((s16) (window->x * 8 + 0x30), (s16) (window->y * 8 + 0x28), 0xA0, 0x10, 0, menu->buttons);
            menu->buttonIds[3] =
                addRectButton((s16) (window->x * 8 + 0x30), (s16) (window->y * 8 + 0x38), 0xA0, 0x10, 0, menu->buttons);
            setWindowSpritePosition(menu->window, 0, (s16) (window->x * 8 + 0x80), (s16) (window->y * 8 + 0x28));
            setWindowSpriteAnim(menu->window, 0, (s16) (menu->unk28 + 3));
            menu->choice = CHOICE_NONE;
            menu->shown  = CHOICE_NONE;
            menu->unk3C  = 0;
            menu->state++;
            break;
        case 0x1F5:
            if (menu->choice < 0) {
                return;
            }
            closeButtonGroup(menu->buttons);
            menu->wait = 0x10;
            switch (menu->choice) {
                case 0:
                    playSound(SE_CHOOSE);
                    if (menu->unk40 != 0) {
                        menu->state = 0x44C;
                    } else {
                        menu->state = 0x258;
                    }
                    break;
                case 1:
                    playSound(SE_CHOOSE);
                    if (menu->unk40 != 0) {
                        menu->state = 0x2BC;
                    } else {
                        menu->unk28 = 1;
                        menu->unk3E = 0x1F4;
                        menu->unk44 = getTableString(data_0211738c, 0x16);
                        menu->state = 0x4B0;
                    }
                    break;
                case 2:
                    playSound(SE_CHOOSE);
                    menu->unk29 = 0;
                    menu->state = 0x320;
                    break;
                case 3:
                    playSound(SE_CANCEL);
                    shiftSubPalette(0, 0x90, 0);
                    markSubPalettesDirty();
                    setScriptGlobal(SCRIPT_GLOBAL(29), -1);
                    menu->state = 0x2710;
                    break;
            }
            break;
        case 0x258:
            fillWindowMap24(menu->window, -1, -1, -1, -1, 0xFFFF);
            drawWindowText(menu->window, 6, 1, 0x14, 8, getTableString(data_0211738c, 0x15), 0, 0, 4);
            menu->sprites[0]   = createSubActorInFreeSlot(0, 0x4C, 0xA2, 0);
            menu->sprites[1]   = createSubActorInFreeSlot(1, 0x84, 0xA2, 1);
            menu->buttons      = createButtonGroup(0, 0, handleTitleMenuFirstPage);
            menu->buttonIds[0] = addObjectButton((s16) menu->sprites[0], 0, menu->buttons);
            menu->buttonIds[1] = addObjectButton((s16) menu->sprites[1], 0, menu->buttons);
            actor              = getSubActor(menu->sprites[0]);
            actor->unk80       = 1;
            actor->unk82       = 0x40;
            actor              = getSubActor(menu->sprites[1]);
            actor->unk80       = 1;
            actor->unk82       = 0x40;
            menu->choice       = CHOICE_NONE;
            menu->shown        = 1;
            menu->state++;
            break;
        case 0x259:
            if (menu->choice < 0) {
                return;
            }
            closeButtonGroup(menu->buttons);
            endSubActor(menu->sprites[0]);
            endSubActor(menu->sprites[1]);
            if (menu->choice == CHOICE_CANCELLED) {
                menu->state = 0x1F4;
                menu->unk28 = 0;
                return;
            }
            initNewGame();
            setFlag68(menu->choice);
            closeWindow(menu->window);
            menu->window = 0xFF;
            menu->state++;
            break;
        case 0x25A:
            setNameEntry(0, 1, 5, &PLAYER_NAME);
            setNameEntryFlag();
            setNameEntryValues(9, 0);
            startNameEntryScriptTask();
            menu->state++;
            break;
        case 0x25B:
            if (isNameEntryArg2Two() == 0) {
                return;
            }
            setScriptGlobal(SCRIPT_GLOBAL(29), 0);
            menu->wait  = 0x10;
            menu->state = 0x2710;
            break;
        case 0x2BC:
            setScriptGlobal(SCRIPT_GLOBAL(29), 1);
            menu->state = 0x2710;
            break;
        case 0x320:
            fillWindowMap24(menu->window, -1, -1, -1, -1, 0xFFFF);
            window = getWindow(menu->window);
            drawWindowText(menu->window, 7, 1, 0x16, 8, getTableString(data_0211738c, 0x12), 0, 0, 4);
            menu->buttons = createButtonGroup(0, menu->unk29, handleTitleMenuThreeChoicePage);
            menu->buttonIds[0] =
                addRectButton((s16) (window->x * 8 + 0x30), (s16) (window->y * 8 + 8), 0xA0, 0x10, 0, menu->buttons);
            menu->buttonIds[1] =
                addRectButton((s16) (window->x * 8 + 0x30), (s16) (window->y * 8 + 0x18), 0xA0, 0x10, 0, menu->buttons);
            menu->buttonIds[2] =
                addRectButton((s16) (window->x * 8 + 0x30), (s16) (window->y * 8 + 0x28), 0xA0, 0x10, 0, menu->buttons);
            menu->buttonIds[3] =
                addRectButton((s16) (window->x * 8 + 0x30), (s16) (window->y * 8 + 0x38), 0xA0, 0x10, 0, menu->buttons);
            setWindowSpritePosition(menu->window, 0, (s16) (window->x * 8 + 0x80), (s16) (window->y * 8 + 0x28));
            setWindowSpriteAnim(menu->window, 0, (s16) (menu->unk29 + 3));
            setWindowSpritePosition(menu->window, 1, (s16) (window->x * 8 + 0x2A), (s16) ((window->y + 1) * 8));
            menu->choice = CHOICE_NONE;
            menu->shown  = CHOICE_NONE;
            menu->unk3C  = 1;
            menu->state++;
            break;
        case 0x321:
            if (menu->choice < 0) {
                return;
            }
            closeButtonGroup(menu->buttons);
            setWindowSpritePosition(menu->window, 1, SPRITE_OFF_SCREEN, SPRITE_OFF_SCREEN);
            switch (menu->choice) {
                case 0:
                    playSound(SE_CHOOSE);
                    setScriptGlobal(SCRIPT_GLOBAL(29), 100);
                    menu->state = 0x2710;
                    break;
                case 1:
                    playSound(SE_CHOOSE);
                    menu->state = 0x384;
                    break;
                case 2:
                    if (menu->unk40 != 0) {
                        if (countWifiFriends() < 16) {
                            menu->state = 0x3E8;
                            break;
                        }
                        menu->unk29 = 2;
                        menu->unk3E = 0x320;
                        menu->unk44 = getFarmText(0xF6);
                        menu->state = 0x4B0;
                    } else {
                        menu->unk29 = 2;
                        menu->unk3E = 0x320;
                        menu->unk44 = getTableString(data_0211738c, 0x16);
                        menu->state = 0x4B0;
                    }
                    break;
                case 3:
                    playSound(SE_CANCEL);
                    menu->unk28 = 2;
                    menu->state = 0x1F4;
                    break;
            }
            menu->wait = 2;
            break;
        case 0x384:
            fillWindowMap24(menu->window, -1, -1, -1, -1, 0xFFFF);
            window = getWindow(menu->window);
            drawWindowText(menu->window, 6, 2, 0x14, 6, getTableString(data_0211738c, 0x13), 0, 0, 4);
            menu->buttons = createButtonGroup(0, 0, handleTitleMenuTwoChoicePage);
            menu->buttonIds[0] =
                addRectButton((s16) (window->x * 8 + 0x30), (s16) (window->y * 8 + 0x10), 0xA0, 0x10, 0, menu->buttons);
            menu->buttonIds[1] =
                addRectButton((s16) (window->x * 8 + 0x30), (s16) (window->y * 8 + 0x20), 0xA0, 0x10, 0, menu->buttons);
            menu->buttonIds[2] =
                addRectButton((s16) (window->x * 8 + 0x30), (s16) (window->y * 8 + 0x30), 0xA0, 0x10, 0, menu->buttons);
            setWindowSpritePosition(menu->window, 0, (s16) (window->x * 8 + 0x80), (s16) (window->y * 8 + 0x28));
            setWindowSpriteAnim(menu->window, 0, 0);
            menu->choice = CHOICE_NONE;
            menu->shown  = CHOICE_NONE;
            menu->state++;
            break;
        case 0x385:
            if (menu->choice < 0) {
                return;
            }
            closeButtonGroup(menu->buttons);
            menu->wait = 0x10;
            switch (menu->choice) {
                case 0:
                    playSound(SE_CHOOSE);
                    setScriptGlobal(SCRIPT_GLOBAL(29), 0x65);
                    menu->state = 0x2710;
                    break;
                case 1:
                    playSound(SE_CHOOSE);
                    setScriptGlobal(SCRIPT_GLOBAL(29), 0x66);
                    menu->state = 0x2710;
                    break;
                case 2:
                    playSound(SE_CANCEL);
                    menu->unk29 = 1;
                    menu->state = 0x320;
                    break;
            }
            break;
        case 0x3E8:
            playSound(SE_CHOOSE);
            fillWindowMap24(menu->window, -1, -1, -1, -1, 0xFFFF);
            window = getWindow(menu->window);
            drawWindowText(menu->window, 6, 2, 0x14, 6, getTableString(data_0211738c, 0x14), 0, 0, 4);
            menu->buttons = createButtonGroup(0, 0, handleTitleMenuTwoChoicePage);
            menu->buttonIds[0] =
                addRectButton((s16) (window->x * 8 + 0x30), (s16) (window->y * 8 + 0x10), 0xA0, 0x10, 0, menu->buttons);
            menu->buttonIds[1] =
                addRectButton((s16) (window->x * 8 + 0x30), (s16) (window->y * 8 + 0x20), 0xA0, 0x10, 0, menu->buttons);
            menu->buttonIds[2] =
                addRectButton((s16) (window->x * 8 + 0x30), (s16) (window->y * 8 + 0x30), 0xA0, 0x10, 0, menu->buttons);
            setWindowSpritePosition(menu->window, 0, (s16) (window->x * 8 + 0x80), (s16) (window->y * 8 + 0x28));
            setWindowSpriteAnim(menu->window, 0, 0);
            menu->choice = CHOICE_NONE;
            menu->shown  = CHOICE_NONE;
            menu->state++;
            break;
        case 0x3E9:
            if (menu->choice < 0) {
                return;
            }
            closeButtonGroup(menu->buttons);
            menu->wait = 0x10;
            switch (menu->choice) {
                case 0:
                    playSound(SE_CHOOSE);
                    setScriptGlobal(SCRIPT_GLOBAL(29), 0x67);
                    menu->state = 0x2710;
                    break;
                case 1:
                    playSound(SE_CHOOSE);
                    setScriptGlobal(SCRIPT_GLOBAL(29), 0x68);
                    menu->state = 0x2710;
                    break;
                case 2:
                    playSound(SE_CANCEL);
                    menu->unk29 = 2;
                    menu->state = 0x320;
                    break;
            }
            break;
        case 0x44C:
            fillWindowMap24(menu->window, -1, -1, -1, -1, 0xFFFF);
            window = getWindow(menu->window);
            drawWindowText(menu->window, 4, 2, 0x18, 8, getTableString(data_0211738c, 0x17), 0, 0, 4);
            setWindowSpritePosition(menu->window, 2, (s16) (window->x * 8 + 0x70), (s16) (window->y * 8 + 0x48));
            playSound(4);
            menu->state++;
            break;
        case 0x44D:
            if (testDigimonListWindowTap(menu->window) == 0 && !(getPadPressed() & PAD_BUTTON_A)) {
                return;
            }
            playSound(SE_CHOOSE);
            setWindowSpritePosition(menu->window, 2, SPRITE_OFF_SCREEN, SPRITE_OFF_SCREEN);
            menu->state = 0x258;
            break;
        case 0x4B0:
            fillWindowMap24(menu->window, -1, -1, -1, -1, 0xFFFF);
            window = getWindow(menu->window);
            drawWindowText(menu->window, 4, 2, 0x17, 6, menu->unk44, 0, 0, 4);
            setWindowSpritePosition(menu->window, 2, (s16) (window->x * 8 + 0x70), (s16) (window->y * 8 + 0x48));
            playSound(4);
            menu->state++;
            break;
        case 0x4B1:
            if (testDigimonListWindowTap(menu->window) == 0 && !(getPadPressed() & PAD_BUTTON_A)) {
                return;
            }
            playSound(SE_CHOOSE);
            setWindowSpritePosition(menu->window, 2, SPRITE_OFF_SCREEN, SPRITE_OFF_SCREEN);
            menu->state = menu->unk3E;
            break;
        case 0x2710:
            if (menu->window != 0xFF) {
                setWindowRedrawRectWithSize(menu->window, 0, 0x2D, 0, 2);
            }
            if (menu->choice != 3) {
                fadeOutMainPalette(0, 0x100, 0, 1, 1);
                fadeOutMainPalette(0x900, 0x100, 0, 1, 1);
                fadeOutMainPalette(0xA00, 0x800, 0, 1, 1);
                fadeOutSubPalette(0, 0x100, 0, 1, 1);
                fadeOutSubPalette(0x900, 0x100, 0, 1, 1);
                fadeOutSubPalette(0xA00, 0x800, 0, 1, 1);
            }
            menu->state++;
            break;
        case 0x2711:
            if (hasWindowFlag200(menu->window) != 0) {
                return;
            }
            if (isMainPaletteEffectRunning(-1) == 1) {
                return;
            }
            if (isSubPaletteEffectRunning(-1) == 1) {
                return;
            }
            if (menu->choice != 3) {
                clearMainScreenPalettesAndGraphics();
                clearSubScreenPalettesAndGraphics();
            }
            closeTitleMenu();
            break;
    }
}

/* Touch-button callback of the title menu's first page: B cancels, a touched
 * choice is taken; the choice under the stylus gets its palette lit and its
 * sprite brought forward. */
void handleTitleMenuFirstPage(s32 button, s16 index, struct ButtonGroup *group) {
    struct TitleMenu *menu;
    u16 held;
    s16 choice;
    s16 shown;

    held = getPadPressed();
    menu = findTask(data_021e5ae0);
    if (menu->choice != CHOICE_NONE) {
        return;
    }
    choice = getGroupChosenButton(group);
    if (held & PAD_BUTTON_B) {
        menu->choice = CHOICE_CANCELLED;
        playSound(SE_CANCEL);
    } else if (choice > -1) {
        menu->choice = choice;
        playSound(SE_CHOOSE);
    }
    shown = menu->shown;
    if (shown != index) {
        shiftSubPalette(shown * PALETTE_COLORS + PALETTES_TITLE, PALETTE_COLORS, BRIGHTNESS_DARK);
        shiftSubPalette(index * PALETTE_COLORS + PALETTES_TITLE, PALETTE_COLORS, 0);
        markSubPalettesDirty();
        setActorAnimation(getSubActor(menu->sprites[menu->shown]), 7);
        setActorAnimation(getSubActor(menu->sprites[index]), 0xF);
        menu->shown = index;
    }
}

/* Touch-button callback of a two-choice page of the title menu: B takes
 * choice 2; the window's sprite shows the choice under the stylus. */
void handleTitleMenuTwoChoicePage(s32 button, s16 index, struct ButtonGroup *group) {
    struct TitleMenu *menu;
    u16 held;
    s32 choice;

    held = getPadPressed();
    menu = findTask(data_021e5ae0);
    if (menu->choice != CHOICE_NONE) {
        return;
    }
    choice = getGroupChosenButton(group);
    if (choice > -1) {
        menu->choice = choice;
        setWindowSpritePosition(menu->window, 0, SPRITE_OFF_SCREEN, SPRITE_OFF_SCREEN);
        playSound(SE_CHOOSE);
    } else if (held & PAD_BUTTON_B) {
        menu->choice = 2;
        setWindowSpritePosition(menu->window, 0, SPRITE_OFF_SCREEN, SPRITE_OFF_SCREEN);
    }
    if (menu->shown != index) {
        setWindowSpriteAnim(menu->window, 0, index);
        menu->shown = index;
    }
}

/* The same, for a three-choice page: B takes choice 3, and the sprite's
 * animations start at 3. */
void handleTitleMenuThreeChoicePage(s32 button, s16 index, struct ButtonGroup *group) {
    struct TitleMenu *menu;
    u16 held;
    s32 choice;

    menu = findTask(data_021e5ae0);
    held = getPadPressed();
    if (menu->choice != CHOICE_NONE) {
        return;
    }
    choice = getGroupChosenButton(group);
    if (choice > -1) {
        menu->choice = choice;
        playSound(SE_CHOOSE);
        setWindowSpritePosition(menu->window, 0, SPRITE_OFF_SCREEN, SPRITE_OFF_SCREEN);
    } else if (held & PAD_BUTTON_B) {
        menu->choice = 3;
        setWindowSpritePosition(menu->window, 0, SPRITE_OFF_SCREEN, SPRITE_OFF_SCREEN);
    }
    if (menu->shown != index) {
        setWindowSpriteAnim(menu->window, 0, index + 3);
        menu->shown = index;
    }
}

/* Closes the title menu and sets flag 0x400. */
void closeTitleMenu(void) {
    struct TitleMenu *menu;

    if (getUiFlag(UI_FLAG_TITLE_MENU) == 0) {
        return;
    }
    menu = findTask(data_021e5ae0);
    if (menu->window != 0xFF) {
        closeWindow(menu->window);
    }
    releaseGfxSlot(menu->gfxSlot);
    releaseSubGfxSlotsWithFile(0);
    endSubActorTask();
    endTask(menu);
    setGameFlag(FLAG_UNK400);
    clearUiFlag(UI_FLAG_TITLE_MENU);
}

/* Blends planes of the sub screen over the others, percent of the way. */
void setSubScreenBlendAlpha(s32 planes, s32 percent) {
    G2x_SetBlendAlpha_(REG_DB_BLDCNT, planes, (u16) (~planes & 0x3F), percent * 31 / 100, (100 - percent) * 31 / 100);
}

/* Starts the window system: creates the task that runs tickWindows,
 * sets the window backgrounds and clears the windows, graphics slots and
 * their globals. */
void startWindowSystem(s8 value, s8 value2) {
    struct Task *task;
    s32 i;

    task          = createTask(&tickWindows, 0x11D);
    data_021e33d4 = getTaskId(task);
    data_021e33c4 = value;
    data_021e33bc = value2;
    data_021e33b8 = value;
    data_021e33c0 = value2;
    for (i = 0; i < 0x18; i++) {
        GFX_SLOTS[i].flags = 0;
    }
    for (i = 0; i < 8; i++) {
        WINDOWS[i].flags = 0;
    }
    resetWindowMapStacks();
    data_021da418 = 0xFFFF;
    data_021da41c = NULL;
    data_021e33d8 = 0;
    data_021e33dc = 0;
    data_021e33d4 = 0;
    data_021e33e0 = 0;
    data_021e33cc = 0;
    data_021e33c8 = 0;
    MI_CpuFill8(UI_FLAGS, 0, 0x14);
}

/* Steps the eight windows a frame: moves the ones sliding, draws their
 * tile maps, runs their callbacks and copies the ones marked for redraw. */
void tickWindows(void) {
    s32 i;
    struct Window *window;
    struct ScreenCopy copy;

    for (i = 0; i < 8; i++) {
        window = getWindow((u8) i);
        if (window->flags == 0) {
            continue;
        }
        if (window->flags & 0x200) {
            if (window->unk20 != NULL) {
                if (window->flags & 1) {
                    clearSubBgRect((u8) window->unk3, window->x, window->y, window->width, window->height, window->unk6);
                } else {
                    clearMainBgRect((u8) window->unk3, window->x, window->y, window->width, window->height, window->unk6);
                }
            }
            if (window->unk24 != NULL) {
                if (window->flags & 1) {
                    clearSubBgRect((u8) window->unk2, window->x, window->y, window->width, window->height, window->unk4);
                } else {
                    clearMainBgRect((u8) window->unk2, window->x, window->y, window->width, window->height, window->unk4);
                }
            }
            if (window->unk1A == 0) {
                window->x = window->unk16;
            } else if (window->x < window->unk16) {
                window->x += window->unk1A;
                if (window->x > window->unk16) {
                    window->x = window->unk16;
                }
            } else {
                window->x -= window->unk1A;
                if (window->x < window->unk16) {
                    window->x = window->unk16;
                }
            }
            if (window->unk1C == 0) {
                window->y = window->unk18;
            } else if (window->y < window->unk18) {
                window->y += window->unk1C;
                if (window->y > window->unk18) {
                    window->y = window->unk18;
                }
            } else {
                window->y -= window->unk1C;
                if (window->y < window->unk18) {
                    window->y = window->unk18;
                }
            }
            if (window->x == window->unk16 && window->y == window->unk18) {
                window->flags &= ~0x200;
            }
            window->flags |= 0xC000;
        }
        if (window->callback != NULL) {
            window->callback(window->flags, window);
        }
        if ((window->flags & 0x4000) && window->unk20 != NULL) {
            copy.bg        = window->unk3;
            copy.unk2      = 0;
            copy.unk4      = 0;
            copy.x         = window->x;
            copy.y         = window->y;
            copy.srcX      = 0;
            copy.srcY      = 0;
            copy.width     = window->width;
            copy.height    = window->height;
            copy.src       = window->unk20;
            copy.srcWidth  = window->width;
            copy.srcHeight = window->height;
            if (window->flags & 1) {
                copySubBgScreenAndFlush((u8 *) &copy);
            } else {
                copyMainBgScreenAndFlush((u8 *) &copy);
            }
        }
        if ((window->flags & 0x8000) && window->unk24 != NULL) {
            copy.bg        = window->unk2;
            copy.unk2      = 0;
            copy.unk4      = 0;
            copy.x         = window->x;
            copy.y         = window->y;
            copy.srcX      = 0;
            copy.srcY      = 0;
            copy.width     = window->width;
            copy.height    = window->height;
            copy.src       = window->unk24;
            copy.srcWidth  = window->width;
            copy.srcHeight = window->height;
            if (window->flags & 1) {
                copySubBgScreenAndFlush((u8 *) &copy);
            } else {
                copyMainBgScreenAndFlush((u8 *) &copy);
            }
        }
        window->flags &= ~0xC000;
    }
}

/* Sets data_021e33c4 and data_021e33bc (loadMainFontFileSlot reads the latter),
 * and clears the text flags. */
void setMainWindowBackgrounds(s8 value, s8 value2) {
    data_021e33c4 = value;
    data_021e33bc = value2;
    data_021e33cc = 0;
}

/* Sets data_021e33b8 (loadSubFontFileSlot reads it) and data_021e33c0, and clears
 * the text flags. */
void setSubWindowBackgrounds(s8 value, s8 value2) {
    data_021e33b8 = value;
    data_021e33c0 = value2;
    data_021e33cc = 0;
}

/* Gets what setSubWindowBackgrounds set. */
void getSubWindowBackgrounds(s8 *value, s8 *value2) {
    *value  = data_021e33b8;
    *value2 = data_021e33c0;
}
