#include "menus/digimon/status_screen.h"
#include "battle/battle_mode/battle_bg.h"
#include "battle/characters/chr.h"
#include "battle/characters/chr_draw.h"
#include "battle/characters/chr_system.h"
#include "engine/bg/bg_affine.h"
#include "engine/bg/bg_layers.h"
#include "engine/bg/bg_screen.h"
#include "engine/data.h"
#include "engine/digimon/digimon_records.h"
#include "engine/digimon/game_data.h"
#include "engine/gfx/gfx_files.h"
#include "engine/input/touch.h"
#include "engine/libs.h"
#include "engine/palette/palette_buffers.h"
#include "engine/palette/palette_fade.h"
#include "engine/sprite/sprite.h"
#include "engine/sprite/sprite_create.h"
#include "engine/sprite/sprite_draw.h"
#include "engine/system/display.h"
#include "engine/system/display_modes.h"
#include "engine/system/setup.h"
#include "engine/system/system.h"
#include "engine/text/font.h"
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
#include "menus/digimon/digimon_menu.h"
#include "menus/digimon/digivolve_screen.h"
#include "menus/widgets/digimon_detail.h"
#include "menus/widgets/menu_displays.h"
#include "menus/widgets/skill_displays.h"
#include "menus/widgets/status_window.h"
#include "menus/widgets/window_anim.h"
#include "nitro/g2.h"
#include "nitro/g2d.h"
#include "nitro/mi.h"
#include "nitro/mmap.h"
#include "nitro/pad.h"
#include "title/title_menu.h"

/* The trait learning menu's buttons' callback: moves the list's cursor to
 * the button and shows the trait it would replace. */
