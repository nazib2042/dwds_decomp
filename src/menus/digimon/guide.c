#include "menus/digimon/guide.h"
#include "battle/characters/chr.h"
#include "battle/characters/chr_draw.h"
#include "battle/characters/chr_system.h"
#include "battle/characters/data.h"
#include "engine/bg/bg_affine.h"
#include "engine/bg/bg_layers.h"
#include "engine/bg/bg_load.h"
#include "engine/bg/bg_screen.h"
#include "engine/data.h"
#include "engine/digimon/game_data.h"
#include "engine/digimon/species_flags.h"
#include "engine/gfx/gfx_files.h"
#include "engine/input/touch.h"
#include "engine/libs.h"
#include "engine/palette/palette_buffers.h"
#include "engine/palette/palette_fade.h"
#include "engine/palette/palette_upload.h"
#include "engine/save/game_state.h"
#include "engine/save/save_data.h"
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
#include "engine/ui/dial.h"
#include "engine/window/window.h"
#include "engine/window/window_draw.h"
#include "field/actors/actor_commands.h"
#include "field/actors/actor_create.h"
#include "field/actors/actor_facing.h"
#include "field/actors/actor_files.h"
#include "field/actors/actor_tasks.h"
#include "field/actors/actor_walk.h"
#include "field/actors/route_run.h"
#include "menus/digimon/data.h"
#include "menus/digimon/guide_slides.h"
#include "menus/widgets/menu_displays.h"
#include "menus/widgets/scroll_bar.h"
#include "menus/widgets/text_list.h"
#include "menus/widgets/window_anim.h"
#include "nitro/g2.h"
#include "nitro/g2d.h"
#include "nitro/mi.h"
#include "nitro/mmap.h"
#include "nitro/pad.h"
#include "title/title_menu.h"

/* Whether the guide has closed. */
u8 isDigimonGuideClosed(void) {
    return DIGIMON_GUIDE == NULL;
}

/* Frees all the guide made but its task, as it closes. */
void closeDigimonGuide(struct DigimonGuide *guide) {
    void *block;

    block = guide->work;
    heapFree(block);
    guide->work = NULL;
    if (guide->unk70 != NULL) {
        block = guide->unk70;
        heapFree(block);
        guide->unk70 = NULL;
    }
    if (guide->unk74 != NULL) {
        block = guide->unk74;
        heapFree(block);
        guide->unk74 = NULL;
    }
    stopSubPaletteEffectsButFades(GUIDE_SUB_PALETTE_EFFECT);
    stopMainPaletteEffectsButFades(GUIDE_MAIN_PALETTE_EFFECT);
    freeMainSprites();
    freeSubSprites();
    removeAllMainBattleChrs();
    removeAllSubBattleChrs();
    endBattleChrs();
    deleteSubActors();
    endSubActorTask();
    closeGuideScrollBar(guide);
    freeGuideBackgroundFiles();
    freeGuideDialGraphics();
    freeGuideCursorSprite();
    closeGuideOrderDial(guide);
    if (guide->listWindow != 0xFF) {
        closeWindow(guide->listWindow);
        guide->listWindow = 0xFF;
    }
    if (guide->unk5F != 0xFF) {
        closeWindow(guide->unk5F);
        guide->unk5F = 0xFF;
    }
    if (guide->unk61 != 0xFF) {
        closeWindow(guide->unk61);
        guide->unk61 = 0xFF;
    }
    if (guide->nameWindow != 0xFF) {
        closeWindow(guide->nameWindow);
        guide->nameWindow = 0xFF;
    }
    if (guide->tabWindow != 0xFF) {
        closeWindow(guide->tabWindow);
        guide->tabWindow = 0xFF;
    }
    if (guide->pageButtons != -1) {
        closeButtonGroup(guide->pageButtons);
        guide->pageButtons = -1;
    }
    if (guide->arrowButtons != -1) {
        closeButtonGroup(guide->arrowButtons);
        guide->arrowButtons = -1;
    }
    if (guide->rowButtons != -1) {
        closeButtonGroup(guide->rowButtons);
        guide->rowButtons = -1;
    }
    if (guide->tabButtons != -1) {
        closeButtonGroup(guide->tabButtons);
        guide->tabButtons = -1;
    }
    if (guide->unk40 != -1) {
        closeButtonGroup(guide->unk40);
        guide->unk40 = -1;
    }
    if (guide->chrButton != -1) {
        closeButtonGroup(guide->chrButton);
        guide->chrButton = -1;
    }
    freeGuideListRows(guide);
    freeGuideNameText();
    freeGuideShortNameText();
    freeGuideTexts();
    freeGuideHelpText();
    freeGuideRecordLabelText();
    freeGuideRecordTexts();
    freeGuideProfileTexts();
    freeAllGfxSlotBuffers();
}

/* Opens the Digimon guide: loads its overlays, clears its state, starts its task and creates its
 * work and lists. */
void openDigimonGuide(void) {
    struct DigimonGuide *guide;

    loadOverlay(OVERLAY_MODE_BATTLE_CHARS);
    loadOverlay(OVERLAY_MODE_DIGIMON_MENU);
    CLEAR(&data_ov006_0229f570, sizeof(data_ov006_0229f570));
    data_ov006_0229f540 = -1;
    CLEAR(&data_ov006_0229f770, sizeof(data_ov006_0229f770));
    CLEAR(&data_ov006_0229f6a8, sizeof(struct TextWindow));
    CLEAR(&data_ov006_0229f680, sizeof(struct TextWindow));
    CLEAR(&data_ov006_0229f658, sizeof(struct TextWindow));
    CLEAR(&data_ov006_0229f630, sizeof(struct TextWindow));
    CLEAR(&data_ov006_0229f720, sizeof(struct TextWindow));
    CLEAR(&data_ov006_0229f6d0, sizeof(struct TextWindow));
    CLEAR(data_ov006_0229f810, sizeof(data_ov006_0229f810));
    setupDisplayModeScreens(8);
    startSubActorTaskWithVram(0x40);
    initMainBattleChrs(0x200);
    initSubBattleChrs(0x200);
    guide             = createTask(tickDigimonGuide, 0x11A);
    DIGIMON_GUIDE     = guide;
    guide->task.onEnd = NULL;
    guide->work       = heapAlloc(sizeof(struct DigimonGuideWork), 4);
    memset(guide->work, 0, sizeof(struct DigimonGuideWork));
    copyGuideSpeciesData(guide);
    data_ov006_0229f548 = (u16 *) guide->work;
    fillGuideSpeciesListById(guide->work->lists[0]);
    fillGuideSpeciesListByTableOrder(guide->work->lists[1]);
    sortGuideSpeciesByUnk3(guide->work->lists[2]);
    sortGuideSpeciesByMeetCount(guide->work->lists[3]);
    clearGuideSpeciesList(guide->work->lists[4]);
    guide->orderDial    = -1;
    guide->dialAngle    = 0;
    guide->listWindow   = 0xFF;
    guide->cursor       = 0;
    guide->rows         = 8;
    guide->scroll       = 0;
    guide->prevScroll   = -1;
    guide->maxScroll    = 0x17F - guide->rows;
    guide->chrChanged   = 0;
    guide->actorState   = 0;
    guide->order        = 0;
    guide->dialTurn     = 0;
    guide->slide        = 0;
    guide->seenCount    = countListedSpeciesFlags640();
    guide->unk80        = countSpeciesFlags7D0();
    guide->scrollBar    = -1;
    guide->list         = -1;
    guide->rowButtons   = -1;
    guide->arrowButtons = -1;
    guide->pageButtons  = -1;
    guide->tabButtons   = -1;
    guide->unk40        = -1;
    guide->chrButton    = -1;
    guide->orderDial    = -1;
    guide->listWindow   = 0xFF;
    guide->unk5F        = 0xFF;
    guide->unk61        = 0xFF;
    guide->nameWindow   = 0xFF;
    guide->tabWindow    = 0xFF;
    guide->unk70        = NULL;
    guide->unk74        = NULL;
    loadGuideBackgroundFiles();
    uploadGuideBackgrounds();
    data_ov006_0229f530 = 0;
    data_ov006_0229f534 = 0;
    data_ov006_0229f528 = 0;
    data_ov006_0229f538 = 0;
    data_ov006_0229f52c = 0;
    data_ov006_0229f524 = 0;
    loadGuideFonts();
    loadGuideDialGraphics();
    showGuideDialBackground();
    data_ov006_0229f52c = -0xD0;
    scrollMainBg3(-0xD0, data_ov006_0229f524);
    createMainSpriteAt(0x22B, 0xA4, 0xB0, 0xC, 0, 0x10);
    setMainSpriteBgPriority(0x10, 0);
    createMainSpriteAt(0x3AA, 0, 0, 0, 0, 0);
    createSubSpriteAt(0x3AA, 0, 0x120, 0, 0, 0);
    createMainSpriteAt(0x3B8, 0x48, -0x90, 5, 0, 5);
    setMainSpriteBgPriority(5, 1);
    createSubSpriteAt(0x3B8, 0x48, 0x90, 1, 0, 1);
    setSubSpriteBgPriority(5, 0);
    guide->orderSprites[0] = createMainSprite(0x3A3, 0, 0, 2, 0);
    guide->orderSprites[1] = createMainSprite(0x3A4, 0, 0, 2, 0);
    guide->orderSprites[2] = createMainSprite(0x3A5, 0, 0, 2, 0);
    guide->orderSprites[3] = createMainSprite(0x3A6, 0, 0, 2, 0);
    createMainSpriteAt(0x3BC, 0x4E, 0x5C, 7, 0, 0xA);
    createMainSpriteAt(0x3AB, 0x44, 0x3A, 8, 0, 0xB);
    addMainSpriteFlags(0xB, 0x10);
    setMainSpriteBgPriority(0xB, 1);
    createGuideSubSprites();
    createMainSpriteAt(0x1F7, 0x14, 0xA8, 0xA, 0, 0xE);
}

/* Opens the guide: loads its overlays and clears its state, makes its task
 * and work, loads its fonts and graphics, and places its sprites. */
/* Rebuilds what freeGuideBeforeStatusScreen freed, with the guide's sprites and BG3
 * scroll. */
void restoreDigimonGuide(void) {
    struct DigimonGuide *guide;

    setupDisplayModeScreens(8);
    initMainBattleChrs(0x200);
    initSubBattleChrs(0x200);
    startSubActorTaskWithVram(0x40);
    guide = DIGIMON_GUIDE;
    loadGuideBackgroundFiles();
    uploadGuideBackgrounds();
    loadGuideFonts();
    loadGuideDialGraphics();
    showGuideDialBackground();
    data_ov006_0229f52c = -0xD0;
    scrollMainBg3(-0xD0, data_ov006_0229f524);
    createMainSpriteAt(0x22B, 0xA4, 0xB0, 0xC, 0, 0x10);
    setMainSpriteBgPriority(0x10, 0);
    createMainSpriteAt(0x3AA, 0, 0, 0, 0, 0);
    createSubSpriteAt(0x3AA, 0, 0x120, 0, 0, 0);
    createMainSpriteAt(0x3B8, 0x48, -0x90, 5, 0, 5);
    setMainSpriteBgPriority(5, 1);
    createSubSpriteAt(0x3B8, (s16) (data_ov006_0229f530 + 0x48), (s16) (data_ov006_0229f534 + 0x90), 1, 0, 1);
    setSubSpriteBgPriority(5, 0);
    guide->orderSprites[0] = createMainSprite(0x3A3, 0, 0, 2, 0);
    guide->orderSprites[1] = createMainSprite(0x3A4, 0, 0, 2, 0);
    guide->orderSprites[2] = createMainSprite(0x3A5, 0, 0, 2, 0);
    guide->orderSprites[3] = createMainSprite(0x3A6, 0, 0, 2, 0);
    createMainSpriteAt(0x3BC, 0x4E, 0x5C, 7, 0, 0xA);
    createMainSpriteAt(0x3AB, 0x44, 0x3A, 8, 0, 0xB);
    addMainSpriteFlags(0xB, 0x10);
    setMainSpriteBgPriority(0xB, 1);
    createGuideSubSprites();
    createGuideSlideSprites();
    getMainSprite(6)->x = 0x98;
    getMainSprite(7)->x = 0x98;
    getMainSprite(8)->x = 0x98;
    getMainSprite(9)->x = 0x98;
    createMainSpriteAt(0x1F7, 0x14, 0xA8, 0xA, 0, 0xE);
    startGuideActorWalkIn();
    guide->state++;
}

/* Frees what the guide shows, but not its task or its work, and clears both
 * screens, before openStatusScreen takes them over with the Digimon of the
 * cursor's row; restoreDigimonGuide makes it all again. */
void freeGuideBeforeStatusScreen(struct DigimonGuide *guide) {
    void *block;

    block = guide->unk70;
    if (block != NULL) {
        heapFree(block);
        guide->unk70 = NULL;
    }
    block = guide->unk74;
    if (block != NULL) {
        heapFree(block);
        guide->unk74 = NULL;
    }
    stopSubPaletteEffectsButFades(GUIDE_SUB_PALETTE_EFFECT);
    stopMainPaletteEffectsButFades(GUIDE_MAIN_PALETTE_EFFECT);
    freeMainSprites();
    freeSubSprites();
    removeAllMainBattleChrs();
    removeAllSubBattleChrs();
    endBattleChrs();
    deleteSubActors();
    endSubActorTask();
    freeGuideBackgroundFiles();
    freeGuideDialGraphics();
    freeGuideCursorSprite();
    closeGuideOrderDial(guide);
    if (guide->listWindow != 0xFF) {
        closeWindow(guide->listWindow);
        guide->listWindow = 0xFF;
    }
    if (guide->unk5F != 0xFF) {
        closeWindow(guide->unk5F);
        guide->unk5F = 0xFF;
    }
    if (guide->unk61 != 0xFF) {
        closeWindow(guide->unk61);
        guide->unk61 = 0xFF;
    }
    if (guide->nameWindow != 0xFF) {
        closeWindow(guide->nameWindow);
        guide->nameWindow = 0xFF;
    }
    if (guide->tabWindow != 0xFF) {
        closeWindow(guide->tabWindow);
        guide->tabWindow = 0xFF;
    }
    if (guide->pageButtons != -1) {
        closeButtonGroup(guide->pageButtons);
        guide->pageButtons = -1;
    }
    if (guide->arrowButtons != -1) {
        closeButtonGroup(guide->arrowButtons);
        guide->arrowButtons = -1;
    }
    if (guide->rowButtons != -1) {
        closeButtonGroup(guide->rowButtons);
        guide->rowButtons = -1;
    }
    if (guide->tabButtons != -1) {
        closeButtonGroup(guide->tabButtons);
        guide->tabButtons = -1;
    }
    if (guide->unk40 != -1) {
        closeButtonGroup(guide->unk40);
        guide->unk40 = -1;
    }
    if (guide->chrButton != -1) {
        closeButtonGroup(guide->chrButton);
        guide->chrButton = -1;
    }
    clearGuideFontSlots();
    freeGuideNameText();
    freeGuideShortNameText();
    freeGuideTexts();
    freeGuideHelpText();
    freeGuideProfileTexts();
    freeGuideRecordLabelText();
    freeGuideRecordTexts();
    freeAllGfxSlotBuffers();
    clearGuideScreenBuffers();
}

