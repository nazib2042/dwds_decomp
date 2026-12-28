#include "menus/farm_stats/ability_pages.h"
#include "engine/bg/bg_layers.h"
#include "engine/bg/bg_screen.h"
#include "engine/data.h"
#include "engine/digimon/game_data.h"
#include "engine/input/touch.h"
#include "engine/libs.h"
#include "engine/palette/palette_fade.h"
#include "engine/sprite/sprite.h"
#include "engine/sprite/sprite_draw.h"
#include "engine/system/display.h"
#include "engine/system/setup.h"
#include "engine/system/system.h"
#include "engine/text/print_text.h"
#include "engine/text/text_banks.h"
#include "engine/text/text_object.h"
#include "engine/text/window_text.h"
#include "engine/ui/buttons.h"
#include "engine/window/window.h"
#include "engine/window/window_draw.h"
#include "menus/farm_stats/sections.h"
#include "menus/farm_stats/stats_open.h"
#include "menus/farm_stats/stats_screen.h"
#include "menus/widgets/menu_displays.h"
#include "menus/widgets/skill_displays.h"
#include "nitro/pad.h"

/* The callback of the section menu's buttons: opens its five sprites on a
 * spiral, moves the choice and its light, and closes them on the reverse. A or
 * a tap of the chosen button starts the chosen section. */
void handleSectionMenuButtons(s16 touched, s16 cursor, struct ButtonGroup *group) {
    s32 taskId;
    s32 changed;
    struct StatsScreen *screen;
    u8 *work;
    struct Sprite *sprite;
    s16 angle;
    u16 rank;

    screen  = findTask(STATS_SCREEN_TASK_ID);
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
            createNarrowTextWindow((u16) (screen->unk4C + 6), (struct TextWindow *) ((u8 *) screen->buffer + 0x28), 2, 0, 2,
                                   0);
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
            closeSectionMenu(screen);
            return;
        case 0xA:
            switch (touched) {
                case 0:
                    if (screen->unk4C != touched) {
                        playSound(0);
                        screen->unk4C = touched;
                        changed       = 1;
                    }
                    break;
                case 1:
                    if (screen->unk4C != touched) {
                        playSound(0);
                        screen->unk4C = touched;
                        changed       = 1;
                    }
                    break;
                case 2:
                    if (screen->unk4C != touched) {
                        playSound(0);
                        screen->unk4C = touched;
                        changed       = 1;
                    }
                    break;
                case 3:
                    if (screen->unk4C != touched) {
                        playSound(0);
                        screen->unk4C = touched;
                        changed       = 1;
                    }
                    break;
                case 4:
                    if (screen->unk4C != touched) {
                        playSound(0);
                        screen->unk4C = touched;
                        changed       = 1;
                    }
                    break;
            }
            if (changed == 1) {
                createNarrowTextWindow((u16) (screen->unk4C + 6), (struct TextWindow *) ((u8 *) screen->buffer + 0x28), 2, 0,
                                       2, 0);
                setMainSpriteAnim(1, 0, -1);
                setMainSpriteAnim(2, 6, -1);
                setMainSpriteAnim(3, 0xC, -1);
                setMainSpriteAnim(4, 9, -1);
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
                    case 2:
                        setMainSpriteAnim(3, 0xD, -1);
                        rank = group->work[2];
                        if (group->work[0] < rank) {
                            group->work[0]++;
                        }
                        if (group->work[1] < rank) {
                            group->work[1]++;
                        }
                        if (group->work[3] < rank) {
                            group->work[3]++;
                        }
                        if (group->work[4] < rank) {
                            group->work[4]++;
                        }
                        group->work[2] = 0;
                        break;
                    case 3:
                        setMainSpriteAnim(4, 0xA, -1);
                        rank = group->work[3];
                        if (group->work[0] < rank) {
                            group->work[0]++;
                        }
                        if (group->work[1] < rank) {
                            group->work[1]++;
                        }
                        if (group->work[2] < rank) {
                            group->work[2]++;
                        }
                        if (group->work[4] < rank) {
                            group->work[4]++;
                        }
                        group->work[3] = 0;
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
                    case 2:
                        playSound(1);
                        screen->state = 0xBC2;
                        break;
                    case 3:
                        playSound(1);
                        screen->state = 0xFAA;
                        break;
                }
            }
            return;
    }
}

