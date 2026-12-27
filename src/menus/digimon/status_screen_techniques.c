#include "menus/digimon/status_screen_techniques.h"
#include "battle/battle_mode/battle_bg.h"
#include "battle/characters/chr.h"
#include "engine/bg/bg_layers.h"
#include "engine/bg/bg_screen.h"
#include "engine/data.h"
#include "engine/digimon/digimon_records.h"
#include "engine/digimon/game_data.h"
#include "engine/input/touch.h"
#include "engine/libs.h"
#include "engine/palette/palette_fade.h"
#include "engine/sprite/sprite.h"
#include "engine/sprite/sprite_create.h"
#include "engine/system/setup.h"
#include "engine/system/system.h"
#include "engine/text/text_object.h"
#include "engine/ui/buttons.h"
#include "engine/window/window.h"
#include "menus/digimon/data.h"
#include "menus/digimon/digimon_menu_icons.h"
#include "menus/digimon/digimon_menu_open.h"
#include "menus/digimon/digimon_menu_pages.h"
#include "menus/digimon/digimon_menu_status.h"
#include "menus/digimon/status_screen_open.h"
#include "menus/digimon/status_screen_pages.h"
#include "menus/widgets/menu_displays.h"
#include "menus/widgets/skill_displays.h"
#include "menus/widgets/window_anim.h"
#include "nitro/pad.h"

/* The callback of the status screen's technique buttons: opens them on a
 * circle, then handles the technique picked, and closes them on the reverse. */
void func_ov006_0228b8bc(s16 button, s16 cursor, struct ButtonGroup *group) {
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
            func_0205b62c((u16) (screen->unk4C + 6), &screen->work->text[1], 2, 0, 2, 0);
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
            func_ov006_0228c308(screen);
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
                func_0205b62c((u16) (screen->unk4C + 6), &screen->work->text[1], 2, 0, 2, 0);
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
                /* match depends on func_0203e878 being called without
                 * sprite_draw.h's u8 prototype, whose truncation would add a mask. */
                func_0203e878(1, (u16) (group->work[0] + 0x40));
                func_0203e878(2, (u16) (group->work[1] + 0x40));
                func_0203e878(3, (u16) (group->work[2] + 0x40));
                func_0203e878(4, (u16) (group->work[3] + 0x40));
                func_0203e878(5, (u16) (group->work[4] + 0x40));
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

    func_020a29c4(screen->species, &screen->work->digimon);
    for (count = 0; count < 7; count++) {
        if (screen->work->digimon.skills[count] == 0xFFFF) {
            break;
        }
    }
    screen->cursor  = 0;
    screen->buttons = createButtonGroup(0x30, screen->cursor, func_ov006_0228b468);
    for (i = 0; i < count; i++) {
        addRectButton(data_ov006_0229f210[i * 4], data_ov006_0229f210[i * 4 + 1], data_ov006_0229f210[i * 4 + 2],
                      data_ov006_0229f210[i * 4 + 3], 0, screen->buttons);
    }
    findTask(screen->buttons);
    func_020846bc((s16) (screen->cursor + 0x31), 1, 8);
}

/* Closes the buttons of openStatusTechniqueButtons and gives the six colors back. */
void closeStatusTechniqueButtons(struct StatusScreen *screen) {
    func_020846bc(0x31, 6, 0);
    if (screen->buttons == -1) {
        return;
    }
    closeButtonGroup(screen->buttons);
    screen->buttons = -1;
}

/* The callback of the status screen's technique buttons: a touch moves the
 * cursor and lights its color, and shows the technique's details, X or the
 * rectangle at (160, 132) plays it. */
