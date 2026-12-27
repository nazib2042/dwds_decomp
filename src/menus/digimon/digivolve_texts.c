#include "menus/digimon/digivolve_texts.h"
#include "engine/data.h"
#include "engine/digimon/game_data.h"
#include "engine/digimon/species_flags.h"
#include "engine/libs.h"
#include "engine/sprite/sprite.h"
#include "engine/sprite/sprite_create.h"
#include "engine/sprite/sprite_draw.h"
#include "engine/system/display.h"
#include "engine/system/display_modes.h"
#include "engine/text/print_text.h"
#include "engine/text/text_args.h"
#include "engine/text/text_banks.h"
#include "engine/text/text_object.h"
#include "engine/text/window_text.h"
#include "engine/window/window.h"
#include "engine/window/window_draw.h"
#include "field/actors/actor_files.h"
#include "menus/digimon/data.h"
#include "menus/digimon/digivolve_screen_open.h"
#include "menus/digimon/digivolve_tree.h"

/* A digivolve condition in a species' record (func_020a137c). */
struct DigivolveCondition {
    /* 0x0 */ s32 type;
    /* 0x4 */ s16 value;
    /* 0x6 */ s16 unk6;
};

/* A species' digivolution record (func_020a137c): the three next forms and
 * three conditions for each. */
struct DigivolutionRecord {
    /* 0x0 */ s32 nextSpecies[3];
    /* 0xC */ struct DigivolveCondition conditions[3][3];
};

/* Draws the texts of the three digivolution conditions of the form selected
 * in the preview window, freeing their old text windows first. */
void func_ov006_02292494(struct DigivolveScreen *screen) {
    struct TextWindow *window;
    u16 *text;
    s32 total;
    s32 lines;
    s32 prevLines;

    func_020a8a98(screen->previewWindow, 1, 9, 0xD, 6, 0);
    redrawWindow(screen->previewWindow);
    if (screen->work->texts[0].width != 0 && screen->work->texts[0].height != 0) {
        freeWindowImage(&screen->work->texts[0]);
        func_02030f18(&screen->work->texts[0], 0, sizeof(struct TextWindow));
    }
    if (screen->work->texts[1].width != 0 && screen->work->texts[1].height != 0) {
        freeWindowImage(&screen->work->texts[1]);
        func_02030f18(&screen->work->texts[1], 0, sizeof(struct TextWindow));
    }
    if (screen->work->texts[2].width != 0 && screen->work->texts[2].height != 0) {
        freeWindowImage(&screen->work->texts[2]);
        func_02030f18(&screen->work->texts[2], 0, sizeof(struct TextWindow));
    }
    total  = 0;
    window = &screen->work->texts[0];
    if (func_ov006_022933fc(screen, 0)) {
        func_020a5848();
    } else {
        func_020a5878();
    }
    text = func_ov006_02291e78(screen, 0);
    if (text != NULL && text[0] != 0xFFFF) {
        lines          = func_0209d02c(text);
        window->unk4   = 0;
        window->unkA   = 0x53;
        window->font   = 2;
        window->width  = 0xD;
        window->height = lines * 2;
        window->unk1C  = allocVramTransferData(lines * 0x340);
        window->unk20  = allocVramTransferData(lines * 0x34);
        window->flags  = 1;
        func_020a6b10(window);
        func_020a5338(window, text, 0, 0x270F);
        func_020a5bbc(window, 1, 9, screen->previewWindow);
        total += lines;
    }
    if (func_ov006_022933fc(screen, 0)) {
        func_020a5830();
    } else {
        func_020a5860();
    }
    window = &screen->work->texts[1];
    if (func_ov006_022933fc(screen, 1)) {
        func_020a5848();
    } else {
        func_020a5878();
    }
    text = func_ov006_02291e78(screen, 1);
    if (text != NULL && text[0] != 0xFFFF) {
        prevLines      = func_0209d02c(text);
        window->unk4   = 0;
        window->unkA   = 0x53 + total * 0x1A;
        window->font   = 2;
        window->width  = 0xD;
        window->height = prevLines * 2;
        window->unk1C  = allocVramTransferData(prevLines * 0x340);
        window->unk20  = allocVramTransferData(prevLines * 0x34);
        window->flags  = 1;
        func_020a6b10(window);
        func_020a5338(window, text, 0, 0x270F);
        func_020a5bbc(window, 1, 9 + total * 2, screen->previewWindow);
        total += prevLines;
    }
    if (func_ov006_022933fc(screen, 1)) {
        func_020a5830();
    } else {
        func_020a5860();
    }
    window = &screen->work->texts[2];
    if (func_ov006_022933fc(screen, 2)) {
        func_020a5848();
    } else {
        func_020a5878();
    }
    text = func_ov006_02291e78(screen, 2);
    if (text != NULL && text[0] != 0xFFFF) {
        lines         = func_0209d02c(text);
        window->unk4  = 0;
        window->unkA  = 0x53 + total * 0x1A;
        window->font  = 2;
        window->width = 0xD;
        /* The game uses the second text's line count for this text's height. */
        window->height = prevLines * 2;
        window->unk1C  = allocVramTransferData(lines * 0x340);
        window->unk20  = allocVramTransferData(lines * 0x34);
        window->flags  = 1;
        func_020a6b10(window);
        func_020a5338(window, text, 0, 0x270F);
        func_020a5bbc(window, 1, 9 + total * 2, screen->previewWindow);
    }
    if (func_ov006_022933fc(screen, 2)) {
        func_020a5830();
    } else {
        func_020a5860();
    }
    clearSubSpriteFlags(screen->work->unk13C, SPRITE_HIDDEN);
    clearSubSpriteFlags(screen->work->unk140, SPRITE_HIDDEN);
    addSubSpriteFlags(screen->work->unk144, SPRITE_HIDDEN);
    clearSubSpriteFlags(screen->work->unk148, SPRITE_HIDDEN);
}

