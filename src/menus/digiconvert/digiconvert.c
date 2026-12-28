#include "menus/digiconvert/digiconvert.h"
#include "battle/characters/chr.h"
#include "battle/characters/chr_draw.h"
#include "battle/characters/chr_system.h"
#include "engine/bg/bg_affine.h"

/* match depends on the background-offset setters returning void: bg_layers.h
 * declares them s32, which changes the order of the moves before a call. */
#define setMainBgOffset decl_setMainBgOffset
#define setSubBgOffset decl_setSubBgOffset
#include "engine/bg/bg_layers.h"
#undef setMainBgOffset
#undef setSubBgOffset
#include "engine/bg/bg_screen.h"
#include "engine/bg/bg_screen_task.h"
#include "engine/data.h"
#include "engine/debug/debug_print.h"
#include "engine/digimon/game_data.h"
#include "engine/gfx/gfx_files.h"
#include "engine/input/touch.h"
#include "engine/libs.h"
#include "engine/palette/palette_buffers.h"
#include "engine/palette/palette_fade.h"
#include "engine/palette/palette_upload.h"
#include "engine/save/game_state.h"
#include "engine/sprite/sprite.h"
#include "engine/sprite/sprite_create.h"
#include "engine/sprite/sprite_draw.h"
#include "engine/system/display.h"
#include "engine/system/display_modes.h"
#include "engine/system/setup.h"
#include "engine/system/system.h"
#include "engine/text/font.h"
#include "engine/ui/dial.h"
#include "engine/ui/gauge.h"
#include "menus/digiconvert/convert_captions.h"
#include "menus/digiconvert/digiconvert_buttons.h"
#include "menus/digiconvert/digiconvert_data.h"
#include "menus/digiconvert/digiconvert_open.h"
#include "menus/digimon/menu_digivolve.h"
#include "menus/widgets/menu_displays.h"
#include "menus/widgets/scroll_bar.h"
#include "menus/widgets/text_list.h"
#include "menus/widgets/window_anim.h"
#include "nitro/g2.h"
#include "nitro/g2d.h"
#include "nitro/mi.h"
#include "nitro/mmap.h"
#include "nitro/pad.h"

void setMainBgOffset(s32 layer, s32 x, s32 y);
void setSubBgOffset(s32 layer, s32 x, s32 y);
void createDigiconvertLists(struct Digiconvert *digiconvert);
void drawConvertStatusPreview(struct Digiconvert *digiconvert);
void updateConvertPreviewStatus(struct Digiconvert *digiconvert);
void createDigiconvertScrollBar(struct Digiconvert *digiconvert);
void freeDigiconvertScrollBar(struct Digiconvert *digiconvert);
void createDigiconvertArrows(struct Digiconvert *digiconvert);
void freeDigiconvertArrows(struct Digiconvert *digiconvert);
void freeConvertDial(struct Digiconvert *digiconvert);
void createConvertDial(struct Digiconvert *digiconvert);
void drawConvertPreviewRect(struct Digiconvert *digiconvert, s32 mode);
u8 openConvertPromptWindow(s16 x, s16 y);
u8 openConvertMessageWindow(s16 x, s16 y);
u8 openConvertListWindow(s16 x, s16 y);

/* The Digiconvert screen's task: its state machine, then redraws its
 * backgrounds and preview sprites every frame. */