void func_ov006_0228b468(s16 button, s16 cursor, struct ButtonGroup *group) {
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
        func_020846bc(0x31, 6, 0);
        func_020846bc((s16) (screen->cursor + 0x31), 1, 8);
        switch (screen->cursor) {
            case 0:
                func_020a29c4(screen->species, &screen->work->digimon);
                species = loadSpeciesData(screen->work->digimon.species);
                if (screen->work->digimon.level >= species->unk34) {
                    func_02056788(0, screen->work->digimon.skills[0]);
                } else {
                    func_02056788(0, 0xFFFF);
                }
                break;
            case 1:
                func_020a29c4(screen->species, &screen->work->digimon);
                species = loadSpeciesData(screen->work->digimon.species);
                if (screen->work->digimon.level >= species->unk35[0]) {
                    func_02056788(0, screen->work->digimon.skills[1]);
                } else {
                    func_02056788(0, 0xFFFF);
                }
                break;
            case 2:
                func_020a29c4(screen->species, &screen->work->digimon);
                species = loadSpeciesData(screen->work->digimon.species);
                if (screen->work->digimon.level >= species->unk35[1]) {
                    func_02056788(0, screen->work->digimon.skills[2]);
                } else {
                    func_02056788(0, 0xFFFF);
                }
                break;
            case 3:
                func_020a29c4(screen->species, &screen->work->digimon);
                species = loadSpeciesData(screen->work->digimon.species);
                if (screen->work->digimon.level >= species->unk35[2]) {
                    func_02056788(0, screen->work->digimon.skills[3]);
                } else {
                    func_02056788(0, 0xFFFF);
                }
                break;
            case 4:
                func_020a29c4(screen->species, &screen->work->digimon);
                func_02056788(0, screen->work->digimon.skills[4]);
                break;
            case 5:
                func_020a29c4(screen->species, &screen->work->digimon);
                func_02056788(0, screen->work->digimon.skills[5]);
                break;
        }
    }
    if ((getPadPressed() & 0x4) != 0 || func_020419c0(0xA0, 0x84, 0x4C, 0x10) != 0) {
        func_020a29c4(screen->species, &screen->work->digimon);
        screen->work->digimon.expCurve = 0xFF;
        screen->work->digimon.unk1D    = 0xFF;
        func_02054808(0, &screen->work->digimon);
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

/* Leaves the Digimon menu: frees its displays, its characters, its text
 * windows, its sprites, backgrounds and fonts, closes its windows and unloads
 * their frames. */
void func_ov006_0228b218(struct DigimonMenu *menu) {
    s32 i;

    func_ov006_02287e54();
    func_ov006_02287d5c();
    func_ov006_02287ca4();
    func_ov006_022873d0(menu);
    func_ov006_02286688(menu);
    func_ov002_0224b800();
    removeAllMainBattleChrs();
    removeAllSubBattleChrs();
    endBattleChrs();
    if (menu->work->helpText.width != 0 && menu->work->helpText.height != 0) {
        freeWindowImage(&menu->work->helpText);
        func_02030f18(&menu->work->helpText, 0, sizeof(struct TextWindow));
    }
    if (menu->work->choiceText.width != 0 && menu->work->choiceText.height != 0) {
        freeWindowImage(&menu->work->choiceText);
        func_02030f18(&menu->work->choiceText, 0, sizeof(struct TextWindow));
    }
    for (i = 0; i < 6; i++) {
        if (*(s16 *) (menu->work->unk234 + i * 0x28 + 0x12) != 0 && *(s16 *) (menu->work->unk234 + i * 0x28 + 0x14) != 0) {
            freeWindowImage(menu->work->unk234 + i * 0x28);
            func_02030f18(menu->work->unk234 + i * 0x28, 0, sizeof(struct TextWindow));
        }
    }
    freeMainSprites();
    freeSubSprites();
    freeDigimonMenuBgs(menu);
    func_ov006_02288020();
    unloadDigimonMenuFonts();
    if (menu->windows[0] != 0xFF) {
        closeWindow(menu->windows[0]);
        menu->windows[0] = 0xFF;
    }
    if (menu->windows[1] != 0xFF) {
        closeWindow(menu->windows[1]);
        menu->windows[1] = 0xFF;
    }
    if (menu->windows[2] != 0xFF) {
        closeWindow(menu->windows[2]);
        menu->windows[2] = 0xFF;
    }
    if (menu->windows[3] != 0xFF) {
        closeWindow(menu->windows[3]);
        menu->windows[3] = 0xFF;
    }
    if (menu->windows[4] != 0xFF) {
        closeWindow(menu->windows[4]);
        menu->windows[4] = 0xFF;
    }
    if (menu->windows[5] != 0xFF) {
        closeWindow(menu->windows[5]);
        menu->windows[5] = 0xFF;
    }
    if (menu->windows[6] != 0xFF) {
        closeWindow(menu->windows[6]);
        menu->windows[6] = 0xFF;
    }
    unloadMainWindowFrame();
    unloadSubWindowFrame();
}

/* Whether the Digimon menu has closed: its task clears DIGIMON_MENU
 * when it ends. */
u8 isDigimonMenuClosed(void) {
    return DIGIMON_MENU == NULL;
}
