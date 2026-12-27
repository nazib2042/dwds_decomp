#include "menus/digimon/technique_rows.h"
#include "engine/bg/bg_layers.h"
#include "engine/bg/bg_screen.h"
#include "engine/data.h"
#include "engine/input/touch.h"
#include "engine/palette/palette_fade.h"
#include "engine/sprite/sprite.h"
#include "engine/system/setup.h"
#include "engine/system/system.h"
#include "engine/ui/buttons.h"
#include "menus/digimon/data.h"
#include "menus/digimon/digimon_menu_icons.h"
#include "menus/digimon/digimon_menu_open.h"
#include "menus/digimon/equip_rows.h"
#include "menus/widgets/menu_displays.h"
#include "nitro/pad.h"

/* The work of the unk5C buttons (func_ov006_022859a4). */
struct Ov006Unk5CWork {
    /* 0x0 */ u8 state;
    /* 0x1 */ u8 palettes[5];
    /* 0x6 */ u8 angle;
    /* 0x7 */ u8 radius;
    /* 0x8 */ u8 unk8[4];
    /* 0xC */ u8 changed;
};

/* The callback of the unk5C buttons and their five sprites: opens them on a
 * spiral, then handles the selected one, and closes them on the reverse. */
void func_ov006_022859a4(s16 button, s16 cursor, struct ButtonGroup *group) {
    struct Ov006Unk5CWork *work;
    struct DigimonMenu *menu;
    struct Sprite *sprite;
    s32 taskId;
    s32 i;
    s16 angle;
    s32 rank;

    menu   = findTask(DIGIMON_MENU_TASK_ID);
    taskId = getTaskId(group);
    work   = (struct Ov006Unk5CWork *) group->work;
    getTouchX();
    getTouchY();
    switch (work->state) {
        case 0:
            work->angle  = 0x22;
            work->radius = 0xFF;
            work->state++;
            return;
        case 1:
            for (i = 0; i < 5; i++) {
                clearMainSpriteFlags(menu->work->unk340[i], 0x10);
            }
            if ((s16) (work->angle + 4) >= 0xFF) {
                work->angle = 0xFF;
                work->state++;
            } else {
                work->angle += 4;
            }
            work->radius -= 4;
            if (work->radius <= 0x22) {
                work->radius = 0x22;
            }
            angle = work->angle - 0x40;
            if (angle < 0) {
                angle += 0xFF;
            }
            angle %= 0x100;
            sprite    = getMainSprite(menu->work->unk340[0]);
            sprite->x = (COSINE_TABLE[angle] * work->radius) / 256 + 0xC4;
            sprite->y = (SINE_TABLE[angle] * work->radius) / 256 + 0x3C;
            angle += 0x33;
            if (angle < 0) {
                angle += 0xFF;
            }
            angle %= 0x100;
            sprite    = getMainSprite(menu->work->unk340[1]);
            sprite->x = (COSINE_TABLE[angle] * work->radius) / 256 + 0xC4;
            sprite->y = (SINE_TABLE[angle] * work->radius) / 256 + 0x3C;
            angle += 0x33;
            if (angle < 0) {
                angle += 0xFF;
            }
            angle %= 0x100;
            sprite    = getMainSprite(menu->work->unk340[2]);
            sprite->x = (COSINE_TABLE[angle] * work->radius) / 256 + 0xC4;
            sprite->y = (SINE_TABLE[angle] * work->radius) / 256 + 0x3C;
            angle += 0x33;
            if (angle < 0) {
                angle += 0xFF;
            }
            angle %= 0x100;
            sprite    = getMainSprite(menu->work->unk340[3]);
            sprite->x = (COSINE_TABLE[angle] * work->radius) / 256 + 0xC4;
            sprite->y = (SINE_TABLE[angle] * work->radius) / 256 + 0x3C;
            angle += 0x33;
            if (angle < 0) {
                angle += 0xFF;
            }
            angle %= 0x100;
            sprite    = getMainSprite(menu->work->unk340[4]);
            sprite->x = (COSINE_TABLE[angle] * work->radius) / 256 + 0xC4;
            sprite->y = (SINE_TABLE[angle] * work->radius) / 256 + 0x3C;
            return;
        case 2:
            switch (menu->unk2C->cursor) {
                case 0:
                    setMainSpriteAnim(menu->work->unk340[0], 1, -1);
                    break;
                case 1:
                    setMainSpriteAnim(menu->work->unk340[1], 7, -1);
                    break;
                case 2:
                    setMainSpriteAnim(menu->work->unk340[2], 13, -1);
                    break;
                case 3:
                    setMainSpriteAnim(menu->work->unk340[3], 10, -1);
                    break;
                case 4:
                    setMainSpriteAnim(menu->work->unk340[4], 4, -1);
                    break;
            }
            func_0205b62c((u16) (menu->unk2C->cursor + 6), &menu->work->choiceText, 2, 0, 2, 0);
            setButtonGroupCursor(menu->unk2C->cursor, menu->unk5C);
            work->state = 0xA;
            return;
        case 0x14:
            work->angle  = 0xFF;
            work->radius = 0x22;
            work->state++;
            return;
        case 0x15:
            work->angle -= 8;
            if (work->angle <= 0x22) {
                work->angle = 0x22;
                work->state++;
            }
            if ((s16) (work->radius + 8) >= 0xFF) {
                work->radius = 0xFF;
            } else {
                work->radius += 8;
            }
            angle = work->angle - 0x40;
            if (angle < 0) {
                angle += 0xFF;
            }
            angle %= 0x100;
            sprite    = getMainSprite(menu->work->unk340[0]);
            sprite->x = (COSINE_TABLE[angle] * work->radius) / 256 + 0xC4;
            sprite->y = (SINE_TABLE[angle] * work->radius) / 256 + 0x3C;
            angle += 0x33;
            if (angle < 0) {
                angle += 0xFF;
            }
            angle %= 0x100;
            sprite    = getMainSprite(menu->work->unk340[1]);
            sprite->x = (COSINE_TABLE[angle] * work->radius) / 256 + 0xC4;
            sprite->y = (SINE_TABLE[angle] * work->radius) / 256 + 0x3C;
            angle += 0x33;
            if (angle < 0) {
                angle += 0xFF;
            }
            angle %= 0x100;
            sprite    = getMainSprite(menu->work->unk340[2]);
            sprite->x = (COSINE_TABLE[angle] * work->radius) / 256 + 0xC4;
            sprite->y = (SINE_TABLE[angle] * work->radius) / 256 + 0x3C;
            angle += 0x33;
            if (angle < 0) {
                angle += 0xFF;
            }
            angle %= 0x100;
            sprite    = getMainSprite(menu->work->unk340[3]);
            sprite->x = (COSINE_TABLE[angle] * work->radius) / 256 + 0xC4;
            sprite->y = (SINE_TABLE[angle] * work->radius) / 256 + 0x3C;
            angle += 0x33;
            if (angle < 0) {
                angle += 0xFF;
            }
            angle %= 0x100;
            sprite    = getMainSprite(menu->work->unk340[4]);
            sprite->x = (COSINE_TABLE[angle] * work->radius) / 256 + 0xC4;
            sprite->y = (SINE_TABLE[angle] * work->radius) / 256 + 0x3C;
            return;
        case 0x16:
            func_ov006_02286688(menu);
            return;
        case 0xA:
            switch (button) {
                case 0:
                    if (menu->unk2C->cursor != button) {
                        playSound(0);
                        menu->unk2C->cursor = button;
                        work->changed       = 1;
                    }
                    break;
                case 1:
                    if (menu->unk2C->cursor != button) {
                        playSound(0);
                        menu->unk2C->cursor = button;
                        work->changed       = 1;
                    }
                    break;
                case 2:
                    if (menu->unk2C->cursor != button) {
                        playSound(0);
                        menu->unk2C->cursor = button;
                        work->changed       = 1;
                    }
                    break;
                case 3:
                    if (menu->unk2C->cursor != button) {
                        playSound(0);
                        menu->unk2C->cursor = button;
                        work->changed       = 1;
                    }
                    break;
                case 4:
                    if (menu->unk2C->cursor != button) {
                        playSound(0);
                        menu->unk2C->cursor = button;
                        work->changed       = 1;
                    }
                    break;
            }
            if (work->changed == 1) {
                work->changed = 0;
                func_0205b62c((u16) (menu->unk2C->cursor + 6), &menu->work->choiceText, 2, 0, 2, 0);
                setMainSpriteAnim(menu->work->unk340[0], 0, -1);
                setMainSpriteAnim(menu->work->unk340[1], 6, -1);
                setMainSpriteAnim(menu->work->unk340[2], 0xC, -1);
                setMainSpriteAnim(menu->work->unk340[3], 9, -1);
                setMainSpriteAnim(menu->work->unk340[4], 3, -1);
                switch (menu->unk2C->cursor) {
                    case 0:
                        setMainSpriteAnim(menu->work->unk340[0], 1, -1);
                        rank = work->palettes[0];
                        if (work->palettes[1] < rank) {
                            work->palettes[1]++;
                        }
                        if (work->palettes[2] < rank) {
                            work->palettes[2]++;
                        }
                        if (work->palettes[3] < rank) {
                            work->palettes[3]++;
                        }
                        if (work->palettes[4] < rank) {
                            work->palettes[4]++;
                        }
                        work->palettes[0] = 0;
                        break;
                    case 1:
                        setMainSpriteAnim(menu->work->unk340[1], 7, -1);
                        rank = work->palettes[1];
                        if (work->palettes[0] < rank) {
                            work->palettes[0]++;
                        }
                        if (work->palettes[2] < rank) {
                            work->palettes[2]++;
                        }
                        if (work->palettes[3] < rank) {
                            work->palettes[3]++;
                        }
                        if (work->palettes[4] < rank) {
                            work->palettes[4]++;
                        }
                        work->palettes[1] = 0;
                        break;
                    case 2:
                        setMainSpriteAnim(menu->work->unk340[2], 13, -1);
                        rank = work->palettes[2];
                        if (work->palettes[0] < rank) {
                            work->palettes[0]++;
                        }
                        if (work->palettes[1] < rank) {
                            work->palettes[1]++;
                        }
                        if (work->palettes[3] < rank) {
                            work->palettes[3]++;
                        }
                        if (work->palettes[4] < rank) {
                            work->palettes[4]++;
                        }
                        work->palettes[2] = 0;
                        break;
                    case 3:
                        setMainSpriteAnim(menu->work->unk340[3], 10, -1);
                        rank = work->palettes[3];
                        if (work->palettes[0] < rank) {
                            work->palettes[0]++;
                        }
                        if (work->palettes[1] < rank) {
                            work->palettes[1]++;
                        }
                        if (work->palettes[2] < rank) {
                            work->palettes[2]++;
                        }
                        if (work->palettes[4] < rank) {
                            work->palettes[4]++;
                        }
                        work->palettes[3] = 0;
                        break;
                    case 4:
                        setMainSpriteAnim(menu->work->unk340[4], 4, -1);
                        rank = work->palettes[4];
                        if (work->palettes[0] < rank) {
                            work->palettes[0]++;
                        }
                        if (work->palettes[1] < rank) {
                            work->palettes[1]++;
                        }
                        if (work->palettes[2] < rank) {
                            work->palettes[2]++;
                        }
                        if (work->palettes[3] < rank) {
                            work->palettes[3]++;
                        }
                        work->palettes[4] = 0;
                        break;
                }
                /* match depends on func_0203e878 being called without sprite_draw.h's u8
                 * prototype, whose truncation would add a mask. */
                func_0203e878(menu->work->unk340[0], (u16) (work->palettes[0] + 0x40));
                func_0203e878(menu->work->unk340[1], (u16) (work->palettes[1] + 0x40));
                func_0203e878(menu->work->unk340[2], (u16) (work->palettes[2] + 0x40));
                func_0203e878(menu->work->unk340[3], (u16) (work->palettes[3] + 0x40));
                func_0203e878(menu->work->unk340[4], (u16) (work->palettes[4] + 0x40));
            }
            if (((getPadPressed() & PAD_BUTTON_A) != 0 && getTouchHeld() == 0) || takeButtonGroupTap(taskId) != 0) {
                playSound(1);
                menu->state = 0x456;
                return;
            }
            if ((getPadPressed() & PAD_BUTTON_B) != 0 || func_020419c0(0x10, 0xA8, 0x30, 0x10) != 0) {
                playSound(3);
                menu->state = 0x2396;
            }
            return;
    }
}