/* The text of condition index (0 to 2) for digivolving into the form the
 * selected actor is next from: one of snk_hlp.sdb's 24 conditions with its
 * value formatted. */
u16 *func_ov006_02291e78(struct DigivolveScreen *screen, s32 index) {
    struct DigivolutionRecord *record;
    struct DigivolveCondition *condition;
    struct Actor *actor;
    void *buffer;
    void *name;
    s32 i;
    s32 stage;
    s32 species;

    stage = func_020a30d4(getSpeciesStage(screen->species));
    actor = getMainActor(screen->work->nextFrom[stage]);
    if (actor == NULL) {
        return NULL;
    }
    species   = func_020a31e8(actor->kind);
    record    = (struct DigivolutionRecord *) func_020a137c(species);
    condition = NULL;
    for (i = 0; i < 3; i++) {
        if (record->nextSpecies[i] == screen->species) {
            condition = &record->conditions[i][index];
            break;
        }
    }
    if (condition == NULL) {
        return NULL;
    }
    switch (condition->type) {
        case 0:
            return func_0209d47c((s16) condition->type, NULL, NULL, NULL);
        case 1:
            buffer = allocVramTransferData(6);
            formatNumber(condition->value, 2, buffer, 0);
            return func_0209d47c((s16) condition->type, buffer, NULL, NULL);
        case 2:
            buffer = allocVramTransferData(0xC);
            formatNumber(condition->value * 10, 5, buffer, 0);
            return func_0209d47c((s16) condition->type, buffer, NULL, NULL);
        case 3:
            buffer = allocVramTransferData(0xC);
            formatNumber(condition->value * 10, 5, buffer, 0);
            return func_0209d47c((s16) condition->type, buffer, NULL, NULL);
        case 4:
            buffer = allocVramTransferData(0xC);
            formatNumber(condition->value * 10, 5, buffer, 0);
            return func_0209d47c((s16) condition->type, buffer, NULL, NULL);
        case 5:
            buffer = allocVramTransferData(0xC);
            formatNumber(condition->value * 10, 5, buffer, 0);
            return func_0209d47c((s16) condition->type, buffer, NULL, NULL);
        case 6:
            buffer = allocVramTransferData(0xC);
            formatNumber(condition->value * 10, 5, buffer, 0);
            return func_0209d47c((s16) condition->type, buffer, NULL, NULL);
        case 7:
            buffer = allocVramTransferData(0xC);
            formatNumber(condition->value * 10, 5, buffer, 0);
            return func_0209d47c((s16) condition->type, buffer, NULL, NULL);
        case 8:
            buffer = allocVramTransferData(0xC);
            formatNumber(condition->value * 10, 5, buffer, 0);
            return func_0209d47c((s16) condition->type, buffer, NULL, NULL);
        case 9:
            buffer = allocVramTransferData(0xC);
            formatNumber(condition->value * 10, 5, buffer, 0);
            return func_0209d47c((s16) condition->type, buffer, NULL, NULL);
        case 10:
            buffer = allocVramTransferData(0xE);
            formatNumber(condition->value * 10, 5, buffer, 0);
            return func_0209d47c((s16) condition->type, buffer, NULL, NULL);
        case 11:
            buffer = allocVramTransferData(8);
            formatNumber(condition->value, 3, buffer, 0);
            return func_0209d47c((s16) condition->type, buffer, NULL, NULL);
        case 12:
            buffer = allocVramTransferData(8);
            formatNumber(condition->value, 3, buffer, 0);
            return func_0209d47c((s16) condition->type, buffer, NULL, NULL);
        case 13:
            buffer = allocVramTransferData(8);
            formatNumber(condition->value, 3, buffer, 0);
            return func_0209d47c((s16) condition->type, buffer, NULL, NULL);
        case 14:
            buffer = allocVramTransferData(8);
            formatNumber(condition->value, 3, buffer, 0);
            return func_0209d47c((s16) condition->type, buffer, NULL, NULL);
        case 15:
        case 16:
            buffer = allocVramTransferData(8);
            formatNumber(condition->value, 3, buffer, 0);
            return func_0209d47c((s16) condition->type, buffer, NULL, NULL);
        case 17:
        case 18:
            buffer = allocVramTransferData(8);
            formatNumber(condition->value, 3, buffer, 0);
            return func_0209d47c((s16) condition->type, buffer, NULL, NULL);
        case 19:
            name = func_0209d5f4(condition->value);
            return func_0209d47c((s16) condition->type, name, NULL, NULL);
        case 20:
            name = getSpeciesShortName(condition->value);
            return func_0209d47c((s16) condition->type, name, NULL, NULL);
        case 21:
            name = getSpeciesShortName(condition->value);
            return func_0209d47c((s16) condition->type, name, NULL, NULL);
        case 22:
            return NULL;
        case 23:
            buffer = allocVramTransferData(6);
            formatNumber(condition->value, 2, buffer, 0);
            return func_0209d47c((s16) condition->type, buffer, NULL, NULL);
    }
    return NULL;
}

