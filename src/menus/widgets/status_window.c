#include "menus/widgets/status_window.h"
#include "battle/ability_bonus.h"
#include "engine/data.h"
#include "engine/digimon/game_data.h"
#include "engine/digimon/species_flags.h"
#include "engine/libs.h"
#include "engine/sprite/sprite.h"
#include "engine/sprite/sprite_create.h"
#include "engine/sprite/sprite_draw.h"
#include "engine/text/text_object.h"
#include "engine/ui/gauge.h"
#include "engine/window/window.h"
#include "engine/window/window_draw.h"
#include "menus/widgets/number_display.h"
#include "types.h"

/* Sets up a status window from params: its sprites, HP and MP numbers, and,
 * when it shows bonuses, its number display. */
/* match depends on the (u16) casts on the sprite priorities and animation
 * index, and on the sub-screen arm's last priority call using sprites[1]
 * with unk24 as the original does: they give its 16-bit truncations. */
void drawStatusWindow(s16 index, struct StatusParams *params) {
    struct StatusWindowView *window = (struct StatusWindowView *) &STATUS_WINDOWS[index];
    struct Window *win;
    struct NumberSprite *number;
    struct NumberDisplayParams numberParams;
    struct Digimon copy;
    s32 i;

    if (window->flags & PANEL_IN_USE) {
        return;
    }
    window->window  = params->window;
    window->flags   = PANEL_IN_USE | PANEL_CHANGED;
    window->x       = params->x;
    window->y       = params->y;
    window->unk6    = params->unk6;
    window->unk8    = params->unk8;
    window->digimon = params->digimon;
    window->unk1C   = params->unk10;
    window->unk1E   = params->unk12;
    window->unk20   = params->unk14;
    window->unk22   = params->unk16;
    window->unk24   = params->unk22;
    for (i = 0; i < 5; i++) {
        window->values[i] = params->unk18[i];
    }
    window->unk30       = params->unk24;
    window->unk32       = params->unk26;
    window->unk34       = params->unk28;
    window->screenFlags = params->unk2A;
    window->unk38       = 0x4A;
    func_02030f18(&window->images[6], 0, sizeof(struct WindowImage));
    func_02030f18(&window->images[7], 0, sizeof(struct WindowImage));
    func_02030f18(&window->images[8], 0, sizeof(struct WindowImage));
    func_02030f18(&window->images[0], 0, sizeof(struct WindowImage));
    func_02030f18(&window->images[1], 0, sizeof(struct WindowImage));
    func_02030f18(&window->images[2], 0, sizeof(struct WindowImage));
    func_02030f18(&window->images[3], 0, sizeof(struct WindowImage));
    func_02030f18(&window->images[4], 0, sizeof(struct WindowImage));
    func_02030f18(&window->images[5], 0, sizeof(struct WindowImage));
    window->unk2EC = params->unk2C;
    win            = getWindow(window->window);
    if (window->screenFlags & PANEL_ON_SUB_SCREEN) {
        window->sprites[0] = createSubSprite(0x3C0, (s16) ((win->x + window->x) * TILE_SIZE),
                                             (s16) ((win->y + window->y) * TILE_SIZE), params->unk10, 0);
        setSubSpriteAnim(window->sprites[0], 0, -1);
        setSubSpriteBgPriority(window->sprites[0], (u16) window->unk24);
        window->sprites[1] = createSubSprite(0x3C9, (s16) ((win->x + window->x) * TILE_SIZE),
                                             (s16) ((win->y + (window->y - 5)) * TILE_SIZE), params->unk12, 0);
        setSubSpriteBgPriority(window->sprites[1], (u16) (window->unk24 + 1));
        window->sprites[2] = func_020a0c00((u16) (window->digimon != NULL ? window->digimon->unk1A : 0),
                                           (s16) ((win->x + (window->x + 9)) * TILE_SIZE),
                                           (s16) ((win->y + (window->y - 2)) * TILE_SIZE), params->unk14, 0xFFFF);
        setSubSpriteBgPriority(window->sprites[1], (u16) window->unk24);
    } else {
        window->sprites[0] = createMainSprite(0x3C0, (s16) ((win->x + window->x) * TILE_SIZE),
                                              (s16) ((win->y + window->y) * TILE_SIZE), params->unk10, 0);
        setMainSpriteAnim(window->sprites[0], 0, -1);
        setMainSpriteBgPriority(window->sprites[0], (u16) window->unk24);
        window->sprites[1] = createMainSprite(0x3C9, (s16) ((win->x + window->x) * TILE_SIZE),
                                              (s16) ((win->y + (window->y - 5)) * TILE_SIZE), params->unk12, 0);
        setMainSpriteBgPriority(window->sprites[1], (u16) (window->unk24 + 1));
        window->sprites[2] = func_020a0c88((u16) (window->digimon != NULL ? window->digimon->unk1A : 0),
                                           (s16) ((win->x + (window->x + 9)) * TILE_SIZE),
                                           (s16) ((win->y + (window->y - 2)) * TILE_SIZE), params->unk14, 0xFFFF);
        setMainSpriteBgPriority(window->sprites[2], (u16) (window->unk24 + 1));
    }
    number          = &window->numbers[0];
    number->unk00   = 0;
    number->unk01   = (u8) window->unk30;
    number->unk02   = window->unk32 + 0x39;
    number->palette = (u8) window->unk22;
    number->unk05   = 0;
    number->digits  = 4;
    number->value   = window->digimon != NULL ? window->digimon->hp : 0;
    number->unk0C   = 0;
    number->unk10   = window->digimon != NULL ? window->digimon->maxHp : 0;
    if (window->screenFlags & PANEL_ON_SUB_SCREEN) {
        func_020a503c(number);
    } else {
        func_020a5134(number);
    }
    number          = &window->numbers[1];
    number->unk00   = 1;
    number->unk01   = (u8) window->unk30;
    number->unk02   = window->unk32 + 0x3D;
    number->palette = (u8) window->unk22;
    number->unk05   = 0;
    number->digits  = 4;
    number->value   = window->digimon != NULL ? window->digimon->mp : 0;
    number->unk0C   = 0;
    number->unk10   = window->digimon != NULL ? window->digimon->maxMp : 0;
    if (window->screenFlags & PANEL_ON_SUB_SCREEN) {
        func_020a503c(number);
    } else {
        func_020a5134(number);
    }
    if (window->unk2EC == 0) {
        return;
    }
    if (window->digimon != NULL) {
        func_020e2454(window->digimon, &copy, sizeof(copy));
        if (getDigimon(copy.id) == NULL) {
            copy.id = 0;
        }
    }
    numberParams.window    = window->window;
    numberParams.x         = window->x + 9;
    numberParams.y         = window->y;
    numberParams.values[0] = window->digimon != NULL ? computeAttackBonus(0, copy.id, &copy) : 0;
    numberParams.values[1] = window->digimon != NULL ? computeDefenseBonus(0, copy.id, &copy) : 0;
    numberParams.values[2] = window->digimon != NULL ? computeSpiritBonus(0, copy.id, &copy) : 0;
    numberParams.values[3] = window->digimon != NULL ? computeSpeedBonus(0, copy.id, &copy) : 0;
    numberParams.unkE      = window->unk30;
    numberParams.unk10     = window->unk32 + window->unk38;
    numberParams.unk12     = window->unk34;
    numberParams.unk14     = window->screenFlags;
    openNumberDisplay(index, &numberParams);
    window->unk38 += 0x32;
}