void tickDigiconvert(void) {
    struct Digiconvert *digiconvert = (struct Digiconvert *) getCurrentTask();
    s16 angle;

    switch (digiconvert->state) {
        case 0x0:
            uploadDigiconvertBackgrounds(digiconvert);
            digiconvert->previewX      = 0xB0;
            digiconvert->previewY      = 0xA0;
            digiconvert->previewSprite = createSubSprite(0x3B8, 0xB0, 0xA0, 0, 0);
            setMainSpriteBgPriority(digiconvert->previewSprite, 1);
            digiconvert->previewSprites[0] = createMainSprite(0x3A3, 0, 0, 1, 0);
            digiconvert->previewSprites[1] = createMainSprite(0x3A4, 0, 0, 1, 0);
            digiconvert->previewSprites[2] = createMainSprite(0x3A5, 0, 0, 1, 0);
            digiconvert->previewSprites[3] = createMainSprite(0x3A6, 0, 0, 1, 0);
            setMainSpriteBgPriority(digiconvert->previewSprites[0], 2);
            setMainSpriteBgPriority(digiconvert->previewSprites[1], 2);
            setMainSpriteBgPriority(digiconvert->previewSprites[2], 2);
            setMainSpriteBgPriority(digiconvert->previewSprites[3], 2);
            digiconvert->unk58 = createMainSprite(0x3E0, 0, 0, 6, 0);
            setMainSpriteBgPriority(digiconvert->unk58, 1);
            digiconvert->unk88 = createMainSprite(0x3BC, 0x4E, 0x5C, 2, 0);
            setMainSpriteBgPriority(digiconvert->unk88, 2);
            digiconvert->unk8C = createMainSprite(0x3AB, 0x44, 0x3A, 3, 0);
            addMainSpriteFlags(digiconvert->unk8C, 0x10);
            setMainSpriteBgPriority(digiconvert->unk8C, 2);
            digiconvert->unk54      = createMainSprite(0x1F7, 0x14, 0xA8, 0xF, 0);
            digiconvert->windows[0] = createMenuWindow(0, 1, -0x10, 3);
            digiconvert->windows[1] = openConvertListWindow(0x20, 1);
            createDigiconvertLists(digiconvert);
            drawConvertStatusPreview(digiconvert);
            digiconvert->order->scrollX = -0xD0;
            digiconvert->order->scrollY = 0x2E;
            digiconvert->order->centerX = 0x64;
            digiconvert->order->centerY = 0x64;
            digiconvert->order->angle   = 0x40;
            fadeInMainPalette(0, 0x100, 0, 0, 4);
            fadeInMainPalette(0x900, 0x100, 0, 0, 4);
            fadeInSubPalette(0, 0x100, 0, 0, 4);
            fadeInSubPalette(0x900, 0x100, 0, 0, 4);
            digiconvert->state++;
            break;
        case 0x1: {
            struct WindowSlideParams params;

            if (isMainPaletteEffectRunning(-1) == 1) {
                break;
            }
            params.window = digiconvert->windows[0];
            params.x      = 1;
            params.y      = 3;
            params.speed  = 1;
            startWindowSlide(&params);
            params.window = digiconvert->windows[1];
            params.x      = 0xE;
            params.y      = 1;
            params.speed  = 1;
            startWindowSlide(&params);
            setTextListPreset(0, (s16 *) digiconvert->order, -0x60, 6);
            digiconvert->order->unkA = 0;
            digiconvert->order->angle -= 0xA0;
            digiconvert->state++;
            break;
        }
        case 0x2: {
            s32 window0Done;
            s32 window1Done;
            s32 presetDone;
            s32 moved;

            window0Done = isWindowSlideDone(digiconvert->windows[0]);
            window1Done = isWindowSlideDone(digiconvert->windows[1]);
            presetDone  = advanceTextListPreset(0);
            if (digiconvert->order->unkA > -0x60) {
                digiconvert->order->unkA -= 4;
                digiconvert->order->angle -= 4;
                moved = 0;
            } else {
                moved = 1;
            }
            if (window0Done != 0 && window1Done != 0 && presetDone != 0 && moved != 0) {
                digiconvert->state++;
            }
            break;
        }
        case 0x3:
            digiconvert->state++;
            break;
        case 0x4:
            createDigiconvertScrollBar(digiconvert);
            createDigiconvertArrows(digiconvert);
            createConvertListButtons(digiconvert);
            createConvertDial(digiconvert);
            setMainSpriteAnim(digiconvert->unk88, 1, 1);
            clearMainSpriteFlags(digiconvert->unk8C, 0x10);
            createBackButton((s16 *) &digiconvert->state, 0x2332, 0x10, 0xA8, 0x30, 0x10, 2);
            digiconvert->state = 0xA;
            break;
        case 0xA: {
            struct DialTask *dial;

            dial = getDial(digiconvert->unk40);
            if (getPadPressed() & 0x200) {
                digiconvert->unk34->unk8 = 1;
            } else if (getPadPressed() & 0x100) {
                digiconvert->unk34->unk8 = 2;
            }
            switch (digiconvert->unk34->unk8) {
                case 1:
                    if (getTouchHeld() != 0) {
                        digiconvert->unk34->unk8 = 0;
                    } else {
                        turnDial(digiconvert->unk40, 4);
                        if (getDialAngle(digiconvert->unk40) % dial->step == 0) {
                            digiconvert->unk34->unk8 = 0;
                            dial->unk1F              = 1;
                        }
                    }
                    break;
                case 2:
                    if (getTouchHeld() != 0) {
                        digiconvert->unk34->unk8 = 0;
                    } else {
                        turnDial(digiconvert->unk40, -4);
                        if (getDialAngle(digiconvert->unk40) % dial->step == 0) {
                            digiconvert->unk34->unk8 = 0;
                            dial->unk1F              = 1;
                        }
                    }
                    break;
            }
            if (dial->unk1E != 0 || digiconvert->unk34->unk8 != 0) {
                setMainSpriteAnim(digiconvert->unk88, 0, 1);
            } else if (dial->unk1F == 1 && getMainSpriteAnim(digiconvert->unk88) == 0) {
                setMainSpriteAnim(digiconvert->unk88, 1, 1);
            }
            digiconvert->order->angle = getDialAngle(digiconvert->unk40);
            digiconvert->scroll->top  = getScrollBarPos(digiconvert->scrollBar);
            setTextListPos(digiconvert->nameList, digiconvert->scroll->top);
            if (digiconvert->scroll->top != digiconvert->scroll->unk4) {
                digiconvert->scroll->unk4 = digiconvert->scroll->top;
                makeScanTexts(digiconvert->work->scanTexts, digiconvert->work->list, digiconvert->scroll->top);
                redrawTextList(digiconvert->scanList);
                digiconvert->species = ((s16 *) digiconvert->work->list)[digiconvert->scroll->top + digiconvert->scroll->unk8];
                markConvertPreviewChanged();
                updateConvertPreviewStatus(digiconvert);
            }
            updateDialListOrder(digiconvert);
            break;
        }
        case 0x2332:
            freeDigiconvertLists(digiconvert);
            hideConvertStatus();
            freeDigiconvertScrollBar(digiconvert);
            freeDigiconvertArrows(digiconvert);
            closeDigiconvertButtons(digiconvert);
            freeConvertDial(digiconvert);
            fadeOutMainPalette(0, 0x100, 0, 0, 4);
            fadeOutMainPalette(0x100, 0x7FD, 0, 0, 4);
            fadeOutMainPalette(0x900, 0x100, 0, 0, 4);
            fadeOutMainPalette(0xA00, 0x7FD, 0, 0, 4);
            fadeOutSubPalette(0, 0x100, 0, 0, 4);
            fadeOutSubPalette(0x900, 0x100, 0, 0, 4);
            fadeOutSubPalette(0xA00, 0x7FD, 0, 0, 4);
            digiconvert->state++;
            break;
        case 0x2333:
            if (isMainPaletteEffectRunning(-1) != 1) {
                digiconvert->state = 0x384;
            }
            break;
        case 0x3F2: {
            struct WindowSlideParams params;

            closeBackButton();
            freeDigiconvertScrollBar(digiconvert);
            freeDigiconvertArrows(digiconvert);
            closeDigiconvertButtons(digiconvert);
            freeConvertDial(digiconvert);
            params.window = digiconvert->windows[1];
            params.x      = 0x20;
            params.y      = 1;
            params.speed  = 2;
            startWindowSlide(&params);
            digiconvert->state++;
            break;
        }
        case 0x3F3:
            if (isWindowSlideDone(digiconvert->windows[1]) != 0) {
                digiconvert->state++;
            }
            break;
        case 0x3F4: {
            struct SpeciesRecord *record;

            if (digiconvert->windows[1] != 0xFF) {
                closeWindow(digiconvert->windows[1]);
                digiconvert->windows[1] = 0xFF;
            }
            freeDigiconvertLists(digiconvert);
            if (getGameFlag(0x384) == 0) {
                record = getSpeciesRecord(digiconvert->species);
                if (record != NULL && record->count2 < 100) {
                    playSound(4);
                    digiconvert->state = 0x1784;
                } else if (findFreeDigimonIndex() == -1) {
                    playSound(4);
                    digiconvert->state = 0x139C;
                } else {
                    playSound(1);
                    digiconvert->state = 0x14;
                }
            } else {
                playSound(1);
                digiconvert->state = 0x14;
            }
            break;
        }
        case 0x139C:
            digiconvert->windows[2] = openConvertMessageWindow(0x20, 6);
            showBefriendLimitMessage(digiconvert);
            digiconvert->state++;
            break;
        case 0x139D: {
            struct WindowSlideParams params;

            params.window = digiconvert->windows[2];
            params.x      = 3;
            params.y      = 6;
            params.speed  = 2;
            startWindowSlide(&params);
            digiconvert->state++;
            break;
        }
        case 0x139E:
            if (isWindowSlideDone(digiconvert->windows[2]) == 0) {
                break;
            }
            digiconvert->state++;
            createBackButton((s16 *) &digiconvert->state, 0x13A0, 0x10, 0xA8, 0x30, 0x10, 2);
            break;
        case 0x139F:
            if ((getPadPressed() & PAD_BUTTON_A) != 0 || getTouchPressed() != 0) {
                closeBackButton();
                digiconvert->state++;
            }
            break;
        case 0x13A0: {
            struct WindowCloseParams params;

            closeBefriendLimitMessage(digiconvert);
            params.window = digiconvert->windows[2];
            params.flags  = 2;
            startWindowClose(&params);
            digiconvert->state++;
            break;
        }
        case 0x13A1:
            if (isWindowCloseDone(digiconvert->windows[2]) != 0) {
                digiconvert->state++;
            }
            break;
        case 0x13A2:
            digiconvert->state = 0x1E;
            break;
        case 0x1784:
            digiconvert->windows[2] = openConvertMessageWindow(0x20, 6);
            showScanTooLowMessage(digiconvert);
            digiconvert->state++;
            break;
        case 0x1785: {
            struct WindowSlideParams params;

            params.window = digiconvert->windows[2];
            params.x      = 3;
            params.y      = 6;
            params.speed  = 2;
            startWindowSlide(&params);
            digiconvert->state++;
            break;
        }
        case 0x1786:
            if (isWindowSlideDone(digiconvert->windows[2]) == 0) {
                break;
            }
            digiconvert->state++;
            createBackButton((s16 *) &digiconvert->state, 0x1788, 0x10, 0xA8, 0x30, 0x10, 2);
            break;
        case 0x1787:
            if ((getPadPressed() & PAD_BUTTON_A) != 0 || getTouchPressed() != 0) {
                closeBackButton();
                digiconvert->state++;
            }
            break;
        case 0x1788: {
            struct WindowCloseParams params;

            closeScanTooLowMessage(digiconvert);
            params.window = digiconvert->windows[2];
            params.flags  = 2;
            startWindowClose(&params);
            digiconvert->state++;
            break;
        }
        case 0x1789:
            if (isWindowCloseDone(digiconvert->windows[2]) != 0) {
                digiconvert->state++;
            }
            break;
        case 0x178A:
            digiconvert->state = 0x1E;
            break;
        case 0x14:
            digiconvert->windows[2] = openConvertMessageWindow(0x20, 6);
            digiconvert->windows[3] = openConvertPromptWindow(0x20, 0xE);
            showDigiconvertPrompt(digiconvert);
            digiconvert->state++;
            break;
        case 0x15: {
            struct WindowSlideParams params;

            params.window = digiconvert->windows[2];
            params.x      = 3;
            params.y      = 6;
            params.speed  = 2;
            startWindowSlide(&params);
            params.window = digiconvert->windows[3];
            params.x      = 3;
            params.y      = 0xE;
            params.speed  = 2;
            startWindowSlide(&params);
            digiconvert->state++;
            break;
        }
        case 0x16: {
            s32 window2Done;
            s32 window3Done;

            window2Done = isWindowSlideDone(digiconvert->windows[2]);
            window3Done = isWindowSlideDone(digiconvert->windows[3]);
            if (window2Done != 0 && window3Done != 0) {
                digiconvert->state++;
            }
            break;
        }
        case 0x17:
            createBackButton((s16 *) &digiconvert->state, 0x2341, 0x10, 0xA8, 0x30, 0x10, 2);
            createDigiconvertChoice(digiconvert);
            digiconvert->state = 0x19;
            break;
        case 0x401: {
            struct WindowCloseParams params;

            closeDigiconvertPrompt(digiconvert);
            freeDigiconvertChoice(digiconvert);
            params.window = digiconvert->windows[2];
            params.flags  = 2;
            startWindowClose(&params);
            params.window = digiconvert->windows[3];
            params.flags  = 2;
            startWindowClose(&params);
            digiconvert->state++;
            break;
        }
        case 0x402: {
            s32 window2Closed;
            s32 window3Closed;

            window2Closed = isWindowCloseDone(digiconvert->windows[2]);
            window3Closed = isWindowCloseDone(digiconvert->windows[3]);
            if (window2Closed != 0 && window3Closed != 0) {
                digiconvert->state++;
            }
            break;
        }
        case 0x403:
            digiconvert->state++;
            break;
        case 0x404:
            digiconvert->state = 0x64;
            break;
        case 0x2341: {
            struct WindowCloseParams params;

            closeDigiconvertPrompt(digiconvert);
            freeDigiconvertChoice(digiconvert);
            params.window = digiconvert->windows[2];
            params.flags  = 2;
            startWindowClose(&params);
            params.window = digiconvert->windows[3];
            params.flags  = 2;
            startWindowClose(&params);
            digiconvert->state++;
            break;
        }
        case 0x2342: {
            s32 window2Closed;
            s32 window3Closed;

            window2Closed = isWindowCloseDone(digiconvert->windows[2]);
            window3Closed = isWindowCloseDone(digiconvert->windows[3]);
            if (window2Closed != 0 && window3Closed != 0) {
                digiconvert->state++;
            }
            break;
        }
        case 0x2343:
            digiconvert->state = 0x1E;
            break;
        /* match depends on this empty case: it makes the switch's dispatch
         * tree lay out like the ROM's. */
        case 0x19:
            break;
        case 0x1E:
            if (digiconvert->windows[2] != 0xFF) {
                closeWindow(digiconvert->windows[2]);
                digiconvert->windows[2] = 0xFF;
            }
            if (digiconvert->windows[3] != 0xFF) {
                closeWindow(digiconvert->windows[3]);
                digiconvert->windows[3] = 0xFF;
            }
            digiconvert->windows[1] = openConvertListWindow(0x20, 1);
            createDigiconvertLists(digiconvert);
            digiconvert->state++;
            break;
        case 0x1F: {
            struct WindowSlideParams params;

            params.window = digiconvert->windows[1];
            params.x      = 0xE;
            params.y      = 1;
            params.speed  = 1;
            startWindowSlide(&params);
            digiconvert->state++;
            break;
        }
        case 0x20:
            if (isWindowSlideDone(digiconvert->windows[1]) != 0) {
                digiconvert->state++;
            }
            break;
        case 0x21:
            createDigiconvertScrollBar(digiconvert);
            createDigiconvertArrows(digiconvert);
            createConvertListButtons(digiconvert);
            createConvertDial(digiconvert);
            createBackButton((s16 *) &digiconvert->state, 0x2332, 0x10, 0xA8, 0x30, 0x10, 2);
            digiconvert->state = 0xA;
            break;
        case 0x64:
            fadeOutMainPalette(0, 0x100, 0xFFFF, 0, 4);
            fadeOutMainPalette(0x100, 0x7FD, 0xFFFF, 0, 4);
            fadeOutMainPalette(0x900, 0x100, 0xFFFF, 0, 4);
            fadeOutMainPalette(0xA00, 0x7FD, 0xFFFF, 0, 4);
            fadeOutSubPalette(0, 0x100, 0xFFFF, 0, 4);
            fadeOutSubPalette(0x900, 0x100, 0xFFFF, 0, 4);
            fadeOutSubPalette(0xA00, 0x7FD, 0xFFFF, 0, 4);
            digiconvert->state++;
            break;
        case 0x65:
            if (isMainPaletteEffectRunning(-1) == 1) {
                break;
            }
            if (digiconvert->windows[2] != 0xFF) {
                closeWindow(digiconvert->windows[2]);
                digiconvert->windows[2] = 0xFF;
            }
            if (digiconvert->windows[3] != 0xFF) {
                closeWindow(digiconvert->windows[3]);
                digiconvert->windows[3] = 0xFF;
            }
            hideConvertStatus();
            unloadDigiconvert(digiconvert);
            digiconvert->state++;
            return;
        case 0x66:
            clearDigiconvertScreens();
            digiconvert->state++;
            return;
        case 0x67:
            startConvert(digiconvert->species);
            digiconvert->state++;
            return;
        case 0x68: {
            s32 id;

            id = getConvertedDigimon();
            if (id == 0) {
                return;
            }
            digiconvert->converted = getDigimon(id);
            digiconvert->state++;
            return;
        }
        case 0x69:
            digiconvert->state++;
            return;
        case 0x6A:
            closeDebugPrint();
            stopDebugPrint();
            setupDisplayModeScreens(8);
            digiconvert->state = 0x190;
            return;
        case 0x190:
            startBgScreenTask(digiconvert->converted);
            digiconvert->state++;
            return;
        case 0x191:
            if (isBgScreenDone() != 0) {
                digiconvert->state++;
            }
            return;
        case 0x192:
            reloadDigiconvert();
            digiconvert->state = 0;
            return;
        case 0x384:
            digiconvert->state++;
            break;
        case 0x385:
            closeDigiconvert(digiconvert);
            digiconvert->state++;
            return;
        case 0x386:
            clearDigiconvertScreens();
            endTask(DIGICONVERT);
            DIGICONVERT = NULL;
            return;
    }
    angle = digiconvert->order->angle;
    if (angle < 0) {
        angle += 0x100;
    }
    angle %= 0x100;
    scrollMainBg3(digiconvert->order->scrollX, digiconvert->order->scrollY);
    setMainBg3Center(digiconvert->order->centerX, digiconvert->order->centerY);
    rotateMainBg3((u8) angle);
    digiconvert->order->angle = angle;
    updateConvertPreview(digiconvert);
    layoutDialPreviewSprites(digiconvert);
}