/* Runs the Digimon guide's task: its state machine, then redraws its
 * backgrounds and sprites every frame. */
void tickDigimonGuide(void) {
    s32 i;
    struct DigimonGuide *guide;
    s32 number;

    guide = (struct DigimonGuide *) getCurrentTask();
    switch (guide->state) {
        case 0x0:
            createGuideListWindow(guide);
            createGuideUnk5FWindow(guide);
            createGuideRecordTexts(guide);
            createGuideList(guide);
            setupGuideSlide(0, &data_ov006_0229f52c, -0x60, 6);
            guide->slide = 0;
            guide->dialAngle -= 0xa0;
            guide->state++;
            break;
        case 0x1:
            guide->state++;
            break;
        case 0x2: {
            s32 done;
            s32 slideDone;
            s32 done2;
            s32 moved;
            s16 angle;

            done      = slideGuideListWindowIn(guide);
            slideDone = stepGuideSlide(0);
            done2     = slideGuideUnk5FWindowLeft(guide);
            if (guide->slide > -0x60) {
                guide->slide -= 4;
                guide->dialAngle -= 4;
                angle = guide->dialAngle;
                if (angle < 0) {
                    angle += 0x100;
                }
                angle %= 0x100;
                rotateMainBg3((u8) angle);
                guide->dialAngle = angle;
                moved            = 0;
            } else {
                moved = 1;
            }
            if (done != 0 && slideDone != 0 && done2 != 0 && moved != 0) {
                guide->state++;
            }
            break;
        }
        case 0x3:
            createGuideOrderDial(guide);
            createGuideScrollBar(guide);
            createGuidePageButtons(guide);
            createGuideScrollArrows(guide);
            createGuideRowButtons(guide);
            setMainSpriteAnim(0xA, 1, 1);
            clearMainSpriteFlags(0xB, 0x10);
            guide->state++;
            break;
        case 0x4:
            guide->state = 0xA;
            break;
        case 0xA: {
            struct DialTask *dial;

            dial = getDial(guide->orderDial);
            if (getPadPressed() & 0x200) {
                guide->dialTurn = 1;
            } else if (getPadPressed() & 0x100) {
                guide->dialTurn = 2;
            }
            switch (guide->dialTurn) {
                case 1:
                    if (getTouchHeld() != 0) {
                        guide->dialTurn = 0;
                    } else {
                        turnDial(guide->orderDial, 4);
                        if (getDialAngle(guide->orderDial) % dial->step == 0) {
                            guide->dialTurn = 0;
                            dial->unk1F     = 1;
                        }
                    }
                    break;
                case 2:
                    if (getTouchHeld() != 0) {
                        guide->dialTurn = 0;
                    } else {
                        turnDial(guide->orderDial, -4);
                        if (getDialAngle(guide->orderDial) % dial->step == 0) {
                            guide->dialTurn = 0;
                            dial->unk1F     = 1;
                        }
                    }
                    break;
            }
            if (dial->unk1E != 0 || guide->dialTurn != 0) {
                setMainSpriteAnim(0xA, 0, 1);
            } else if (dial->unk1F == 1 && getMainSpriteAnim(0xA) == 0) {
                setMainSpriteAnim(0xA, 1, 1);
            }
            guide->dialAngle = getDialAngle(guide->orderDial);
            guide->scroll    = getScrollBarPos(guide->scrollBar);
            setTextListPos(guide->list, guide->scroll);
            if (guide->scroll != guide->prevScroll) {
                guide->prevScroll = guide->scroll;
                markGuideCharacterChanged();
                for (i = 0; i < 8; i++) {
                    if (data_ov006_0229f548[guide->scroll + i] == 0xFFFE || data_ov006_0229f548[guide->scroll + i] == 0xFFFF ||
                        getSpeciesFlag640(data_ov006_0229f548[guide->scroll + i]) == 0) {
                        addMainSpriteFlags(data_ov006_0229f610[i], 0x10);
                    } else {
                        clearMainSpriteFlags(data_ov006_0229f610[i], 0x10);
                    }
                    if (data_ov006_0229f548[guide->scroll + i] != 0xFFFE && data_ov006_0229f548[guide->scroll + i] != 0xFFFF) {
                        if (guide->order == 0) {
                            number = guide->scroll + i;
                        } else if ((u16) (s16) (guide->order - 1) <= 2) {
                            for (number = 0; number < SPECIES_COUNT; number++) {
                                if (guide->work->lists[0][number] == data_ov006_0229f548[guide->scroll + i]) {
                                    break;
                                }
                            }
                        }
                        number++;
                    } else {
                        number = data_ov006_0229f548[guide->scroll + i];
                    }
                    drawGuideRowNumber((u16) number, 0xC, (s16) (i * 2 + 1), (s16) (0x91 + i * 10), guide->listWindow);
                }
            }
            updateGuideOrderDial(guide);
            break;
        }
        case 0xB:
            closeBackButton();
            closeGuideOrderDial(guide);
            closeGuideScrollBar(guide);
            closeGuidePageButtons(guide);
            closeGuideScrollArrows(guide);
            closeGuideRowButtons(guide);
            setMainSpriteAnim(0xA, 0, 1);
            addMainSpriteFlags(0xB, 0x10);
            guide->state++;
            break;
        case 0xC:
            guide->state = 0x14;
            break;
        case 0x14: {
            struct WindowCloseParams params;

            createGuideSlideSprites();
            setupGuideSlide(0, &data_ov006_0229f534, 0x120, 8);
            setupGuideSlide(1, &data_ov006_0229f538, -0x120, -8);
            setupGuideSlide(2, &data_ov006_0229f52c, -0xD0, -6);
            createGuideUnk61Window(guide);
            createGuideNameWindow(guide);
            loadGuideTexts();
            params.window = guide->unk5F;
            params.flags  = 2;
            startWindowClose(&params);
            guide->state++;
            break;
        }
        case 0x15: {
            s32 a;
            s32 b;
            s32 c;

            a = stepGuideSlide(2);
            c = slideGuideListWindowOut(guide);
            b = isWindowCloseDone(guide->unk5F);
            if (a != 0 && b != 0 && c != 0) {
                closeGuideListWindow(guide);
                closeGuideUnk5FWindow(guide);
                freeGuideListRows(guide);
                freeGuideRecordTexts();
                guide->state++;
            }
            break;
        }
        case 0x16: {
            s32 a;
            s32 b;
            s32 c;
            s32 d;

            a = stepGuideSlide(0);
            b = stepGuideSlide(1);
            c = slideGuideUnk61WindowDown(guide);
            d = slideGuideNameWindowDown(guide);
            if (a != 0 && b != 0 && c != 0 && d != 0) {
                createGuideTabWindow(guide);
                guide->state++;
            }
            break;
        }
        case 0x17:
            startGuideActorWalkIn();
            guide->state++;
            break;
        case 0x18: {
            s32 a;
            s32 b;

            a = slideGuideTabWindowIn(guide);
            b = stepGuideSlideSprites();
            if (a != 0 && b != 0) {
                guide->state++;
            }
            break;
        }
        case 0x19:
            guide->state = 0x1E;
            break;
        case 0x1E:
            createGuideTabButtons(guide);
            createGuideCursorStepButtons(guide);
            createGuideBattleCharacterButton(guide);
            showGuideShortName(guide);
            showGuideName(guide);
            showGuideHelpText(guide);
            createBackButton((s16 *) &guide->state, 0x406, 0x10, 0xa8, 0x30, 0x10, 2);
            guide->state++;
            break;
        case 0x1F:
            break;
        case 0x406: {
            struct WindowCloseParams params;

            hideGuideSubSprites();
            freeGuideNameText();
            freeGuideShortNameText();
            freeGuideHelpText();
            freeGuideTexts();
            closeGuideTabButtons(guide);
            closeGuideCursorStepButtons(guide);
            closeGuideBattleCharacterButton(guide);
            startGuideActorWalkOut();
            freeGuideSlideSprites();
            removeGuideCursorSprite();
            params.window = guide->tabWindow;
            params.flags  = 6;
            startWindowClose(&params);
            params.window = guide->nameWindow;
            params.flags  = 6;
            startWindowClose(&params);
            guide->state++;
            break;
        }
        case 0x407: {
            s32 done;

            done = isWindowCloseDone(guide->tabWindow);
            isWindowCloseDone(guide->nameWindow);
            if (done != 0) {
                closeGuideUnk61Window(guide);
                guide->tabWindow  = 0xFF;
                guide->nameWindow = 0xFF;
                REG_DB_BLDCNT     = 0;
                guide->state++;
            }
            break;
        }
        case 0x408:
            setupGuideSlide(0, &data_ov006_0229f534, 0, -8);
            setupGuideSlide(1, &data_ov006_0229f538, 0, 8);
            guide->state++;
            break;
        case 0x409: {
            s32 a;
            s32 b;

            a = stepGuideSlide(0);
            b = stepGuideSlide(1);
            if (a != 0 && b != 0) {
                guide->state++;
            }
            break;
        }
        case 0x40A:
            guide->state = 0;
            break;
        case 0x7EE:
            if (guide->pageButtons != -1) {
                closeButtonGroup(guide->pageButtons);
                guide->pageButtons = -1;
            }
            if (guide->arrowButtons != -1) {
                closeButtonGroup(guide->arrowButtons);
                guide->arrowButtons = -1;
            }
            if (guide->rowButtons != -1) {
                closeButtonGroup(guide->rowButtons);
                guide->rowButtons = -1;
            }
            if (guide->tabButtons != -1) {
                closeButtonGroup(guide->tabButtons);
                guide->tabButtons = -1;
            }
            if (guide->unk40 != -1) {
                closeButtonGroup(guide->unk40);
                guide->unk40 = -1;
            }
            if (guide->chrButton != -1) {
                closeButtonGroup(guide->chrButton);
                guide->chrButton = -1;
            }
            if ((*(s16 *) &guide->work->unk747C)++ < 0x10) {
                break;
            }
            closeBackButton();
            freeGuideBeforeStatusScreen(guide);
            guide->state++;
            return;
        case 0x7EF:
            openStatusScreen(data_ov006_0229f548[guide->scroll + guide->cursor]);
            guide->state++;
            return;
        case 0x7F0:
            if (isStatusScreenClosed() == 0) {
                return;
            }
            restoreDigimonGuide();
            hideMainLayers(0x1F);
            hideSubLayers(0x1F);
            return;
        case 0x7F1: {
            struct Window *window;

            createGuideUnk61Window(guide);
            window = getWindow(guide->unk61);
            setWindowRedrawRect(guide->unk61, window->x, 0x21);
            createGuideNameWindow(guide);
            window = getWindow(guide->nameWindow);
            setWindowRedrawRect(guide->nameWindow, window->x, 3);
            guide->state++;
            break;
        }
        case 0x7F2: {
            struct Window *window;

            createGuideTabWindow(guide);
            window = getWindow(guide->tabWindow);
            setWindowRedrawRect(guide->tabWindow, 1, window->y);
            G2S_SetBlendAlpha(2, 0x3D, 10, 6);
            loadGuideTexts();
            guide->state++;
            break;
        }
        case 0x7F3:
            showGuideName(guide);
            showGuideShortName(guide);
            showGuideHelpText(guide);
            guide->state++;
            break;
        case 0x7F4:
            createGuideTabButtons(guide);
            createGuideCursorStepButtons(guide);
            createGuideBattleCharacterButton(guide);
            guide->state++;
            break;
        case 0x7F5:
            showMainLayers(0x1F);
            showSubLayers(0x1F);
            fadeInMainPalette(0, 0x100, 0, 0, 2);
            fadeInMainPalette(0x900, 0x100, 0, 0, 2);
            fadeInMainPalette(0xA00, 0x800, 0, 0, 2);
            fadeInSubPalette(0, 0x100, 0, 0, 2);
            fadeInSubPalette(0x900, 0x100, 0, 0, 2);
            fadeInSubPalette(0xA00, 0x800, 0, 0, 2);
            guide->wait = 0x10;
            guide->state++;
            break;
        case 0x7F6:
            if (guide->wait > 0) {
                guide->wait--;
                break;
            }
            markGuideCharacterChanged();
            guide->state++;
            break;
        case 0x7F7:
            createBackButton((s16 *) &guide->state, 0x406, 0x10, 0xa8, 0x30, 0x10, 2);
            guide->state = 0x1F;
            break;
        case 0x384:
            guide->state++;
            break;
        case 0x385:
            closeDigimonGuide(guide);
            guide->state++;
            return;
        case 0x386:
            clearGuideScreenBuffers();
            endTask(DIGIMON_GUIDE);
            DIGIMON_GUIDE = NULL;
            return;
    }
    scrollMainBg3(data_ov006_0229f52c, data_ov006_0229f524);
    setMainBg3Center(0x64, 0x64);
    rotateMainBg3((u8) guide->dialAngle);
    updateGuideBattleCharacters(guide);
    placeGuideBattleCharacters();
    placeGuideScrollAndRowSprites(guide);
    tickGuideCursorActor(guide);
    layoutGuideOrderSprites(guide);
}

/* Follows the order dial: when its order changes, points the guide at the new
 * order's list, redraws and flags the rows' numbers, and plays a sound. */
