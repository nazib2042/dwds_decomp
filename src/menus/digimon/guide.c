#include "menus/digimon/guide.h"
#include "battle/characters/chr.h"
#include "battle/characters/chr_draw.h"
#include "battle/characters/data.h"
#include "engine/bg/bg_affine.h"
#include "engine/bg/bg_layers.h"
#include "engine/bg/bg_screen.h"
#include "engine/data.h"
#include "engine/digimon/species_flags.h"
#include "engine/input/touch.h"
#include "engine/libs.h"
#include "engine/palette/palette_fade.h"
#include "engine/sprite/sprite.h"
#include "engine/sprite/sprite_draw.h"
#include "engine/system/display.h"
#include "engine/system/display_modes.h"
#include "engine/system/setup.h"
#include "engine/system/system.h"
#include "engine/ui/buttons.h"
#include "engine/ui/dial.h"
#include "engine/window/window.h"
#include "menus/digimon/data.h"
#include "menus/digimon/guide_close.h"
#include "menus/digimon/guide_data.h"
#include "menus/digimon/guide_graphics.h"
#include "menus/digimon/guide_list.h"
#include "menus/digimon/guide_open.h"
#include "menus/digimon/guide_orders.h"
#include "menus/digimon/guide_slides.h"
#include "menus/digimon/guide_tabs.h"
#include "menus/digimon/guide_window_texts.h"
#include "menus/digimon/guide_windows.h"
#include "menus/widgets/menu_displays.h"
#include "menus/widgets/scroll_bar.h"
#include "menus/widgets/text_list.h"
#include "menus/widgets/window_anim.h"
#include "nitro/g2.h"

/* Runs the Digimon guide's task: its state machine, then redraws its
 * backgrounds and sprites every frame. */
