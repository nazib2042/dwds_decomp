#include "menus/digiconvert/digiconvert_data.h"
#include "battle/characters/chr.h"
#include "battle/characters/chr_draw.h"
#include "battle/characters/data.h"
#include "engine/bg/bg_layers.h"
#include "engine/data.h"
#include "engine/digimon/game_data.h"
#include "engine/digimon/species_flags.h"
#include "engine/input/touch.h"
#include "engine/libs.h"
#include "engine/palette/palette_fade.h"
#include "engine/palette/palette_upload.h"
#include "engine/save/game_state.h"
#include "engine/sprite/sprite.h"
#include "engine/system/display.h"
#include "engine/system/display_modes.h"
#include "engine/system/system.h"
#include "engine/text/text_banks.h"
#include "engine/ui/buttons.h"
#include "menus/digiconvert/digiconvert_view.h"
#include "menus/widgets/compare_colors.h"
#include "menus/widgets/menu_displays.h"
#include "menus/widgets/scroll_bar.h"
#include "nitro/pad.h"

/* The rows' callback: scrolls the list with the pad and arrows, moves the
 * cursor to a tapped row or selected row button, and brightens it. */
void handleConvertListRows(s16 button, s16 cursor, struct ButtonGroup *group) {
    s32 i;
    s32 changed;
    s32 selected;
    s32 taskId;
    struct Digiconvert *digiconvert = DIGICONVERT;

    taskId   = getTaskId(group);
    changed  = 0;
    selected = 0;
    if (getTouchHeld() != 0 || getTouchReleased() != 0) {
        getTouchX();
        getTouchY();
        if (getTouchReleased() != 0) {
            group->work[7] = 0;
        }
    }
    if (isTouchInRects(data_021168e0, 8) == 0) {
        if (getTouchPressed() != 0) {
            group->work[7] = 1;
        }
    }
    if (group->work[7] == 1) {
        return;
    }
    if (button == -1) {
        group->work[0] = 0x20;
        group->work[1] = 0x20;
    }
    if (digiconvert->scroll->top <= 0) {
        addMainSpriteFlags(digiconvert->arrowSprites[0], 0x10);
    } else {
        clearMainSpriteFlags(digiconvert->arrowSprites[0], 0x10);
    }
    if (digiconvert->scroll->top >= digiconvert->scroll->maxTop) {
        addMainSpriteFlags(digiconvert->arrowSprites[1], 0x10);
    } else {
        clearMainSpriteFlags(digiconvert->arrowSprites[1], 0x10);
    }
    switch (digiconvert->scroll->unk8) {
        case 0:
            if (digiconvert->scroll->top > 0 && (getPadRepeat() & PAD_KEY_UP) != 0 && isTouchInRects(data_021168e0, 8) != 1) {
                digiconvert->scroll->top--;
                playSound(0);
                setScrollBarPos(digiconvert->scrollBar, digiconvert->scroll->top);
                digiconvert->species = ((s16 *) digiconvert->work->list)[digiconvert->scroll->top + digiconvert->scroll->unk8];
                markConvertPreviewChanged();
                updateConvertPreviewStatus(digiconvert);
                changed = 1;
            }
            break;
        case 7:
            if (digiconvert->scroll->top < digiconvert->scroll->maxTop && (getPadRepeat() & PAD_KEY_DOWN) != 0 &&
                isTouchInRects(data_021168e0, 8) != 1) {
                digiconvert->scroll->top++;
                playSound(0);
                setScrollBarPos(digiconvert->scrollBar, digiconvert->scroll->top);
                digiconvert->species = ((s16 *) digiconvert->work->list)[digiconvert->scroll->top + digiconvert->scroll->unk8];
                markConvertPreviewChanged();
                updateConvertPreviewStatus(digiconvert);
                changed = 1;
            }
            break;
    }
    if ((getPadRepeat() & PAD_KEY_LEFT) != 0) {
        if (digiconvert->scroll->top > 0) {
            digiconvert->scroll->top -= 7;
            if (digiconvert->scroll->top <= 0) {
                digiconvert->scroll->top = 0;
            }
            playSound(0);
            setScrollBarPos(digiconvert->scrollBar, digiconvert->scroll->top);
            changed = 1;
        }
    } else if ((getPadRepeat() & PAD_KEY_RIGHT) != 0) {
        if (digiconvert->scroll->top < digiconvert->scroll->maxTop) {
            digiconvert->scroll->top += 7;
            if (digiconvert->scroll->top >= digiconvert->scroll->maxTop) {
                digiconvert->scroll->top = digiconvert->scroll->maxTop;
            }
            playSound(0);
            setScrollBarPos(digiconvert->scrollBar, digiconvert->scroll->top);
            changed = 1;
        }
    }
    switch (button) {
        case 0:
            if (digiconvert->scroll->unk8 != button) {
                digiconvert->scroll->unk8 = button;
                digiconvert->species = ((s16 *) digiconvert->work->list)[digiconvert->scroll->top + digiconvert->scroll->unk8];
                markConvertPreviewChanged();
                updateConvertPreviewStatus(digiconvert);
                changed = 1;
            }
            break;
        case 1:
            group->work[0] = 0x20;
            group->work[1] = 0x20;
            if (digiconvert->scroll->unk8 != button) {
                digiconvert->scroll->unk8 = button;
                digiconvert->species = ((s16 *) digiconvert->work->list)[digiconvert->scroll->top + digiconvert->scroll->unk8];
                markConvertPreviewChanged();
                updateConvertPreviewStatus(digiconvert);
                changed = 1;
            }
            break;
        case 2:
            group->work[0] = 0x20;
            group->work[1] = 0x20;
            if (digiconvert->scroll->unk8 != button) {
                digiconvert->scroll->unk8 = button;
                digiconvert->species = ((s16 *) digiconvert->work->list)[digiconvert->scroll->top + digiconvert->scroll->unk8];
                markConvertPreviewChanged();
                updateConvertPreviewStatus(digiconvert);
                changed = 1;
            }
            break;
        case 3:
            group->work[0] = 0x20;
            group->work[1] = 0x20;
            if (digiconvert->scroll->unk8 != button) {
                digiconvert->scroll->unk8 = button;
                digiconvert->species = ((s16 *) digiconvert->work->list)[digiconvert->scroll->top + digiconvert->scroll->unk8];
                markConvertPreviewChanged();
                updateConvertPreviewStatus(digiconvert);
                changed = 1;
            }
            break;
        case 4:
            group->work[0] = 0x20;
            group->work[1] = 0x20;
            if (digiconvert->scroll->unk8 != button) {
                digiconvert->scroll->unk8 = button;
                digiconvert->species = ((s16 *) digiconvert->work->list)[digiconvert->scroll->top + digiconvert->scroll->unk8];
                markConvertPreviewChanged();
                updateConvertPreviewStatus(digiconvert);
                changed = 1;
            }
            break;
        case 5:
            group->work[0] = 0x20;
            group->work[1] = 0x20;
            if (digiconvert->scroll->unk8 != button) {
                digiconvert->scroll->unk8 = button;
                digiconvert->species = ((s16 *) digiconvert->work->list)[digiconvert->scroll->top + digiconvert->scroll->unk8];
                markConvertPreviewChanged();
                updateConvertPreviewStatus(digiconvert);
                changed = 1;
            }
            break;
        case 6:
            group->work[0] = 0x20;
            group->work[1] = 0x20;
            if (digiconvert->scroll->unk8 != button) {
                digiconvert->scroll->unk8 = button;
                digiconvert->species = ((s16 *) digiconvert->work->list)[digiconvert->scroll->top + digiconvert->scroll->unk8];
                markConvertPreviewChanged();
                updateConvertPreviewStatus(digiconvert);
                changed = 1;
            }
            break;
        case 7:
            if (digiconvert->scroll->unk8 != button) {
                digiconvert->scroll->unk8 = button;
                digiconvert->species = ((s16 *) digiconvert->work->list)[digiconvert->scroll->top + digiconvert->scroll->unk8];
                markConvertPreviewChanged();
                updateConvertPreviewStatus(digiconvert);
                changed = 1;
            }
            break;
    }
    if ((getPadPressed() & PAD_BUTTON_A) != 0 && getTouchHeld() == 0) {
        if ((s16) digiconvert->species >= 0) {
            selected           = 1;
            digiconvert->state = 0x3F2;
        }
    } else if (takeButtonGroupTap(taskId) != 0) {
        if ((s16) digiconvert->species >= 0) {
            selected           = 1;
            digiconvert->state = 0x3F2;
        }
    }
    if (selected == 1) {
        for (i = 0; i < 8; i++) {
            shiftMainPalette((s16) (i + 0x31), 1, 0);
        }
        markMainPalettesDirty();
        return;
    }
    if (changed == 1) {
        group->work[5] = 0x40;
        group->work[6] = -4;
        for (i = 0; i < 8; i++) {
            if (digiconvert->scroll->unk8 == i) {
                shiftMainPalette((s16) (i + 0x31), 1, 8);
            } else {
                shiftMainPalette((s16) (i + 0x31), 1, 0);
            }
        }
        markMainPalettesDirty();
        return;
    }
    group->work[5] += group->work[6];
    if (group->work[5] < 0) {
        group->work[5] = 0;
        group->work[6] *= -1;
    } else if (group->work[5] > 0x40) {
        group->work[5] = 0x40;
        group->work[6] *= -1;
    }
    shiftMainPalette((s16) (digiconvert->scroll->unk8 + 0x31), 1, group->work[5] / 8);
    markMainPalettesDirty();
}