/* Returns 0x7C: the callers add an offset to it and put it in their params. */
s32 func_02058a24(void) {
    return 0x7C;
}

/* Closes a status window: closes its number display if open, frees its
 * number sprites and images, and empties it. */
/* match depends on the nine image checks being written out separately in
 * this order: a loop gives different code. */
void func_020587fc(s16 index) {
    struct StatusWindowView *window = (struct StatusWindowView *) &STATUS_WINDOWS[index];

    if (!(window->flags & PANEL_IN_USE)) {
        return;
    }
    if (window->unk2EC != 0) {
        closeNumberDisplay(index);
    }
    func_020a4c9c(&window->numbers[0]);
    func_020a4c9c(&window->numbers[1]);
    if (window->images[0].width != 0 && window->images[0].height != 0) {
        freeWindowImage(&window->images[0]);
        func_02030f18(&window->images[0], 0, sizeof(struct WindowImage));
    }
    if (window->images[1].width != 0 && window->images[1].height != 0) {
        freeWindowImage(&window->images[1]);
        func_02030f18(&window->images[1], 0, sizeof(struct WindowImage));
    }
    if (window->images[2].width != 0 && window->images[2].height != 0) {
        freeWindowImage(&window->images[2]);
        func_02030f18(&window->images[2], 0, sizeof(struct WindowImage));
    }
    if (window->images[3].width != 0 && window->images[3].height != 0) {
        freeWindowImage(&window->images[3]);
        func_02030f18(&window->images[3], 0, sizeof(struct WindowImage));
    }
    if (window->images[4].width != 0 && window->images[4].height != 0) {
        freeWindowImage(&window->images[4]);
        func_02030f18(&window->images[4], 0, sizeof(struct WindowImage));
    }
    if (window->images[5].width != 0 && window->images[5].height != 0) {
        freeWindowImage(&window->images[5]);
        func_02030f18(&window->images[5], 0, sizeof(struct WindowImage));
    }
    if (window->images[6].width != 0 && window->images[6].height != 0) {
        freeWindowImage(&window->images[6]);
        func_02030f18(&window->images[6], 0, sizeof(struct WindowImage));
    }
    if (window->images[7].width != 0 && window->images[7].height != 0) {
        freeWindowImage(&window->images[7]);
        func_02030f18(&window->images[7], 0, sizeof(struct WindowImage));
    }
    if (window->images[8].width != 0 && window->images[8].height != 0) {
        freeWindowImage(&window->images[8]);
        func_02030f18(&window->images[8], 0, sizeof(struct WindowImage));
    }
    func_02030f18(window, 0, sizeof(struct StatusWindow));
}