/* Opens buttons for the Digimon's skills (which an id from 0x1B3 on
 * ends), the first lit. */
/* match depends on count being read uninitialised, as the original does: it
 * starts from the caller's r10 before the loop increments it. */
void openSkillButtons(struct StatsScreen *screen) {
    s32 i;
    s32 count;

    for (i = 0; i < 7; i++) {
        if (screen->digimon->skills[count] >= 0x1B3) {
            break;
        }
        count++;
    }
    screen->page    = 0;
    screen->buttons = createButtonGroup(0x30, screen->page, handleSkillButtons);
    for (i = 0; i < count; i++) {
        addRectButton(data_02128424[i * 4], data_02128424[i * 4 + 1], data_02128424[i * 4 + 2], data_02128424[i * 4 + 3], 0,
                      screen->buttons);
    }
    findTask(screen->buttons);
    shiftMainPalette((s16) (screen->page + MENU_TAB_COLORS), 1, TAB_LIGHT);
}

/* Closes the six buttons openSkillButtons opens (callback handleSkillButtons): dims
 * them back and ends their group. */
void closeSkillButtons(struct StatsScreen *screen) {
    shiftMainPalette(MENU_TAB_COLORS, MENU_TAB_COUNT, 0);
    if (screen->buttons == -1) {
        return;
    }
    closeButtonGroup(screen->buttons);
    screen->buttons = -1;
}

/* The callback of the six buttons openSkillButtons opens: a touch moves the page
 * and lights its color, and shows the skill, whose display the pad's 0x4
 * button or the rectangle at (160, 132) plays. */
void handleSkillButtons(s16 touched, s16 cursor, struct ButtonGroup *group) {
    s32 changed;
    struct StatsScreen *screen;
    struct SpeciesData *species;

    screen = findTask(STATS_SCREEN_TASK_ID);
    getTaskId(group);
    changed = 0;
    getTouchX();
    getTouchY();
    switch (touched) {
        case 0:
            if (screen->page != touched) {
                screen->page = touched;
                changed      = 1;
            }
            break;
        case 1:
            if (screen->page != touched) {
                screen->page = touched;
                changed      = 1;
            }
            break;
        case 2:
            if (screen->page != touched) {
                screen->page = touched;
                changed      = 1;
            }
            break;
        case 3:
            if (screen->page != touched) {
                screen->page = touched;
                changed      = 1;
            }
            break;
        case 4:
            if (screen->page != touched) {
                screen->page = touched;
                changed      = 1;
            }
            break;
        case 5:
            if (screen->page != touched) {
                screen->page = touched;
                changed      = 1;
            }
            break;
    }
    if (changed == 1) {
        shiftMainPalette(MENU_TAB_COLORS, MENU_TAB_COUNT, 0);
        shiftMainPalette((s16) (screen->page + MENU_TAB_COLORS), 1, TAB_LIGHT);
        switch (screen->page) {
            case 0:
                species = loadSpeciesData(screen->digimon->species);
                if (screen->digimon->level >= species->unk34) {
                    setAbilityDisplayItem(0, screen->digimon->skills[0]);
                } else {
                    setAbilityDisplayItem(0, 0xFFFF);
                }
                break;
            case 1:
                species = loadSpeciesData(screen->digimon->species);
                if (screen->digimon->level >= species->unk35[0]) {
                    setAbilityDisplayItem(0, screen->digimon->skills[1]);
                } else {
                    setAbilityDisplayItem(0, 0xFFFF);
                }
                break;
            case 2:
                species = loadSpeciesData(screen->digimon->species);
                if (screen->digimon->level >= species->unk35[1]) {
                    setAbilityDisplayItem(0, screen->digimon->skills[2]);
                } else {
                    setAbilityDisplayItem(0, 0xFFFF);
                }
                break;
            case 3:
                species = loadSpeciesData(screen->digimon->species);
                if (screen->digimon->level >= species->unk35[2]) {
                    setAbilityDisplayItem(0, screen->digimon->skills[3]);
                } else {
                    setAbilityDisplayItem(0, 0xFFFF);
                }
                break;
            case 4:
                setAbilityDisplayItem(0, screen->digimon->skills[4]);
                break;
            case 5:
                setAbilityDisplayItem(0, screen->digimon->skills[5]);
                break;
        }
    }
    if ((getPadPressed() & 0x4) != 0 || isTapInRect(0xA0, 0x84, 0x4C, 0x10) != 0) {
        toggleAbilityListDisplay(0, screen->digimon);
    }
}

