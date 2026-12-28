#include "eggs/egg_breeding.h"
#include "eggs/egg_panel.h"
#include "eggs/family_tree_sprites.h"
#include "engine/bg/bg_layers.h"
#include "engine/data.h"
#include "engine/digimon/digimon_records.h"
#include "engine/digimon/game_data.h"
#include "engine/palette/palette_buffers.h"
#include "engine/palette/palette_fade.h"
#include "engine/palette/palette_upload.h"
#include "engine/save/progress.h"
#include "engine/script/interpreter.h"
#include "engine/system/display.h"
#include "engine/system/display_modes.h"
#include "engine/system/system.h"
#include "engine/ui/gauge.h"
#include "engine/window/message_box.h"
#include "farm/data.h"
#include "farm/farm_groups.h"
#include "farm/panel_pages.h"
#include "field/actors/actor_create.h"
#include "field/actors/actor_tasks.h"
#include "link/farm_visit.h"
#include "nitro/gx.h"
#include "title/title_menu.h"

/* Whether Digimon meets one of the 47 breeding conditions (0 to 46), with
 * value for the comparisons and other for the family and name ones. */
BOOL matchesBreedingCondition(s32 condition, s32 value, struct Digimon *digimon, struct Digimon *other) {
    BOOL result;
    s32 i;

    result = 0;
    if (digimon == NULL) {
        return result;
    }
    switch (condition) {
        case 0:
            result = 1;
            break;
        case 1:
            if (digimon->level >= value) {
                result = 1;
            }
            break;
        case 2:
            if (digimon->exp[0] >= value) {
                result = 1;
            }
            break;
        case 3:
            if (digimon->exp[1] >= value) {
                result = 1;
            }
            break;
        case 4:
            if (digimon->exp[2] >= value) {
                result = 1;
            }
            break;
        case 5:
            if (digimon->exp[3] >= value) {
                result = 1;
            }
            break;
        case 6:
            if (digimon->exp[4] >= value) {
                result = 1;
            }
            break;
        case 7:
            if (digimon->exp[5] >= value) {
                result = 1;
            }
            break;
        case 8:
            if (digimon->exp[6] >= value) {
                result = 1;
            }
            break;
        case 9:
            if (digimon->exp[7] >= value) {
                result = 1;
            }
            break;
        case 10: {
            s32 sum;
            sum = digimon->exp[0];
            sum += digimon->exp[1];
            sum += digimon->exp[2];
            sum += digimon->exp[3];
            sum += digimon->exp[4];
            sum += digimon->exp[5];
            sum += digimon->exp[6];
            sum += digimon->exp[7];
            if (sum >= value) {
                result = 1;
            }
        } break;
        case 11:
            if (digimon->maxHp >= value) {
                result = 1;
            }
            break;
        case 12:
            if (digimon->maxMp >= value) {
                result = 1;
            }
            break;
        case 13:
            if (digimon->attack >= value) {
                result = 1;
            }
            break;
        case 14:
            if (digimon->defense >= value) {
                result = 1;
            }
            break;
        case 15:
            if (digimon->spirit >= value) {
                result = 1;
            }
            break;
        case 16:
            if (digimon->speed >= value) {
                result = 1;
            }
            break;
        case 17:
            if (digimon->maxLevel >= value) {
                result = 1;
            }
            break;
        case 18:
            if (digimon->unk72 >= value) {
                result = 1;
            }
            break;
        case 19:
            if (digimon->unk72 <= value) {
                result = 1;
            }
            break;
        case 20:
            if (digimon->unk70 >= value) {
                result = 1;
            }
            break;
        case 21:
            if (digimon->unk70 <= value) {
                result = 1;
            }
            break;
        case 22:
            if (digimon->unk1A == 0) {
                result = 1;
            }
            break;
        case 23:
            if (digimon->unk1A == 1) {
                result = 1;
            }
            break;
        case 24:
            if (digimon->unk1A == 2) {
                result = 1;
            }
            break;
        case 25:
            if (digimon->unk1A == 3) {
                result = 1;
            }
            break;
        case 26:
            if (digimon->unk1A == 4) {
                result = 1;
            }
            break;
        case 27:
            if (digimon->unk1A == 5) {
                result = 1;
            }
            break;
        case 28:
            if (digimon->unk1A == 6) {
                result = 1;
            }
            break;
        case 29:
            if (digimon->unk1A == 7) {
                result = 1;
            }
            break;
        case 30:
            if (digimon->unk1D == 0) {
                result = 1;
            }
            break;
        case 31:
            if (digimon->unk1D == 1) {
                result = 1;
            }
            break;
        case 32:
            if (digimon->unk1D == 2) {
                result = 1;
            }
            break;
        case 33:
            if (digimon->unk1D == 3) {
                result = 1;
            }
            break;
        case 34:
            if (digimon->unk1D == 4) {
                result = 1;
            }
            break;
        case 35:
            if (digimon->unk1D == 5) {
                result = 1;
            }
            break;
        case 36:
            if (digimon->unk1D == 6) {
                result = 1;
            }
            break;
        case 37:
            if (digimon->unk1D == 7) {
                result = 1;
            }
            break;
        case 38:
            if (other == NULL) {
                break;
            }
            {
                u16 *name      = (u16 *) digimon->name;
                u16 *otherName = (u16 *) other->name;
                for (i = 0; name[i] != 0xFFFF; i++) {
                    if (name[i] != otherName[i]) {
                        break;
                    }
                }
                if (name[i] == 0xFFFF && otherName[i] == 0xFFFF) {
                    result = 1;
                }
            }
            break;
        case 39:
            if (other == NULL) {
                break;
            }
            if (isParentSpecies(-1, digimon) != 0) {
                break;
            }
            if (isParentSpecies(-1, other) != 0) {
                break;
            }
            if (isParentSpecies(digimon->parents[0].species, other) != 0 ||
                isParentSpecies(digimon->parents[1].species, other) != 0) {
                result = 1;
            }
            break;
        case 40:
            if (other == NULL) {
                break;
            }
            if (isGrandparentSpecies(-1, digimon) != 0) {
                break;
            }
            if (isGrandparentSpecies(-1, other) != 0) {
                break;
            }
            if (isGrandparentSpecies(digimon->grandparents[0].species, other) != 0 ||
                isGrandparentSpecies(digimon->grandparents[1].species, other) != 0 ||
                isGrandparentSpecies(digimon->grandparents[2].species, other) != 0 ||
                isGrandparentSpecies(digimon->grandparents[3].species, other) != 0) {
                result = 1;
            }
            break;
        case 41:
            if (other == NULL) {
                break;
            }
            if (isParentSpecies(-1, digimon) != 0) {
                break;
            }
            if (isGrandparentSpecies(-1, digimon) != 0) {
                break;
            }
            if (isParentSpecies(-1, other) != 0) {
                break;
            }
            if (isGrandparentSpecies(-1, other) != 0) {
                break;
            }
            if ((isParentSpecies(digimon->parents[0].species, other) != 0 ||
                 isParentSpecies(digimon->parents[1].species, other) != 0) &&
                (isGrandparentSpecies(digimon->grandparents[0].species, other) != 0 ||
                 isGrandparentSpecies(digimon->grandparents[1].species, other) != 0 ||
                 isGrandparentSpecies(digimon->grandparents[2].species, other) != 0 ||
                 isGrandparentSpecies(digimon->grandparents[3].species, other) != 0)) {
                result = 1;
            }
            break;
        case 42:
            if (other == NULL) {
                break;
            }
            if ((digimon->species == 0xF2 && other->species == 0xF4) || (digimon->species == 0xF4 && other->species == 0xF2)) {
                result = 1;
            }
            break;
        case 43:
            if (other == NULL) {
                break;
            }
            if ((digimon->species == 0x124 && other->species == 0x10C) ||
                (digimon->species == 0x10C && other->species == 0x124)) {
                result = 1;
            }
            break;
        case 44:
            if (other == NULL) {
                break;
            }
            if ((digimon->species == 0x59 && other->species == 0x5A) || (digimon->species == 0x5A && other->species == 0x59)) {
                result = 1;
            }
            break;
        case 45:
            if (other == NULL) {
                break;
            }
            if ((digimon->species == 0xEE && other->species == 0xEF) || (digimon->species == 0xEF && other->species == 0xEE)) {
                result = 1;
            }
            break;
        case 46:
            if (other == NULL) {
                break;
            }
            if ((digimon->species == 0xAC && other->species == 0x9D) || (digimon->species == 0x9D && other->species == 0xAC)) {
                result = 1;
            }
            break;
    }
    return result;
}

