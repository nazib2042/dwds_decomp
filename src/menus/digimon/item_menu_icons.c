#include "menus/digimon/item_menu_icons.h"
#include "battle/battle_state.h"
#include "battle/characters/chr_system.h"
#include "battle/characters/fade_sprite_slot.h"
#include "battle/characters/move_script.h"
#include "engine/bg/bg_layers.h"
#include "engine/data.h"
#include "engine/digimon/game_data.h"
#include "engine/gfx/gfx_files.h"
#include "engine/input/touch.h"
#include "engine/libs.h"
#include "engine/palette/palette_fade.h"
#include "engine/sprite/sprite.h"
#include "engine/system/display.h"
#include "engine/system/system.h"
#include "engine/text/text_banks.h"
#include "engine/ui/buttons.h"
#include "items/inventory_queries.h"
#include "menus/digimon/data.h"
#include "menus/digimon/item_menu_open.h"
#include "menus/widgets/icon_display.h"
#include "menus/widgets/item_menu_panel.h"
#include "menus/widgets/menu_displays.h"
#include "menus/widgets/unit_panel_slots.h"
#include "nitro/g2.h"
#include "nitro/g2d.h"
#include "nitro/pad.h"

/* The bits at 0x14 of an item record (func_020a1410) that pick its icons. */
struct ItemRecord {
    /* 0x00 */ u8 unk0[0xC];
    /* 0x0C */ u16 unkC;
    /* 0x0E */ u8 unkE[6];
    /* 0x14 */ u32 unk14_0 : 24;
    u32 flag0 : 1;
    u32 flag1 : 1;
    u32 flag2 : 1;
    u32 flag3 : 1;
    u32 flag4 : 1;
    u32 unk14_1 : 3;
};

/* The work of the item icons' button group (func_ov006_0227d820). */
struct ItemPopupWork {
    /* 0x0 */ struct ItemRecord *item;
    /* 0x4 */ struct ItemSlot *slot;
    /* 0x8 */ u8 flags;
    /* 0x9 */ u8 step;
    /* 0xA */ s16 unkA;
    /* 0xC */ u8 unkC; /* on use: 0 closes the details, else restores the back button */
};

/* The item icons' callback: moves the cursor over the eight icon buttons,
 * then, on A or a tap, applies the item to the shown Digimon when any can
 * take it and waits for the move script to finish. */