/* Opens the ability pages on the first: a button group for the five page tabs,
 * with handleAbilityPageButtons for its callback, and the first tab lit. */
void openAbilityPages(struct StatsScreen *screen) {
    s32 i;

    screen->page    = 0;
    screen->buttons = createButtonGroup(0x30, screen->page, handleAbilityPageButtons);
    for (i = 0; i < ABILITY_PAGE_COUNT; i++) {
        addRectButton(data_021283d4[i * 4], data_021283d4[i * 4 + 1], data_021283d4[i * 4 + 2], data_021283d4[i * 4 + 3], 0,
                      screen->buttons);
    }
    findTask(screen->buttons);
    shiftMainPalette((s16) (screen->page + ABILITY_TAB_COLORS), 1, TAB_LIGHT);
}

/* Closes the ability pages: dims their tabs back and ends their group. */
void closeAbilityPages(struct StatsScreen *screen) {
    shiftMainPalette(ABILITY_TAB_COLORS, ABILITY_PAGE_COUNT, 0);
    if (screen->buttons == -1) {
        return;
    }
    closeButtonGroup(screen->buttons);
    screen->buttons = -1;
}

/* The ability pages' button group callback: a touched tab turns to its page,
 * which shows one of the Digimon's four abilities (with its unk2C) or, on the
 * last, its species' (unk28). B or the Back button at (16, 168) closes them. */
void handleAbilityPageButtons(s16 touched, s16 cursor, struct ButtonGroup *group) {
    struct StatsScreen *screen;
    s32 changed;
    struct Digimon *digimon;
    struct SpeciesData *species;

    screen = findTask(STATS_SCREEN_TASK_ID);
    getTaskId(group);
    changed = 0;
    getTouchX();
    getTouchY();
    if (touched != -1 && screen->page != touched) {
        screen->page = touched;
        changed      = 1;
    }
    if (changed == 1) {
        shiftMainPalette(ABILITY_TAB_COLORS, ABILITY_PAGE_COUNT, 0);
        shiftMainPalette((s16) (screen->page + ABILITY_TAB_COLORS), 1, TAB_LIGHT);
        switch (screen->page) {
            case 0:
                digimon = screen->digimon;
                setMoveDisplayMoveAndSpecies(0, digimon->abilities[0], digimon->unk2C[0]);
                break;
            case 1:
                digimon = screen->digimon;
                setMoveDisplayMoveAndSpecies(0, digimon->abilities[1], digimon->unk2C[1]);
                break;
            case 2:
                digimon = screen->digimon;
                setMoveDisplayMoveAndSpecies(0, digimon->abilities[2], digimon->unk2C[2]);
                break;
            case 3:
                digimon = screen->digimon;
                setMoveDisplayMoveAndSpecies(0, digimon->abilities[3], digimon->unk2C[3]);
                break;
            case 4:
                species = loadSpeciesData(screen->digimon->species);
                setMoveDisplayMoveAndSpecies(0, species->unk28, -1);
                break;
        }
    }
    if (!(getPadPressed() & PAD_BUTTON_B) && isTapInRect(16, 168, 48, 16) == 0) {
        return;
    }
    closeAbilityPages(screen);
    screen->state = STATS_STATE_ABILITIES_CLOSED;
}

/* Clears the ability display's area of a window and, for a valid ability,
 * draws its name as text at x, y on the window's background, using tiles as
 * its tile base. */
void drawAbilityNameInWindow(s32 ability, u8 window, s16 x, s16 y, u16 tiles, u16 bg, u16 flags) {
    struct TextWindow text;
    void *name;

    memset(&text, -1, sizeof(text));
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
    if (name != NULL) {
        setTextFlag80();
        text.unk4   = bg;
        text.unkA   = tiles + 1;
        text.font   = 2;
        text.width  = 8;
        text.height = 2;
        text.unk1C  = allocVramTransferData(0x200);
        text.unk20  = allocVramTransferData(0x20);
        text.flags  = flags;
        initTextCanvas(&text);
        printTextToCanvas(&text, name, 0, 0x270F);
        drawWindowPictureBg2(&text, x, y, window);
        clearTextFlag80();
    }
    if (text.width == 0 || text.height == 0) {
        return;
    }
    freeWindowImage(&text);
    CLEAR(&text, sizeof(text));
}