/* Frees the screen's text windows, those allocated, and clears a rectangle of
 * 13 by 6 tiles of the preview window (func_020a8a98). */
void func_ov006_02291d78(struct DigivolveScreen *screen) {
    if (screen->work->texts[0].width != 0 && screen->work->texts[0].height != 0) {
        freeWindowImage(&screen->work->texts[0]);
        func_02030f18(&screen->work->texts[0], 0, sizeof(struct TextWindow));
    }
    if (screen->work->texts[1].width != 0 && screen->work->texts[1].height != 0) {
        freeWindowImage(&screen->work->texts[1]);
        func_02030f18(&screen->work->texts[1], 0, sizeof(struct TextWindow));
    }
    if (screen->work->texts[2].width != 0 && screen->work->texts[2].height != 0) {
        freeWindowImage(&screen->work->texts[2]);
        func_02030f18(&screen->work->texts[2], 0, sizeof(struct TextWindow));
    }
    func_020a8a98(screen->previewWindow, 1, 9, 0xD, 6, 0);
    redrawWindow(screen->previewWindow);
}

/* Draws text 0xF in a text window of 20 by 4 tiles at tile (9, 2), then frees
 * the window. */
void func_ov006_02291c84(void) {
    struct TextWindow window;
    void *text;

    text = func_0209cd08(0xF);
    func_020a5848();
    window.width  = 20;
    window.height = 4;
    window.unk4   = 0;
    window.unkA   = 0x380;
    window.font   = 2;
    window.unk1C  = allocVramTransferData(window.width * window.height * 32);
    window.unk20  = allocVramTransferData(window.width * window.height * 2);
    window.flags  = 1;
    func_020a6b10(&window);
    func_020a5338(&window, text, 0, 9999);
    func_020a5d1c(9, 2, &window);
    if (window.width != 0 && window.height != 0) {
        freeWindowImage(&window);
        CLEAR(&window, sizeof(window));
    }
    func_020a5830();
}

/* Sets up one of the screen's two stat views (index 0 the digimon's, 1 the
 * form selected's): its window, sprites, number sprites and text windows. */