void updateGuideOrderDial(struct DigimonGuide *guide) {
    s32 order;
    s32 i;
    s32 number;

    order = getDialValue(guide->orderDial);
    if (order == guide->order) {
        return;
    }
    guide->order = order;
    switch (guide->order + 1) {
        case 1:
            data_ov006_0229f548 = guide->work->lists[0];
            setTextListRowData(guide->list, (s32) data_ov006_0229f548);
            markGuideCharacterChanged();
            break;
        case 4:
            data_ov006_0229f548 = guide->work->lists[1];
            setTextListRowData(guide->list, (s32) data_ov006_0229f548);
            markGuideCharacterChanged();
            break;
        case 3:
            data_ov006_0229f548 = guide->work->lists[2];
            setTextListRowData(guide->list, (s32) data_ov006_0229f548);
            markGuideCharacterChanged();
            break;
        case 2:
            data_ov006_0229f548 = guide->work->lists[3];
            setTextListRowData(guide->list, (s32) data_ov006_0229f548);
            markGuideCharacterChanged();
            break;
        case 0:
            data_ov006_0229f548 = guide->work->lists[4];
            setTextListRowData(guide->list, (s32) data_ov006_0229f548);
            markGuideCharacterChanged();
            break;
    }
    for (i = 0; i < 8; i++) {
        if (data_ov006_0229f548[guide->scroll + i] == 0xFFFE || data_ov006_0229f548[guide->scroll + i] == 0xFFFF ||
            getSpeciesFlag640(data_ov006_0229f548[guide->scroll + i]) == 0) {
            addMainSpriteFlags(data_ov006_0229f610[i], 0x10);
        } else {
            clearMainSpriteFlags(data_ov006_0229f610[i], 0x10);
        }
        if (data_ov006_0229f548[guide->scroll + i] != 0xFFFE && data_ov006_0229f548[guide->scroll + i] != 0xFFFF) {
            if (guide->order == 0) {
                number = guide->scroll + i;
            } else if ((u16) (s16) (guide->order - 1) <= 2) {
                for (number = 0; number < SPECIES_COUNT; number++) {
                    if (guide->work->lists[0][number] == data_ov006_0229f548[guide->scroll + i]) {
                        break;
                    }
                }
            }
            number++;
        } else {
            number = data_ov006_0229f548[guide->scroll + i];
        }
        drawGuideRowNumber((u16) number, 0xC, (s16) (i * 2 + 1), (s16) (0x91 + i * 10), guide->listWindow);
    }
    if (guide->order != -1) {
        playSound(0xE);
    }
}

/* Lays out the four order sprites around the dial: each at its angle's place
 * on the circle, scaled down away from its angle's centre with its BG
 * priority 1. */
void layoutGuideOrderSprites(struct DigimonGuide *guide) {
    s16 angle;
    s16 scaleAngle;
    s16 x;
    s16 y;
    union Fixed16 scaleX;
    union Fixed16 scaleY;

    setMainSpriteBgPriority(guide->orderSprites[0], 1);
    angle = 0xe0 - guide->dialAngle;
    if (angle < 0) {
        angle += 0x100;
    }
    angle %= 0x100;
    x = (s16) ((COSINE_TABLE[angle] * 0x58) / 256);
    y = (s16) ((SINE_TABLE[angle] * 0x58) / 256);
    x += data_ov006_0229f52c + 0x64;
    y += data_ov006_0229f524 + 0x64;
    setMainSpritePos(guide->orderSprites[0], x, y);
    scaleAngle = 0x100 - guide->dialAngle;
    if (scaleAngle < 0) {
        scaleAngle += 0x100;
    }
    scaleAngle %= 0x100;
    if (scaleAngle > 0xc0) {
        scaleX.value = scaleY.value = 0x8000 + (scaleAngle - 0xc0) * 0x400 / 2;
    } else if (scaleAngle < 0x40) {
        scaleX.value = scaleY.value = 0x8000 + (0x40 - scaleAngle) * 0x400 / 2;
    } else {
        scaleX.value = scaleY.value = 0x8000;
    }
    setMainSpriteScale(guide->orderSprites[0], scaleX, scaleY);
    setMainSpriteBgPriority(guide->orderSprites[1], 1);
    angle -= 0x40;
    if (angle < 0) {
        angle += 0x100;
    }
    angle %= 0x100;
    x = (s16) ((COSINE_TABLE[angle] * 0x58) / 256);
    y = (s16) ((SINE_TABLE[angle] * 0x58) / 256);
    x += data_ov006_0229f52c + 0x64;
    y += data_ov006_0229f524 + 0x64;
    setMainSpritePos(guide->orderSprites[1], x, y);
    scaleAngle -= 0x40;
    if (scaleAngle < 0) {
        scaleAngle += 0x100;
    }
    scaleAngle %= 0x100;
    if (scaleAngle > 0xc0) {
        scaleX.value = scaleY.value = 0x8000 + (scaleAngle - 0xc0) * 0x400 / 2;
    } else if (scaleAngle < 0x40) {
        scaleX.value = scaleY.value = 0x8000 + (0x40 - scaleAngle) * 0x400 / 2;
    } else {
        scaleX.value = scaleY.value = 0x8000;
    }
    setMainSpriteScale(guide->orderSprites[1], scaleX, scaleY);
    setMainSpriteBgPriority(guide->orderSprites[2], 1);
    angle -= 0x40;
    if (angle < 0) {
        angle += 0x100;
    }
    angle %= 0x100;
    x = (s16) ((COSINE_TABLE[angle] * 0x58) / 256);
    y = (s16) ((SINE_TABLE[angle] * 0x58) / 256);
    x += data_ov006_0229f52c + 0x64;
    y += data_ov006_0229f524 + 0x64;
    setMainSpritePos(guide->orderSprites[2], x, y);
    scaleAngle -= 0x40;
    if (scaleAngle < 0) {
        scaleAngle += 0x100;
    }
    scaleAngle %= 0x100;
    if (scaleAngle > 0xc0) {
        scaleX.value = scaleY.value = 0x8000 + (scaleAngle - 0xc0) * 0x400 / 2;
    } else if (scaleAngle < 0x40) {
        scaleX.value = scaleY.value = 0x8000 + (0x40 - scaleAngle) * 0x400 / 2;
    } else {
        scaleX.value = scaleY.value = 0x8000;
    }
    setMainSpriteScale(guide->orderSprites[2], scaleX, scaleY);
    setMainSpriteBgPriority(guide->orderSprites[3], 1);
    angle -= 0x40;
    if (angle < 0) {
        angle += 0x100;
    }
    angle %= 0x100;
    x = (s16) ((COSINE_TABLE[angle] * 0x58) / 256);
    y = (s16) ((SINE_TABLE[angle] * 0x58) / 256);
    x += data_ov006_0229f52c + 0x64;
    y += data_ov006_0229f524 + 0x64;
    setMainSpritePos(guide->orderSprites[3], x, y);
    scaleAngle -= 0x40;
    if (scaleAngle < 0) {
        scaleAngle += 0x100;
    }
    scaleAngle %= 0x100;
    if (scaleAngle > 0xc0) {
        scaleX.value = scaleY.value = 0x8000 + (scaleAngle - 0xc0) * 0x400 / 2;
    } else if (scaleAngle < 0x40) {
        scaleX.value = scaleY.value = 0x8000 + (0x40 - scaleAngle) * 0x400 / 2;
    } else {
        scaleX.value = scaleY.value = 0x8000;
    }
    setMainSpriteScale(guide->orderSprites[3], scaleX, scaleY);
}

/* Has updateGuideBattleCharacters show the Digimon of the cursor's row. */
void markGuideCharacterChanged(void) {
    if (DIGIMON_GUIDE != NULL) {
        DIGIMON_GUIDE->chrChanged = 1;
    }
}

/* Once the cursor's Digimon changed, makes it battle character 0 of each
 * screen, above sub screen sprite 1 and main screen sprite 5 (see
 * placeGuideBattleCharacters), or removes the character for an empty entry. */
void updateGuideBattleCharacters(struct DigimonGuide *guide) {
    u16 id;
    s32 chr;
    struct SpriteOffset *offset;
    struct Sprite *sprite;

    if (guide->chrChanged == 0) {
        return;
    }
    guide->chrChanged = 0;
    id                = data_ov006_0229f548[guide->scroll + guide->cursor];
    if (id == 0xFFFE || id == 0xFFFF) {
        removeSubBattleChr(0);
        return;
    }
    chr    = getSpeciesFormNumber(id);
    offset = getSpriteOffset(chr);
    sprite = getSubSprite(1);
    startSubBattleChrPlaceTask(chr, sprite->x + offset->x, sprite->y + offset->y, 0, 0, 0, 0, 0, 4, guide->task.priority, 1);
    sprite = getMainSprite(5);
    startMainBattleChrPlaceTask(chr, sprite->x + offset->x, sprite->y + offset->y, 0, 0, 0, 0, 0, 8, guide->task.priority);
}

/* Places the Digimon's battle character on each screen above its sprite, sub
 * screen sprite 1 and main screen sprite 5, which follow the screens' scroll
 * (data_ov006_0229f530 and data_ov006_0229f534). */
void placeGuideBattleCharacters(void) {
    struct Sprite *subSprite;
    struct Sprite *mainSprite;
    struct BattleChr *subChr;
    struct BattleChr *mainChr;
    struct SpriteOffset *offset;

    subChr     = getSubBattleChr(0);
    mainChr    = getMainBattleChr(0);
    subSprite  = getSubSprite(1);
    mainSprite = getMainSprite(5);
    if (subSprite != NULL) {
        subSprite->x = data_ov006_0229f530 + 0x48;
        subSprite->y = data_ov006_0229f534 + 0x90;
    }
    if (subChr != NULL) {
        offset    = getSpriteOffset(subChr->chr);
        subChr->x = subSprite->x + offset->x;
        subChr->y = subSprite->y - 0x60 + offset->y;
    }
    if (mainSprite != NULL) {
        mainSprite->x = data_ov006_0229f530 + 0x48;
        mainSprite->y = data_ov006_0229f534 - 0x90;
    }
    if (mainChr != NULL) {
        offset     = getSpriteOffset(mainChr->chr);
        mainChr->x = mainSprite->x + offset->x;
        mainChr->y = mainSprite->y - 0x60 + offset->y;
    }
    setSubSpriteBgPriority(1, 3);
    setMainSpriteBgPriority(5, 3);
    setSubBattleChrPriority(0, 3);
    setMainBattleChrPriority(0, 3);
}

/* Has tickGuideCursorActor walk the cursor's Digimon in. */
void startGuideActorWalkIn(void) {
    if (DIGIMON_GUIDE != NULL) {
        DIGIMON_GUIDE->actorState = 1;
    }
}

/* Has tickGuideCursorActor walk it out. */
void startGuideActorWalkOut(void) {
    if (DIGIMON_GUIDE != NULL) {
        DIGIMON_GUIDE->actorState = 1001;
    }
}

/* Walks the cursor's Digimon in from the left as sub screen actor 0 (made by
 * createSubActor), or walks it back out and deletes it, waiting for each walk.
 * The cast is that of createSubActor's u16 id, which its header doesn't give
 * yet. */
void tickGuideCursorActor(struct DigimonGuide *guide) {
    struct Actor *actor;

    switch (guide->actorState) {
        case 0:
            break;
        case 1:
            if (data_ov006_0229f548[guide->scroll + guide->cursor] == 0xFFFE ||
                data_ov006_0229f548[guide->scroll + guide->cursor] == 0xFFFF) {
                guide->actorState = 0;
                return;
            }
            guide->actorState++;
            createSubActor((u16) getSpeciesKey(data_ov006_0229f548[guide->scroll + guide->cursor]), -0x20, 0x38, 0x10, 0);
            setSubActorPriority(0, 0);
            walkSubActorTo(0, 0, 0xE0, 0x38, 2);
            break;
        case 2:
            if (getSubActor(0) == NULL) {
                guide->actorState = 0;
                return;
            }
            if (isSubActorWalkDone(0) != 0) {
                guide->actorState++;
            }
            break;
        case 3:
            actor = getSubActor(0);
            if (actor == NULL) {
                guide->actorState = 0;
                return;
            }
            fixSubActorFacing(0);
            setActorAnimation(actor, 0x11);
            guide->actorState = 0;
            break;
        case 1001:
            stopSubActorWalk(0);
            freeSubActorFacing(0);
            walkSubActorTo(0, 0, -0x20, 0x38, 3);
            guide->actorState++;
            break;
        case 1002:
            if (getSubActor(0) == NULL) {
                guide->actorState = 0;
                return;
            }
            if (isSubActorWalkDone(0) != 0) {
                guide->actorState++;
            }
            break;
        case 1003:
            endSubActor(0);
            guide->actorState = 0;
            break;
    }
}

/* Places sprite 0 of each screen by the scroll, and the rows' sprites at the
 * left of the rows. */
void placeGuideScrollAndRowSprites(struct DigimonGuide *guide) {
    s32 i;
    struct Sprite *subSprite;
    struct Sprite *mainSprite;
    struct Window *window;
    s32 row;

    subSprite  = getSubSprite(0);
    mainSprite = getMainSprite(0);
    if (subSprite != NULL && mainSprite != NULL) {
        subSprite->x  = data_ov006_0229f528;
        subSprite->y  = data_ov006_0229f538 + 0x120;
        mainSprite->x = data_ov006_0229f528;
        mainSprite->y = data_ov006_0229f538;
    }
    window = getWindow(guide->listWindow);
    if (window == NULL) {
        return;
    }
    for (i = 0, row = 1; i < 8; i++, row += 2) {
        mainSprite    = getMainSprite(data_ov006_0229f610[i]);
        mainSprite->x = window->x * 8 + 8;
        mainSprite->y = (window->y + row) * 8;
    }
}

/* Loads the window frames (loadGuideListWindowFrame) and the graphics of two
 * backgrounds, entries 0xF and 4 of data_0213537c (/dat/bg/m_bg02 and
 * md_flame00). */
void loadGuideBackgroundFiles(void) {
    const char **files;

    loadGuideListWindowFrame();
    files                           = getBgGraphicsFiles(0xF);
    data_ov006_0229f5a0.paletteFile = loadPaletteFile(&data_ov006_0229f5a0.palette, files[0]);
    data_ov006_0229f5a0.charFile    = loadCharFile(&data_ov006_0229f5a0.chars, files[1]);
    data_ov006_0229f5a0.screenFile  = loadScreenFile(&data_ov006_0229f5a0.screen, files[2]);
    files                           = getBgGraphicsFiles(4);
    data_ov006_0229f5b8.paletteFile = loadPaletteFile(&data_ov006_0229f5b8.palette, files[0]);
    data_ov006_0229f5b8.charFile    = loadCharFile(&data_ov006_0229f5b8.chars, files[1]);
    data_ov006_0229f5b8.screenFile  = loadScreenFile(&data_ov006_0229f5b8.screen, files[2]);
}