void tickDigimonGuide(void) {
    s32 i;
    struct DigimonGuide *guide;
    s32 number;

    guide = (struct DigimonGuide *) getCurrentTask();
    switch (guide->state) {
        case 0x0:
            func_ov006_0229bd64(guide);
            func_ov006_0229bc10(guide);
            func_ov006_02298d2c(guide);
            func_ov006_0229b2ec(guide);
            func_ov006_0229801c(0, &data_ov006_0229f52c, -0x60, 6);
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

            done      = func_ov006_0229bce4(guide);
            slideDone = func_ov006_02297f58(0);
            done2     = func_ov006_0229bb90(guide);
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
            func_ov006_0229b830(guide);
            func_ov006_0229b780(guide);
            func_ov006_0229b1f0(guide);
            func_ov006_0229aec4(guide);
            func_ov006_0229ac94(guide);
            setMainSpriteAnim(0xA, 1, 1);
            clearMainSpriteFlags(0xB, 0x10);
            guide->state++;
            break;
        case 0x4:
            guide->state = 0xA;
            break;
        case 0xA: {
            struct DialTask *dial;

            dial = func_02043558(guide->orderDial);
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
                        func_020433f4(guide->orderDial, 4);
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
                        func_020433f4(guide->orderDial, -4);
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
                func_ov006_0229ccc0();
                for (i = 0; i < 8; i++) {
                    if (data_ov006_0229f548[guide->scroll + i] == 0xFFFE || data_ov006_0229f548[guide->scroll + i] == 0xFFFF ||
                        func_020a0f98(data_ov006_0229f548[guide->scroll + i]) == 0) {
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
                    func_ov006_02297d74((u16) number, 0xC, (s16) (i * 2 + 1), (s16) (0x91 + i * 10), guide->listWindow);
                }
            }
            func_ov006_0229d254(guide);
            break;
        }
        case 0xB:
            closeBackButton();
            func_ov006_0229b814(guide);
            func_ov006_0229b75c(guide);
            func_ov006_0229b1c8(guide);
            func_ov006_0229ae8c(guide);
            func_ov006_0229ac6c(guide);
            setMainSpriteAnim(0xA, 0, 1);
            addMainSpriteFlags(0xB, 0x10);
            guide->state++;
            break;
        case 0xC:
            guide->state = 0x14;
            break;
        case 0x14: {
            struct WindowCloseParams params;

            func_ov006_02298598();
            func_ov006_0229801c(0, &data_ov006_0229f534, 0x120, 8);
            func_ov006_0229801c(1, &data_ov006_0229f538, -0x120, -8);
            func_ov006_0229801c(2, &data_ov006_0229f52c, -0xD0, -6);
            func_ov006_0229bb14(guide);
            func_ov006_0229ba18(guide);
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

            a = func_ov006_02297f58(2);
            c = func_ov006_0229bc88(guide);
            b = isWindowCloseDone(guide->unk5F);
            if (a != 0 && b != 0 && c != 0) {
                func_ov006_0229bd40(guide);
                func_ov006_0229bbec(guide);
                func_ov006_0229b29c(guide);
                func_ov006_02298cc4();
                guide->state++;
            }
            break;
        }
        case 0x16: {
            s32 a;
            s32 b;
            s32 c;
            s32 d;

            a = func_ov006_02297f58(0);
            b = func_ov006_02297f58(1);
            c = func_ov006_0229ba94(guide);
            d = func_ov006_0229b9bc(guide);
            if (a != 0 && b != 0 && c != 0 && d != 0) {
                func_ov006_0229b940(guide);
                guide->state++;
            }
            break;
        }
        case 0x17:
            func_ov006_0229ca1c();
            guide->state++;
            break;
        case 0x18: {
            s32 a;
            s32 b;

            a = func_ov006_0229b8c4(guide);
            b = func_ov006_02298054();
            if (a != 0 && b != 0) {
                guide->state++;
            }
            break;
        }
        case 0x19:
            guide->state = 0x1E;
            break;
        case 0x1E:
            func_ov006_0229a600(guide);
            func_ov006_0229a260(guide);
            func_ov006_02299cd0(guide);
            func_ov006_022993c0(guide);
            func_ov006_022995a4(guide);
            func_ov006_022991a8(guide);
            createBackButton((s16 *) &guide->state, 0x406, 0x10, 0xa8, 0x30, 0x10, 2);
            guide->state++;
            break;
        case 0x1F:
            break;
        case 0x406: {
            struct WindowCloseParams params;

            func_ov006_02298298();
            func_ov006_02299548();
            func_ov006_02299364();
            func_ov006_0229914c();
            freeGuideTexts();
            func_ov006_0229a5d8(guide);
            func_ov006_0229a228(guide);
            func_ov006_02299c98(guide);
            func_ov006_0229c9fc();
            func_ov006_02298568();
            func_ov006_0229be38();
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
                func_ov006_0229baf0(guide);
                guide->tabWindow  = 0xFF;
                guide->nameWindow = 0xFF;
                REG_DB_BLDCNT     = 0;
                guide->state++;
            }
            break;
        }
        case 0x408:
            func_ov006_0229801c(0, &data_ov006_0229f534, 0, -8);
            func_ov006_0229801c(1, &data_ov006_0229f538, 0, 8);
            guide->state++;
            break;
        case 0x409: {
            s32 a;
            s32 b;

            a = func_ov006_02297f58(0);
            b = func_ov006_02297f58(1);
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
            func_ov006_0229e2d0(guide);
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

            func_ov006_0229bb14(guide);
            window = getWindow(guide->unk61);
            func_020a8e3c(guide->unk61, window->x, 0x21);
            func_ov006_0229ba18(guide);
            window = getWindow(guide->nameWindow);
            func_020a8e3c(guide->nameWindow, window->x, 3);
            guide->state++;
            break;
        }
        case 0x7F2: {
            struct Window *window;

            func_ov006_0229b940(guide);
            window = getWindow(guide->tabWindow);
            func_020a8e3c(guide->tabWindow, 1, window->y);
            G2S_SetBlendAlpha(2, 0x3D, 10, 6);
            loadGuideTexts();
            guide->state++;
            break;
        }
        case 0x7F3:
            func_ov006_022995a4(guide);
            func_ov006_022993c0(guide);
            func_ov006_022991a8(guide);
            guide->state++;
            break;
        case 0x7F4:
            func_ov006_0229a600(guide);
            func_ov006_0229a260(guide);
            func_ov006_02299cd0(guide);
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
            func_ov006_0229ccc0();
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
            func_ov006_0229c164();
            endTask(DIGIMON_GUIDE);
            DIGIMON_GUIDE = NULL;
            return;
    }
    scrollMainBg3(data_ov006_0229f52c, data_ov006_0229f524);
    setMainBg3Center(0x64, 0x64);
    rotateMainBg3((u8) guide->dialAngle);
    func_ov006_0229cb68(guide);
    func_ov006_0229ca38();
    func_ov006_0229c6f4(guide);
    func_ov006_0229c7bc(guide);
    func_ov006_0229ccdc(guide);
}