/* Frees a status window's sprites. */
void freeStatusWindowSprites(s16 index) {
    struct StatusWindow *window = &STATUS_WINDOWS[index];
    s32 i;

    if (!(window->flags & PANEL_IN_USE)) {
        return;
    }
    if (window->screenFlags & PANEL_ON_SUB_SCREEN) {
        for (i = 0; i < 3; i++) {
            freeSubSprite(window->sprites[i]);
        }
    } else {
        for (i = 0; i < 3; i++) {
            freeMainSprite(window->sprites[i]);
        }
    }
}

/* Sets a status window's Digimon, its HP and MP number sprites and, when it
 * shows bonuses, the number display's values. */
void func_02058590(s16 index, struct Digimon *digimon) {
    struct StatusWindowView *window = (struct StatusWindowView *) &STATUS_WINDOWS[index];
    struct NumberSprite *number;
    struct Digimon copy;
    s16 attack;
    s16 defense;
    s16 spirit;
    s16 speed;

    if (!(window->flags & PANEL_IN_USE)) {
        return;
    }
    window->flags |= PANEL_CHANGED;
    window->digimon = digimon;
    number          = &window->numbers[0];
    number->unk00   = 0;
    number->unk01   = (u8) window->unk30;
    number->unk02   = window->unk32 + 0x39;
    number->palette = (u8) window->unk22;
    number->unk05   = 0;
    number->digits  = 4;
    number->value   = window->digimon != NULL ? window->digimon->hp : 0;
    number->unk0C   = 0;
    number->unk10   = window->digimon != NULL ? window->digimon->maxHp : 0;
    number          = &window->numbers[1];
    number->unk00   = 1;
    number->unk01   = (u8) window->unk30;
    number->unk02   = window->unk32 + 0x3D;
    number->palette = (u8) window->unk22;
    number->unk05   = 0;
    number->digits  = 4;
    number->value   = window->digimon != NULL ? window->digimon->mp : 0;
    number->unk0C   = 0;
    number->unk10   = window->digimon != NULL ? window->digimon->maxMp : 0;
    if (window->unk2EC == 0) {
        return;
    }
    if (window->digimon != NULL) {
        func_020e2454(window->digimon, &copy, sizeof(copy));
        if (getDigimon(copy.id) == NULL) {
            copy.id = 0;
        }
    }
    attack  = window->digimon != NULL ? computeAttackBonus(0, copy.id, &copy) : 0;
    defense = window->digimon != NULL ? computeDefenseBonus(0, copy.id, &copy) : 0;
    spirit  = window->digimon != NULL ? computeSpiritBonus(0, copy.id, &copy) : 0;
    speed   = window->digimon != NULL ? computeSpeedBonus(0, copy.id, &copy) : 0;
    setNumberDisplayValues(index, attack, defense, spirit, speed);
}