/* Makes the prompt's two buttons. */
void createDigiconvertChoice(struct Digiconvert *digiconvert) {
    s32 i;
    struct ButtonGroup *group;

    digiconvert->choiceButtons = createButtonGroup(0x32, 1, onDigiconvertChoice);
    for (i = 0; i < 2; i++) {
        addRectButton(data_02116880[i * 4], data_02116880[i * 4 + 1], data_02116880[i * 4 + 2], data_02116880[i * 4 + 3], 0,
                      digiconvert->choiceButtons);
    }
    group          = findTask(digiconvert->choiceButtons);
    group->work[0] = 1;
    group->work[7] = 0;
}

/* Frees the Digiconvert screen's Yes/No buttons, if it has them. */
void freeDigiconvertChoice(struct Digiconvert *digiconvert) {
    if (digiconvert->choiceButtons == -1) {
        return;
    }
    closeButtonGroup(digiconvert->choiceButtons);
    digiconvert->choiceButtons = -1;
}

/* The prompt's Yes/No button callback: picks the button and, when confirmed,
 * sets the screen's next state. */
void onDigiconvertChoice(s16 button, s16 cursor, struct ButtonGroup *group) {
    s32 taskId;
    s32 changed;
    struct Digiconvert *digiconvert = DIGICONVERT;

    taskId  = getTaskId(group);
    changed = 0;
    switch (button) {
        case 0:
            if (group->work[0] != button) {
                group->work[0] = button;
                changed        = 1;
            }
            break;
        case 1:
            if (group->work[0] != button) {
                group->work[0] = button;
                changed        = 1;
            }
            break;
    }
    if (changed == 1) {
        drawConvertPreviewRect(digiconvert, group->work[0] & 0xFF);
    }
    if ((getPadPressed() & PAD_BUTTON_A) != 0 || takeButtonGroupTap(taskId) != 0) {
        switch (group->work[0]) {
            case 0:
                closeBackButton();
                digiconvert->state = 0x401;
                playSubBattleChrSeq(0, 1, 1);
                break;
            case 1:
                closeBackButton();
                digiconvert->state = 0x2341;
                break;
        }
    }
}