void func_ov006_0227d820(s16 button, s16 cursor, struct ButtonGroup *group) {
    s32 changed;
    s32 taskId;
    s32 count;
    s32 i;
    s32 used[3];
    struct ItemPopupWork *work;
    struct ItemMenu *menu;
    struct Digimon *digimon;
    u16 *text;

    menu    = ITEM_MENU;
    changed = 0;
    setUnitPanelValue(0, 1);
    setUnitPanelValue(1, 1);
    setUnitPanelValue(2, 1);
    setUnitPanelValue(3, 1);
    setUnitPanelValue(4, 1);
    setUnitPanelValue(5, 1);
    taskId = getTaskId(group);
    work   = (struct ItemPopupWork *) group->work;
    getTouchX();
    getTouchY();
    switch (work->step) {
        case 0:
            switch (button) {
                case 0:
                    if (menu->unk38->cursor != button) {
                        work->flags = (work->item->flag4 << 4) | (work->item->flag3 << 3) | (work->item->flag2 << 2) |
                                      (work->item->flag1 << 1) | work->item->flag0;
                        for (count = 0; count < 2; count++) {
                            if ((work->flags & 0x10) != 0) {
                                break;
                            }
                            work->flags <<= 1;
                        }
                        if (count == 2) {
                            menu->unk38->prevCursor = menu->unk38->cursor;
                            menu->unk38->cursor     = button;
                        } else if (count == 1) {
                            setButtonGroupCursor(1, taskId);
                            menu->unk38->prevCursor = menu->unk38->cursor;
                            menu->unk38->cursor     = 1;
                        } else {
                            setButtonGroupCursor(2, taskId);
                            menu->unk38->prevCursor = menu->unk38->cursor;
                            menu->unk38->cursor     = 2;
                        }
                        changed = 1;
                    }
                    break;
                case 1:
                    if (menu->unk38->cursor != button) {
                        work->flags = (work->item->flag4 << 4) | (work->item->flag3 << 3) | (work->item->flag2 << 2) |
                                      (work->item->flag1 << 1) | work->item->flag0;
                        count = 0;
                        if ((work->flags & 0x10) == 0) {
                            work->flags <<= 1;
                            count++;
                        }
                        if (count == 1) {
                            menu->unk38->prevCursor = menu->unk38->cursor;
                            menu->unk38->cursor     = button;
                        } else {
                            setButtonGroupCursor(2, taskId);
                            menu->unk38->prevCursor = menu->unk38->cursor;
                            menu->unk38->cursor     = 2;
                        }
                        changed = 1;
                    }
                    break;
                case 2:
                    if (menu->unk38->cursor != button) {
                        work->flags = (work->item->flag4 << 4) | (work->item->flag3 << 3) | (work->item->flag2 << 2) |
                                      (work->item->flag1 << 1) | work->item->flag0;
                        menu->unk38->prevCursor = menu->unk38->cursor;
                        menu->unk38->cursor     = button;
                        changed                 = 1;
                    }
                    break;
                case 3:
                    if (menu->unk38->cursor != button) {
                        work->flags = (work->item->flag4 << 4) | (work->item->flag3 << 3) | (work->item->flag2 << 2) |
                                      (work->item->flag1 << 1) | work->item->flag0;
                        count = 0;
                        if ((work->flags & 1) == 0) {
                            work->flags >>= 1;
                            count++;
                        }
                        if (count == 1) {
                            menu->unk38->prevCursor = menu->unk38->cursor;
                            menu->unk38->cursor     = button;
                        } else {
                            setButtonGroupCursor(2, taskId);
                            menu->unk38->prevCursor = menu->unk38->cursor;
                            menu->unk38->cursor     = 2;
                        }
                        changed = 1;
                    }
                    break;
                case 4:
                    if (menu->unk38->cursor != button) {
                        work->flags = (work->item->flag4 << 4) | (work->item->flag3 << 3) | (work->item->flag2 << 2) |
                                      (work->item->flag1 << 1) | work->item->flag0;
                        for (count = 0; count < 2; count++) {
                            if ((work->flags & 1) != 0) {
                                break;
                            }
                            work->flags >>= 1;
                        }
                        if (count == 2) {
                            menu->unk38->prevCursor = menu->unk38->cursor;
                            menu->unk38->cursor     = button;
                        } else if (count == 1) {
                            setButtonGroupCursor(3, taskId);
                            menu->unk38->prevCursor = menu->unk38->cursor;
                            menu->unk38->cursor     = 3;
                        } else {
                            setButtonGroupCursor(2, taskId);
                            menu->unk38->prevCursor = menu->unk38->cursor;
                            menu->unk38->cursor     = 2;
                        }
                        changed = 1;
                    }
                    break;
                case 5:
                    if (menu->unk38->cursor != button) {
                        work->flags = (work->item->flag4 << 4) | (work->item->flag3 << 3) | (work->item->flag2 << 2) |
                                      (work->item->flag1 << 1) | work->item->flag0;
                        count = 0;
                        if ((work->flags & 8) == 0) {
                            work->flags <<= 1;
                            count++;
                        }
                        if (count == 1) {
                            menu->unk38->prevCursor = menu->unk38->cursor;
                            menu->unk38->cursor     = button;
                        } else {
                            setButtonGroupCursor(6, taskId);
                            menu->unk38->prevCursor = menu->unk38->cursor;
                            menu->unk38->cursor     = 6;
                        }
                        changed = 1;
                    }
                    break;
                case 6:
                    if (menu->unk38->cursor != button) {
                        work->flags = (work->item->flag4 << 4) | (work->item->flag3 << 3) | (work->item->flag2 << 2) |
                                      (work->item->flag1 << 1) | work->item->flag0;
                        menu->unk38->prevCursor = menu->unk38->cursor;
                        menu->unk38->cursor     = button;
                        changed                 = 1;
                    }
                    break;
                case 7:
                    if (menu->unk38->cursor != button) {
                        work->flags = (work->item->flag4 << 4) | (work->item->flag3 << 3) | (work->item->flag2 << 2) |
                                      (work->item->flag1 << 1) | work->item->flag0;
                        count = 0;
                        if ((work->flags & 2) == 0) {
                            work->flags >>= 1;
                            count++;
                        }
                        if (count == 1) {
                            menu->unk38->prevCursor = menu->unk38->cursor;
                            menu->unk38->cursor     = button;
                        } else {
                            setButtonGroupCursor(6, taskId);
                            menu->unk38->prevCursor = menu->unk38->cursor;
                            menu->unk38->cursor     = 6;
                        }
                        changed = 1;
                    }
                    break;
            }
            if (changed == 1) {
                G2_SetBlendAlpha(1, 0x1E, 0xA, 0xC);
                if (menu->unk38->cursor < 5) {
                    func_ov006_0227d600(0, 0, 0, 0, 0, 1);
                    func_ov006_0227d600(work->flags & 0x10, work->flags & 0x8, work->flags & 0x4, work->flags & 0x2,
                                        work->flags & 0x1, 0);
                    func_0204c818(menu->graphics->panels, work->flags, 0);
                    func_0204e710(0, getDigimon(menu->graphics->panels[0]));
                    func_0204e710(1, getDigimon(menu->graphics->panels[1]));
                    func_0204e710(2, getDigimon(menu->graphics->panels[2]));
                } else {
                    func_ov006_0227d600(0, 0, 0, 0, 0, 0);
                    func_ov006_0227d600(work->flags & 0x10, work->flags & 0x8, work->flags & 0x4, work->flags & 0x2,
                                        work->flags & 0x1, 1);
                    func_0204c818(menu->graphics->panels, work->flags, 1);
                    func_0204e710(0, getDigimon(menu->graphics->panels[0]));
                    func_0204e710(1, getDigimon(menu->graphics->panels[1]));
                    func_0204e710(2, getDigimon(menu->graphics->panels[2]));
                }
                setMainSpriteAnim(menu->popupSprite, menu->unk38->cursor, -1);
            }
            if (!(getPadPressed() & PAD_BUTTON_A) && takeButtonGroupTap(taskId) == 0) {
                return;
            }
            if (work->slot->count <= 0) {
                return;
            }
            if (menu->unk38->cursor < 5) {
                func_0204c818(menu->graphics->panels, work->flags, 0);
                for (i = 0; i < 3; i++) {
                    used[i]               = 0;
                    menu->graphics->hp[i] = -1;
                    menu->graphics->mp[i] = -1;
                    if (menu->graphics->panels[i] != 0) {
                        digimon               = getDigimon(menu->graphics->panels[i]);
                        menu->graphics->hp[i] = (s16) digimon->hp;
                        menu->graphics->mp[i] = digimon->mp;
                        used[i]               = func_020809fc(menu->itemId, digimon);
                    }
                }
            } else {
                func_0204c818(menu->graphics->panels, work->flags, 1);
                for (i = 0; i < 3; i++) {
                    used[i]               = 0;
                    menu->graphics->hp[i] = -1;
                    menu->graphics->mp[i] = -1;
                    if (menu->graphics->panels[i] != 0) {
                        digimon               = getDigimon(menu->graphics->panels[i]);
                        menu->graphics->hp[i] = (s16) digimon->hp;
                        menu->graphics->mp[i] = digimon->mp;
                        used[i]               = func_020809fc(menu->itemId, digimon);
                    }
                }
            }
            if (used[0] != 0 || used[1] != 0 || used[2] != 0) {
                closeBackButton();
                work->unkC = 1;
                if (func_0205c728(menu->itemId, -1) == NULL) {
                    work->unkC = 0;
                }
                text = func_0209d5f4((s16) menu->itemId);
                if (work->unkC == 1) {
                    func_0204db64(text, work->slot->count);
                } else {
                    func_0204db64(text, 0);
                }
                func_ov006_0227d600(0, 0, 0, 0, 0, 0);
                func_ov006_0227d600(0, 0, 0, 0, 0, 1);
                if (menu->unk38->cursor < 5) {
                    setEffectTileOffset((s16) (menu->unk38->cursor * 6 - 0xC), -0xC);
                } else {
                    setEffectTileOffset((s16) ((menu->unk38->cursor - 5) * 6), -6);
                }
                runMoveScript((u16) (work->item->unkC * 2 + 1));
                work->unkA = 0;
                work->step++;
            } else {
                playSound(4);
            }
            return;
        case 1:
            if (menu->unk38->cursor < 5) {
                for (i = 0; i < 3; i++) {
                    if (menu->graphics->panels[i] != 0) {
                        func_0204e710((s16) i, getDigimon(menu->graphics->panels[i]));
                        func_0204ca8c((u16) i, menu->graphics->hp[i], menu->graphics->mp[i]);
                    }
                }
            } else {
                for (i = 0; i < 3; i++) {
                    if (menu->graphics->panels[i] != 0) {
                        func_0204e710((s16) i, getDigimon(menu->graphics->panels[i]));
                        func_0204ca8c((u16) (i + 3), menu->graphics->hp[i], menu->graphics->mp[i]);
                    }
                }
            }
            work->step++;
            return;
        case 2:
            work->unkA++;
            if (work->unkA < 0x3C) {
                return;
            }
            if (isMoveScriptDone() == 0) {
                return;
            }
            work->step = 0;
            setButtonGroupCursor(menu->unk38->cursor, taskId);
            G2_SetBlendAlpha(1, 0x1E, 0xA, 0xC);
            if (menu->unk38->cursor < 5) {
                func_ov006_0227d600(work->flags & 0x10, work->flags & 0x8, work->flags & 0x4, work->flags & 0x2,
                                    work->flags & 0x1, 0);
            } else {
                func_ov006_0227d600(work->flags & 0x10, work->flags & 0x8, work->flags & 0x4, work->flags & 0x2,
                                    work->flags & 0x1, 1);
            }
            if (work->unkC == 0) {
                menu->state = 0x2396;
                return;
            }
            createBackButton((s16 *) &menu->state, 0x2396, 0x10, 0xA8, 0x30, 0x10, 2);
            return;
    }
}