void func_ov006_02291910(s32 index, struct DigivolveStatViewParams *params) {
    struct DigivolveStatView *view;
    struct Window *window;
    struct NumberSprite *number;

    if (DIGIVOLVE_SCREEN == NULL) {
        return;
    }
    view = &DIGIVOLVE_SCREEN->work->views[index];
    if (view->flags & 1) {
        return;
    }
    view->window      = params->window;
    view->flags       = 3;
    view->x           = params->x;
    view->y           = params->y;
    view->digimon     = params->digimon;
    view->unk10       = params->unkC;
    view->unk18       = params->unkE;
    view->unk1A       = params->unk10;
    view->unk1C       = params->unk12;
    view->unk1E       = params->unk14;
    view->unk20       = params->unk16;
    view->screenFlags = params->unk18;
    view->unk24       = 0x29;
    func_02030f18(&view->texts[0], 0, sizeof(struct TextWindow));
    func_02030f18(&view->texts[1], 0, sizeof(struct TextWindow));
    func_02030f18(&view->texts[2], 0, sizeof(struct TextWindow));
    func_02030f18(&view->texts[3], 0, sizeof(struct TextWindow));
    window = getWindow(view->window);
    if (view->screenFlags & PANEL_ON_SUB_SCREEN) {
        view->sprite =
            createSubSprite(0x3C9, (s16) ((window->x + view->x) * 8), (s16) ((window->y + (view->y + 1)) * 8), view->unk10, 0);
        setSubSpriteBgPriority(view->sprite, view->unk1C);
        addSubSpriteFlags(view->sprite, SPRITE_HIDDEN);
        view->sprite2 =
            func_020a0c00(0, (s16) ((window->x + view->x) * 8), (s16) ((window->y + (view->y + 6)) * 8), view->unk18, 0xFFFF);
        setSubSpriteBgPriority(view->sprite2, view->unk1C);
        addSubSpriteFlags(view->sprite2, SPRITE_HIDDEN);
    } else {
        view->sprite = createMainSprite(0x3C9, (s16) ((window->x + view->x) * 8), (s16) ((window->y + (view->y + 1)) * 8),
                                        view->unk10, 0);
        setMainSpriteBgPriority(view->sprite, view->unk1C);
        addMainSpriteFlags(view->sprite, SPRITE_HIDDEN);
        view->sprite2 =
            func_020a0c88(0, (s16) ((window->x + view->x) * 8), (s16) ((window->y + (view->y + 6)) * 8), view->unk18, 0xFFFF);
        setMainSpriteBgPriority(view->sprite2, view->unk1C);
        addMainSpriteFlags(view->sprite2, SPRITE_HIDDEN);
    }
    number          = &view->numbers[0];
    number->unk00   = 0;
    number->unk01   = (u8) view->unk1E;
    number->unk02   = view->unk20 + 0x1B;
    number->palette = (u8) view->unk1A;
    number->unk05   = 0;
    number->digits  = 4;
    number->value   = view->digimon != NULL ? view->digimon->hp : 0;
    number->unk0C   = 0;
    number->unk10   = view->digimon != NULL ? view->digimon->maxHp : 0;
    if (view->screenFlags & PANEL_ON_SUB_SCREEN) {
        func_020a503c(number);
    } else {
        func_020a5134(number);
    }
    number          = &view->numbers[1];
    number->unk00   = 1;
    number->unk01   = (u8) view->unk1E;
    number->unk02   = view->unk20 + 0x26;
    number->palette = (u8) view->unk1A;
    number->unk05   = 0;
    number->digits  = 4;
    number->value   = view->digimon != NULL ? view->digimon->mp : 0;
    number->unk0C   = 0;
    number->unk10   = view->digimon != NULL ? view->digimon->maxMp : 0;
    if (view->screenFlags & PANEL_ON_SUB_SCREEN) {
        func_020a503c(number);
    } else {
        func_020a5134(number);
    }
}

/* Updates the number sprites of a stat view from a digimon's HP and MP. */
void func_ov006_02291814(s16 index, struct Digimon *digimon) {
    struct DigivolveStatView *view;
    struct NumberSprite *number;

    if (DIGIVOLVE_SCREEN == NULL) {
        return;
    }
    view = &DIGIVOLVE_SCREEN->work->views[index];
    if (!(view->flags & 1)) {
        return;
    }
    view->flags |= 2;
    view->digimon   = digimon;
    number          = &view->numbers[0];
    number->unk00   = 0;
    number->unk01   = (u8) view->unk1E;
    number->unk02   = view->unk20 + 0x1B;
    number->palette = (u8) view->unk1A;
    number->unk05   = 0;
    number->digits  = 4;
    number->value   = view->digimon != NULL ? view->digimon->hp : 0;
    number->unk0C   = 0;
    number->unk10   = view->digimon != NULL ? view->digimon->maxHp : 0;
    number          = &view->numbers[1];
    number->unk00   = 1;
    number->unk01   = (u8) view->unk1E;
    number->unk02   = view->unk20 + 0x26;
    number->palette = (u8) view->unk1A;
    number->unk05   = 0;
    number->digits  = 4;
    number->value   = view->digimon != NULL ? view->digimon->mp : 0;
    number->unk0C   = 0;
    number->unk10   = view->digimon != NULL ? view->digimon->maxMp : 0;
}