/* How many species are listed. */
s16 countListedSpecies(void) {
    s32 i;
    s32 count;

    for (count = 0, i = 0; i < SPECIES_COUNT; i++) {
        if (getDigiconvertSpecies(i)->listed != 0) {
            count++;
        }
    }
    return count;
}

/* Fills the list with the listed species in id order, 0xFFFE for one whose
 * record is not shown. */
void fillConvertListById(u16 *list) {
    struct SpeciesData *data;
    s32 species;
    s32 count;
    s32 flag640;
    s32 flag7D0;

    memset(list, -1, sizeof(DIGICONVERT->work->lists[0]));
    count = 0;
    for (species = 0; species < SPECIES_COUNT; species++) {
        data = getDigiconvertSpecies(species);
        if (data->listed == 0) {
            continue;
        }
        flag640 = getSpeciesFlag640(species);
        flag7D0 = getSpeciesFlag7D0(species);
        if (flag640 != 0 || flag7D0 != 0) {
            list[count] = species;
        } else {
            list[count] = 0xFFFE;
        }
        count++;
    }
}

/* Fills the list with the listed species in the game data's order,
 * 0xFFFE for one whose record is not shown. */
void fillConvertListByGameOrder(u16 *list) {
    s32 i;
    s32 count;
    s32 *order;
    s32 flag640;
    s32 flag7D0;

    memset(list, -1, sizeof(DIGICONVERT->work->lists[0]));
    order = getSpeciesOrderTable();
    count = 0;
    for (i = 0; i < SPECIES_COUNT; i++) {
        if (getDigiconvertSpecies(order[i])->listed == 0) {
            continue;
        }
        flag640 = getSpeciesFlag640(order[i]);
        flag7D0 = getSpeciesFlag7D0(order[i]);
        if (flag640 != 0 || flag7D0 != 0) {
            list[count] = order[i];
        } else {
            list[count] = 0xFFFE;
        }
        count++;
    }
}