/* Queues the copy of background 3's characters to background 0's VRAM, past
 * 0x3000, and loads its palette: the same as func_ov006_02281f70, for the item
 * menu. */
void func_ov006_0227d780(void) {
    struct ItemMenu *menu = ITEM_MENU;
    struct VramCopy copy  = {0};
    struct CharacterData *chars;
    struct NNSG2dPaletteData *palette;

    chars     = menu->graphics->bg[3].chars;
    copy.src  = chars->data;
    copy.dest = (void *) (func_020db56c() + 0x3000);
    copy.size = chars->size;
    if (copy.size >= 0x1000) {
        copy.size = 0x1000;
    }
    queueVramTransfer(&copy);
    palette = menu->graphics->bg[3].palette;
    loadMainPalette(0x60, (u16) (getPaletteSize((s32) menu->graphics->bg[3].paletteFile, palette) >> 1),
                    (s32) palette->pRawData);
}

/* Draws, on background 0, the icons of 6 by 8 tiles whose flag is set and
 * clears the others: five of them in mode 0, else only flag1 to flag3 at the
 * three places after those five. The same as func_ov006_02281dd8, for the item
 * menu. */
void func_ov006_0227d600(u8 flag0, u8 flag1, u8 flag2, u8 flag3, u8 flag4, u8 mode) {
    u8 flags[5]            = {flag0, flag1, flag2, flag3, flag4};
    struct ItemMenu *menu  = ITEM_MENU;
    struct ScreenCopy copy = {0};
    struct ScreenData *screen;
    s32 i;

    screen         = menu->graphics->bg[3].screen;
    copy.bg        = 0;
    copy.unk2      = 0x180;
    copy.unk4      = 6;
    copy.srcWidth  = 32;
    copy.srcHeight = 32;
    if (mode == 0) {
        for (i = 0; i < 5; i++) {
            copy.srcX   = 0;
            copy.x      = data_ov006_0229efd0[i * 2];
            copy.srcY   = 0;
            copy.width  = 6;
            copy.height = 8;
            copy.y      = data_ov006_0229efd0[i * 2 + 1];
            if (flags[i] != 0) {
                copy.src = screen->data;
            } else {
                copy.src = NULL;
            }
            copyMainBgScreenAndFlush((u8 *) &copy);
        }
    } else {
        for (i = 1; i < 4; i++) {
            copy.srcX   = 0;
            copy.x      = data_ov006_0229efd0[(i - 1) * 2 + 10];
            copy.srcY   = 0;
            copy.width  = 6;
            copy.height = 8;
            copy.y      = data_ov006_0229efd0[(i - 1) * 2 + 11];
            if (flags[i] != 0) {
                copy.src = screen->data;
            } else {
                copy.src = NULL;
            }
            copyMainBgScreenAndFlush((u8 *) &copy);
        }
    }
}