/* Makes the touch buttons of the techniques' rows, one for each of the
 * Digimon's skills (which an id from SKILL_COUNT on ends), with the
 * cursor on the first, and lights the row of the cursor. */
void openTechniqueRows(struct DigimonMenu *menu) {
    s32 i;
    s32 count;
    struct Digimon *digimon;

    digimon = menu->work->digimon;
    for (i = 0, count = 0; i < 7; i++, count++) {
        if (digimon->skills[count] >= SKILL_COUNT) {
            break;
        }
    }
    menu->techniques->cursor = 0;
    menu->rowButtons         = createButtonGroup(0x30, menu->techniques->cursor, func_ov006_02285424);
    for (i = 0; i < count; i++) {
        addRectButton(data_ov006_0229f178[i * 4], data_ov006_0229f178[i * 4 + 1], data_ov006_0229f178[i * 4 + 2],
                      data_ov006_0229f178[i * 4 + 3], 0, menu->rowButtons);
    }
    findTask(menu->rowButtons);
    func_020846bc((s16) (menu->techniques->cursor + 0x31), 1, 8);
}

/* Removes the buttons of the techniques' rows and their light. */
void closeTechniqueRows(struct DigimonMenu *menu) {
    func_020846bc(0x31, 6, 0);
    if (menu->rowButtons != -1) {
        closeButtonGroup(menu->rowButtons);
        menu->rowButtons = -1;
    }
}