void handleLearnTraitSlotButtons(s16 touched, s16 cursor, struct ButtonGroup *group) {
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
        shiftMainPalette(0x37, 5, 0);
        shiftMainPalette((s16) (menu->list->cursor + 0x37), 1, 8);
        switch (menu->list->cursor) {
            case 0:
                setMoveDisplayMoveAndSpecies(0, menu->digimon->abilities[0], menu->digimon->unk2C[0]);
                break;
            case 1:
                setMoveDisplayMoveAndSpecies(0, menu->digimon->abilities[1], menu->digimon->unk2C[1]);
                break;
            case 2:
                setMoveDisplayMoveAndSpecies(0, menu->digimon->abilities[2], menu->digimon->unk2C[2]);
                break;
            case 3:
                setMoveDisplayMoveAndSpecies(0, menu->digimon->abilities[3], menu->digimon->unk2C[3]);
                break;
            case 4:
                setMoveDisplayMoveAndSpecies(0, menu->id, -1);
                break;
        }
    }
    if ((getPadPressed() & PAD_BUTTON_A) != 0 || takeButtonGroupTap(taskId) != 0) {
        switch (menu->list->cursor) {
            case 0:
                if (menu->digimon->abilities[0] != -1) {
                    pauseLearnTraitChoiceForMessage(menu);
                    menu->state = 0x44C;
                    closeBackButton();
                }
                break;
            case 1:
                if (menu->digimon->abilities[1] != -1) {
                    pauseLearnTraitChoiceForMessage(menu);
                    menu->state = 0x44C;
                    closeBackButton();
                }
                break;
            case 2:
                if (menu->digimon->abilities[2] != -1) {
                    pauseLearnTraitChoiceForMessage(menu);
                    menu->state = 0x44C;
                    closeBackButton();
                }
                break;
            case 3:
                if (menu->digimon->abilities[3] != -1) {
                    pauseLearnTraitChoiceForMessage(menu);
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
void askDeleteTraitWhenFull(void) {
    openFarmMessage(0x74, 1, 8, 0xB, 0xD, 4);
}

/* Asks 0x75, "Unable to learn <trait>. Is this OK?", of the trait offered. */
void askUnableLearnTrait(struct LearnTraitMenu *menu) {
    setTextArg(0, getAbilityName(menu->id));
    openFarmMessage(0x75, 1, 8, 0xB, 0xD, 4);
}

/* Asks 0x76, "Delete <slot's trait> and learn <trait>?", of the slot the
 * cursor is on. */
void askReplaceTraitForLearn(struct LearnTraitMenu *menu) {
    setTextArg(0, getAbilityName(menu->id));
    setTextArg(1, getAbilityName(menu->digimon->abilities[menu->list->cursor]));
    openFarmMessage(0x76, 1, 8, 0xB, 0xD, 4);
}

/* Asks 0x77, "Cancel learning <trait>?". */
void askCancelLearnTrait(struct LearnTraitMenu *menu) {
    setTextArg(0, getAbilityName(menu->id));
    openFarmMessage(0x77, 1, 8, 0xB, 0xD, 4);
}

/* Once the message window has an answer, closes it and goes on to the state
 * for the first choice or for the second. */
void finishLearnTraitMessage(struct LearnTraitMenu *menu, s16 state0, s16 state1) {
    switch (getMessageWindowResult()) {
        case 0:
            closeMessageWindow();
            menu->state = state0;
            break;
        case 1:
            closeMessageWindow();
            menu->state = state1;
            break;
    }
}

/* Clears the ability display's area of a window and, for a valid ability,
 * draws its name as text at x, y on the window's background, using tiles as
 * its tile base. */
void drawStatusAbilityName(struct TextWindow *text, s16 ability, u8 window, s16 x, s16 y, u16 tiles, u16 bg, u16 flags) {
    void *name;

    if (text->width != 0 && text->height != 0) {
        freeWindowImage(text);
        memset(text, 0, sizeof(struct TextWindow));
    }
    getWindow(window);
    fillWindowMap24(window, x, y, 8, 2, 0);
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
    setTextFlag80();
    text->unk4   = bg;
    text->unkA   = tiles + 1;
    text->font   = 2;
    text->width  = 8;
    text->height = 2;
    text->unk1C  = allocVramTransferData(0x200);
    text->unk20  = allocVramTransferData(0x20);
    text->flags  = flags;
    initTextCanvas(text);
    printTextToCanvas(text, name, 0, 0x270F);
    drawWindowPictureBg2(text, x, y, window);
    clearTextFlag80();
}

/* Frees the status screen's text windows, displays, sprites, backgrounds and
 * windows. */
void destroyStatusScreen(struct StatusScreen *screen) {
    closeStatusDigimonDetail();
    closeStatusSummaryStatus();
    if (screen->work->text[0].width != 0 && screen->work->text[0].height != 0) {
        freeWindowImage(&screen->work->text[0]);
        memset(&screen->work->text[0], 0, sizeof(struct TextWindow));
    }
    if (screen->work->text[1].width != 0 && screen->work->text[1].height != 0) {
        freeWindowImage(&screen->work->text[1]);
        memset(&screen->work->text[1], 0, sizeof(struct TextWindow));
    }
    unloadStatusScreenFonts();
    closeStatusTechniqueCircle(screen);
    freeMainSprites();
    freeSubSprites();
    removeAllMainBattleChrs();
    removeAllSubBattleChrs();
    endBattleChrs();
    freeStatusScreenBgs(screen);
    clearStatusScreenBuffers();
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

    setupDisplayModeScreens(9);
    initSubBattleChrs(0);
    screen                = createTask(tickStatusScreen, 0x11A);
    STATUS_SCREEN_TASK_ID = getTaskId(screen);
    STATUS_SCREEN         = screen;
    screen->task.onEnd    = onStatusScreenEnd;
    screen->work          = heapAlloc(0x1D0, 4);
    memset(screen->work, 0, 0x1D0);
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
    uploadStatusScreenBackgrounds(screen);
    setMainWindowBackgrounds(2, 1);
    setSubWindowBackgrounds(2, 1);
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

/* Runs the status screen's task: its state machine. It opens and closes the
 * screen's windows and each page's displays as the back button moves between
 * them, closes the screen when the last back button is used, and redraws the
 * Digimon's battle model each frame. */
void tickStatusScreen(void) {
    struct StatusScreen *screen;

    screen = (struct StatusScreen *) getCurrentTask();
    switch (screen->state) {
        case 0:
            screen->windows[1] = createMenuWindow(2, 1, -0x11, 7);
            screen->windows[2] = createMenuWindow(0, 0, -0x11, 2);
            screen->windows[3] = createMenuWindow(0xB, 0, 0x20, 0xE);
            redrawStatusBattleCharacter();
            showStatusDigimonDetail(screen);
            showStatusSummaryStatus(screen);
            createStatusTechniqueCircle(screen);
            createMainSpriteAt(0x222, 0xA4, 0xB0, 0xF, 0, screen->unk28);
            screen->state++;
            break;
        case 1: {
            struct WindowSlideParams params;

            if (isMainFading() != 0) {
                break;
            }
            params.window = screen->windows[1];
            params.x      = 1;
            params.y      = 7;
            params.speed  = 1;
            startWindowSlide(&params);
            params.window = screen->windows[2];
            params.x      = 1;
            params.y      = 2;
            params.speed  = 1;
            startWindowSlide(&params);
            params.window = screen->windows[3];
            params.x      = 0x11;
            params.y      = 0xE;
            params.speed  = 1;
            startWindowSlide(&params);
            screen->state++;
            break;
        }
        case 2: {
            s32 window1Done;
            s32 window2Done;
            s32 window3Done;

            window1Done = isWindowSlideDone(screen->windows[1]);
            window2Done = isWindowSlideDone(screen->windows[2]);
            window3Done = isWindowSlideDone(screen->windows[3]);
            if (window1Done != 0 && window2Done != 0 && window3Done != 0) {
                screen->state++;
            }
            break;
        }
        case 3:
            createWideTextWindow(0xB, &screen->work->text[0], 2, 0, 2, 1);
            screen->state = 0xA;
            createBackButton((s16 *) &screen->state, 0x2332, 0x10, 0xA8, 0x30, 0x10, 2);
            break;
        /* match depends on the empty cases 0xA, 0x1E and 0x32: they make the
         * switch's jump table and dispatch tree lay out like the ROM's. */
        case 0xA:
            break;
        case 0x3F2: {
            struct WindowCloseParams params;

            params.window = screen->windows[1];
            params.flags  = 2;
            startWindowClose(&params);
            params.window = screen->windows[2];
            params.flags  = 2;
            startWindowClose(&params);
            params.window = screen->windows[3];
            params.flags  = 2;
            startWindowClose(&params);
            copyMenuBackgroundStrip(2, 0);
            closeStatusDigimonDetail();
            closeStatusSummaryStatus();
            triggerStatusTechniqueCircleClose(screen);
            closeBackButton();
            screen->state++;
            break;
        }
        case 0x3F3: {
            s32 window1Closed;
            s32 window2Closed;
            s32 window3Closed;
            s32 buttonsClosed;

            window1Closed = isWindowCloseDone(screen->windows[1]);
            window2Closed = isWindowCloseDone(screen->windows[2]);
            window3Closed = isWindowCloseDone(screen->windows[3]);
            buttonsClosed = isStatusButtonGroupClosed(screen);
            if (window1Closed != 0 && window2Closed != 0 && window3Closed != 0 && buttonsClosed != 0) {
                screen->state++;
            }
            break;
        }
        case 0x3F4:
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
            screen->state = 0x14;
            break;
        case 0x7DA: {
            struct WindowCloseParams params;

            params.window = screen->windows[1];
            params.flags  = 2;
            startWindowClose(&params);
            params.window = screen->windows[2];
            params.flags  = 2;
            startWindowClose(&params);
            params.window = screen->windows[3];
            params.flags  = 2;
            startWindowClose(&params);
            copyMenuBackgroundStrip(2, 0);
            closeStatusDigimonDetail();
            closeStatusSummaryStatus();
            triggerStatusTechniqueCircleClose(screen);
            closeBackButton();
            screen->state++;
            break;
        }
        case 0x7DB: {
            s32 window1Closed;
            s32 window2Closed;
            s32 window3Closed;
            s32 buttonsClosed;

            window1Closed = isWindowCloseDone(screen->windows[1]);
            window2Closed = isWindowCloseDone(screen->windows[2]);
            window3Closed = isWindowCloseDone(screen->windows[3]);
            buttonsClosed = isStatusButtonGroupClosed(screen);
            if (window1Closed != 0 && window2Closed != 0 && window3Closed != 0 && buttonsClosed != 0) {
                screen->state++;
            }
            break;
        }
        case 0x7DC:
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
            screen->state = 0x28;
            break;
        case 0x14:
            screen->windows[7] = createMenuWindow(1, 1, 0x20, 7);
            screen->windows[8] = createMenuWindow(4, 0, -0x20, 3);
            screen->windows[2] = createMenuWindow(0, 1, -0x11, 7);
            createWideTextWindow(0xC, &screen->work->text[0], 2, 0, 2, 1);
            showStatusAbilityWidgets(screen);
            createMainSpriteAt(0x224, 0xA4, 0xB0, 0xF, 0, screen->unk28);
            setSubBattleChrFlags(0, 0x10);
            screen->state++;
            break;
        case 0x15: {
            struct WindowSlideParams params;

            params.window = screen->windows[7];
            params.x      = 0x10;
            params.y      = 7;
            params.speed  = 1;
            startWindowSlide(&params);
            params.window = screen->windows[8];
            params.x      = 2;
            params.y      = 3;
            params.speed  = 2;
            startWindowSlide(&params);
            params.window = screen->windows[2];
            params.x      = 1;
            params.y      = 7;
            params.speed  = 1;
            startWindowSlide(&params);
            screen->state++;
            break;
        }
        case 0x16: {
            s32 window7Done;
            s32 window8Done;
            s32 window2Done;

            window7Done = isWindowSlideDone(screen->windows[7]);
            window8Done = isWindowSlideDone(screen->windows[8]);
            window2Done = isWindowSlideDone(screen->windows[2]);
            if (window7Done != 0 && window8Done != 0 && window2Done != 0) {
                screen->state++;
            }
            break;
        }
        case 0x17:
            openStatusTechniqueButtons(screen);
            createBackButton((s16 *) &screen->state, 0x406, 0x10, 0xA8, 0x30, 0x10, 2);
            screen->state = 0x1E;
            break;
        case 0x1E:
            break;
        case 0x406: {
            struct WindowCloseParams params;

            playSound(3);
            closeStatusTechniqueButtons(screen);
            params.window = screen->windows[7];
            params.flags  = 2;
            startWindowClose(&params);
            params.window = screen->windows[8];
            params.flags  = 2;
            startWindowClose(&params);
            params.window = screen->windows[2];
            params.flags  = 2;
            startWindowClose(&params);
            closeStatusAbilityWidgets();
            screen->state++;
            break;
        }
        case 0x407: {
            s32 window7Closed;
            s32 window8Closed;
            s32 window2Closed;

            window7Closed = isWindowCloseDone(screen->windows[7]);
            window8Closed = isWindowCloseDone(screen->windows[8]);
            window2Closed = isWindowCloseDone(screen->windows[2]);
            if (window7Closed != 0 && window8Closed != 0 && window2Closed != 0) {
                screen->state++;
            }
            break;
        }
        case 0x408:
            if (screen->windows[7] != 0xFF) {
                closeWindow(screen->windows[7]);
                screen->windows[7] = 0xFF;
            }
            if (screen->windows[8] != 0xFF) {
                closeWindow(screen->windows[8]);
                screen->windows[8] = 0xFF;
            }
            if (screen->windows[2] != 0xFF) {
                closeWindow(screen->windows[2]);
                screen->windows[2] = 0xFF;
            }
            clearSubBattleChrFlags(0, 0x10);
            screen->state = 0;
            break;
        case 0x28:
            screen->windows[4] = createMenuWindow(0, 1, -0x11, 7);
            screen->windows[5] = createMenuWindow(3, 0, -0x11, 2);
            screen->windows[6] = createMenuWindow(8, 0, 0x20, 4);
            createWideTextWindow(0xD, &screen->work->text[0], 2, 0, 2, 1);
            showStatusMoveWidgets(screen);
            showStatusMovePageStatus(screen);
            createMainSpriteAt(0x223, 0xA4, 0xB0, 0xF, 0, screen->unk28);
            screen->state++;
            break;
        case 0x29: {
            struct WindowSlideParams params;

            params.window = screen->windows[4];
            params.x      = 1;
            params.y      = 7;
            params.speed  = 1;
            startWindowSlide(&params);
            params.window = screen->windows[5];
            params.x      = 1;
            params.y      = 2;
            params.speed  = 1;
            startWindowSlide(&params);
            params.window = screen->windows[6];
            params.x      = 0x10;
            params.y      = 4;
            params.speed  = 1;
            startWindowSlide(&params);
            screen->state++;
            break;
        }
        case 0x2A: {
            s32 window4Done;
            s32 window5Done;
            s32 window6Done;

            window4Done = isWindowSlideDone(screen->windows[4]);
            window5Done = isWindowSlideDone(screen->windows[5]);
            window6Done = isWindowSlideDone(screen->windows[6]);
            if (window4Done != 0 && window5Done != 0 && window6Done != 0) {
                screen->state++;
            }
            break;
        }
        case 0x2B:
            createBackButton((s16 *) &screen->state, 0x41A, 0x10, 0xA8, 0x30, 0x10, 2);
            screen->state = 0x32;
            break;
        case 0x32:
            break;
        case 0x41A: {
            struct WindowCloseParams params;

            playSound(3);
            params.window = screen->windows[4];
            params.flags  = 2;
            startWindowClose(&params);
            params.window = screen->windows[5];
            params.flags  = 2;
            startWindowClose(&params);
            params.window = screen->windows[6];
            params.flags  = 2;
            startWindowClose(&params);
            closeStatusMovePageStatus();
            closeStatusMoveWidgets();
            screen->state++;
            break;
        }
        case 0x41B: {
            s32 window4Closed;
            s32 window5Closed;
            s32 window6Closed;

            window4Closed = isWindowCloseDone(screen->windows[4]);
            window5Closed = isWindowCloseDone(screen->windows[5]);
            window6Closed = isWindowCloseDone(screen->windows[6]);
            if (window4Closed != 0 && window5Closed != 0 && window6Closed != 0) {
                screen->state++;
            }
            break;
        }
        case 0x41C:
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
            screen->state = 0;
            break;
        case 0x2332:
            playSound(3);
            screen->state = 0x384;
            break;
        case 0x384:
            if (isMainFading() == 0) {
                destroyStatusScreen(screen);
                screen->state++;
            }
            break;
        case 0x385:
            endTask(screen);
            break;
        default:
            break;
    }
    drawStatusBattleCharacter(screen);
}

/* Loads the graphics of the status screen's three backgrounds: entries 0xF,
 * 0xF and 4 of data_0213537c (/dat/bg/m_bg02 twice and md_flame00). */
void loadStatusScreenBgs(void) {
    const char **files;

    files                           = getBgGraphicsFiles(0xF);
    data_ov006_0229f4cc.paletteFile = loadPaletteFile(&data_ov006_0229f4cc.palette, files[0]);
    data_ov006_0229f4cc.charFile    = loadCharFile(&data_ov006_0229f4cc.chars, files[1]);
    data_ov006_0229f4cc.screenFile  = loadScreenFile(&data_ov006_0229f4cc.screen, files[2]);

    files                           = getBgGraphicsFiles(0xF);
    data_ov006_0229f4fc.paletteFile = loadPaletteFile(&data_ov006_0229f4fc.palette, files[0]);
    data_ov006_0229f4fc.charFile    = loadCharFile(&data_ov006_0229f4fc.chars, files[1]);
    data_ov006_0229f4fc.screenFile  = loadScreenFile(&data_ov006_0229f4fc.screen, files[2]);

    files                           = getBgGraphicsFiles(4);
    data_ov006_0229f4e4.paletteFile = loadPaletteFile(&data_ov006_0229f4e4.palette, files[0]);
    data_ov006_0229f4e4.charFile    = loadCharFile(&data_ov006_0229f4e4.chars, files[1]);
    data_ov006_0229f4e4.screenFile  = loadScreenFile(&data_ov006_0229f4e4.screen, files[2]);
}

/* Stops the screen's palette effects and frees the backgrounds' graphics. */
void freeStatusScreenBgs(struct StatusScreen *screen) {
    stopSubPaletteEffectsButFades(screen->subPaletteEffect);
    stopMainPaletteEffectsButFades(screen->mainPaletteEffect);
    if (data_ov006_0229f4cc.paletteFile != NULL) {
        heapFree(data_ov006_0229f4cc.paletteFile);
        data_ov006_0229f4cc.paletteFile = NULL;
    }
    if (data_ov006_0229f4cc.charFile != NULL) {
        heapFree(data_ov006_0229f4cc.charFile);
        data_ov006_0229f4cc.charFile = NULL;
    }
    if (data_ov006_0229f4cc.screenFile != NULL) {
        heapFree(data_ov006_0229f4cc.screenFile);
        data_ov006_0229f4cc.screenFile = NULL;
    }
    if (data_ov006_0229f4fc.paletteFile != NULL) {
        heapFree(data_ov006_0229f4fc.paletteFile);
        data_ov006_0229f4fc.paletteFile = NULL;
    }
    if (data_ov006_0229f4fc.charFile != NULL) {
        heapFree(data_ov006_0229f4fc.charFile);
        data_ov006_0229f4fc.charFile = NULL;
    }
    if (data_ov006_0229f4fc.screenFile != NULL) {
        heapFree(data_ov006_0229f4fc.screenFile);
        data_ov006_0229f4fc.screenFile = NULL;
    }
    if (data_ov006_0229f4e4.paletteFile != NULL) {
        heapFree(data_ov006_0229f4e4.paletteFile);
        data_ov006_0229f4e4.paletteFile = NULL;
    }
    if (data_ov006_0229f4e4.charFile != NULL) {
        heapFree(data_ov006_0229f4e4.charFile);
        data_ov006_0229f4e4.charFile = NULL;
    }
    if (data_ov006_0229f4e4.screenFile != NULL) {
        heapFree(data_ov006_0229f4e4.screenFile);
        data_ov006_0229f4e4.screenFile = NULL;
    }
}

/* Copies the status screen's three backgrounds' characters and screens to
 * VRAM, loads their palettes, starts the palette effects and resets the BG
 * offsets. */
void uploadStatusScreenBackgrounds(struct StatusScreen *screen) {
    struct VramCopy copy         = {0};
    struct ScreenCopy screenCopy = {0};
    struct CharacterData *chars;
    struct NNSG2dPaletteData *palette;
    struct ScreenData *screenData;
    s32 size;

    chars     = data_ov006_0229f4cc.chars;
    copy.src  = chars->data;
    copy.dest = (void *) G2S_GetBG0CharPtr();
    copy.size = chars->size;
    queueVramTransfer(&copy);
    palette = data_ov006_0229f4cc.palette;
    size    = getPaletteSize((s32) data_ov006_0229f4cc.paletteFile, palette);
    loadSubPalette(0, (u16) (size >> 1), (s32) palette->pRawData);
    screen->subPaletteEffect = startSubPaletteFlash(2, 0xE, 6, 1, 10000);
    screenData               = data_ov006_0229f4cc.screen;
    screenCopy.bg            = 0;
    screenCopy.unk2          = 0;
    screenCopy.unk4          = 0;
    screenCopy.x             = 0;
    screenCopy.y             = 0;
    screenCopy.srcX          = 0;
    screenCopy.srcY          = 0;
    screenCopy.width         = 0x20;
    screenCopy.height        = 0x20;
    screenCopy.src           = screenData->data;
    screenCopy.srcWidth      = 0x20;
    screenCopy.srcHeight     = 0x20;
    copySubBgScreenAndFlush((u8 *) &screenCopy);

    chars     = data_ov006_0229f4fc.chars;
    copy.src  = chars->data;
    copy.dest = (void *) G2_GetBG0CharPtr();
    copy.size = chars->size;
    queueVramTransfer(&copy);
    palette = data_ov006_0229f4fc.palette;
    size    = getPaletteSize((s32) data_ov006_0229f4fc.paletteFile, palette);
    loadMainPalette(0, (u16) (size >> 1), (s32) palette->pRawData);
    screen->mainPaletteEffect = startMainPaletteFlash(2, 0xE, 6, 1, 10000);
    screenData                = data_ov006_0229f4fc.screen;
    screenCopy.bg             = 0;
    screenCopy.unk2           = 0;
    screenCopy.unk4           = 0;
    screenCopy.x              = 0;
    screenCopy.y              = 0;
    screenCopy.srcX           = 0;
    screenCopy.srcY           = 0;
    screenCopy.width          = 0x20;
    screenCopy.height         = 0x20;
    screenCopy.src            = screenData->data;
    screenCopy.srcWidth       = 0x20;
    screenCopy.srcHeight      = 0x20;
    copyMainBgScreenAndFlush((u8 *) &screenCopy);

    chars     = data_ov006_0229f4e4.chars;
    copy.src  = chars->data;
    copy.dest = (void *) (G2_GetBG2CharPtr() + 0x7000);
    copy.size = chars->size;
    queueVramTransfer(&copy);
    palette = data_ov006_0229f4e4.palette;
    size    = getPaletteSize((s32) data_ov006_0229f4e4.paletteFile, palette);
    loadMainPalette(0x50, (u16) (size >> 1), (s32) palette->pRawData);
    screenData           = data_ov006_0229f4e4.screen;
    screenCopy.bg        = 2;
    screenCopy.unk2      = 0x380;
    screenCopy.unk4      = 5;
    screenCopy.x         = 0;
    screenCopy.y         = 0;
    screenCopy.srcX      = 0;
    screenCopy.srcY      = 0;
    screenCopy.width     = 0x20;
    screenCopy.height    = 0x20;
    screenCopy.src       = screenData->data;
    screenCopy.srcWidth  = 0x20;
    screenCopy.srcHeight = 0x20;
    copyMainBgScreenAndFlush((u8 *) &screenCopy);

    setMainBgOffset(0, 0, 0);
    setMainBgOffset(1, 0, 0);
    setMainBgOffset(2, 0, 0);
    setMainBgOffset(3, 0, 0);
    setSubBgOffset(0, 0, 0);
    setSubBgOffset(1, 0, 0);
    setSubBgOffset(2, 0, 0);
    setSubBgOffset(3, 0, 0);
}

/* Clears both screens' backgrounds and sprites and switches their blending
 * off, as main's clearScreens does. */
void clearStatusScreenBuffers(void) {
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

/* Loads the fonts the status screen writes with (data_02127184's): font_dg,
 * font00, font_s and font_s2 on each screen. */
void loadStatusScreenFonts(void) {
    loadMainFontEntry(1, 3, 0xF);
    loadMainFontEntry(2, 5, 0xF);
    loadMainFontEntry(4, 7, 0xF);
    loadMainFontEntry(5, 9, 0xF);
    loadSubFontEntry(1, 2, 0xF);
    loadSubFontEntry(2, 4, 0xF);
    loadSubFontEntry(4, 6, 0xF);
    loadSubFontEntry(5, 8, 0xF);
}

/* Unloads the fonts of loadStatusScreenFonts. */
void unloadStatusScreenFonts(void) {
    releaseMainGfxSlotsWithFile(1);
    releaseMainGfxSlotsWithFile(2);
    releaseMainGfxSlotsWithFile(4);
    releaseMainGfxSlotsWithFile(5);
    releaseSubGfxSlotsWithFile(1);
    releaseSubGfxSlotsWithFile(2);
    releaseSubGfxSlotsWithFile(4);
    releaseSubGfxSlotsWithFile(5);
}

/* Has drawStatusBattleCharacter draw again, if the status screen is up. */
void redrawStatusBattleCharacter(void) {
    struct StatusScreen *screen = findTask(STATUS_SCREEN_TASK_ID);

    if (screen != NULL) {
        screen->flags |= 1;
    }
}

/* Draws the status screen's Digimon battle character on the sub screen
 * again, and sets its BG priority. */
void drawStatusBattleCharacter(struct StatusScreen *screen) {
    struct SpriteOffset *offset;
    s32 chr;

    if (screen->flags & 1) {
        screen->flags &= ~1;
        chr    = getSpeciesFormNumber(screen->species);
        offset = getSpriteOffset(chr);
        startSubBattleChrPlaceTask(chr, offset->x + 0xC0, offset->y + offset->y / 2 + 0xA6, 0, 0, 0, 0, 0, 5,
                                   screen->task.priority, 1);
    }
    setSubBattleChrPriority(0, 3);
}

/* Shows the Digimon's drawDigimonDetail display in the first window. */
void showStatusDigimonDetail(struct StatusScreen *screen) {
    struct Params02059d8c params;

    buildDigimonRecord(screen->species, &screen->work->digimon);
    screen->work->digimon.expCurve = 0xFF;
    screen->work->digimon.unk1D    = 0xFF;
    params.digimon                 = &screen->work->digimon;
    params.window                  = screen->windows[1];
    params.x                       = 1;
    params.y                       = 1;
    params.unkC                    = 0;
    params.unkE                    = 1;
    params.unk10                   = 2;
    params.unk12                   = 0xE;
    params.unk14[0]                = 0;
    params.unk14[1]                = 0;
    params.unk14[2]                = 0;
    params.unk14[3]                = 0;
    params.unk14[4]                = 0;
    params.unk1E                   = 2;
    params.unk20                   = 2;
    params.unk22                   = 0x50;
    params.unk24                   = 2;
    params.unk26                   = 9;
    drawDigimonDetail(0, &params);
}

/* Closes the Digimon's details that showStatusDigimonDetail draws. */
void closeStatusDigimonDetail(void) {
    freeDigimonDetailSprites(0);
    closeDigimonDetailDisplay(0);
}

/* Shows the Digimon's status in window 2, with the stat texts at tile 7,
 * their backgrounds at 8 and 9 and the tile base 0x30. */
void showStatusSummaryStatus(struct StatusScreen *screen) {
    struct StatusParams status;

    MI_CpuFill8(&status, 0, sizeof(status));
    buildDigimonRecord(screen->species, &screen->work->digimon);
    screen->work->digimon.expCurve = 0xFF;
    screen->work->digimon.unk1D    = 0xFF;
    status.digimon                 = &screen->work->digimon;
    status.window                  = screen->windows[2];
    status.x                       = 1;
    status.y                       = 5;
    status.unk6                    = 1;
    status.unk8                    = 1;
    status.unk10                   = 7;
    status.unk12                   = 8;
    status.unk14                   = 9;
    status.unk16                   = 0xE;
    status.unk24                   = 2;
    status.unk26                   = 0x30;
    status.unk28                   = 2;
    status.unk2A                   = 0;
    status.unk22                   = 1;
    status.unk2C                   = 0;
    drawStatusWindow(0, &status);
}

/* Closes the status window of showStatusSummaryStatus. */
void closeStatusSummaryStatus(void) {
    freeStatusWindowSprites(0);
    closeStatusWindow(0);
}

/* Shows the Digimon's status in window 4. */
void showStatusMovePageStatus(struct StatusScreen *screen) {
    struct StatusParams status;

    MI_CpuFill8(&status, 0, sizeof(status));
    buildDigimonRecord(screen->species, &screen->work->digimon);
    screen->work->digimon.expCurve = 0xFF;
    screen->work->digimon.unk1D    = 0xFF;
    status.digimon                 = &screen->work->digimon;
    status.window                  = screen->windows[4];
    status.x                       = 1;
    status.y                       = 5;
    status.unk6                    = 1;
    status.unk8                    = 1;
    status.unk10                   = 0;
    status.unk12                   = 1;
    status.unk14                   = 2;
    status.unk16                   = 0xE;
    status.unk24                   = 2;
    status.unk26                   = 0x50;
    status.unk28                   = 2;
    status.unk2A                   = 1;
    status.unk22                   = 2;
    status.unk2C                   = 1;
    drawStatusWindow(0, &status);
}

/* Closes the status window of showStatusMovePageStatus. */
void closeStatusMovePageStatus(void) {
    freeStatusWindowSprites(0);
    closeStatusWindow(0);
}

/* Shows the Digimon in openAbilityListDisplay's display in window 8, its first skill in
 * openAbilityDisplay's in window 7 once it has its species' level for it, and its
 * status in window 2. */
void showStatusAbilityWidgets(struct StatusScreen *screen) {
    struct StatusParams status;
    struct Params02056940 skill;
    struct Params02054e00 params;
    struct SpeciesData *species;

    buildDigimonRecord(screen->species, &screen->work->digimon);
    screen->work->digimon.expCurve = 0xFF;
    screen->work->digimon.unk1D    = 0xFF;
    params.digimon                 = &screen->work->digimon;
    species                        = loadSpeciesData(params.digimon->species);
    params.window                  = screen->windows[8];
    params.x                       = 1;
    params.y                       = 0;
    params.unkC                    = 7;
    params.unk10                   = 8;
    params.unkE                    = 9;
    params.unk12                   = 0;
    params.unk14[0]                = 1;
    params.unk14[1]                = 2;
    params.unk14[2]                = 3;
    params.unk14[3]                = 4;
    params.unk14[4]                = 5;
    params.unk14[5]                = 6;
    params.unk20                   = 2;
    params.unk22                   = 1;
    params.unk24                   = 2;
    params.unk26                   = 0;
    openAbilityListDisplay(0, &params);
    if (params.digimon->level >= species->unk34) {
        skill.item = params.digimon->skills[0];
    } else {
        skill.item = 0xFFFF;
    }
    skill.window = screen->windows[7];
    skill.x      = 0;
    skill.y      = 4;
    skill.unk6   = 1;
    skill.unk8   = 1;
    skill.unkC   = 3;
    skill.unk10  = 4;
    skill.unkE   = 5;
    skill.unk12  = 2;
    skill.unk14  = 0x50;
    skill.unk16  = 2;
    skill.unk18  = 1;
    openAbilityDisplay(0, &skill);
    MI_CpuFill8(&status, 0, sizeof(status));
    status.digimon = &screen->work->digimon;
    status.window  = screen->windows[2];
    status.x       = 1;
    status.y       = 5;
    status.unk6    = 1;
    status.unk8    = 1;
    status.unk10   = 0;
    status.unk12   = 1;
    status.unk14   = 2;
    status.unk16   = 0xE;
    status.unk24   = 2;
    status.unk26   = 0xC2;
    status.unk28   = 2;
    status.unk2A   = 1;
    status.unk22   = 2;
    status.unk2C   = 0;
    drawStatusWindow(0, &status);
}

/* Closes the status window and the trait displays of showStatusAbilityWidgets. */
void closeStatusAbilityWidgets(void) {
    freeStatusWindowSprites(0);
    closeStatusWindow(0);
    freeAbilityDisplaySprites(0);
    closeAbilityDisplay(0);
    freeAbilityListDisplaySprites(0);
    closeAbilityListDisplay(0);
}

/* Shows openMoveListDisplay's display of the Digimon in window 6 and its first
 * ability in openMoveDisplay's in window 5. */
void showStatusMoveWidgets(struct StatusScreen *screen) {
    struct Params020539ac ability;
    struct Params02053200 params;

    params.window = screen->windows[6];
    params.x      = 0;
    params.y      = 0;
    buildDigimonRecord(screen->species, &screen->work->digimon);
    screen->work->digimon.expCurve = 0xFF;
    screen->work->digimon.unk1D    = 0xFF;
    params.digimon                 = &screen->work->digimon;
    params.unkC                    = 1;
    params.unkE                    = 2;
    params.unk10                   = 0xD0;
    params.unk12                   = 2;
    params.unk14                   = 0;
    openMoveListDisplay(0, &params);
    ability.unkA   = params.digimon->abilities[0];
    ability.unkC   = params.digimon->unk2C[0];
    ability.window = screen->windows[5];
    ability.x      = 1;
    ability.y      = 4;
    ability.unk6   = 1;
    ability.unk8   = 1;
    ability.unk10  = 0;
    ability.unk12  = 1;
    ability.unk14  = 2;
    ability.unk16  = 0;
    ability.unk18  = 2;
    ability.unk1A  = 0;
    openMoveDisplay(0, &ability);
}

/* Closes the technique displays of showStatusMoveWidgets. */
void closeStatusMoveWidgets(void) {
    freeMoveListDisplaySprite(0);
    closeMoveListDisplay(0);
    freeMoveDisplaySprite(0);
    closeMoveDisplay(0);
}

/* Makes the technique menu: the five sprites around the circle, its button
 * group and the sprites' priorities, flags, animations and colors. */
void createStatusTechniqueCircle(struct StatusScreen *screen) {
    struct ButtonGroup *group;
    s32 i;

    createMainSpriteAt(0x3BF, 0xA4, 0x32, 0, 0, 5);
    createMainSpriteAt(0x3BF, 0xB0, 0x54, 0, 0, 4);
    createMainSpriteAt(0x3BF, 0xD8, 0x54, 0, 0, 3);
    createMainSpriteAt(0x3BF, 0xE4, 0x32, 0, 0, 2);
    createMainSpriteAt(0x3BF, 0xC4, 0x1C, 0, 0, 1);
    addMainSpriteFlags(1, 0x10);
    addMainSpriteFlags(2, 0x10);
    addMainSpriteFlags(3, 0x10);
    addMainSpriteFlags(4, 0x10);
    addMainSpriteFlags(5, 0x10);
    setMainSpriteBgPriority(1, 0);
    setMainSpriteBgPriority(2, 0);
    setMainSpriteBgPriority(3, 0);
    setMainSpriteBgPriority(4, 0);
    setMainSpriteBgPriority(5, 0);
    setMainSpriteAnim(1, 0, -1);
    setMainSpriteAnim(2, 6, -1);
    setMainSpriteAnim(3, 0xE, -1);
    setMainSpriteAnim(4, 0xB, -1);
    setMainSpriteAnim(5, 5, -1);
    screen->buttons = createButtonGroup(0x38, screen->unk4C, handleStatusTechniqueCircleButtons);
    for (i = 0; i < 2; i++) {
        addRectButton(data_ov006_0229f1e8[i * 4], data_ov006_0229f1e8[i * 4 + 1], data_ov006_0229f1e8[i * 4 + 2],
                      data_ov006_0229f1e8[i * 4 + 3], 0, screen->buttons);
    }
    group          = findTask(screen->buttons);
    group->work[0] = 0;
    group->work[1] = 1;
    group->work[2] = 2;
    group->work[3] = 3;
    group->work[4] = 4;
    setMainSpriteUnk1D(1, (u16) (group->work[0] + 0x40));
    setMainSpriteUnk1D(2, (u16) (group->work[1] + 0x40));
    setMainSpriteUnk1D(3, (u16) (group->work[2] + 0x40));
    setMainSpriteUnk1D(4, (u16) (group->work[3] + 0x40));
    setMainSpriteUnk1D(5, (u16) (group->work[4] + 0x40));
    group->work[5] = 0;
    group->work[6] = 0;
}

/* Sets work[6] of the page's button group to 20. */
void triggerStatusTechniqueCircleClose(struct StatusScreen *screen) {
    struct ButtonGroup *group = findTask(screen->buttons);

    group->work[6] = 20;
}

/* Frees main screen sprites 1 to 5 and closes the button group of
 * createStatusTechniqueCircle. */
void closeStatusTechniqueCircle(struct StatusScreen *screen) {
    freeMainSprite(1);
    freeMainSprite(2);
    freeMainSprite(3);
    freeMainSprite(4);
    freeMainSprite(5);
    if (screen->buttons == -1) {
        return;
    }
    closeButtonGroup(screen->buttons);
    screen->buttons = -1;
}

/* Whether the page has no button group. */
u8 isStatusButtonGroupClosed(struct StatusScreen *screen) {
    return screen->buttons == -1;
}

/* The callback of the status screen's technique buttons: opens them on a
 * circle, then handles the technique picked, and closes them on the reverse. */
void handleStatusTechniqueCircleButtons(s16 button, s16 cursor, struct ButtonGroup *group) {
    s32 taskId;
    s32 changed;
    struct StatusScreen *screen;
    u8 *work;
    struct Sprite *sprite;
    s16 angle;
    u16 rank;

    screen  = findTask(STATUS_SCREEN_TASK_ID);
    taskId  = getTaskId(group);
    work    = (u8 *) &group->work[5];
    changed = FALSE;
    getTouchX();
    getTouchY();
    switch (group->work[6]) {
        case 0:
            work[0] = 0x22;
            work[1] = 0xFF;
            group->work[6]++;
            return;
        case 1:
            clearMainSpriteFlags(1, 0x10);
            clearMainSpriteFlags(2, 0x10);
            clearMainSpriteFlags(3, 0x10);
            clearMainSpriteFlags(4, 0x10);
            clearMainSpriteFlags(5, 0x10);
            if ((s16) (work[0] + 4) >= 0xFF) {
                work[0] = 0xFF;
                group->work[6]++;
            } else {
                work[0] += 4;
            }
            work[1] -= 4;
            if (work[1] <= 0x22) {
                work[1] = 0x22;
            }
            angle = work[0] - 0x40;
            if (angle < 0) {
                angle += 0xFF;
            }
            angle %= 0x100;
            sprite    = getMainSprite(1);
            sprite->x = (COSINE_TABLE[angle] * work[1]) / 256 + 0xC4;
            sprite->y = (SINE_TABLE[angle] * work[1]) / 256 + 0x3C;
            angle += 0x33;
            if (angle < 0) {
                angle += 0xFF;
            }
            angle %= 0x100;
            sprite    = getMainSprite(2);
            sprite->x = (COSINE_TABLE[angle] * work[1]) / 256 + 0xC4;
            sprite->y = (SINE_TABLE[angle] * work[1]) / 256 + 0x3C;
            angle += 0x33;
            if (angle < 0) {
                angle += 0xFF;
            }
            angle %= 0x100;
            sprite    = getMainSprite(3);
            sprite->x = (COSINE_TABLE[angle] * work[1]) / 256 + 0xC4;
            sprite->y = (SINE_TABLE[angle] * work[1]) / 256 + 0x3C;
            angle += 0x33;
            if (angle < 0) {
                angle += 0xFF;
            }
            angle %= 0x100;
            sprite    = getMainSprite(4);
            sprite->x = (COSINE_TABLE[angle] * work[1]) / 256 + 0xC4;
            sprite->y = (SINE_TABLE[angle] * work[1]) / 256 + 0x3C;
            angle += 0x33;
            if (angle < 0) {
                angle += 0xFF;
            }
            angle %= 0x100;
            sprite    = getMainSprite(5);
            sprite->x = (COSINE_TABLE[angle] * work[1]) / 256 + 0xC4;
            sprite->y = (SINE_TABLE[angle] * work[1]) / 256 + 0x3C;
            return;
        case 2:
            switch (screen->unk4C) {
                case 0:
                    setMainSpriteAnim(1, 1, -1);
                    break;
                case 1:
                    setMainSpriteAnim(2, 7, -1);
                    break;
            }
            createNarrowTextWindow((u16) (screen->unk4C + 6), &screen->work->text[1], 2, 0, 2, 0);
            group->work[6] = 0xA;
            return;
        case 0x14:
            work[0] = 0xFF;
            work[1] = 0x22;
            group->work[6]++;
            return;
        case 0x15:
            work[0] -= 8;
            if (work[0] <= 0x22) {
                work[0] = 0x22;
                group->work[6]++;
            }
            if ((s16) (work[1] + 8) >= 0xFF) {
                work[1] = 0xFF;
            } else {
                work[1] += 8;
            }
            angle = work[0] - 0x40;
            if (angle < 0) {
                angle += 0xFF;
            }
            angle %= 0x100;
            sprite    = getMainSprite(1);
            sprite->x = (COSINE_TABLE[angle] * work[1]) / 256 + 0xC4;
            sprite->y = (SINE_TABLE[angle] * work[1]) / 256 + 0x3C;
            angle += 0x33;
            if (angle < 0) {
                angle += 0xFF;
            }
            angle %= 0x100;
            sprite    = getMainSprite(2);
            sprite->x = (COSINE_TABLE[angle] * work[1]) / 256 + 0xC4;
            sprite->y = (SINE_TABLE[angle] * work[1]) / 256 + 0x3C;
            angle += 0x33;
            if (angle < 0) {
                angle += 0xFF;
            }
            angle %= 0x100;
            sprite    = getMainSprite(3);
            sprite->x = (COSINE_TABLE[angle] * work[1]) / 256 + 0xC4;
            sprite->y = (SINE_TABLE[angle] * work[1]) / 256 + 0x3C;
            angle += 0x33;
            if (angle < 0) {
                angle += 0xFF;
            }
            angle %= 0x100;
            sprite    = getMainSprite(4);
            sprite->x = (COSINE_TABLE[angle] * work[1]) / 256 + 0xC4;
            sprite->y = (SINE_TABLE[angle] * work[1]) / 256 + 0x3C;
            angle += 0x33;
            if (angle < 0) {
                angle += 0xFF;
            }
            angle %= 0x100;
            sprite    = getMainSprite(5);
            sprite->x = (COSINE_TABLE[angle] * work[1]) / 256 + 0xC4;
            sprite->y = (SINE_TABLE[angle] * work[1]) / 256 + 0x3C;
            return;
        case 0x16:
            closeStatusTechniqueCircle(screen);
            return;
        case 0xA:
            switch (button) {
                case 0:
                    if (screen->unk4C != button) {
                        playSound(0);
                        screen->unk4C = button;
                        changed       = TRUE;
                    }
                    break;
                case 1:
                    if (screen->unk4C != button) {
                        playSound(0);
                        screen->unk4C = button;
                        changed       = TRUE;
                    }
                    break;
                case 2:
                case 3:
                case 4:
                    return;
            }
            if (changed == TRUE) {
                createNarrowTextWindow((u16) (screen->unk4C + 6), &screen->work->text[1], 2, 0, 2, 0);
                setMainSpriteAnim(1, 0, -1);
                setMainSpriteAnim(2, 6, -1);
                setMainSpriteAnim(3, 0xE, -1);
                setMainSpriteAnim(4, 0xB, -1);
                setMainSpriteAnim(5, 5, -1);
                switch (screen->unk4C) {
                    case 0:
                        setMainSpriteAnim(1, 1, -1);
                        rank = group->work[0];
                        if (group->work[1] < rank) {
                            group->work[1]++;
                        }
                        if (group->work[2] < rank) {
                            group->work[2]++;
                        }
                        if (group->work[3] < rank) {
                            group->work[3]++;
                        }
                        if (group->work[4] < rank) {
                            group->work[4]++;
                        }
                        group->work[0] = 0;
                        break;
                    case 1:
                        setMainSpriteAnim(2, 7, -1);
                        rank = group->work[1];
                        if (group->work[0] < rank) {
                            group->work[0]++;
                        }
                        if (group->work[2] < rank) {
                            group->work[2]++;
                        }
                        if (group->work[3] < rank) {
                            group->work[3]++;
                        }
                        if (group->work[4] < rank) {
                            group->work[4]++;
                        }
                        group->work[1] = 0;
                        break;
                }
                /* match depends on setMainSpriteUnk1D being called without
                 * sprite_draw.h's u8 prototype, whose truncation would add a mask. */
                setMainSpriteUnk1D(1, (u16) (group->work[0] + 0x40));
                setMainSpriteUnk1D(2, (u16) (group->work[1] + 0x40));
                setMainSpriteUnk1D(3, (u16) (group->work[2] + 0x40));
                setMainSpriteUnk1D(4, (u16) (group->work[3] + 0x40));
                setMainSpriteUnk1D(5, (u16) (group->work[4] + 0x40));
            }
            if (((getPadPressed() & PAD_BUTTON_A) != 0 && getTouchHeld() == 0) || takeButtonGroupTap(taskId) != 0) {
                switch (screen->unk4C) {
                    case 0:
                        playSound(1);
                        screen->state = 0x3F2;
                        break;
                    case 1:
                        playSound(1);
                        screen->state = 0x7DA;
                        break;
                }
            }
            return;
    }
}

/* Opens a button for each entry of the Digimon's skills list, up to seven, the
 * first one chosen: its color, one of the six from 0x31, is brightened. */
void openStatusTechniqueButtons(struct StatusScreen *screen) {
    s32 count;
    s32 i;

    buildDigimonRecord(screen->species, &screen->work->digimon);
    for (count = 0; count < 7; count++) {
        if (screen->work->digimon.skills[count] == 0xFFFF) {
            break;
        }
    }
    screen->cursor  = 0;
    screen->buttons = createButtonGroup(0x30, screen->cursor, handleStatusTechniqueButton);
    for (i = 0; i < count; i++) {
        addRectButton(data_ov006_0229f210[i * 4], data_ov006_0229f210[i * 4 + 1], data_ov006_0229f210[i * 4 + 2],
                      data_ov006_0229f210[i * 4 + 3], 0, screen->buttons);
    }
    findTask(screen->buttons);
    shiftMainPalette((s16) (screen->cursor + 0x31), 1, 8);
}

/* Closes the buttons of openStatusTechniqueButtons and gives the six colors back. */
void closeStatusTechniqueButtons(struct StatusScreen *screen) {
    shiftMainPalette(0x31, 6, 0);
    if (screen->buttons == -1) {
        return;
    }
    closeButtonGroup(screen->buttons);
    screen->buttons = -1;
}

/* The callback of the status screen's technique buttons: a touch moves the
 * cursor and lights its color, and shows the technique's details, X or the
 * rectangle at (160, 132) plays it. */
void handleStatusTechniqueButton(s16 button, s16 cursor, struct ButtonGroup *group) {
    s32 changed;
    struct StatusScreen *screen;
    struct SpeciesData *species;

    screen = findTask(STATUS_SCREEN_TASK_ID);
    getTaskId(group);
    changed = FALSE;
    getTouchX();
    getTouchY();
    switch (button) {
        case 0:
            if (screen->cursor != button) {
                screen->cursor = button;
                changed        = TRUE;
            }
            break;
        case 1:
            if (screen->cursor != button) {
                screen->cursor = button;
                changed        = TRUE;
            }
            break;
        case 2:
            if (screen->cursor != button) {
                screen->cursor = button;
                changed        = TRUE;
            }
            break;
        case 3:
            if (screen->cursor != button) {
                screen->cursor = button;
                changed        = TRUE;
            }
            break;
        case 4:
            if (screen->cursor != button) {
                screen->cursor = button;
                changed        = TRUE;
            }
            break;
        case 5:
            if (screen->cursor != button) {
                screen->cursor = button;
                changed        = TRUE;
            }
            break;
    }
    if (changed == TRUE) {
        shiftMainPalette(0x31, 6, 0);
        shiftMainPalette((s16) (screen->cursor + 0x31), 1, 8);
        switch (screen->cursor) {
            case 0:
                buildDigimonRecord(screen->species, &screen->work->digimon);
                species = loadSpeciesData(screen->work->digimon.species);
                if (screen->work->digimon.level >= species->unk34) {
                    setAbilityDisplayItem(0, screen->work->digimon.skills[0]);
                } else {
                    setAbilityDisplayItem(0, 0xFFFF);
                }
                break;
            case 1:
                buildDigimonRecord(screen->species, &screen->work->digimon);
                species = loadSpeciesData(screen->work->digimon.species);
                if (screen->work->digimon.level >= species->unk35[0]) {
                    setAbilityDisplayItem(0, screen->work->digimon.skills[1]);
                } else {
                    setAbilityDisplayItem(0, 0xFFFF);
                }
                break;
            case 2:
                buildDigimonRecord(screen->species, &screen->work->digimon);
                species = loadSpeciesData(screen->work->digimon.species);
                if (screen->work->digimon.level >= species->unk35[1]) {
                    setAbilityDisplayItem(0, screen->work->digimon.skills[2]);
                } else {
                    setAbilityDisplayItem(0, 0xFFFF);
                }
                break;
            case 3:
                buildDigimonRecord(screen->species, &screen->work->digimon);
                species = loadSpeciesData(screen->work->digimon.species);
                if (screen->work->digimon.level >= species->unk35[2]) {
                    setAbilityDisplayItem(0, screen->work->digimon.skills[3]);
                } else {
                    setAbilityDisplayItem(0, 0xFFFF);
                }
                break;
            case 4:
                buildDigimonRecord(screen->species, &screen->work->digimon);
                setAbilityDisplayItem(0, screen->work->digimon.skills[4]);
                break;
            case 5:
                buildDigimonRecord(screen->species, &screen->work->digimon);
                setAbilityDisplayItem(0, screen->work->digimon.skills[5]);
                break;
        }
    }
    if ((getPadPressed() & 0x4) != 0 || isTapInRect(0xA0, 0x84, 0x4C, 0x10) != 0) {
        buildDigimonRecord(screen->species, &screen->work->digimon);
        screen->work->digimon.expCurve = 0xFF;
        screen->work->digimon.unk1D    = 0xFF;
        toggleAbilityListDisplay(0, &screen->work->digimon);
    }
}

/* Whether the touch screen was tapped in the rectangle, its edges included. */
BOOL isRectTappedInclusive(s32 x, s32 y, s32 width, s32 height) {
    s16 touchX;
    s16 touchY;

    if (getTouchTap() == 0) {
        return FALSE;
    }
    touchX = getTouchX();
    touchY = getTouchY();
    if (x <= touchX && x + width >= touchX && y <= touchY && y + height >= touchY) {
        return TRUE;
    }
    return FALSE;
}

const s16 data_ov006_0229f1e8[5 * 4] = {
    0xb0, 8, 0x28, 0x28, 0xd0, 0x1e, 0x28, 0x28, 0xc4, 0x40, 0x28, 0x28, 0x9c, 0x40, 0x28, 0x28, 0x90, 0x1e, 0x28, 0x28,
};
const s16 data_ov006_0229f210[6 * 4] = {
    0x10, 0x20, 0xe0, 0x10, 0x10, 0x30, 0xe0, 0x10, 0x10, 0x40, 0xe0, 0x10,
    0x10, 0x50, 0xe0, 0x10, 0x10, 0x60, 0xe0, 0x10, 0x10, 0x70, 0xe0, 0x10,
};
s32 STATUS_SCREEN_TASK_ID;
struct StatusScreen *STATUS_SCREEN;
struct BgGraphics data_ov006_0229f4cc;
struct BgGraphics data_ov006_0229f4fc;
struct BgGraphics data_ov006_0229f4e4;