/* Follows the order dial: when its order changes, points the guide at the new
 * order's list, redraws and flags the rows' numbers, and plays a sound. */
void func_ov006_0229d254(struct DigimonGuide *guide) {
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
            func_0204bfd8(guide->list, (s32) data_ov006_0229f548);
            func_ov006_0229ccc0();
            break;
        case 4:
            data_ov006_0229f548 = guide->work->lists[1];
            func_0204bfd8(guide->list, (s32) data_ov006_0229f548);
            func_ov006_0229ccc0();
            break;
        case 3:
            data_ov006_0229f548 = guide->work->lists[2];
            func_0204bfd8(guide->list, (s32) data_ov006_0229f548);
            func_ov006_0229ccc0();
            break;
        case 2:
            data_ov006_0229f548 = guide->work->lists[3];
            func_0204bfd8(guide->list, (s32) data_ov006_0229f548);
            func_ov006_0229ccc0();
            break;
        case 0:
            data_ov006_0229f548 = guide->work->lists[4];
            func_0204bfd8(guide->list, (s32) data_ov006_0229f548);
            func_ov006_0229ccc0();
            break;
    }
    for (i = 0; i < 8; i++) {
        if (data_ov006_0229f548[guide->scroll + i] == 0xFFFE || data_ov006_0229f548[guide->scroll + i] == 0xFFFF ||
            func_020a0f98(data_ov006_0229f548[guide->scroll + i]) == 0) {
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
        func_ov006_02297d74((u16) number, 0xC, (s16) (i * 2 + 1), (s16) (0x91 + i * 10), guide->listWindow);
    }
    if (guide->order != -1) {
        playSound(0xE);
    }
}

/* Lays out the four order sprites around the dial: each at its angle's place
 * on the circle, scaled down away from its angle's centre with its BG
 * priority 1. */
void func_ov006_0229ccdc(struct DigimonGuide *guide) {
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
    func_0203f7d8(guide->orderSprites[0], scaleX, scaleY);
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
    func_0203f7d8(guide->orderSprites[1], scaleX, scaleY);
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
    func_0203f7d8(guide->orderSprites[2], scaleX, scaleY);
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
    func_0203f7d8(guide->orderSprites[3], scaleX, scaleY);
}

/* Has func_ov006_0229cb68 show the Digimon of the cursor's row. */
void func_ov006_0229ccc0(void) {
    if (DIGIMON_GUIDE != NULL) {
        DIGIMON_GUIDE->chrChanged = 1;
    }
}

/* Once the cursor's Digimon changed, makes it battle character 0 of each
 * screen, above sub screen sprite 1 and main screen sprite 5 (see
 * func_ov006_0229ca38), or removes the character for an empty entry. */
void func_ov006_0229cb68(struct DigimonGuide *guide) {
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
    chr    = func_020a31d8(id);
    offset = getSpriteOffset(chr);
    sprite = getSubSprite(1);
    startSubBattleChrPlaceTask(chr, sprite->x + offset->x, sprite->y + offset->y, 0, 0, 0, 0, 0, 4, guide->task.priority, 1);
    sprite = getMainSprite(5);
    startMainBattleChrPlaceTask(chr, sprite->x + offset->x, sprite->y + offset->y, 0, 0, 0, 0, 0, 8, guide->task.priority);
}

/* Places the Digimon's battle character on each screen above its sprite, sub
 * screen sprite 1 and main screen sprite 5, which follow the screens' scroll
 * (data_ov006_0229f530 and data_ov006_0229f534). */
void func_ov006_0229ca38(void) {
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

/* Has func_ov006_0229c7bc walk the cursor's Digimon in. */
void func_ov006_0229ca1c(void) {
    if (DIGIMON_GUIDE != NULL) {
        DIGIMON_GUIDE->actorState = 1;
    }
}

/* Has func_ov006_0229c7bc walk it out. */
void func_ov006_0229c9fc(void) {
    if (DIGIMON_GUIDE != NULL) {
        DIGIMON_GUIDE->actorState = 1001;
    }
}