/* Returns whether a species is one of a Digimon's parents. */
BOOL isParentSpecies(s32 species, struct Digimon *digimon) {
    if (species == digimon->parents[0].species || species == digimon->parents[1].species) {
        return TRUE;
    }
    return FALSE;
}

/* Returns whether a species is one of a Digimon's grandparents. */
BOOL isGrandparentSpecies(s32 species, struct Digimon *digimon) {
    if (species == digimon->grandparents[0].species || species == digimon->grandparents[1].species ||
        species == digimon->grandparents[2].species || species == digimon->grandparents[3].species) {
        return TRUE;
    }
    return FALSE;
}

/* The egg's size from its two parents' grades: 90 to 110 percent of their
 * sum and visits, times the fixed 0xB2, over 100. */
s16 getEggSize(struct Digimon *parentA, struct Digimon *parentB) {
    s32 total;

    total = getParentEggGrade(parentA) + getParentEggGrade(parentB) + data_021e0af8.visits / 10;
    return (s16) (total * 0xB2 * (getRandom(0x15) + 0x5A) / 100);
}

/* Grades a parent for its egg's size, 7 to 21: 1 to 3 points for each of its
 * max HP, max MP, attack, defense, spirit and speed, and unk70. */
s32 getParentEggGrade(struct Digimon *digimon) {
    s32 grade = 0;

    if (digimon->maxHp >= 1200) {
        grade += 3;
    } else if (digimon->maxHp >= 300) {
        grade += 2;
    } else {
        grade += 1;
    }
    if (digimon->maxMp >= 1200) {
        grade += 3;
    } else if (digimon->maxMp >= 300) {
        grade += 2;
    } else {
        grade += 1;
    }
    if (digimon->attack >= 300) {
        grade += 3;
    } else if (digimon->attack >= 90) {
        grade += 2;
    } else {
        grade += 1;
    }
    if (digimon->defense >= 300) {
        grade += 3;
    } else if (digimon->defense >= 90) {
        grade += 2;
    } else {
        grade += 1;
    }
    if (digimon->spirit >= 300) {
        grade += 3;
    } else if (digimon->spirit >= 90) {
        grade += 2;
    } else {
        grade += 1;
    }
    if (digimon->speed >= 300) {
        grade += 3;
    } else if (digimon->speed >= 90) {
        grade += 2;
    } else {
        grade += 1;
    }
    if (digimon->unk70 >= 90) {
        grade += 3;
    } else if (digimon->unk70 >= 60) {
        grade += 2;
    } else {
        grade += 1;
    }
    return grade;
}

