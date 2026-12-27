#include "menus/digimon/guide_data.h"
#include "engine/bg/bg_load.h"
#include "engine/data.h"
#include "engine/digimon/game_data.h"
#include "engine/libs.h"
#include "engine/save/game_state.h"
#include "engine/system/system.h"
#include "engine/text/font.h"
#include "engine/text/print_text.h"
#include "engine/text/text_banks.h"
#include "engine/text/text_object.h"
#include "engine/text/window_text.h"
#include "menus/digimon/data.h"
#include "menus/digimon/guide_open.h"
#include "menus/digimon/guide_orders.h"

/* Sorts the guide's list of species by their unk3 (func_ov006_02299818), the
 * smallest first, keeping the missing ones at the end. */
void func_ov006_0229992c(u16 *list) {
    s16 i;
    s16 j;
    u16 tmp;
    u16 cur;
    u16 prev;

    func_ov006_02299a90(list);
    for (i = 0; i < SPECIES_COUNT; i++) {
        for (j = SPECIES_COUNT - 1; j > i; j--) {
            cur  = list[j];
            prev = list[j - 1];
            if ((s16) cur >= 0) {
                if ((s16) prev < 0) {
                    tmp         = list[j];
                    list[j]     = list[j - 1];
                    list[j - 1] = tmp;
                } else if (func_ov006_02299818(cur)->unk3 < func_ov006_02299818(prev)->unk3) {
                    tmp         = list[j];
                    list[j]     = list[j - 1];
                    list[j - 1] = tmp;
                }
            }
        }
    }
}

/* Sorts the guide's list of species by how often they have been met
 * (func_020a0470's count2), the most first, keeping the missing ones at the
 * end. */
void func_ov006_02299854(u16 *list) {
    s16 i;
    s16 j;
    u16 tmp;
    u16 cur;
    u16 prev;

    func_ov006_02299a90(list);
    for (i = 0; i < SPECIES_COUNT; i++) {
        for (j = SPECIES_COUNT - 1; j > i; j--) {
            cur  = list[j];
            prev = list[j - 1];
            if ((s16) cur >= 0) {
                if ((s16) prev < 0) {
                    tmp         = list[j];
                    list[j]     = list[j - 1];
                    list[j - 1] = tmp;
                } else if (((struct SpeciesRecord *) func_020a0470(cur))->count2 >
                           ((struct SpeciesRecord *) func_020a0470(prev))->count2) {
                    tmp         = list[j];
                    list[j]     = list[j - 1];
                    list[j - 1] = tmp;
                }
            }
        }
    }
}

/* Empties one of the guide's lists (0xFFFF in every entry). */
void func_ov006_02299840(u16 *list) {
    func_02030f18(list, -1, SPECIES_COUNT * sizeof(u16));
}

/* The guide's copy of the species' data. */
struct SpeciesData *func_ov006_02299818(s32 species) {
    return &DIGIMON_GUIDE->work->species[species];
}

/* Copies every species' data (loadSpeciesData's) into the guide's work. */
void func_ov006_022997bc(struct DigimonGuide *guide) {
    s32 i;

    for (i = 0; i < SPECIES_COUNT; i++) {
        func_020e2454(loadSpeciesData(i), &guide->work->species[i], sizeof(struct SpeciesData));
    }
}

/* Loads the fonts the guide writes with (data_02127184's), each into a slot
 * it empties first: font_dg and font00 on the sub screen, font_dg and font_n
 * on the main screen. */
void loadGuideFonts(void) {
    func_020a9610(4);
    func_020a9ae0(1, 4, 14);
    func_020a9610(3);
    func_020a9ae0(2, 3, 14);
    func_020a9610(5);
    func_020a9c40(1, 5, 14);
    func_020a9610(6);
    func_020a9c40(3, 6, 14);
}

/* Empties slots 3 and 6, two of loadGuideFonts's fonts. */
void func_ov006_0229972c(void) {
    func_020a9610(3);
    func_020a9610(6);
}

/* Shows the name of the cursor's Digimon in the text window of
 * data_ov006_0229f680, when it has one. */
void func_ov006_022995a4(struct DigimonGuide *guide) {
    struct TextWindow *window;
    void *text;

    if ((u16) (data_ov006_0229f548[guide->scroll + guide->cursor] + 2) <= 1) {
        return;
    }
    func_ov006_02299548();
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
    func_020a6b10(window);
    func_020a5338(window, text, 0, 0x270F);
    func_020a5bbc(window, 2, 1, guide->tabWindow);
}

/* Frees the text window of data_ov006_0229f680, if it has one. */
void func_ov006_02299548(void) {
    if (data_ov006_0229f680.width == 0 || data_ov006_0229f680.height == 0) {
        return;
    }
    freeWindowImage(&data_ov006_0229f680);
    CLEAR(&data_ov006_0229f680, sizeof(struct TextWindow));
}

/* Shows the short name of the cursor's Digimon in the text window of
 * data_ov006_0229f658, when it has one. */
void func_ov006_022993c0(struct DigimonGuide *guide) {
    struct TextWindow *window;
    void *text;

    if ((u16) (data_ov006_0229f548[guide->scroll + guide->cursor] + 2) <= 1) {
        return;
    }
    func_ov006_02299364();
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
    func_020a6b10(window);
    func_020a5338(window, text, 0, 0x270F);
    func_020a5bbc(window, 3, 1, guide->nameWindow);
}

/* Frees the text window of data_ov006_0229f658, if it has one. */
void func_ov006_02299364(void) {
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
void func_ov006_022991a8(struct DigimonGuide *guide) {
    struct TextWindow *window;
    void *text;

    if ((u16) (data_ov006_0229f548[guide->scroll + guide->cursor] + 2) <= 1) {
        return;
    }
    func_ov006_0229914c();
    text           = func_0209d6f8(data_ov006_0229f548[guide->scroll + guide->cursor]);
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
    func_020a6b10(window);
    func_020a5338(window, text, 0, 0x270F);
    func_020a5bbc(window, 2, 3, guide->tabWindow);
}

/* Frees the text window of data_ov006_0229f630, if it has one. */
void func_ov006_0229914c(void) {
    if (data_ov006_0229f630.width == 0 || data_ov006_0229f630.height == 0) {
        return;
    }
    freeWindowImage(&data_ov006_0229f630);
    CLEAR(&data_ov006_0229f630, sizeof(struct TextWindow));
}