/* Picks the order of lists the dial shows: updates the list, its names and
 * scan texts, and the species picked. */
void updateDialListOrder(struct Digiconvert *digiconvert) {
    struct DigiconvertWork *work;
    s32 value;

    value = getDialValue(digiconvert->unk40);
    if (value == digiconvert->order->order) {
        return;
    }
    digiconvert->order->order = value;
    switch (digiconvert->order->order + 1) {
        case 1:
            work       = digiconvert->work;
            work->list = work->lists[0];
            setTextListRowData(digiconvert->nameList, (s32) digiconvert->work->list);
            makeScanTexts(digiconvert->work->scanTexts, digiconvert->work->list, digiconvert->scroll->top);
            redrawTextList(digiconvert->scanList);
            digiconvert->species = ((s16 *) digiconvert->work->list)[digiconvert->scroll->top + digiconvert->scroll->unk8];
            markConvertPreviewChanged();
            updateConvertPreviewStatus(digiconvert);
            break;
        case 4:
            work       = digiconvert->work;
            work->list = work->lists[1];
            setTextListRowData(digiconvert->nameList, (s32) digiconvert->work->list);
            makeScanTexts(digiconvert->work->scanTexts, digiconvert->work->list, digiconvert->scroll->top);
            redrawTextList(digiconvert->scanList);
            digiconvert->species = ((s16 *) digiconvert->work->list)[digiconvert->scroll->top + digiconvert->scroll->unk8];
            markConvertPreviewChanged();
            updateConvertPreviewStatus(digiconvert);
            break;
        case 3:
            work       = digiconvert->work;
            work->list = work->lists[2];
            setTextListRowData(digiconvert->nameList, (s32) digiconvert->work->list);
            makeScanTexts(digiconvert->work->scanTexts, digiconvert->work->list, digiconvert->scroll->top);
            redrawTextList(digiconvert->scanList);
            digiconvert->species = ((s16 *) digiconvert->work->list)[digiconvert->scroll->top + digiconvert->scroll->unk8];
            markConvertPreviewChanged();
            updateConvertPreviewStatus(digiconvert);
            break;
        case 2:
            work       = digiconvert->work;
            work->list = work->lists[3];
            setTextListRowData(digiconvert->nameList, (s32) digiconvert->work->list);
            makeScanTexts(digiconvert->work->scanTexts, digiconvert->work->list, digiconvert->scroll->top);
            redrawTextList(digiconvert->scanList);
            digiconvert->species = ((s16 *) digiconvert->work->list)[digiconvert->scroll->top + digiconvert->scroll->unk8];
            markConvertPreviewChanged();
            updateConvertPreviewStatus(digiconvert);
            break;
        case 0:
            work       = digiconvert->work;
            work->list = work->lists[4];
            setTextListRowData(digiconvert->nameList, (s32) digiconvert->work->list);
            digiconvert->species = ((s16 *) digiconvert->work->list)[digiconvert->scroll->top + digiconvert->scroll->unk8];
            markConvertPreviewChanged();
            updateConvertPreviewStatus(digiconvert);
            break;
    }
}