/* Shows a Digimon of the other DS in the farm's panel pages, as the Digimon
 * of id -2. */
void showOtherDsDigimonInFarm(s32 id, s32 unk2D, s32 unk30) {
    /* declared an s32 in farm/data.h */
    data_ov005_022a1d14 = (s32) getPartnerDigimon(id);
    openFarmDigimonPanelById(-2, unk2D, unk30); /* kept at 0x2D and 0x30 of its task */
}

/* Makes an egg of a kind and size from two parents, and records it in the
 * DigiEgg gallery: one more egg of the kind and, for the biggest yet, its
 * size and its parents' species. Returns the egg's id, or 0 when the 40
 * records are in use. */
s32 createEgg(s8 kind, s16 size, struct Digimon *parentA, u16 *tamerA, struct Digimon *parentB, u16 *tamerB) {
    struct Digimon *egg;
    struct EggRecord *record;

    egg = getDigimonAt(addDigimon(kind + 378));
    if (egg == NULL) {
        return 0;
    }
    egg->eggKind = kind;
    egg->stage   = 0;
    egg->eggSize = size;
    setDigimonStatusBits(egg, 0x10);
    recordEggParents(egg, parentA, tamerA, parentB, tamerB);
    record = &EGG_GALLERY[kind];
    record->count++;
    if (record->count > 99) {
        record->count = 99;
    }
    if (record->bestSize < size) {
        record->bestSize = size;
        record->parentA  = parentA->species;
        record->parentB  = parentB->species;
    }
    addDigimonToFreeFarm(egg);
    return egg->id;
}