/* Sorts the list ascending by the species' icon, 0xFFFE last. */
void sortConvertListByIcon(u16 *list) {
    struct SpeciesData *data;
    struct SpeciesData *prev;
    u16 temp;
    u16 species;
    u16 prevSpecies;
    s16 i;
    s16 j;

    fillConvertListById(list);
    for (i = 0; i < SPECIES_COUNT; i++) {
        for (j = SPECIES_COUNT - 1; j > i; j--) {
            species     = list[j];
            prevSpecies = list[j - 1];
            if ((s16) species < 0) {
                continue;
            }
            if ((s16) prevSpecies < 0) {
                temp        = list[j];
                list[j]     = list[j - 1];
                list[j - 1] = temp;
                continue;
            }
            data = getDigiconvertSpecies(species);
            prev = getDigiconvertSpecies(prevSpecies);
            if (data->unk3 < prev->unk3) {
                temp        = list[j];
                list[j]     = list[j - 1];
                list[j - 1] = temp;
            }
        }
    }
}

/* Sorts the list descending by the species' scan percentage, 0xFFFE last. */
void sortConvertListByScan(u16 *list) {
    struct SpeciesRecord *record;
    struct SpeciesRecord *prev;
    u16 temp;
    u16 species;
    u16 prevSpecies;
    s16 i;
    s16 j;

    fillConvertListById(list);
    for (i = 0; i < SPECIES_COUNT; i++) {
        for (j = SPECIES_COUNT - 1; j > i; j--) {
            species     = list[j];
            prevSpecies = list[j - 1];
            if ((s16) species < 0) {
                continue;
            }
            if ((s16) prevSpecies < 0) {
                temp        = list[j];
                list[j]     = list[j - 1];
                list[j - 1] = temp;
                continue;
            }
            record = getSpeciesRecord(species);
            prev   = getSpeciesRecord(prevSpecies);
            if (record->count2 > prev->count2) {
                temp        = list[j];
                list[j]     = list[j - 1];
                list[j - 1] = temp;
            }
        }
    }
}

/* Makes the eight rows' scan percentage texts, "999%" or "---", and stores
 * them in texts. */
void makeScanTexts(u16 **texts, u16 *list, s32 top) {
    struct SpeciesRecord *record;
    s32 i;
    s32 j;
    u16 *text;
    s32 end;

    end = top + 8;
    for (i = top, j = 0; i < end; i++, j++) {
        text = (u16 *) allocVramTransferData(0xA);
        if ((s16) list[i] >= 0) {
            record = getSpeciesRecord(list[i]);
            formatNumber(record->count2, 3, text, 0);
            text[3] = 0xC;
        } else {
            text[0] = 0;
            text[1] = 0;
            text[2] = 0;
            text[3] = 0;
        }
        text[4]  = 0xFFFF;
        texts[j] = text;
    }
}

/* Fills a list with 0xFFFF. */
void clearSpeciesList(u16 *list) {
    memset(list, -1, sizeof(DIGICONVERT->work->lists[0]));
}

/* Sets the Digiconvert screen's unk9E, if it is open. */
void markConvertPreviewChanged(void) {
    if (DIGICONVERT != NULL) {
        DIGICONVERT->unk9E = 1;
    }
}

/* Places the preview Digimon's battle character on the sub screen and
 * updates its sprite from the preview's position. */
void updateConvertPreview(struct Digiconvert *digiconvert) {
    struct Sprite *sprite;
    struct BattleChr *chr;

    sprite = getSubSprite(digiconvert->previewSprite);
    if (digiconvert->unk9E == 1 && sprite != NULL) {
        digiconvert->unk9E = 0;
        startSubBattleChrPlaceTask(getSpeciesFormNumber(digiconvert->species), sprite->x, sprite->y, 0, 0, 0, 0, 0, 5,
                                   digiconvert->task.priority, 0);
    }
    if (sprite != NULL) {
        chr       = getSubBattleChr(0);
        sprite->x = digiconvert->previewX;
        sprite->y = digiconvert->previewY;
        if (chr != NULL) {
            chr->x = digiconvert->previewX;
            chr->y = digiconvert->previewY - 0x60;
            if (isSubBattleChrSeqDone(0) != 0) {
                playSubBattleChrSeq(0, 0, -1);
            }
        }
    }
    if (digiconvert->species >= 0) {
        clearSubBattleChrFlags(0, 0x10);
    } else {
        setSubBattleChrFlags(0, 0x10);
    }
    if (chr != NULL) {
        setSubBattleChrPriority(0, 0);
    }
}

/* The screen's copy of a species' data. */
struct SpeciesData *getDigiconvertSpecies(s32 index) {
    return &DIGICONVERT->work->species[index];
}

/* Copies every species' data into the work block. */
void loadDigiconvertSpecies(struct Digiconvert *digiconvert) {
    s32 i;

    for (i = 0; i < SPECIES_COUNT; i++) {
        MI_CpuCopy8(loadSpeciesData(i), &digiconvert->work->species[i], sizeof(struct SpeciesData));
    }
}