/* Lays out the four preview sprites around the dial: each at its angle's
 * place on the circle, scaled down away from its angle's centre with BG
 * priority 2. */
void layoutDialPreviewSprites(struct Digiconvert *digiconvert) {
    s16 angle;
    s16 scaleAngle;
    s16 x;
    s16 y;
    union Fixed16 scaleX;
    union Fixed16 scaleY;

    setMainSpriteBgPriority(digiconvert->previewSprites[0], 2);
    angle = 0xE0 - digiconvert->order->angle;
    if (angle < 0) {
        angle += 0x100;
    }
    angle %= 0x100;
    x = (s16) ((COSINE_TABLE[angle] * 0x58) / 256);
    y = (s16) ((SINE_TABLE[angle] * 0x58) / 256);
    x += digiconvert->order->scrollX + 0x64;
    y += digiconvert->order->scrollY + 0x64;
    setMainSpritePos(digiconvert->previewSprites[0], x, y);
    scaleAngle = 0x100 - digiconvert->order->angle;
    if (scaleAngle < 0) {
        scaleAngle += 0x100;
    }
    scaleAngle %= 0x100;
    if (scaleAngle > 0xC0) {
        scaleX.value = scaleY.value = 0x8000 + (scaleAngle - 0xC0) * 0x400 / 2;
    } else if (scaleAngle < 0x40) {
        scaleX.value = scaleY.value = 0x8000 + (0x40 - scaleAngle) * 0x400 / 2;
    } else {
        scaleX.value = scaleY.value = 0x8000;
    }
    setMainSpriteScale(digiconvert->previewSprites[0], scaleX, scaleY);
    setMainSpriteBgPriority(digiconvert->previewSprites[1], 2);
    angle -= 0x40;
    if (angle < 0) {
        angle += 0x100;
    }
    angle %= 0x100;
    x = (s16) ((COSINE_TABLE[angle] * 0x58) / 256);
    y = (s16) ((SINE_TABLE[angle] * 0x58) / 256);
    x += digiconvert->order->scrollX + 0x64;
    y += digiconvert->order->scrollY + 0x64;
    setMainSpritePos(digiconvert->previewSprites[1], x, y);
    scaleAngle -= 0x40;
    if (scaleAngle < 0) {
        scaleAngle += 0x100;
    }
    scaleAngle %= 0x100;
    if (scaleAngle > 0xC0) {
        scaleX.value = scaleY.value = 0x8000 + (scaleAngle - 0xC0) * 0x400 / 2;
    } else if (scaleAngle < 0x40) {
        scaleX.value = scaleY.value = 0x8000 + (0x40 - scaleAngle) * 0x400 / 2;
    } else {
        scaleX.value = scaleY.value = 0x8000;
    }
    setMainSpriteScale(digiconvert->previewSprites[1], scaleX, scaleY);
    setMainSpriteBgPriority(digiconvert->previewSprites[2], 2);
    angle -= 0x40;
    if (angle < 0) {
        angle += 0x100;
    }
    angle %= 0x100;
    x = (s16) ((COSINE_TABLE[angle] * 0x58) / 256);
    y = (s16) ((SINE_TABLE[angle] * 0x58) / 256);
    x += digiconvert->order->scrollX + 0x64;
    y += digiconvert->order->scrollY + 0x64;
    setMainSpritePos(digiconvert->previewSprites[2], x, y);
    scaleAngle -= 0x40;
    if (scaleAngle < 0) {
        scaleAngle += 0x100;
    }
    scaleAngle %= 0x100;
    if (scaleAngle > 0xC0) {
        scaleX.value = scaleY.value = 0x8000 + (scaleAngle - 0xC0) * 0x400 / 2;
    } else if (scaleAngle < 0x40) {
        scaleX.value = scaleY.value = 0x8000 + (0x40 - scaleAngle) * 0x400 / 2;
    } else {
        scaleX.value = scaleY.value = 0x8000;
    }
    setMainSpriteScale(digiconvert->previewSprites[2], scaleX, scaleY);
    setMainSpriteBgPriority(digiconvert->previewSprites[3], 2);
    angle -= 0x40;
    if (angle < 0) {
        angle += 0x100;
    }
    angle %= 0x100;
    x = (s16) ((COSINE_TABLE[angle] * 0x58) / 256);
    y = (s16) ((SINE_TABLE[angle] * 0x58) / 256);
    x += digiconvert->order->scrollX + 0x64;
    y += digiconvert->order->scrollY + 0x64;
    setMainSpritePos(digiconvert->previewSprites[3], x, y);
    scaleAngle -= 0x40;
    if (scaleAngle < 0) {
        scaleAngle += 0x100;
    }
    scaleAngle %= 0x100;
    if (scaleAngle > 0xC0) {
        scaleX.value = scaleY.value = 0x8000 + (scaleAngle - 0xC0) * 0x400 / 2;
    } else if (scaleAngle < 0x40) {
        scaleX.value = scaleY.value = 0x8000 + (0x40 - scaleAngle) * 0x400 / 2;
    } else {
        scaleX.value = scaleY.value = 0x8000;
    }
    setMainSpriteScale(digiconvert->previewSprites[3], scaleX, scaleY);
}

