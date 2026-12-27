#include "menus/digimon/guide_window_texts.h"
#include "engine/bg/bg_load.h"
#include "engine/bg/bg_screen.h"
#include "engine/data.h"
#include "engine/digimon/species_flags.h"
#include "engine/libs.h"
#include "engine/save/game_state.h"
#include "engine/save/save_data.h"
#include "engine/system/system.h"
#include "engine/text/print_text.h"
#include "engine/text/text_args.h"
#include "engine/text/text_banks.h"
#include "engine/text/text_object.h"
#include "engine/text/window_text.h"
#include "menus/digimon/data.h"
#include "menus/digimon/guide_data.h"
#include "menus/digimon/guide_open.h"

/* Creates the text window of data_ov006_0229f6a8, with the text
 * data_0210afa4. */
void func_ov006_02299014(struct DigimonGuide *guide) {
    struct TextWindow *window;
    void *text;

    func_ov006_02298fb8();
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
    func_020a6b10(window);
    func_020a5338(window, text, 0, 0x270F);
    func_020a5bbc(window, 2, 1, guide->unk5F);
}

/* Frees the text window of data_ov006_0229f6a8, if it has one. */
void func_ov006_02298fb8(void) {
    if (data_ov006_0229f6a8.width == 0 || data_ov006_0229f6a8.height == 0) {
        return;
    }
    freeWindowImage(&data_ov006_0229f6a8);
    CLEAR(&data_ov006_0229f6a8, sizeof(struct TextWindow));
}

/* Creates the guide's four text windows of data_ov006_0229f770, the two
 * three-digit numbers and two dashes in data_ov006_0229f5f0 to
 * data_ov006_0229f608, and the text window of data_ov006_0229f6a8. */
void func_ov006_02298d2c(struct DigimonGuide *guide) {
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
    func_ov006_02298cc4();
    func_020a5848();
    func_ov006_02299014(guide);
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
        func_020a6b10(window);
        func_020a5338(window, text, 0, 0x270F);
        func_020a5bbc(window, xs[i], ys[i], guide->unk5F);
    }
    func_020a5830();
}

/* Frees the guide's four text windows of data_ov006_0229f770, after the one
 * func_ov006_02298fb8 frees. */
void func_ov006_02298cc4(void) {
    s32 i;
    struct TextWindow *window;

    func_ov006_02298fb8();
    for (i = 0, window = data_ov006_0229f770; i < 4; i++, window++) {
        if (window->width != 0 && window->height != 0) {
            freeWindowImage(window);
            func_02030f18(window, 0, sizeof(struct TextWindow));
        }
    }
}

/* Creates the guide's text windows of data_ov006_0229f748, data_ov006_0229f720,
 * data_ov006_0229f6f8 and data_ov006_0229f6d0 for the cursor's Digimon. */
void func_ov006_02298768(struct DigimonGuide *guide) {
    struct SpeciesData *speciesData;
    struct TextWindow *window;
    void *text;
    s32 *table;
    s32 species;

    species     = data_ov006_0229f548[guide->scroll + guide->cursor];
    speciesData = func_ov006_02299818(species);
    func_ov006_02298640();
    func_020a5848();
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
    func_020a6b10(window);
    func_020a5338(window, text, 0, 0x270F);
    func_020a5bbc(window, 0x13, 5, guide->tabWindow);
    table = data_0210af2c;
    if (func_020a0f98(speciesData->id) == 0) {
        text = (u8 *) table + table[6];
    } else if (func_020a0ec0(speciesData->id) == 0) {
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
    func_020a6b10(window);
    func_020a5338(window, text, 0, 0x270F);
    func_020a5bbc(window, 0x13, 9, guide->tabWindow);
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
    func_020a6b10(window);
    func_020a5338(window, text, 0, 0x270F);
    func_020a5bbc(window, 0x1A, 0xB, guide->tabWindow);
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
    func_020a6b10(window);
    func_020a5338(window, text, 0, 0x270F);
    func_020a5bbc(window, 0x1A, 0xD, guide->tabWindow);
    func_020a5830();
}

/* Frees the four text windows of data_ov006_0229f748, data_ov006_0229f720,
 * data_ov006_0229f6f8 and data_ov006_0229f6d0. */
void func_ov006_02298640(void) {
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
 * past the right edge, for func_ov006_02298054 to slide in. */
void func_ov006_02298598(void) {
    createMainSpriteAt(0x3AC, 0x118, 0x40, 6, 0, 6);
    createMainSpriteAt(0x3AD, 0x118, 0x50, 6, 0, 7);
    createMainSpriteAt(0x3AE, 0x118, 0x60, 6, 0, 8);
    createMainSpriteAt(0x3AF, 0x118, 0x70, 6, 0, 9);
}