/* Frees the files loadGuideBackgroundFiles loaded. */
void freeGuideBackgroundFiles(void) {
    void *file;

    file = data_ov006_0229f5a0.paletteFile;
    if (file != NULL) {
        heapFree(file);
        data_ov006_0229f5a0.paletteFile = NULL;
    }
    file = data_ov006_0229f5a0.charFile;
    if (file != NULL) {
        heapFree(file);
        data_ov006_0229f5a0.charFile = NULL;
    }
    file = data_ov006_0229f5a0.screenFile;
    if (file != NULL) {
        heapFree(file);
        data_ov006_0229f5a0.screenFile = NULL;
    }
    file = data_ov006_0229f5b8.paletteFile;
    if (file != NULL) {
        heapFree(file);
        data_ov006_0229f5b8.paletteFile = NULL;
    }
    file = data_ov006_0229f5b8.charFile;
    if (file != NULL) {
        heapFree(file);
        data_ov006_0229f5b8.charFile = NULL;
    }
    file = data_ov006_0229f5b8.screenFile;
    if (file != NULL) {
        heapFree(file);
        data_ov006_0229f5b8.screenFile = NULL;
    }
}

/* Loads the guide's two background graphics, their palettes and effects,
 * copies their backgrounds and sets the background offsets. */
void uploadGuideBackgrounds(void) {
    struct VramCopy copy     = {0};
    struct ScreenCopy screen = {0};
    struct CharacterData *chars;
    struct NNSG2dPaletteData *palette;
    struct ScreenData *screenData;
    s32 size;

    chars     = data_ov006_0229f5a0.chars;
    copy.src  = chars->data;
    copy.dest = (void *) G2_GetBG0CharPtr();
    copy.size = chars->size;
    queueVramTransfer(&copy);
    palette = data_ov006_0229f5a0.palette;
    size    = getPaletteSize((s32) data_ov006_0229f5a0.paletteFile, palette);
    loadMainPalette(0, (u16) (size >> 1), (s32) palette->pRawData);
    GUIDE_MAIN_PALETTE_EFFECT = startMainPaletteFlash(2, 0xE, 6, 1, 10000);
    screenData                = data_ov006_0229f5a0.screen;
    *(u8 *) &screen.bg        = 0;
    screen.src                = screenData->data;
    screen.width              = 0x20;
    screen.height             = 0x20;
    screen.srcWidth           = 0x20;
    screen.srcHeight          = 0x20;
    screen.unk2               = 0;
    screen.unk4               = 0;
    screen.x                  = 0;
    screen.y                  = 0;
    screen.srcX               = 0;
    screen.srcY               = 0;
    copyMainBgScreenAndFlush((u8 *) &screen);
    chars     = data_ov006_0229f5b8.chars;
    copy.src  = chars->data;
    copy.dest = (void *) (G2_GetBG2CharPtr() + 0x7000);
    copy.size = chars->size;
    queueVramTransfer(&copy);
    palette = data_ov006_0229f5b8.palette;
    size    = getPaletteSize((s32) data_ov006_0229f5b8.paletteFile, palette);
    loadMainPalette(0xD0, (u16) (size >> 1), (s32) palette->pRawData);
    screen.bg        = 2;
    screen.unk2      = 0x380;
    screen.unk4      = 0xD;
    screen.x         = 0;
    screen.y         = 0;
    screen.srcX      = 0;
    screen.srcY      = 0;
    screen.width     = 0x20;
    screen.height    = 0x20;
    screen.src       = data_ov006_0229f5b8.screen->data;
    screen.srcWidth  = 0x20;
    screen.srcHeight = 0x20;
    copyMainBgScreenAndFlush((u8 *) &screen);
    chars     = data_ov006_0229f5a0.chars;
    copy.src  = chars->data;
    copy.dest = (void *) G2S_GetBG0CharPtr();
    copy.size = chars->size;
    queueVramTransfer(&copy);
    palette = data_ov006_0229f5a0.palette;
    size    = getPaletteSize((s32) data_ov006_0229f5a0.paletteFile, palette);
    loadSubPalette(0, (u16) (size >> 1), (s32) palette->pRawData);
    GUIDE_SUB_PALETTE_EFFECT = startSubPaletteFlash(2, 0xE, 6, 1, 10000);
    screen.bg                = 0;
    screen.unk2              = 0;
    screen.unk4              = 0;
    screen.x                 = 0;
    screen.y                 = 0;
    screen.srcX              = 0;
    screen.srcY              = 0;
    screen.width             = 0x20;
    screen.height            = 0x20;
    screen.src               = data_ov006_0229f5a0.screen->data;
    screen.srcWidth          = 0x20;
    screen.srcHeight         = 0x20;
    copySubBgScreenAndFlush((u8 *) &screen);
    setMainBgOffset(0, 0, 0);
    setMainBgOffset(1, 0, 0);
    setMainBgOffset(2, 0, 0);
}

/* Clears both screens' backgrounds and sprites and switches their blending
 * off, as clearScreens does. */