/* Loads the screen's backgrounds: m_bg02 twice and m_kaiten. */
void loadDigiconvertBgs(struct Digiconvert *digiconvert) {
    const char **files;

    files                                  = getBgGraphicsFiles(0xF);
    digiconvert->work->bg02[1].paletteFile = loadPaletteFile(&digiconvert->work->bg02[1].palette, files[0]);
    digiconvert->work->bg02[1].charFile    = loadCharFile(&digiconvert->work->bg02[1].chars, files[1]);
    digiconvert->work->bg02[1].screenFile  = loadScreenFile(&digiconvert->work->bg02[1].screen, files[2]);
    files                                  = getBgGraphicsFiles(0xF);
    digiconvert->work->bg02[0].paletteFile = loadPaletteFile(&digiconvert->work->bg02[0].palette, files[0]);
    digiconvert->work->bg02[0].charFile    = loadCharFile(&digiconvert->work->bg02[0].chars, files[1]);
    digiconvert->work->bg02[0].screenFile  = loadScreenFile(&digiconvert->work->bg02[0].screen, files[2]);
    files                                  = getBgGraphicsFiles(0xE);
    digiconvert->work->kaiten.paletteFile  = loadPaletteFile(&digiconvert->work->kaiten.palette, files[0]);
    digiconvert->work->kaiten.charFile     = loadCharFile(&digiconvert->work->kaiten.chars, files[1]);
    digiconvert->work->kaiten.screenFile   = loadScreenFile(&digiconvert->work->kaiten.screen, files[2]);
}