/* Opens the DigiEgg gallery (UI flag 0xF). */
void openEggGallery(void) {
    struct EggGallery *gallery;

    gallery        = createTask(runEggGallery, 0x113);
    gallery->state = 0;
    gallery->wait  = 0;
    data_021da408  = getTaskId(gallery);
    setUiFlag(0xF);
}

/* The DigiEgg gallery's task: sets up its screen, fades the backgrounds in,
 * runs until the menu closes, fades them out and closes the gallery. */
void runEggGallery(void) {
    struct EggGallery *gallery;
    struct BgGraphics gfx;

    gallery = (struct EggGallery *) getCurrentTask();
    if (gallery->wait != 0) {
        gallery->wait--;
        return;
    }
    switch (gallery->state) {
        case 0:
            lockMainPalettes();
            lockSubPalettes();
            clearMainScreenPalettesAndGraphics();
            clearSubScreenPalettesAndGraphics();
            REG_POWCNT1 |= REG_POWCNT1_DSEL_MASK;
            setupDisplayModeScreens(4);
            setupDisplayModeScreens(2);
            initFamilyTreeGfx();
            startMainActorTask();
            startSubActorTask();
            setMainWindowBackgrounds(1, 2);
            setSubWindowBackgrounds(0, 1);
            gallery->state++;
            break;
        case 1:
            loadBgGraphicsEntry(100, (s32 *) &gfx);
            gallery->unk22 = loadMainBgLayer(&gfx, 3, 0xFFFF, 2, 0, 0, 0x20, 0x18, 0, 0);
            gallery->unk24 = loadSubBgLayer(&gfx, 3, 0xFFFF, 0, 0, 0, 0x20, 0x18, 0, 0);
            gallery->unk20 = startMainPaletteFlash(0x22, 0xE, 6, 1, 10000);
            gallery->unk21 = startSubPaletteFlash(2, 0xE, 6, 1, 10000);
            gallery->state++;
            break;
        case 2:
            openEggMenu(5, 9, 0, 0, 3);
            fadeInMainPalette(0, 0x100, 0, 0, 4);
            fadeInMainPalette(0x900, 0x100, 0, 0, 4);
            fadeInMainPalette(0xA00, 0x300, 0, 0, 4);
            fadeInSubPalette(0, 0x100, 0, 0, 4);
            fadeInSubPalette(0x900, 0x100, 0, 0, 4);
            fadeInSubPalette(0xA00, 0x300, 0, 0, 4);
            unlockMainPalettes();
            unlockSubPalettes();
            gallery->state++;
            break;
        case 3:
            if (isMainPaletteEffectRunning(-1) == 1) {
                return;
            }
            if (isSubPaletteEffectRunning(-1) == 1) {
                return;
            }
            gallery->state = 500;
            break;
        case 500:
            if (isEggPopupOpen() == 0) {
                gallery->state = 10000;
            }
            break;
        case 10000:
            fadeOutMainPalette(0, 0x100, 0, 0, 4);
            fadeOutMainPalette(0x900, 0x100, 0, 0, 4);
            fadeOutMainPalette(0xA00, 0x300, 0, 0, 4);
            fadeOutSubPalette(0, 0x100, 0, 0, 4);
            fadeOutSubPalette(0x900, 0x100, 0, 0, 4);
            fadeOutSubPalette(0xA00, 0x300, 0, 0, 4);
            gallery->state++;
            break;
        case 10001:
            if (isMainPaletteEffectRunning(-1) == 1) {
                return;
            }
            if (isSubPaletteEffectRunning(-1) == 1) {
                return;
            }
            closeEggGallery();
            break;
        default:
            break;
    }
}

/* Returns whether the DigiEgg gallery is open. */
BOOL isEggGalleryOpen(void) {
    if (getUiFlag(0xF) != 0) {
        return TRUE;
    }
    return FALSE;
}

/* Closes the DigiEgg gallery. */
void closeEggGallery(void) {
    struct EggGallery *gallery;

    gallery = findTask(data_021da408);
    freeFamilyTreeGfx();
    popMainVramToMark(3, gallery->unk22);
    popSubVramToMark(3, gallery->unk24);
    stopMainPaletteEffects(gallery->unk20);
    stopSubPaletteEffects(gallery->unk21);
    deleteMainActors();
    deleteSubActors();
    endMainActorTask();
    endSubActorTask();
    endTask(gallery);
    data_021da408 = 0;
    clearUiFlag(0xF);
}