void clearGuideScreenBuffers(void) {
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

/* Loads the graphics of entry 0xE of data_0213537c, /dat/bg/m_kaiten
 * (probably the order dial's: "kaiten" is Japanese for turning). */
void loadGuideDialGraphics(void) {
    const char **files;

    files                           = getBgGraphicsFiles(0xE);
    data_ov006_0229f588.paletteFile = loadPaletteFile(&data_ov006_0229f588.palette, files[0]);
    data_ov006_0229f588.charFile    = loadCharFile(&data_ov006_0229f588.chars, files[1]);
    data_ov006_0229f588.screenFile  = loadScreenFile(&data_ov006_0229f588.screen, files[2]);
}

/* Frees the graphics loadGuideDialGraphics loaded. */
void freeGuideDialGraphics(void) {
    void *file;

    file = data_ov006_0229f588.paletteFile;
    if (file != NULL) {
        heapFree(file);
        data_ov006_0229f588.paletteFile = NULL;
    }
    file = data_ov006_0229f588.charFile;
    if (file != NULL) {
        heapFree(file);
        data_ov006_0229f588.charFile = NULL;
    }
    file = data_ov006_0229f588.screenFile;
    if (file != NULL) {
        heapFree(file);
        data_ov006_0229f588.screenFile = NULL;
    }
}

/* Loads the main screen background data_ov006_0229f588 into graphics slot 2,
 * sets up its BG3, and scrolls it to (-0x60, 0x2e) with a 100 degree center. */
void showGuideDialBackground(void) {
    struct VramCopy copy     = {0};
    struct ScreenCopy screen = {0};
    struct CharacterData *chars;
    struct NNSG2dPaletteData *palette;
    s32 size;

    chars     = data_ov006_0229f588.chars;
    copy.src  = chars->data;
    copy.dest = (void *) G2_GetBG3CharPtr();
    copy.size = chars->size;
    queueVramTransfer(&copy);
    palette = data_ov006_0229f588.palette;
    size    = getPaletteSize((s32) data_ov006_0229f588.paletteFile, palette);
    loadMainPalette(0x100, (u16) (size >> 1), (s32) palette->pRawData);
    screen.bg        = 3;
    screen.unk2      = 0;
    screen.unk4      = 0;
    screen.x         = 0;
    screen.y         = 0;
    screen.srcX      = 0;
    screen.srcY      = 0;
    screen.width     = 0x20;
    screen.height    = 0x20;
    screen.src       = data_ov006_0229f588.screen->data;
    screen.srcWidth  = 0x20;
    screen.srcHeight = 0x20;
    copyMainBgScreenAndFlush((u8 *) &screen);
    data_ov006_0229f52c = -0x60;
    data_ov006_0229f524 = 0x2e;
    scrollMainBg3(-0x60, 0x2e);
    setMainBg3Center(0x64, 0x64);
    rotateMainBg3(0);
}

/* Frees the cursor Digimon's sub screen sprite, then makes a new one from
 * the species' entry in data_ov006_0229f36c at offset 0x39 of its record. */
void refreshGuideCursorSprite(struct DigimonGuide *guide) {
    struct SpeciesData *species;

    freeGuideCursorSprite();
    freeSubSprite(data_ov006_0229f540);
    data_ov006_0229f540 = -1;
    species             = getGuideSpeciesData(data_ov006_0229f548[guide->scroll + guide->cursor]);
    data_ov006_0229f540 = createSubSprite(data_ov006_0229f36c[species->unk35[4]], 0x18, 0x38, 7, 0);
}

/* Frees the sub screen sprite refreshGuideCursorSprite makes for the cursor's
 * Digimon. */
void freeGuideCursorSprite(void) {
    freeSubSprite(data_ov006_0229f540);
    data_ov006_0229f540 = -1;
}

/* Does nothing; the callbacks of the tab buttons and of sprites 12 and 13
 * call it. */
void doNothingGuideCallback(void) {}

/* The same as freeGuideCursorSprite. */
void removeGuideCursorSprite(void) {
    freeSubSprite(data_ov006_0229f540);
    data_ov006_0229f540 = -1;
}

/* Loads the window frame of /dat/bg/m_listbg00 (entry 0xD of data_0213537c)
 * into graphics slot 0 of the main screen and slot 1 of the sub screen,
 * emptying them first. */
void loadGuideListWindowFrame(void) {
    void *files = getBgGraphicsFiles(0xD);

    setMainWindowBackgrounds(2, 1);
    releaseFontSlot(0);
    loadMainGfxFileOnCurrentBg(files, 0, -1, 2);
    setSubWindowBackgrounds(2, 1);
    releaseFontSlot(1);
    loadSubGfxFileOnCurrentBg(files, 1, -1, 2);
}

/* The windows below are made off their screen, then slid in or out a tile a
 * frame by the functions after them, which return 1 once there (or once the
 * window is gone). */

/* The window of the list's rows. */
void createGuideListWindow(struct DigimonGuide *guide) {
    struct WindowParams params;

    params.flags      = 0;
    params.x          = 32;
    params.y          = 1;
    params.gfxSlot    = 0;
    params.unk8       = 0;
    params.unkA       = 0;
    params.width      = 18;
    params.height     = 18;
    params.unk10      = 0;
    params.unk12      = 0;
    params.unk14      = 0xFFFF;
    params.unk16      = 0xFFFF;
    params.unk18      = 0xFFFF;
    params.callback   = NULL;
    guide->listWindow = createWindow(&params);
}

/* Closes the list's window. */
void closeGuideListWindow(struct DigimonGuide *guide) {
    if (guide->listWindow != 0xFF) {
        closeWindow(guide->listWindow);
        guide->listWindow = 0xFF;
    }
}

/* Slides the list's window left, to x 14. */
s32 slideGuideListWindowIn(struct DigimonGuide *guide) {
    s32 done = 0;
    struct Window *window;
    s16 x;
    s16 y;

    window = getWindow(guide->listWindow);
    if (window == NULL) {
        return 1;
    }
    x = window->x - 1;
    y = window->y;
    if (x <= 14) {
        x    = 14;
        done = 1;
    }
    setWindowRedrawRect(guide->listWindow, x, y);
    return done;
}

/* Slides the list's window right, out to x 32. */
s32 slideGuideListWindowOut(struct DigimonGuide *guide) {
    s32 done = 0;
    struct Window *window;
    s16 x;
    s16 y;

    window = getWindow(guide->listWindow);
    if (window == NULL) {
        return 1;
    }
    x = window->x + 1;
    y = window->y;
    if (x >= 32) {
        x    = 32;
        done = 1;
    }
    setWindowRedrawRect(guide->listWindow, x, y);
    return done;
}

/* Window unk5F, 15 by 18 tiles, at x 32. */
void createGuideUnk5FWindow(struct DigimonGuide *guide) {
    struct WindowParams params;

    params.flags    = 1;
    params.x        = 32;
    params.y        = 4;
    params.gfxSlot  = 1;
    params.unk8     = 18;
    params.unkA     = 0;
    params.width    = 15;
    params.height   = 18;
    params.unk10    = 0;
    params.unk12    = 0;
    params.unk14    = 0xFFFF;
    params.unk16    = 0xFFFF;
    params.unk18    = 0xFFFF;
    params.callback = NULL;
    guide->unk5F    = createWindow(&params);
}

/* Closes window unk5F. */
void closeGuideUnk5FWindow(struct DigimonGuide *guide) {
    if (guide->unk5F != 0xFF) {
        closeWindow(guide->unk5F);
        guide->unk5F = 0xFF;
    }
}

/* Slides window unk5F left, to x 17. */
s32 slideGuideUnk5FWindowLeft(struct DigimonGuide *guide) {
    s32 done = 0;
    struct Window *window;
    s16 x;
    s16 y;

    window = getWindow(guide->unk5F);
    if (window == NULL) {
        return 1;
    }
    x = window->x - 1;
    y = window->y;
    if (x <= 17) {
        x    = 17;
        done = 1;
    }
    setWindowRedrawRect(guide->unk5F, x, y);
    return done;
}

/* Window unk61, 17 by 14 tiles, at y -14. */
void createGuideUnk61Window(struct DigimonGuide *guide) {
    struct WindowParams params;

    params.flags    = 1;
    params.x        = 16;
    params.y        = -14;
    params.gfxSlot  = 1;
    params.unk8     = 0;
    params.unkA     = 18;
    params.width    = 17;
    params.height   = 14;
    params.unk10    = 0;
    params.unk12    = 0;
    params.unk14    = 0xFFFF;
    params.unk16    = 0xFFFF;
    params.unk18    = 0xFFFF;
    params.callback = NULL;
    guide->unk61    = createWindow(&params);
}

/* Closes window unk61. */
void closeGuideUnk61Window(struct DigimonGuide *guide) {
    if (guide->unk61 != 0xFF) {
        closeWindow(guide->unk61);
        guide->unk61 = 0xFF;
    }
}

/* Slides window unk61 down, to y 33. */
s32 slideGuideUnk61WindowDown(struct DigimonGuide *guide) {
    s32 done = 0;
    struct Window *window;
    s16 x;
    s16 y;

    window = getWindow(guide->unk61);
    if (window == NULL) {
        return 1;
    }
    x = window->x;
    y = window->y + 1;
    if (y >= 33) {
        y    = 33;
        done = 1;
    }
    setWindowRedrawRect(guide->unk61, x, y);
    return done;
}

/* The name window, 17 by 14 tiles, at y -44. */
void createGuideNameWindow(struct DigimonGuide *guide) {
    struct WindowParams params;

    params.flags      = 0;
    params.x          = 16;
    params.y          = -44;
    params.gfxSlot    = 1;
    params.unk8       = 0;
    params.unkA       = 18;
    params.width      = 17;
    params.height     = 14;
    params.unk10      = 0;
    params.unk12      = 0;
    params.unk14      = 0xFFFF;
    params.unk16      = 0xFFFF;
    params.unk18      = 0xFFFF;
    params.callback   = NULL;
    guide->nameWindow = createWindow(&params);
}

/* Slides the name window down, to y 3. */
s32 slideGuideNameWindowDown(struct DigimonGuide *guide) {
    s32 done = 0;
    struct Window *window;
    s16 x;
    s16 y;

    window = getWindow(guide->nameWindow);
    if (window == NULL) {
        return 1;
    }
    x = window->x;
    y = window->y + 1;
    if (y >= 3) {
        y    = 3;
        done = 1;
    }
    setWindowRedrawRect(guide->nameWindow, x, y);
    return done;
}

/* The tab window, 31 by 19 tiles, at x -32. */
void createGuideTabWindow(struct DigimonGuide *guide) {
    struct WindowParams params;

    params.flags     = 1;
    params.x         = -32;
    params.y         = 4;
    params.gfxSlot   = 1;
    params.unk8      = 33;
    params.unkA      = 0;
    params.width     = 31;
    params.height    = 19;
    params.unk10     = 0;
    params.unk12     = 0;
    params.unk14     = 0xFFFF;
    params.unk16     = 0xFFFF;
    params.unk18     = 0xFFFF;
    params.callback  = NULL;
    guide->tabWindow = createWindow(&params);
}

/* Slides the tab window right, two tiles a frame, to x 1, blending it over
 * the screen behind it. */
s32 slideGuideTabWindowIn(struct DigimonGuide *guide) {
    s32 done = 0;
    struct Window *window;
    s16 x;
    s16 y;

    window = getWindow(guide->tabWindow);
    if (window == NULL) {
        return 1;
    }
    x = window->x + 2;
    y = window->y;
    if (x >= 1) {
        x    = 1;
        done = 1;
    }
    setWindowRedrawRect(guide->tabWindow, x, y);
    G2S_SetBlendAlpha(2, 0x3D, 10, 6);
    return done;
}

/* Clears the inside of the tab window, 30 by 20 tiles from tile (2, 3). */
void clearGuideTabWindow(struct DigimonGuide *guide) {
    fillWindowMap24(guide->tabWindow, 2, 3, 30, 20, 0);
    redrawWindow(guide->tabWindow);
}

/* The dial that picks the order of the list, set to the current one. */
void createGuideOrderDial(struct DigimonGuide *guide) {
    struct {
        s16 unk0;
        s16 unk2;
        s16 unk4;
        s16 unk6;
        s16 unk8;
        s16 count; /* of positions */
        s16 value;
    } params;

    params.unk0      = 4;
    params.unk2      = 0x92;
    params.unk4      = 0x64;
    params.unk6      = 0x20;
    params.count     = 4;
    params.unk8      = 0x30;
    params.value     = guide->order;
    guide->orderDial = openDial((struct DialParams *) &params);
}

/* Closes the order dial. */
void closeGuideOrderDial(struct DigimonGuide *guide) {
    closeDial(guide->orderDial);
    guide->orderDial = -1;
}

/* The scroll bar of the list, and its sprite. */
void createGuideScrollBar(struct DigimonGuide *guide) {
    struct {
        s16 value;
        s16 rows;  /* shown */
        s16 count; /* the bar's range is count less rows */
        s16 x;
        s16 y;
        s16 width;
        s16 height;
        u32 sprite;
        s16 spriteX; /* the sprite's offset */
        s16 spriteY;
    } params;

    guide->scrollBarSprite = createMainSprite(0x3A1, 0, 0, 1, 0);
    params.value           = guide->scroll;
    params.rows            = guide->rows;
    params.count           = guide->maxScroll + guide->rows;
    params.x               = 0xE8;
    params.y               = 0x10;
    params.width           = 0x10;
    params.height          = 0x80;
    params.sprite          = guide->scrollBarSprite;
    params.spriteX         = 0;
    params.spriteY         = -8;
    guide->scrollBar       = createScrollBar(0, &params);
}

/* Frees the scroll bar's sprite and closes the scroll bar. */
void closeGuideScrollBar(struct DigimonGuide *guide) {
    freeMainSprite(guide->scrollBarSprite);
    closeScrollBar(guide->scrollBar);
    guide->scrollBar = -1;
}

/* Creates the guide's list for the current order: makes the guide's order
 * names and lists if needed, fills the text list parameters and the eight
 * window images with their sprites, then creates the text list. */
void createGuideList(struct DigimonGuide *guide) {
    struct TextListParams params;
    struct Window *window;
    s32 i;
    s32 number;

    releaseFontSlot(2);
    loadMainFontEntry(1, 2, 0xE);
    if (guide->unk70 == NULL) {
        guide->unk70 = collectSpeciesShortNames();
        guide->unk74 = buildSpeciesNamePlaces(guide->unk70);
    }
    switch (guide->order + 1) {
        case 1:
            data_ov006_0229f548 = guide->work->lists[0];
            break;
        case 4:
            data_ov006_0229f548 = guide->work->lists[1];
            break;
        case 3:
            data_ov006_0229f548 = guide->work->lists[2];
            break;
        case 2:
            data_ov006_0229f548 = guide->work->lists[3];
            break;
        case 0:
            data_ov006_0229f548 = guide->work->lists[4];
            break;
    }
    params.unk8      = 2;
    guide->rows      = 8;
    guide->maxScroll = countGuideListedSpecies() - guide->rows;
    params.unk9      = 9;
    params.unkA      = 1;
    params.unkC      = 1;
    params.unk0      = guide->unk70;
    params.unk4      = data_ov006_0229f548;
    params.unkE      = -1;
    params.unk10     = guide->rows;
    params.unk12     = guide->maxScroll + guide->rows;
    params.unk14     = data_ov006_0229f32c;
    params.unk1C     = guide->scroll;
    params.unk24     = guide->listWindow;
    params.unk18     = 0;
    params.unk1A     = 0;
    window           = getWindow(guide->listWindow);
    for (i = 0; i < params.unk10; i++) {
        data_ov006_0229f810[i].bg     = params.unk8;
        data_ov006_0229f810[i].tiles  = params.unkA;
        data_ov006_0229f810[i].file   = 1;
        data_ov006_0229f810[i].width  = params.unk9;
        data_ov006_0229f810[i].height = 2;
        data_ov006_0229f810[i].pixels = heapAlloc(params.unk9 * 64, -8);
        data_ov006_0229f810[i].map    = heapAlloc(params.unk9 * 4, -8);
        freeLater(data_ov006_0229f810[i].pixels);
        freeLater(data_ov006_0229f810[i].map);
        data_ov006_0229f810[i].flags = 0;
        data_ov006_0229f610[i] =
            createMainSprite(0x3A2, (s16) (window->x * 8 + 8), (s16) ((window->y + (i * 2 + 1)) * 8), 4, 0);
        if (data_ov006_0229f548[guide->scroll + i] == 0xFFFE || data_ov006_0229f548[guide->scroll + i] == 0xFFFF ||
            getSpeciesFlag640(data_ov006_0229f548[guide->scroll + i]) == 0) {
            addMainSpriteFlags(data_ov006_0229f610[i], 0x10);
        }
        if (data_ov006_0229f548[guide->scroll + i] != 0xFFFE && data_ov006_0229f548[guide->scroll + i] != 0xFFFF) {
            if (guide->order == 0) {
                number = guide->scroll + i;
            } else if ((u16) (s16) (guide->order - 1) <= 2) {
                for (number = 0; number < SPECIES_COUNT; number++) {
                    if (guide->work->lists[0][number] == data_ov006_0229f548[guide->scroll + i]) {
                        break;
                    }
                }
            }
            number++;
        } else {
            number = data_ov006_0229f548[guide->scroll + i];
        }
        drawGuideRowNumber((u16) number, 0xC, (s16) (i * 2 + 1), (s16) (0x91 + i * 10), guide->listWindow);
    }
    params.unk20 = data_ov006_0229f810;
    for (i = 0; i < 8; i++) {
        params.unk25[i] = 0;
    }
    guide->list = createTextList(&params);
}

/* Frees the rows of the list and their sprites. */
void freeGuideListRows(struct DigimonGuide *guide) {
    s32 i;

    releaseFontSlot(2);
    closeTextList(guide->list);
    for (i = 0; i < 8; i++) {
        freeMainSprite(data_ov006_0229f610[i]);
        data_ov006_0229f610[i] = -1;
    }
    guide->list = -1;
}

/* Makes the two page buttons (data_ov006_0229f2ec), run by
 * handleGuidePageButtons. */
void createGuidePageButtons(struct DigimonGuide *guide) {
    s32 i;
    struct ButtonGroup *group;

    guide->pageButtons = createButtonGroup(0x32, 0, handleGuidePageButtons);
    for (i = 0; i < 2; i++) {
        addRectButton(data_ov006_0229f2ec[i * 4], data_ov006_0229f2ec[i * 4 + 1], data_ov006_0229f2ec[i * 4 + 2],
                      data_ov006_0229f2ec[i * 4 + 3], 0, guide->pageButtons);
    }
    group          = findTask(guide->pageButtons);
    group->work[0] = 32;
    group->work[1] = 32;
}

/* Closes the page buttons. */
void closeGuidePageButtons(struct DigimonGuide *guide) {
    if (guide->pageButtons != -1) {
        closeButtonGroup(guide->pageButtons);
        guide->pageButtons = -1;
    }
}

/* The page buttons' callback: while one is held, scrolls the list by seven
 * rows after 32 frames, then 8 frames sooner each time, down to every 4 frames
 * (work[0] counts the frames, work[1] is the wait). While neither is touched,
 * left and right scroll by seven rows at the pad's repeat, unless the screen
 * is touched. */
void handleGuidePageButtons(s16 button, s16 cursor, struct ButtonGroup *group) {
    struct DigimonGuide *guide = DIGIMON_GUIDE;

    if (isGuideRectTouched((s16 *) data_ov006_0229f2ec, 2) == 0) {
        if (getTouchHeld() != 0) {
            return;
        }
        if (!(getPadRepeat() & PAD_KEY_LEFT) && !(getPadRepeat() & PAD_KEY_RIGHT)) {
            return;
        }
        if (getPadRepeat() & PAD_KEY_LEFT) {
            if (guide->scroll > 0) {
                guide->scroll -= 7;
                if (guide->scroll < 0) {
                    guide->scroll = 0;
                }
                setScrollBarPos(guide->scrollBar, guide->scroll);
                markGuideCharacterChanged();
                playSound(0);
            }
        } else if (getPadRepeat() & PAD_KEY_RIGHT) {
            if (guide->scroll < guide->maxScroll) {
                guide->scroll += 7;
                if (guide->scroll > guide->maxScroll) {
                    guide->scroll = guide->maxScroll;
                }
                setScrollBarPos(guide->scrollBar, guide->scroll);
                markGuideCharacterChanged();
                playSound(0);
            }
        }
        return;
    }
    if (button == -1) {
        group->work[0] = 32;
        group->work[1] = 32;
    }
    switch (button) {
        case 0:
            if (guide->scroll > 0) {
                group->work[0]++;
                if (group->work[0] >= group->work[1]) {
                    guide->scroll -= 7;
                    if (guide->scroll < 0) {
                        guide->scroll = 0;
                    }
                    setScrollBarPos(guide->scrollBar, guide->scroll);
                    markGuideCharacterChanged();
                    group->work[0] = 0;
                    group->work[1] -= 8;
                    if (group->work[1] < 4) {
                        group->work[1] = 4;
                    }
                }
            }
            break;
        case 1:
            if (guide->scroll < guide->maxScroll) {
                group->work[0]++;
                if (group->work[0] >= group->work[1]) {
                    guide->scroll += 7;
                    if (guide->scroll > guide->maxScroll) {
                        guide->scroll = guide->maxScroll;
                    }
                    setScrollBarPos(guide->scrollBar, guide->scroll);
                    markGuideCharacterChanged();
                    group->work[0] = 0;
                    group->work[1] -= 8;
                    if (group->work[1] < 4) {
                        group->work[1] = 4;
                    }
                }
            }
            break;
    }
}

/* Makes the arrows' touch buttons, and the arrows as sprites 3 and 4. */
void createGuideScrollArrows(struct DigimonGuide *guide) {
    s32 i;
    struct ButtonGroup *group;

    guide->arrowButtons = createButtonGroup(0x32, 0, handleGuideScrollArrows);
    for (i = 0; i < 2; i++) {
        addRectButton(data_ov006_0229f2fc[i * 4], data_ov006_0229f2fc[i * 4 + 1], data_ov006_0229f2fc[i * 4 + 2],
                      data_ov006_0229f2fc[i * 4 + 3], 0, guide->arrowButtons);
    }
    group          = findTask(guide->arrowButtons);
    group->work[0] = 32;
    group->work[1] = 32;
    createMainSpriteAt(0x3A7, 0xA8, 0, 4, 0, 3);
    createMainSpriteAt(0x3A8, 0xA8, 0x90, 4, 0, 4);
}

/* Closes the arrows' buttons and frees their sprites. */
void closeGuideScrollArrows(struct DigimonGuide *guide) {
    if (guide->arrowButtons != -1) {
        closeButtonGroup(guide->arrowButtons);
        guide->arrowButtons = -1;
    }
    freeMainSprite(3);
    freeMainSprite(4);
}

/* The arrows' callback: as the page buttons', by one row. */
void handleGuideScrollArrows(s16 button, s16 cursor, struct ButtonGroup *group) {
    struct DigimonGuide *guide = DIGIMON_GUIDE;

    if (isGuideRectTouched((s16 *) data_ov006_0229f2fc, 2) == 0) {
        return;
    }
    if (button == -1) {
        group->work[0] = 32;
        group->work[1] = 32;
    }
    switch (button) {
        case 0:
            if (guide->scroll > 0) {
                group->work[0]++;
                if (group->work[0] >= group->work[1]) {
                    guide->scroll--;
                    setScrollBarPos(guide->scrollBar, guide->scroll);
                    markGuideCharacterChanged();
                    group->work[0] = 0;
                    group->work[1] -= 8;
                    if (group->work[1] < 4) {
                        group->work[1] = 4;
                    }
                }
            }
            break;
        case 1:
            if (guide->scroll < guide->maxScroll) {
                group->work[0]++;
                if (group->work[0] >= group->work[1]) {
                    guide->scroll++;
                    setScrollBarPos(guide->scrollBar, guide->scroll);
                    markGuideCharacterChanged();
                    group->work[0] = 0;
                    group->work[1] -= 8;
                    if (group->work[1] < 4) {
                        group->work[1] = 4;
                    }
                }
            }
            break;
    }
}

/* Makes the touch buttons of the eight rows, with the cursor on its row. */
void createGuideRowButtons(struct DigimonGuide *guide) {
    s32 i;
    struct ButtonGroup *group;

    guide->rowButtons = createButtonGroup(0x32, guide->cursor, handleGuideRowButtons);
    for (i = 0; i < 8; i++) {
        addRectButton(data_ov006_0229f3ac[i * 4], data_ov006_0229f3ac[i * 4 + 1], data_ov006_0229f3ac[i * 4 + 2],
                      data_ov006_0229f3ac[i * 4 + 3], 0, guide->rowButtons);
    }
    group          = findTask(guide->rowButtons);
    group->work[0] = 32;
    group->work[1] = 32;
    group->work[5] = 0x40;
    group->work[6] = -4;
    group->work[7] = 0;
}

/* Closes the rows' buttons. */
void closeGuideRowButtons(struct DigimonGuide *guide) {
    if (guide->rowButtons != -1) {
        closeButtonGroup(guide->rowButtons);
        guide->rowButtons = -1;
    }
}

/* The rows' callback: chooses the row with A or a tap, leaves with B or the
 * back button, scrolls with Up and Down from the first and last rows, moves
 * the cursor to a touched row and brightens the row of the cursor. */
void handleGuideRowButtons(s16 touched, s16 cursor, struct ButtonGroup *group) {
    s32 i;
    s32 moved;
    s32 selected;
    s32 taskId;
    struct DigimonGuide *guide = DIGIMON_GUIDE;

    taskId   = getTaskId(group);
    moved    = 0;
    selected = 0;
    if ((getPadPressed() & PAD_BUTTON_A) != 0 && getTouchHeld() == 0) {
        if (data_ov006_0229f548[guide->scroll + guide->cursor] != 0xFFFE &&
            data_ov006_0229f548[guide->scroll + guide->cursor] != 0xFFFF) {
            guide->state++;
            selected = 1;
            closeBackButton();
            closeGuideRowButtons(guide);
        }
    } else if (isButtonGroupTapped(taskId) != 0) {
        if (data_ov006_0229f548[guide->scroll + guide->cursor] != 0xFFFE &&
            data_ov006_0229f548[guide->scroll + guide->cursor] != 0xFFFF) {
            guide->state++;
            selected = 1;
            closeBackButton();
            closeGuideRowButtons(guide);
        }
    } else if ((getPadPressed() & PAD_BUTTON_B) != 0 || isTapInRect(0x10, 0xA8, 0x30, 0x10) != 0) {
        playSound(3);
        guide->state = 0x384;
        closeGuideRowButtons(guide);
    }
    if (getTouchHeld() != 0 || getTouchReleased() != 0) {
        getTouchX();
        getTouchY();
        if (getTouchReleased() != 0) {
            group->work[7] = 0;
        }
    }
    if (isGuideRectTouched((s16 *) data_ov006_0229f3ac, 8) == 0) {
        if (getTouchPressed() != 0) {
            group->work[7] = 1;
        }
    }
    if (group->work[7] == 1) {
        return;
    }
    if (touched == -1) {
        group->work[0] = 0x20;
        group->work[1] = 0x20;
    }
    if (guide->scroll <= 0) {
        addMainSpriteFlags(3, 0x10);
    } else {
        clearMainSpriteFlags(3, 0x10);
    }
    if (guide->scroll >= guide->maxScroll) {
        addMainSpriteFlags(4, 0x10);
    } else {
        clearMainSpriteFlags(4, 0x10);
    }
    switch (guide->cursor) {
        case 0:
            if (guide->scroll > 0 && (getPadRepeat() & PAD_KEY_UP) != 0 &&
                isGuideRectTouched((s16 *) data_ov006_0229f3ac, 8) != 1) {
                guide->scroll--;
                setScrollBarPos(guide->scrollBar, guide->scroll);
                markGuideCharacterChanged();
                playSound(0);
                moved = 1;
            }
            break;
        case 7:
            if (guide->scroll < guide->maxScroll && (getPadRepeat() & PAD_KEY_DOWN) != 0 &&
                isGuideRectTouched((s16 *) data_ov006_0229f3ac, 8) != 1) {
                guide->scroll++;
                setScrollBarPos(guide->scrollBar, guide->scroll);
                markGuideCharacterChanged();
                playSound(0);
                moved = 1;
            }
            break;
    }
    if (selected != 1) {
        switch (touched) {
            case 0:
                if (guide->cursor != touched) {
                    guide->cursor = touched;
                    markGuideCharacterChanged();
                    moved = 1;
                }
                break;
            case 1:
                group->work[0] = 0x20;
                group->work[1] = 0x20;
                if (guide->cursor != touched) {
                    guide->cursor = touched;
                    markGuideCharacterChanged();
                    moved = 1;
                }
                break;
            case 2:
                group->work[0] = 0x20;
                group->work[1] = 0x20;
                if (guide->cursor != touched) {
                    guide->cursor = touched;
                    markGuideCharacterChanged();
                    moved = 1;
                }
                break;
            case 3:
                group->work[0] = 0x20;
                group->work[1] = 0x20;
                if (guide->cursor != touched) {
                    guide->cursor = touched;
                    markGuideCharacterChanged();
                    moved = 1;
                }
                break;
            case 4:
                group->work[0] = 0x20;
                group->work[1] = 0x20;
                if (guide->cursor != touched) {
                    guide->cursor = touched;
                    markGuideCharacterChanged();
                    moved = 1;
                }
                break;
            case 5:
                group->work[0] = 0x20;
                group->work[1] = 0x20;
                if (guide->cursor != touched) {
                    guide->cursor = touched;
                    markGuideCharacterChanged();
                    moved = 1;
                }
                break;
            case 6:
                group->work[0] = 0x20;
                group->work[1] = 0x20;
                if (guide->cursor != touched) {
                    guide->cursor = touched;
                    markGuideCharacterChanged();
                    moved = 1;
                }
                break;
            case 7:
                if (guide->cursor != touched) {
                    guide->cursor = touched;
                    markGuideCharacterChanged();
                    moved = 1;
                }
                break;
        }
    }
    if (selected == 1) {
        for (i = 0; i < 8; i++) {
            shiftMainPalette((s16) (i + 0x31), 1, 0);
        }
        markMainPalettesDirty();
        playSound(1);
        return;
    }
    if (moved == 1) {
        group->work[5] = 0x40;
        group->work[6] = -4;
        for (i = 0; i < 8; i++) {
            if (guide->cursor == i) {
                shiftMainPalette((s16) (i + 0x31), 1, 8);
            } else {
                shiftMainPalette((s16) (i + 0x31), 1, 0);
            }
        }
        markMainPalettesDirty();
        return;
    }
    group->work[5] += group->work[6];
    if (group->work[5] < 0) {
        group->work[5] = 0;
        group->work[6] *= -1;
    } else if (group->work[5] > 0x40) {
        group->work[5] = 0x40;
        group->work[6] *= -1;
    }
    shiftMainPalette((s16) (guide->cursor + 0x31), 1, group->work[5] / 8);
    markMainPalettesDirty();
}

/* Makes the four tab buttons, over the sprites of data_ov006_0229f31c, with
 * tab 0 picked (its sprite plays animation 1). */
void createGuideTabButtons(struct DigimonGuide *guide) {
    s32 i;
    struct ButtonGroup *group;

    guide->tabButtons = createButtonGroup(0x32, 0, handleGuideTabButtons);
    for (i = 0; i < 4; i++) {
        addRectButton(data_ov006_0229f34c[i * 4], data_ov006_0229f34c[i * 4 + 1], data_ov006_0229f34c[i * 4 + 2],
                      data_ov006_0229f34c[i * 4 + 3], 0, guide->tabButtons);
    }
    guide->prevTab = guide->tab = 0;
    group                       = findTask(guide->tabButtons);
    group->work[7]              = 0;
    setMainSpriteAnim(data_ov006_0229f31c[guide->tab], 1, -1);
}

/* Closes the tab buttons. */
void closeGuideTabButtons(struct DigimonGuide *guide) {
    if (guide->tabButtons == -1) {
        return;
    }
    closeButtonGroup(guide->tabButtons);
    guide->tabButtons = -1;
}

/* The tab buttons' callback: picks the tab touched, plays its sprite's
 * animation 1 and the others' 0, and switches the panels with A or a tap. */
void handleGuideTabButtons(s16 touched, s16 cursor, struct ButtonGroup *group) {
    s32 taskId;
    s32 changed;
    s32 i;
    struct DigimonGuide *guide = DIGIMON_GUIDE;

    taskId  = getTaskId(group);
    changed = 0;
    if (getTouchHeld() != 0 || getTouchReleased() != 0) {
        getTouchX();
        getTouchY();
        if (getTouchReleased() != 0) {
            group->work[7] = 0;
        }
    }
    if (isGuideRectTouched((s16 *) data_ov006_0229f34c, 4) == 0) {
        if (getTouchPressed() != 0) {
            group->work[7] = 1;
        }
    }
    if (group->work[7] == 1) {
        return;
    }
    switch (touched) {
        case 0:
            if (guide->tab != touched) {
                guide->tab = touched;
                changed    = 1;
            }
            break;
        case 1:
            if (guide->tab != touched) {
                guide->tab = touched;
                changed    = 1;
            }
            break;
        case 2:
            if (guide->tab != touched) {
                guide->tab = touched;
                changed    = 1;
            }
            break;
        case 3:
            if (guide->tab != touched) {
                guide->tab = touched;
                changed    = 1;
            }
            break;
    }
    if (changed == 1) {
        for (i = 0; i < 4; i++) {
            if (guide->tab == i) {
                setMainSpriteAnim(data_ov006_0229f31c[guide->tab], 1, -1);
            } else {
                setMainSpriteAnim(data_ov006_0229f31c[i], 0, -1);
            }
        }
    }
    if (((getPadPressed() & PAD_BUTTON_A) != 0 && getTouchHeld() == 0) || isButtonGroupTapped(taskId) != 0) {
        hideGuideSubSprites();
        playSound(1);
        switch (guide->tab) {
            case 0:
                removeGuideCursorSprite();
                clearGuideTabWindow(guide);
                showGuideHelpText(guide);
                break;
            case 1:
                clearGuideTabWindow(guide);
                refreshGuideCursorSprite(guide);
                doNothingGuideCallback();
                setGuideSpeciesCountDigits(guide);
                showGuideSubSprites();
                createGuideProfileTexts(guide);
                break;
            case 2:
                guide->state                   = 0x7EE;
                *(u16 *) &guide->work->unk747C = 0;
                closeBackButton();
                break;
            case 3:
                closeBackButton();
                guide->state = 0x406;
                break;
        }
        guide->prevTab = guide->tab;
    }
}

/* Makes two buttons, with main screen sprites 12 and 13 (0x3BA and 0x3B9),
 * which work[0] and work[1] time the holding of; both start disabled. */
void createGuideCursorStepButtons(struct DigimonGuide *guide) {
    s32 i;
    struct ButtonGroup *group;
    s32 id;

    guide->unk40 = createButtonGroup(0x34, 0, handleGuideCursorStepButtons);
    createMainSpriteAt(0x3BA, 0, 0x4E, 9, 0, 12);
    setMainSpriteBgPriority(12, 2);
    createMainSpriteAt(0x3B9, 0x72, 0x5C, 9, 0, 13);
    setMainSpriteBgPriority(12, 2);
    addMainSpriteFlags(12, SPRITE_HIDDEN);
    addMainSpriteFlags(13, SPRITE_HIDDEN);
    for (i = 0; i < 2; i++) {
        addRectButton(data_ov006_0229f30c[i * 4], data_ov006_0229f30c[i * 4 + 1], data_ov006_0229f30c[i * 4 + 2],
                      data_ov006_0229f30c[i * 4 + 3], 0, guide->unk40);
    }
    group          = findTask(guide->unk40);
    group->work[0] = 32;
    group->work[1] = 32;
    group->work[7] = 0;
    id             = getTaskId(group);
    disableButton(0, id);
    disableButton(1, id);
}

/* Closes the buttons of sprites 12 and 13 and frees the sprites. */
void closeGuideCursorStepButtons(struct DigimonGuide *guide) {
    if (guide->unk40 != -1) {
        closeButtonGroup(guide->unk40);
        guide->unk40 = -1;
    }
    freeMainSprite(12);
    freeMainSprite(13);
}

/* The callback of the buttons of sprites 12 and 13: moves the cursor up or
 * down a row, scrolling past the top or bottom and skipping entries that are
 * 0xFFFE or 0xFFFF, and enables the buttons for the entries each can reach. */
void handleGuideCursorStepButtons(s16 touched, s16 cursor, struct ButtonGroup *group) {
    s32 taskId;
    s32 changed;
    struct DigimonGuide *guide = DIGIMON_GUIDE;
    u16 oldCursor;
    u16 oldScroll;
    s32 success;
    s32 index;
    s32 i;
    s32 valid;

    taskId  = getTaskId(group);
    changed = 0;
    if (getTouchHeld() != 0 || getTouchReleased() != 0) {
        getTouchX();
        getTouchY();
        if (getTouchReleased() != 0) {
            group->work[7] = 0;
        }
    }
    if (isGuideRectTouched((s16 *) data_ov006_0229f30c, 2) == 0) {
        if ((getPadHeld() & PAD_KEY_LEFT) != 0) {
            touched = 0;
        } else if ((getPadHeld() & PAD_KEY_RIGHT) != 0) {
            touched = 1;
        } else if (getTouchPressed() != 0) {
            group->work[7] = 1;
        }
    }
    if (group->work[7] == 1) {
        return;
    }
    if (touched == -1) {
        group->work[0] = 0x20;
        group->work[1] = 0x20;
    }
    switch (touched) {
        case 0:
            group->work[0]++;
            if (group->work[0] >= group->work[1]) {
                oldCursor = guide->cursor;
                oldScroll = guide->scroll;
                success   = 1;
                while (1) {
                    guide->cursor--;
                    if (guide->cursor < 0) {
                        guide->cursor = 0;
                        guide->scroll--;
                        if (guide->scroll < 0) {
                            guide->scroll = 0;
                            success       = 0;
                        }
                        if (guide->scroll != guide->prevScroll) {
                            guide->prevScroll = guide->scroll;
                        }
                    }
                    index = guide->scroll + guide->cursor;
                    if ((u16) (data_ov006_0229f548[index] + 2) > 1) {
                        break;
                    }
                    if (index <= 0) {
                        addMainSpriteFlags(12, 0x10);
                        guide->cursor = oldCursor;
                        guide->scroll = oldScroll;
                        success       = 0;
                        break;
                    }
                }
                if (success != 0) {
                    clearMainSpriteFlags(12, 0x10);
                    markGuideCharacterChanged();
                    startGuideActorWalkIn();
                }
                group->work[0] = 0;
                group->work[1] -= 8;
                if (group->work[1] < 4) {
                    group->work[1] = 4;
                }
                if (success != 0) {
                    changed = 1;
                }
            }
            break;
        case 1:
            group->work[0]++;
            if (group->work[0] >= group->work[1]) {
                oldCursor = guide->cursor;
                oldScroll = guide->scroll;
                success   = 1;
                while (1) {
                    guide->cursor++;
                    if (guide->cursor > guide->rows - 1) {
                        guide->cursor = guide->rows - 1;
                        guide->scroll++;
                        if (guide->scroll > guide->maxScroll) {
                            guide->scroll = guide->maxScroll;
                            success       = 0;
                        }
                        if (guide->scroll != guide->prevScroll) {
                            guide->prevScroll = guide->scroll;
                        }
                    }
                    index = guide->scroll + guide->cursor;
                    if ((u16) (data_ov006_0229f548[index] + 2) > 1) {
                        break;
                    }
                    if (index >= guide->maxScroll + guide->rows - 1) {
                        addMainSpriteFlags(13, 0x10);
                        guide->cursor = oldCursor;
                        guide->scroll = oldScroll;
                        success       = 0;
                        break;
                    }
                }
                if (success != 0) {
                    clearMainSpriteFlags(13, 0x10);
                    markGuideCharacterChanged();
                    startGuideActorWalkIn();
                }
                group->work[0] = 0;
                group->work[1] -= 8;
                if (group->work[1] < 4) {
                    group->work[1] = 4;
                }
                if (success != 0) {
                    changed = 1;
                }
            }
            break;
    }
    valid = 0;
    for (i = 0; i < guide->cursor + guide->scroll; i++) {
        if (data_ov006_0229f548[i] != 0xFFFE && data_ov006_0229f548[i] != 0xFFFF) {
            valid = 1;
            break;
        }
    }
    if (valid == 0) {
        addMainSpriteFlags(12, 0x10);
        disableButton(0, taskId);
    } else {
        clearMainSpriteFlags(12, 0x10);
        enableButton(0, taskId);
    }
    valid = 0;
    for (i = guide->cursor + guide->scroll + 1; i < guide->rows + guide->maxScroll; i++) {
        if (data_ov006_0229f548[i] != 0xFFFE && data_ov006_0229f548[i] != 0xFFFF) {
            valid = 1;
            break;
        }
    }
    if (valid == 0) {
        addMainSpriteFlags(13, 0x10);
        disableButton(1, taskId);
    } else {
        clearMainSpriteFlags(13, 0x10);
        enableButton(1, taskId);
    }
    if (changed != 1) {
        return;
    }
    showGuideName(guide);
    showGuideShortName(guide);
    hideGuideSubSprites();
    switch (guide->prevTab) {
        case 0:
            removeGuideCursorSprite();
            clearGuideTabWindow(guide);
            showGuideHelpText(guide);
            break;
        case 1:
            clearGuideTabWindow(guide);
            refreshGuideCursorSprite(guide);
            doNothingGuideCallback();
            setGuideSpeciesCountDigits(guide);
            showGuideSubSprites();
            createGuideProfileTexts(guide);
            break;
        case 2:
            removeGuideCursorSprite();
            clearGuideTabWindow(guide);
            break;
    }
}

/* Makes the battle character's touch button, data_ov006_0229f2c8's
 * rectangle, run by handleGuideBattleCharacterButton. */
void createGuideBattleCharacterButton(struct DigimonGuide *guide) {
    struct ButtonGroup *group;

    guide->chrButton = createButtonGroup(0x34, 0, handleGuideBattleCharacterButton);
    addRectButton(data_ov006_0229f2c8.x, data_ov006_0229f2c8.y, data_ov006_0229f2c8.width, data_ov006_0229f2c8.height, 0,
                  guide->chrButton);
    group          = findTask(guide->chrButton);
    group->work[0] = 0;
    group->work[7] = 0;
}

/* Closes the battle character's button and loops its sequence 0 again. */
void closeGuideBattleCharacterButton(struct DigimonGuide *guide) {
    if (guide->chrButton != -1) {
        closeButtonGroup(guide->chrButton);
        guide->chrButton = -1;
    }
    playMainBattleChrSeq(0, 0, -1);
}

/* Plays sequence 1 of the guide's battle character once when its button is
 * tapped or Y pressed, and sequence 0 again once it has played. */
void handleGuideBattleCharacterButton(s16 touched, s16 cursor, struct ButtonGroup *group) {
    if (isButtonGroupTapped(getTaskId(group)) != 0 || (getPadPressed() & PAD_BUTTON_Y) != 0) {
        playMainBattleChrSeq(0, 1, 1);
    }
    if (isMainBattleChrSeqDone(0) == 0) {
        return;
    }
    playMainBattleChrSeq(0, 0, -1);
}

/* Whether the touch is inside one of the rectangles, each four halfwords of x,
 * y, width and height; FALSE while there is no touch. */
s32 isGuideRectTouched(s16 *rects, s32 count) {
    s16 x = -1;
    s16 y = -1;
    s32 i;

    if (getTouchHeld() != 0 || getTouchReleased() != 0) {
        x = getTouchX();
        y = getTouchY();
    }
    for (i = 0; i < count; i++) {
        if (rects[i * 4] <= x && rects[i * 4] + rects[i * 4 + 2] >= x && rects[i * 4 + 1] <= y &&
            rects[i * 4 + 1] + rects[i * 4 + 3] >= y) {
            return 1;
        }
    }
    return 0;
}

/* How many species the guide lists. */
s16 countGuideListedSpecies(void) {
    s32 i;
    s32 count;

    count = 0;
    for (i = 0; i < SPECIES_COUNT; i++) {
        if (getGuideSpeciesData(i)->listed != 0) {
            count++;
        }
    }
    return count;
}

/* The guide's species in id order, 0xFFFE for one whose game flags 0x640 (by
 * its kind, getSpeciesFlag640) and 0x7D0 (getSpeciesFlag7D0) are both clear. */
void fillGuideSpeciesListById(u16 *list) {
    s32 i;
    s32 count;
    s32 flag640;
    s32 flag7D0;

    memset(list, -1, SPECIES_COUNT * sizeof(u16));
    count = 0;
    for (i = 0; i < SPECIES_COUNT; i++) {
        if (getGuideSpeciesData(i)->listed != 0) {
            flag640 = getSpeciesFlag640(i);
            flag7D0 = getSpeciesFlag7D0(i);
            if (flag640 != 0 || flag7D0 != 0) {
                list[count] = i;
            } else {
                list[count] = 0xFFFE;
            }
            count++;
        }
    }
}

/* fillGuideSpeciesListById in the order of getSpeciesOrderTable's table. */
void fillGuideSpeciesListByTableOrder(u16 *list) {
    s32 i;
    s32 count;
    s32 *order;
    s32 flag640;
    s32 flag7D0;

    memset(list, -1, SPECIES_COUNT * sizeof(u16));
    order = getSpeciesOrderTable();
    count = 0;
    for (i = 0; i < SPECIES_COUNT; i++) {
        if (getGuideSpeciesData(order[i])->listed != 0) {
            flag640 = getSpeciesFlag640(order[i]);
            flag7D0 = getSpeciesFlag7D0(order[i]);
            if (flag640 != 0 || flag7D0 != 0) {
                list[count] = order[i];
            } else {
                list[count] = 0xFFFE;
            }
            count++;
        }
    }
}

/* Sorts the guide's list of species by their unk3 (getGuideSpeciesData), the
 * smallest first, keeping the missing ones at the end. */
void sortGuideSpeciesByUnk3(u16 *list) {
    s16 i;
    s16 j;
    u16 tmp;
    u16 cur;
    u16 prev;

    fillGuideSpeciesListById(list);
    for (i = 0; i < SPECIES_COUNT; i++) {
        for (j = SPECIES_COUNT - 1; j > i; j--) {
            cur  = list[j];
            prev = list[j - 1];
            if ((s16) cur >= 0) {
                if ((s16) prev < 0) {
                    tmp         = list[j];
                    list[j]     = list[j - 1];
                    list[j - 1] = tmp;
                } else if (getGuideSpeciesData(cur)->unk3 < getGuideSpeciesData(prev)->unk3) {
                    tmp         = list[j];
                    list[j]     = list[j - 1];
                    list[j - 1] = tmp;
                }
            }
        }
    }
}

/* Sorts the guide's list of species by how often they have been met
 * (getSpeciesRecord's count2), the most first, keeping the missing ones at the
 * end. */
void sortGuideSpeciesByMeetCount(u16 *list) {
    s16 i;
    s16 j;
    u16 tmp;
    u16 cur;
    u16 prev;

    fillGuideSpeciesListById(list);
    for (i = 0; i < SPECIES_COUNT; i++) {
        for (j = SPECIES_COUNT - 1; j > i; j--) {
            cur  = list[j];
            prev = list[j - 1];
            if ((s16) cur >= 0) {
                if ((s16) prev < 0) {
                    tmp         = list[j];
                    list[j]     = list[j - 1];
                    list[j - 1] = tmp;
                } else if (((struct SpeciesRecord *) getSpeciesRecord(cur))->count2 >
                           ((struct SpeciesRecord *) getSpeciesRecord(prev))->count2) {
                    tmp         = list[j];
                    list[j]     = list[j - 1];
                    list[j - 1] = tmp;
                }
            }
        }
    }
}

/* Empties one of the guide's lists (0xFFFF in every entry). */
void clearGuideSpeciesList(u16 *list) {
    memset(list, -1, SPECIES_COUNT * sizeof(u16));
}

/* The guide's copy of the species' data. */
struct SpeciesData *getGuideSpeciesData(s32 species) {
    return &DIGIMON_GUIDE->work->species[species];
}

/* Copies every species' data (loadSpeciesData's) into the guide's work. */
void copyGuideSpeciesData(struct DigimonGuide *guide) {
    s32 i;

    for (i = 0; i < SPECIES_COUNT; i++) {
        MI_CpuCopy8(loadSpeciesData(i), &guide->work->species[i], sizeof(struct SpeciesData));
    }
}

/* Loads the fonts the guide writes with (data_02127184's), each into a slot
 * it empties first: font_dg and font00 on the sub screen, font_dg and font_n
 * on the main screen. */
void loadGuideFonts(void) {
    releaseFontSlot(4);
    loadSubFontEntry(1, 4, 14);
    releaseFontSlot(3);
    loadSubFontEntry(2, 3, 14);
    releaseFontSlot(5);
    loadMainFontEntry(1, 5, 14);
    releaseFontSlot(6);
    loadMainFontEntry(3, 6, 14);
}

/* Empties slots 3 and 6, two of loadGuideFonts's fonts. */
void clearGuideFontSlots(void) {
    releaseFontSlot(3);
    releaseFontSlot(6);
}

/* Shows the name of the cursor's Digimon in the text window of
 * data_ov006_0229f680, when it has one. */
void showGuideName(struct DigimonGuide *guide) {
    struct TextWindow *window;
    void *text;

    if ((u16) (data_ov006_0229f548[guide->scroll + guide->cursor] + 2) <= 1) {
        return;
    }
    freeGuideNameText();
    text           = getSpeciesName((s16) data_ov006_0229f548[guide->scroll + guide->cursor]);
    window         = &data_ov006_0229f680;
    window->unk4   = 2;
    window->unkA   = 1;
    window->font   = 1;
    window->width  = 0x1C;
    window->height = 2;
    window->unk1C  = heapAlloc(0x700, -8);
    window->unk20  = heapAlloc(0x70, -8);
    freeLater(window->unk1C);
    freeLater(window->unk20);
    window->flags = 1;
    initTextCanvas(window);
    printTextToCanvas(window, text, 0, 0x270F);
    drawWindowPictureBg2(window, 2, 1, guide->tabWindow);
}

/* Frees the text window of data_ov006_0229f680, if it has one. */
void freeGuideNameText(void) {
    if (data_ov006_0229f680.width == 0 || data_ov006_0229f680.height == 0) {
        return;
    }
    freeWindowImage(&data_ov006_0229f680);
    CLEAR(&data_ov006_0229f680, sizeof(struct TextWindow));
}

/* Shows the short name of the cursor's Digimon in the text window of
 * data_ov006_0229f658, when it has one. */
void showGuideShortName(struct DigimonGuide *guide) {
    struct TextWindow *window;
    void *text;

    if ((u16) (data_ov006_0229f548[guide->scroll + guide->cursor] + 2) <= 1) {
        return;
    }
    freeGuideShortNameText();
    text           = getSpeciesShortName(data_ov006_0229f548[guide->scroll + guide->cursor]);
    window         = &data_ov006_0229f658;
    window->unk4   = 2;
    window->unkA   = 1;
    window->font   = 1;
    window->width  = 0xA;
    window->height = 2;
    window->unk1C  = heapAlloc(0x280, -8);
    window->unk20  = heapAlloc(0x28, -8);
    freeLater(window->unk1C);
    freeLater(window->unk20);
    window->flags = 1;
    initTextCanvas(window);
    printTextToCanvas(window, text, 0, 0x270F);
    drawWindowPictureBg2(window, 3, 1, guide->nameWindow);
}

/* Frees the text window of data_ov006_0229f658, if it has one. */
void freeGuideShortNameText(void) {
    if (data_ov006_0229f658.width == 0 || data_ov006_0229f658.height == 0) {
        return;
    }
    freeWindowImage(&data_ov006_0229f658);
    CLEAR(&data_ov006_0229f658, sizeof(struct TextWindow));
}

/* Loads the guide's texts, text bank 0 (/dat/msg/DigZknHelp.sdb). */
void loadGuideTexts(void) {
    loadTextBank(0);
}

/* Frees the text bank. */
void freeGuideTexts(void) {
    freeTextBank();
}

/* Shows the help text of the cursor's Digimon in the text window of
 * data_ov006_0229f630, when it has one. */
void showGuideHelpText(struct DigimonGuide *guide) {
    struct TextWindow *window;
    void *text;

    if ((u16) (data_ov006_0229f548[guide->scroll + guide->cursor] + 2) <= 1) {
        return;
    }
    freeGuideHelpText();
    text           = getTextBankText(data_ov006_0229f548[guide->scroll + guide->cursor]);
    window         = &data_ov006_0229f630;
    window->unk4   = 2;
    window->unkA   = data_ov006_0229f680.width * data_ov006_0229f680.height + 1;
    window->font   = 2;
    window->width  = 0x1C;
    window->height = 0xC;
    window->unk1C  = heapAlloc(0x2A00, -8);
    window->unk20  = heapAlloc(0x2A0, -8);
    freeLater(window->unk1C);
    freeLater(window->unk20);
    window->flags = 1;
    initTextCanvas(window);
    printTextToCanvas(window, text, 0, 0x270F);
    drawWindowPictureBg2(window, 2, 3, guide->tabWindow);
}

/* Frees the text window of data_ov006_0229f630, if it has one. */
void freeGuideHelpText(void) {
    if (data_ov006_0229f630.width == 0 || data_ov006_0229f630.height == 0) {
        return;
    }
    freeWindowImage(&data_ov006_0229f630);
    CLEAR(&data_ov006_0229f630, sizeof(struct TextWindow));
}

/* Creates the text window of data_ov006_0229f6a8, with the text
 * data_0210afa4. */
void createGuideRecordLabelText(struct DigimonGuide *guide) {
    struct TextWindow *window;
    void *text;

    freeGuideRecordLabelText();
    text           = data_0210afa4;
    window         = &data_ov006_0229f6a8;
    window->unk4   = 2;
    window->unkA   = 1;
    window->font   = 2;
    window->width  = 0x18;
    window->height = 0x10;
    window->unk1C  = heapAlloc(0x3000, -8);
    window->unk20  = heapAlloc(0x300, -8);
    freeLater(window->unk1C);
    freeLater(window->unk20);
    window->flags = 1;
    initTextCanvas(window);
    printTextToCanvas(window, text, 0, 0x270F);
    drawWindowPictureBg2(window, 2, 1, guide->unk5F);
}

/* Frees the text window of data_ov006_0229f6a8, if it has one. */
void freeGuideRecordLabelText(void) {
    if (data_ov006_0229f6a8.width == 0 || data_ov006_0229f6a8.height == 0) {
        return;
    }
    freeWindowImage(&data_ov006_0229f6a8);
    CLEAR(&data_ov006_0229f6a8, sizeof(struct TextWindow));
}

/* Creates the guide's four text windows of data_ov006_0229f770, the two
 * three-digit numbers and two dashes in data_ov006_0229f5f0 to
 * data_ov006_0229f608, and the text window of data_ov006_0229f6a8. */
void createGuideRecordTexts(struct DigimonGuide *guide) {
    s16 xs[4];
    s16 ys[4];
    u16 textOffsets[5];
    void *text;
    s32 i;
    u16 tiles;

    textOffsets[0] = data_ov006_0229f2e0[0];
    textOffsets[1] = data_ov006_0229f2e0[1];
    textOffsets[2] = data_ov006_0229f2e0[2];
    textOffsets[3] = data_ov006_0229f2e0[3];
    textOffsets[4] = data_ov006_0229f2e0[4];
    xs[0]          = data_ov006_0229f2d0[0];
    xs[1]          = data_ov006_0229f2d0[1];
    xs[2]          = data_ov006_0229f2d0[2];
    xs[3]          = data_ov006_0229f2d0[3];
    ys[0]          = data_ov006_0229f2d8[0];
    ys[1]          = data_ov006_0229f2d8[1];
    ys[2]          = data_ov006_0229f2d8[2];
    ys[3]          = data_ov006_0229f2d8[3];
    freeGuideRecordTexts();
    setTextFlag80();
    createGuideRecordLabelText(guide);
    tiles = data_ov006_0229f6a8.width * data_ov006_0229f6a8.height;
    formatNumber(guide->unk80, 3, data_ov006_0229f5f0, 0);
    formatNumber(0xEF, 3, data_ov006_0229f5f8, 0);
    formatNumber(guide->seenCount, 3, data_ov006_0229f600, 0);
    formatNumber(0xEF, 3, data_ov006_0229f608, 0);
    for (i = 0; i < 4; i++) {
        struct TextWindow *window = &data_ov006_0229f770[i];
        text                      = &data_ov006_0229f5f0[textOffsets[i]];
        window->unk4              = 2;
        window->unkA              = tiles + 1 + i * 6;
        window->font              = 2;
        window->width             = 3;
        window->height            = 2;
        window->unk1C             = heapAlloc(0xC0, -8);
        window->unk20             = heapAlloc(0xC, -8);
        freeLater(window->unk1C);
        freeLater(window->unk20);
        window->flags = 3;
        initTextCanvas(window);
        printTextToCanvas(window, text, 0, 0x270F);
        drawWindowPictureBg2(window, xs[i], ys[i], guide->unk5F);
    }
    clearTextFlag80();
}

/* Frees the guide's four text windows of data_ov006_0229f770, after the one
 * freeGuideRecordLabelText frees. */
void freeGuideRecordTexts(void) {
    s32 i;
    struct TextWindow *window;

    freeGuideRecordLabelText();
    for (i = 0, window = data_ov006_0229f770; i < 4; i++, window++) {
        if (window->width != 0 && window->height != 0) {
            freeWindowImage(window);
            memset(window, 0, sizeof(struct TextWindow));
        }
    }
}

/* Creates the guide's text windows of data_ov006_0229f748, data_ov006_0229f720,
 * data_ov006_0229f6f8 and data_ov006_0229f6d0 for the cursor's Digimon. */
void createGuideProfileTexts(struct DigimonGuide *guide) {
    struct SpeciesData *speciesData;
    struct TextWindow *window;
    void *text;
    s32 *table;
    s32 species;

    species     = data_ov006_0229f548[guide->scroll + guide->cursor];
    speciesData = getGuideSpeciesData(species);
    freeGuideProfileTexts();
    setTextFlag80();
    text           = (u8 *) data_0210b014 + data_0210b014[speciesData->unk35[4]];
    window         = &data_ov006_0229f748;
    window->unk4   = 2;
    window->font   = 2;
    window->height = 2;
    window->unkA   = data_ov006_0229f680.width * data_ov006_0229f680.height + 1;
    window->width  = 0xA;
    window->unk1C  = heapAlloc(0x280, -8);
    window->unk20  = heapAlloc(0x28, -8);
    freeLater(window->unk1C);
    freeLater(window->unk20);
    window->flags = 1;
    initTextCanvas(window);
    printTextToCanvas(window, text, 0, 0x270F);
    drawWindowPictureBg2(window, 0x13, 5, guide->tabWindow);
    table = data_0210af2c;
    if (getSpeciesFlag640(speciesData->id) == 0) {
        text = (u8 *) table + table[6];
    } else if (getSpeciesFlag4B0(speciesData->id) == 0) {
        text = &PLAYER_NAME;
    } else {
        text = (u8 *) table + table[5];
    }
    window         = &data_ov006_0229f720;
    window->unk4   = 2;
    window->unkA   = data_ov006_0229f680.width * data_ov006_0229f680.height + 0x15;
    window->font   = 2;
    window->width  = 0xA;
    window->height = 2;
    window->unk1C  = heapAlloc(0x280, -8);
    window->unk20  = heapAlloc(0x28, -8);
    freeLater(window->unk1C);
    freeLater(window->unk20);
    window->flags = 1;
    initTextCanvas(window);
    printTextToCanvas(window, text, 0, 0x270F);
    drawWindowPictureBg2(window, 0x13, 9, guide->tabWindow);
    formatNumber(SPECIES_RECORDS[species].count0, 3, data_ov006_0229f5f0, 0);
    formatNumber(SPECIES_RECORDS[species].count1, 3, data_ov006_0229f600, 0);
    window         = &data_ov006_0229f6f8;
    text           = data_ov006_0229f5f0;
    window->unk4   = 2;
    window->unkA   = data_ov006_0229f680.width * data_ov006_0229f680.height + 0x29;
    window->font   = 2;
    window->width  = 3;
    window->height = 2;
    window->unk1C  = heapAlloc(0xC0, -8);
    window->unk20  = heapAlloc(0xC, -8);
    freeLater(window->unk1C);
    freeLater(window->unk20);
    window->flags = 3;
    initTextCanvas(window);
    printTextToCanvas(window, text, 0, 0x270F);
    drawWindowPictureBg2(window, 0x1A, 0xB, guide->tabWindow);
    window         = &data_ov006_0229f6d0;
    text           = data_ov006_0229f600;
    window->unk4   = 2;
    window->unkA   = data_ov006_0229f680.width * data_ov006_0229f680.height + 0x2F;
    window->font   = 2;
    window->width  = 3;
    window->height = 2;
    window->unk1C  = heapAlloc(0xC0, -8);
    window->unk20  = heapAlloc(0xC, -8);
    freeLater(window->unk1C);
    freeLater(window->unk20);
    window->flags = 3;
    initTextCanvas(window);
    printTextToCanvas(window, text, 0, 0x270F);
    drawWindowPictureBg2(window, 0x1A, 0xD, guide->tabWindow);
    clearTextFlag80();
}

/* Frees the four text windows of data_ov006_0229f748, data_ov006_0229f720,
 * data_ov006_0229f6f8 and data_ov006_0229f6d0. */
void freeGuideProfileTexts(void) {
    if (data_ov006_0229f748.width != 0 && data_ov006_0229f748.height != 0) {
        freeWindowImage(&data_ov006_0229f748);
        CLEAR(&data_ov006_0229f748, sizeof(struct TextWindow));
    }
    if (data_ov006_0229f720.width != 0 && data_ov006_0229f720.height != 0) {
        freeWindowImage(&data_ov006_0229f720);
        CLEAR(&data_ov006_0229f720, sizeof(struct TextWindow));
    }
    if (data_ov006_0229f6f8.width != 0 && data_ov006_0229f6f8.height != 0) {
        freeWindowImage(&data_ov006_0229f6f8);
        CLEAR(&data_ov006_0229f6f8, sizeof(struct TextWindow));
    }
    if (data_ov006_0229f6d0.width != 0 && data_ov006_0229f6d0.height != 0) {
        freeWindowImage(&data_ov006_0229f6d0);
        CLEAR(&data_ov006_0229f6d0, sizeof(struct TextWindow));
    }
}

/* Makes main screen sprites 6 to 9 (0x3AC to 0x3AF), one above the other
 * past the right edge, for stepGuideSlideSprites to slide in. */
void createGuideSlideSprites(void) {
    createMainSpriteAt(0x3AC, 0x118, 0x40, 6, 0, 6);
    createMainSpriteAt(0x3AD, 0x118, 0x50, 6, 0, 7);
    createMainSpriteAt(0x3AE, 0x118, 0x60, 6, 0, 8);
    createMainSpriteAt(0x3AF, 0x118, 0x70, 6, 0, 9);
}

const struct Rect data_ov006_0229f2c8 = {0x20, 8, 0x52, 0x80};
const u16 data_ov006_0229f2d8[4]      = {
    3,
    3,
    7,
    7,
};
const u16 data_ov006_0229f2d0[4] = {
    4,
    8,
    4,
    8,
};
const u16 data_ov006_0229f2e0[5] = {
    0, 4, 8, 0xc, 0x10,
};
const s16 data_ov006_0229f2fc[2 * 4] = {
    0xa8, 0, 0x10, 0x10, 0xa8, 0x90, 0x10, 0x10,
};
const s16 data_ov006_0229f30c[2 * 4] = {
    0, 0x4e, 0x20, 0x20, 0x72, 0x5c, 0x20, 0x20,
};
const u32 data_ov006_0229f31c[4] = {
    6,
    7,
    8,
    9,
};
const s16 data_ov006_0229f2ec[2 * 4] = {
    0xe8, 0x10, 0x18, 0x10, 0xe8, 0x88, 0x18, 0x10,
};
const s16 data_ov006_0229f32c[8 * 2] = {
    2, 1, 2, 3, 2, 5, 2, 7, 2, 9, 2, 0xb, 2, 0xd, 2, 0xf,
};
const s16 data_ov006_0229f34c[4 * 4] = {
    0x98, 0x40, 0x58, 0x10, 0x98, 0x50, 0x58, 0x10, 0x98, 0x60, 0x58, 0x10, 0x98, 0x70, 0x58, 0x10,
};
const u16 data_ov006_0229f36c[31] = {
    0x3fb, 0x3fc, 0x3fd, 0x3fe, 0x3ff, 0x400, 0x401, 0x3fb, 0x402, 0x403, 0x3fb, 0x404, 0x405, 0x406, 0x407, 0x408,
    0x3fb, 0x409, 0x3fb, 0x40a, 0x40b, 0x3fb, 0x3fb, 0x3fb, 0x3fb, 0x3fb, 0x3fb, 0x3fb, 0x3fb, 0x3fb, 0x3fa,
};
const s16 data_ov006_0229f3ac[8 * 4] = {
    0x80, 0x10, 0x60, 0x10, 0x80, 0x20, 0x60, 0x10, 0x80, 0x30, 0x60, 0x10, 0x80, 0x40, 0x60, 0x10,
    0x80, 0x50, 0x60, 0x10, 0x80, 0x60, 0x60, 0x10, 0x80, 0x70, 0x60, 0x10, 0x80, 0x80, 0x60, 0x10,
};
u16 data_ov006_0229f608[4];
u16 data_ov006_0229f5f0[4];
u16 data_ov006_0229f5f8[4];
u16 data_ov006_0229f600[4];
u32 data_ov006_0229f610[8];
struct TextWindow data_ov006_0229f6a8;
struct TextWindow data_ov006_0229f630;
struct TextWindow data_ov006_0229f748;
struct TextWindow data_ov006_0229f720;
struct TextWindow data_ov006_0229f6f8;
struct TextWindow data_ov006_0229f6d0;
struct TextWindow data_ov006_0229f680;
struct TextWindow data_ov006_0229f658;
struct TextWindow data_ov006_0229f770[4];
struct WindowImage data_ov006_0229f810[8];