/* Frees the backgrounds' files. */
void freeDigiconvertBgs(struct Digiconvert *digiconvert) {
    void *file;

    stopSubPaletteEffectsButFades(digiconvert->unkA0);
    stopMainPaletteEffectsButFades(digiconvert->unkA4);
    file = digiconvert->work->bg02[1].paletteFile;
    if (file != NULL) {
        heapFree(file);
        digiconvert->work->bg02[1].paletteFile = NULL;
    }
    file = digiconvert->work->bg02[1].charFile;
    if (file != NULL) {
        heapFree(file);
        digiconvert->work->bg02[1].charFile = NULL;
    }
    file = digiconvert->work->bg02[1].screenFile;
    if (file != NULL) {
        heapFree(file);
        digiconvert->work->bg02[1].screenFile = NULL;
    }
    file = digiconvert->work->bg02[0].paletteFile;
    if (file != NULL) {
        heapFree(file);
        digiconvert->work->bg02[0].paletteFile = NULL;
    }
    file = digiconvert->work->bg02[0].charFile;
    if (file != NULL) {
        heapFree(file);
        digiconvert->work->bg02[0].charFile = NULL;
    }
    file = digiconvert->work->bg02[0].screenFile;
    if (file != NULL) {
        heapFree(file);
        digiconvert->work->bg02[0].screenFile = NULL;
    }
    file = digiconvert->work->kaiten.paletteFile;
    if (file != NULL) {
        heapFree(file);
        digiconvert->work->kaiten.paletteFile = NULL;
    }
    file = digiconvert->work->kaiten.charFile;
    if (file != NULL) {
        heapFree(file);
        digiconvert->work->kaiten.charFile = NULL;
    }
    file = digiconvert->work->kaiten.screenFile;
    if (file == NULL) {
        return;
    }
    heapFree(file);
    digiconvert->work->kaiten.screenFile = NULL;
}

/* Clears the main screen's BG2 and copies the Digiconvert screen's
 * backgrounds, characters, palettes and screens to VRAM. */
void uploadDigiconvertBackgrounds(struct Digiconvert *digiconvert) {
    struct VramCopy copy     = {0};
    struct ScreenCopy screen = {0};
    struct CharacterData *chars;
    struct NNSG2dPaletteData *palette;
    struct ScreenData *screenData;
    s32 size;

    screen.bg        = 2;
    screen.unk2      = 0;
    screen.unk4      = 0;
    screen.x         = 0;
    screen.y         = 0;
    screen.srcX      = 0;
    screen.srcY      = 0;
    screen.width     = 0x20;
    screen.height    = 0x20;
    screen.src       = NULL;
    screen.srcWidth  = 0x20;
    screen.srcHeight = 0x20;
    copyMainBgScreenAndFlush((u8 *) &screen);

    chars     = digiconvert->work->bg02[0].chars;
    copy.src  = chars->data;
    copy.dest = (void *) G2S_GetBG0CharPtr();
    copy.size = chars->size;
    queueVramTransfer(&copy);
    palette = digiconvert->work->bg02[0].palette;
    size    = getPaletteSize((s32) digiconvert->work->bg02[0].paletteFile, palette);
    loadSubPalette(0, (u16) (size >> 1), (s32) palette->pRawData);
    digiconvert->unkA0 = startSubPaletteFlash(2, 0xE, 6, 1, 10000);
    screenData         = digiconvert->work->bg02[0].screen;
    screen.bg          = 0;
    screen.unk2        = 0;
    screen.unk4        = 0;
    screen.x           = 0;
    screen.y           = 0;
    screen.srcX        = 0;
    screen.srcY        = 0;
    screen.width       = 0x20;
    screen.height      = 0x20;
    screen.src         = screenData->data;
    screen.srcWidth    = 0x20;
    screen.srcHeight   = 0x20;
    copySubBgScreenAndFlush((u8 *) &screen);

    chars     = digiconvert->work->bg02[1].chars;
    copy.src  = chars->data;
    copy.dest = (void *) G2_GetBG0CharPtr();
    copy.size = chars->size;
    queueVramTransfer(&copy);
    palette = digiconvert->work->bg02[1].palette;
    size    = getPaletteSize((s32) digiconvert->work->bg02[1].paletteFile, palette);
    loadMainPalette(0, (u16) (size >> 1), (s32) palette->pRawData);
    digiconvert->unkA4 = startMainPaletteFlash(2, 0xE, 6, 1, 10000);
    screenData         = digiconvert->work->bg02[1].screen;
    screen.bg          = 0;
    screen.unk2        = 0;
    screen.unk4        = 0;
    screen.x           = 0;
    screen.y           = 0;
    screen.srcX        = 0;
    screen.srcY        = 0;
    screen.width       = 0x20;
    screen.height      = 0x20;
    screen.src         = screenData->data;
    screen.srcWidth    = 0x20;
    screen.srcHeight   = 0x20;
    copyMainBgScreenAndFlush((u8 *) &screen);

    chars     = digiconvert->work->kaiten.chars;
    copy.src  = chars->data;
    copy.dest = (void *) G2_GetBG3CharPtr();
    copy.size = chars->size;
    queueVramTransfer(&copy);
    palette = digiconvert->work->kaiten.palette;
    size    = getPaletteSize((s32) digiconvert->work->kaiten.paletteFile, palette);
    loadMainPalette(0x100, (u16) (size >> 1), (s32) palette->pRawData);
    screenData       = digiconvert->work->kaiten.screen;
    screen.bg        = 3;
    screen.unk2      = 0;
    screen.unk4      = 0;
    screen.x         = 0;
    screen.y         = 0;
    screen.srcX      = 0;
    screen.srcY      = 0;
    screen.width     = 0x20;
    screen.height    = 0x20;
    screen.src       = screenData->data;
    screen.srcWidth  = 0x20;
    screen.srcHeight = 0x20;
    copyMainBgScreenAndFlush((u8 *) &screen);
    setMainBgOffset(0, 0, 0);
    setMainBgOffset(1, 0, 0);
    setMainBgOffset(2, 0, 0);
    setSubBgOffset(0, 0, 0);
    setSubBgOffset(1, 0, 0);
    setSubBgOffset(2, 0, 0);
    setSubBgOffset(3, 0, 0);
}

/* Clears both screens' backgrounds, sprites and blending. */
void clearDigiconvertScreens(void) {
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

/* Loads the window frame and m_listbg00 (bg file 0xD). */
void loadDigiconvertBackground(void) {
    loadSubWindowFrameInSlot(1, 2);
    loadMainGfxFileOnCurrentBg(getBgGraphicsFiles(0xD), 0, -1, 2);
}

/* Unloads the window frame and m_listbg00. */
void freeDigiconvertBackground(void) {
    unloadSubWindowFrame();
    releaseFontSlot(0);
}
