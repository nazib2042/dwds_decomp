#include "engine/system/display_modes.h"
#include "engine/bg/bg_layers.h"
#include "engine/data.h"
#include "engine/digimon/digimon_records.h"
#include "engine/digimon/game_data.h"
#include "engine/libs.h"
#include "engine/system/display.h"
#include "engine/window/window.h"
#include "farm/farm_queries.h"
#include "nitro/gx.h"

#define PLACE_NONE 99
#define ORDER_NONE 9999
#define ORDER_IN_GROUP 100 /* plus the place of the group */
#define ORDER_ELSE 200

/* match depends on the NitroSDK inline forms of GX_SetBGScrOffset,
 * GX_SetBGCharOffset and GX_SetDispSelect: direct register writes allocate
 * differently. */

/* Sets up both screens' displays and backgrounds for the mode. */
void setupDisplayModeScreens(s32 mode) {
    switch (mode) {
        case 0:
            freeAllGfxSlotBuffers();
            closeAllWindows();
            initMainVramStacks(1, 1, 1, 1, 1);
            initSubVramStacks(1, 1, 1, 1, 1);
            GX_SetDispSelect(GX_DISP_SELECT_SUB_MAIN);
            GX_SetBankForBG(1);
            GX_SetBankForSubBG(4);
            GX_SetBankForOBJ(2);
            GX_SetBankForSubOBJ(8);
            GX_SetGraphicsMode(1, 0, 0);
            GXS_SetGraphicsMode(0);
            REG_DISPCNT    = (REG_DISPCNT & 0xFFCFFFEF) | 0x00200010;
            REG_DB_DISPCNT = (REG_DB_DISPCNT & 0xFFCFFFEF) | 0x00200010;
            setMainLayersShown(0x1F);
            setSubLayersShown(0x1F);
            setMainBgPriorities(0, 1, 2, 3);
            setSubBgPriorities(0, 1, 2, 3);
            GX_SetBGScrOffset(0);
            GX_SetBGCharOffset(0);
            GX_SetBankForBGExtPltt(0x10);
            GX_SetBankForOBJExtPltt(0x20);
            GX_SetBankForSubBGExtPltt(0x80);
            GX_SetBankForSubOBJExtPltt(0x100);
            REG_DB_BG3CNT = (REG_DB_BG3CNT & 0x43) | 0x4;
            REG_DB_BG2CNT = (REG_DB_BG2CNT & 0x43) | 0x8210;
            REG_DB_BG1CNT = (REG_DB_BG1CNT & 0x43) | 0x8414;
            REG_DB_BG0CNT = (REG_DB_BG0CNT & 0x43) | 0x4618;
            REG_BG3CNT    = (REG_BG3CNT & 0x43) | 0x4004;
            REG_BG1CNT    = (REG_BG1CNT & 0x43) | 0x4418;
            REG_BG2CNT    = (REG_BG2CNT & 0x43) | 0x420c;
            REG_BG0CNT    = (REG_BG0CNT & 0x43) | 0x4610;
            break;
        case 1:
            initMainVramStacks(1, 1, 1, 1, 1);
            GX_SetBankForBG(1);
            GX_SetBankForOBJ(2);
            GX_SetGraphicsMode(1, 0, 0);
            GXS_SetGraphicsMode(0);
            REG_DISPCNT = (REG_DISPCNT & 0xFFCFFFEF) | 0x00200010;
            setMainLayersShown(0x1F);
            setMainBgPriorities(0, 1, 3, 2);
            GX_SetBGScrOffset(0);
            GX_SetBGCharOffset(0);
            GX_SetBankForBGExtPltt(0x10);
            GX_SetBankForOBJExtPltt(0x20);
            REG_BG2CNT = (REG_BG2CNT & 0x43) | 0x4004;
            REG_BG3CNT = (REG_BG3CNT & 0x43) | 0x420c;
            REG_BG1CNT = (REG_BG1CNT & 0x43) | 0x4410;
            REG_BG0CNT = (REG_BG0CNT & 0x43) | 0x4614;
            break;
        case 2:
            initSubVramStacks(1, 1, 1, 1, 1);
            GX_SetBankForSubBG(4);
            GX_SetBankForSubOBJ(8);
            GX_SetGraphicsMode(1, 0, 0);
            GXS_SetGraphicsMode(0);
            REG_DB_DISPCNT = (REG_DB_DISPCNT & 0xFFCFFFEF) | 0x00200010;
            setSubLayersShown(0x1F);
            setSubBgPriorities(0, 1, 3, 2);
            GX_SetBGScrOffset(0);
            GX_SetBGCharOffset(0);
            GX_SetBankForSubBGExtPltt(0x80);
            GX_SetBankForSubOBJExtPltt(0x100);
            REG_DB_BG2CNT = (REG_DB_BG2CNT & 0x43) | 0x4004;
            REG_DB_BG3CNT = (REG_DB_BG3CNT & 0x43) | 0x420c;
            REG_DB_BG1CNT = (REG_DB_BG1CNT & 0x43) | 0x4410;
            REG_DB_BG0CNT = (REG_DB_BG0CNT & 0x43) | 0x4614;
            break;
        case 3:
            initMainVramStacks(1, 1, 1, 1, 1);
            GX_SetBankForBG(1);
            GX_SetBankForOBJ(2);
            GX_SetGraphicsMode(1, 0, 0);
            GXS_SetGraphicsMode(0);
            REG_DISPCNT = (REG_DISPCNT & 0xFFCFFFEF) | 0x00200010;
            setMainLayersShown(0x1F);
            setMainBgPriorities(3, 2, 1, 0);
            GX_SetBGScrOffset(0);
            GX_SetBGCharOffset(0);
            GX_SetBankForBGExtPltt(0x10);
            GX_SetBankForOBJExtPltt(0x20);
            REG_BG0CNT = (REG_BG0CNT & 0x43) | 0x84;
            REG_BG1CNT = (REG_BG1CNT & 0x43) | 0x4210;
            REG_BG2CNT = (REG_BG2CNT & 0x43) | 0x4414;
            REG_BG3CNT = (REG_BG3CNT & 0x43) | 0x4618;
            break;
        case 4:
            initMainVramStacks(1, 1, 1, 1, 1);
            GX_SetBankForBG(1);
            GX_SetBankForOBJ(2);
            GX_SetGraphicsMode(1, 0, 0);
            GXS_SetGraphicsMode(0);
            REG_DISPCNT = (REG_DISPCNT & 0xFFCFFFEF) | 0x00200010;
            setMainLayersShown(0x1F);
            setMainBgPriorities(0, 1, 2, 3);
            GX_SetBGScrOffset(0);
            GX_SetBGCharOffset(0);
            GX_SetBankForBGExtPltt(0x10);
            GX_SetBankForOBJExtPltt(0x20);
            REG_BG0CNT = (REG_BG0CNT & 0x43) | 0x4014;
            REG_BG1CNT = (REG_BG1CNT & 0x43) | 0x4210;
            REG_BG2CNT = (REG_BG2CNT & 0x43) | 0x404;
            REG_BG3CNT = (REG_BG3CNT & 0x43) | 0x60c;
            setMainBgOffset(0, 0, 0);
            setMainBgOffset(1, 0, 0);
            setMainBgOffset(2, 0, 0);
            setMainBgOffset(3, 0, 0);
            break;
        case 5:
        case 11:
            freeAllGfxSlotBuffers();
            closeAllWindows();
            GX_SetDispSelect(GX_DISP_SELECT_MAIN_SUB);
            initMainVramStacks(1, 1, 1, 1, 1);
            initSubVramStacks(1, 1, 1, 1, 1);
            GX_SetBankForBG(1);
            GX_SetBankForSubBG(4);
            GX_SetBankForOBJ(2);
            GX_SetBankForSubOBJ(8);
            GX_SetGraphicsMode(1, 0, 0);
            GXS_SetGraphicsMode(0);
            REG_DISPCNT    = (REG_DISPCNT & 0xFFCFFFEF) | 0x00200010;
            REG_DB_DISPCNT = (REG_DB_DISPCNT & 0xFFCFFFEF) | 0x00200010;
            setMainLayersShown(0x1F);
            setSubLayersShown(0x1F);
            setMainBgPriorities(0, 1, 2, 3);
            setSubBgPriorities(0, 1, 2, 3);
            GX_SetBGScrOffset(0);
            GX_SetBGCharOffset(0);
            GX_SetBankForBGExtPltt(0x10);
            GX_SetBankForOBJExtPltt(0x20);
            GX_SetBankForSubBGExtPltt(0x80);
            GX_SetBankForSubOBJExtPltt(0x100);
            REG_BG0CNT    = (REG_BG0CNT & 0x43) | 0x4014;
            REG_BG1CNT    = (REG_BG1CNT & 0x43) | 0x4210;
            REG_BG2CNT    = (REG_BG2CNT & 0x43) | 0x404;
            REG_BG3CNT    = (REG_BG3CNT & 0x43) | 0x60c;
            REG_DB_BG0CNT = (REG_DB_BG0CNT & 0x43) | 0x14;
            REG_DB_BG1CNT = (REG_DB_BG1CNT & 0x43) | 0x210;
            REG_DB_BG2CNT = (REG_DB_BG2CNT & 0x43) | 0x404;
            REG_DB_BG3CNT = (REG_DB_BG3CNT & 0x43) | 0x60c;
            break;
        case 6:
            break;
        case 7:
            freeAllGfxSlotBuffers();
            closeAllWindows();
            initMainVramStacks(1, 1, 1, 1, 1);
            initSubVramStacks(1, 0, 1, 1, 1);
            GX_SetDispSelect(GX_DISP_SELECT_SUB_MAIN);
            GX_SetBankForBG(1);
            GX_SetBankForSubBG(4);
            GX_SetBankForOBJ(2);
            GX_SetBankForSubOBJ(8);
            GX_SetGraphicsMode(1, 0, 0);
            GXS_SetGraphicsMode(0);
            REG_DISPCNT    = (REG_DISPCNT & 0xFFCFFFEF) | 0x00200010;
            REG_DB_DISPCNT = (REG_DB_DISPCNT & 0xFFCFFFEF) | 0x00200010;
            setMainLayersShown(0x1F);
            setSubLayersShown(0x1F);
            setMainBgPriorities(0, 1, 2, 3);
            setSubBgPriorities(0, 1, 2, 3);
            GX_SetBGScrOffset(0);
            GX_SetBGCharOffset(0);
            GX_SetBankForBGExtPltt(0x10);
            GX_SetBankForOBJExtPltt(0x20);
            GX_SetBankForSubBGExtPltt(0x80);
            GX_SetBankForSubOBJExtPltt(0x100);
            REG_DB_BG3CNT = (REG_DB_BG3CNT & 0x43) | 0x4004;
            REG_DB_BG2CNT = (REG_DB_BG2CNT & 0x43) | 0x4208;
            REG_DB_BG1CNT = (REG_DB_BG1CNT & 0x43) | 0x440c;
            REG_DB_BG0CNT = (REG_DB_BG0CNT & 0x43) | 0x4610;
            REG_BG3CNT    = (REG_BG3CNT & 0x43) | 0x4004;
            REG_BG2CNT    = (REG_BG2CNT & 0x43) | 0x4208;
            REG_BG1CNT    = (REG_BG1CNT & 0x43) | 0x440c;
            REG_BG0CNT    = (REG_BG0CNT & 0x43) | 0x4610;
            break;
        case 8:
            freeAllGfxSlotBuffers();
            closeAllWindows();
            initMainVramStacks(1, 0, 1, 1, 1);
            initSubVramStacks(1, 0, 1, 1, 1);
            GX_SetDispSelect(GX_DISP_SELECT_SUB_MAIN);
            GX_SetBankForBG(1);
            GX_SetBankForSubBG(4);
            GX_SetBankForOBJ(2);
            GX_SetBankForSubOBJ(8);
            GX_SetGraphicsMode(1, 3, 0);
            GXS_SetGraphicsMode(3);
            REG_DISPCNT    = (REG_DISPCNT & 0xFFCFFFEF) | 0x00200010;
            REG_DB_DISPCNT = (REG_DB_DISPCNT & 0xFFCFFFEF) | 0x00200010;
            setMainLayersShown(0x1F);
            setSubLayersShown(0x1F);
            setMainBgPriorities(3, 1, 0, 2);
            setSubBgPriorities(3, 2, 1, 0);
            GX_SetBGScrOffset(0);
            GX_SetBGCharOffset(0);
            GX_SetBankForBGExtPltt(0x10);
            GX_SetBankForOBJExtPltt(0x20);
            GX_SetBankForSubBGExtPltt(0x80);
            GX_SetBankForSubOBJExtPltt(0x100);
            REG_DB_BG0CNT = (REG_DB_BG0CNT & 0x43) | 0x4004;
            REG_DB_BG1CNT = (REG_DB_BG1CNT & 0x43) | 0x4208;
            REG_DB_BG2CNT = (REG_DB_BG2CNT & 0x43) | 0x440c;
            REG_DB_BG3CNT = (REG_DB_BG3CNT & 0x43) | 0x4614;
            REG_BG0CNT    = (REG_BG0CNT & 0x43) | 0x4004;
            REG_BG1CNT    = (REG_BG1CNT & 0x43) | 0x4208;
            REG_BG3CNT    = (REG_BG3CNT & 0x43) | 0x440c;
            REG_BG2CNT    = (REG_BG2CNT & 0x43) | 0x4610;
            break;
        case 9:
            freeAllGfxSlotBuffers();
            closeAllWindows();
            initMainVramStacks(1, 0, 1, 1, 1);
            initSubVramStacks(1, 0, 1, 1, 1);
            GX_SetDispSelect(GX_DISP_SELECT_SUB_MAIN);
            GX_SetBankForBG(1);
            GX_SetBankForSubBG(4);
            GX_SetBankForOBJ(2);
            GX_SetBankForSubOBJ(8);
            GX_SetGraphicsMode(1, 0, 0);
            GXS_SetGraphicsMode(0);
            REG_DISPCNT    = (REG_DISPCNT & 0xFFCFFFEF) | 0x00200010;
            REG_DB_DISPCNT = (REG_DB_DISPCNT & 0xFFCFFFEF) | 0x00200010;
            setMainLayersShown(0x1F);
            setSubLayersShown(0x1F);
            setMainBgPriorities(3, 2, 1, 0);
            setSubBgPriorities(3, 2, 1, 0);
            GX_SetBGScrOffset(0);
            GX_SetBGCharOffset(0);
            GX_SetBankForBGExtPltt(0x10);
            GX_SetBankForOBJExtPltt(0x20);
            GX_SetBankForSubBGExtPltt(0x80);
            GX_SetBankForSubOBJExtPltt(0x100);
            REG_DB_BG0CNT = (REG_DB_BG0CNT & 0x43) | 0x4004;
            REG_DB_BG1CNT = (REG_DB_BG1CNT & 0x43) | 0x4208;
            REG_DB_BG2CNT = (REG_DB_BG2CNT & 0x43) | 0x440c;
            REG_DB_BG3CNT = (REG_DB_BG3CNT & 0x43) | 0x4614;
            REG_BG0CNT    = (REG_BG0CNT & 0x43) | 0x4004;
            REG_BG1CNT    = (REG_BG1CNT & 0x43) | 0x4208;
            REG_BG2CNT    = (REG_BG2CNT & 0x43) | 0x440c;
            REG_BG3CNT    = (REG_BG3CNT & 0x43) | 0x4614;
            break;
        case 10:
            freeAllGfxSlotBuffers();
            closeAllWindows();
            initMainVramStacks(1, 0, 1, 1, 1);
            initSubVramStacks(1, 0, 1, 1, 1);
            GX_SetDispSelect(GX_DISP_SELECT_SUB_MAIN);
            GX_SetBankForBG(1);
            GX_SetBankForSubBG(4);
            GX_SetBankForOBJ(2);
            GX_SetBankForSubOBJ(8);
            GX_SetGraphicsMode(1, 0, 0);
            GXS_SetGraphicsMode(0);
            REG_DISPCNT    = (REG_DISPCNT & 0xFFCFFFEF) | 0x00200010;
            REG_DB_DISPCNT = (REG_DB_DISPCNT & 0xFFCFFFEF) | 0x00200010;
            setMainLayersShown(0x1F);
            setSubLayersShown(0x1F);
            setMainBgPriorities(0, 2, 1, 3);
            setSubBgPriorities(3, 2, 1, 0);
            GX_SetBGScrOffset(0);
            GX_SetBGCharOffset(0);
            GX_SetBankForBGExtPltt(0x10);
            GX_SetBankForOBJExtPltt(0x20);
            GX_SetBankForSubBGExtPltt(0x80);
            GX_SetBankForSubOBJExtPltt(0x100);
            REG_DB_BG0CNT = (REG_DB_BG0CNT & 0x43) | 0x4004;
            REG_DB_BG1CNT = (REG_DB_BG1CNT & 0x43) | 0x4208;
            REG_DB_BG2CNT = (REG_DB_BG2CNT & 0x43) | 0x440c;
            REG_DB_BG3CNT = (REG_DB_BG3CNT & 0x43) | 0x4614;
            REG_BG3CNT    = (REG_BG3CNT & 0x43) | 0x4614;
            REG_BG1CNT    = (REG_BG1CNT & 0x43) | 0x4208;
            REG_BG2CNT    = (REG_BG2CNT & 0x43) | 0x440c;
            REG_BG0CNT    = (REG_BG0CNT & 0x43) | 0x4004;
            break;
        case 12:
            initSubVramStacks(1, 1, 1, 1, 1);
            GX_SetBankForSubBG(4);
            GX_SetBankForSubOBJ(8);
            GX_SetGraphicsMode(1, 0, 0);
            GXS_SetGraphicsMode(0);
            REG_DB_DISPCNT = (REG_DB_DISPCNT & 0xFFCFFFEF) | 0x00200010;
            setSubLayersShown(0x1F);
            setSubBgPriorities(0, 1, 3, 2);
            GX_SetBGScrOffset(0);
            GX_SetBGCharOffset(0);
            GX_SetBankForSubBGExtPltt(0x80);
            GX_SetBankForSubOBJExtPltt(0x100);
            REG_DB_BG2CNT = (REG_DB_BG2CNT & 0x43) | 0x4004;
            REG_DB_BG3CNT = (REG_DB_BG3CNT & 0x43) | 0x4208;
            REG_DB_BG1CNT = (REG_DB_BG1CNT & 0x43) | 0x440c;
            REG_DB_BG0CNT = (REG_DB_BG0CNT & 0x43) | 0x4614;
            break;
        default:
            break;
    }
}

/* Counts the Digimon kept. */
s32 countKeptDigimon(void) {
    s32 i;
    s32 count = 0;
    struct Digimon *digimon;

    for (i = 0; i < 40; i++) {
        digimon = getDigimonAt(i);
        if (digimon->id != 0) {
            count++;
        }
    }
    return count;
}

/* Returns where a Digimon is: PLACE_PARTY, PLACE_GROUP, PLACE_ELSEWHERE, or
 * 99 when there is no such Digimon. */
s32 getDigimonPlace(s32 id) {
    s32 slot;
    s32 group;

    if (getDigimon(id) == NULL) {
        return PLACE_NONE;
    }
    slot  = getDigimonPartySlot(id);
    group = getDigimonFarmId(id);
    if (slot != -1) {
        return PLACE_PARTY;
    }
    if (group != 0) {
        return PLACE_GROUP;
    }
    return PLACE_ELSEWHERE;
}

/* Returns where a Digimon sorts: its party slot, 100 plus the place of its
 * group, 200 elsewhere, or 9999 when there is no such Digimon. */
s32 getDigimonSortPlace(s32 id) {
    s32 order;
    s32 place;

    if (getDigimon(id) == NULL) {
        return ORDER_NONE;
    }
    order = getDigimonPartySlot(id);
    place = getDigimonFarmPlace(id);
    if (order == -1) {
        if (place != -1) {
            order = place + ORDER_IN_GROUP;
        } else {
            order = ORDER_ELSE;
        }
    }
    return order;
}

/* Counts the Digimon kept that are of a species. */
s32 countDigimonOfSpecies(s32 species) {
    s32 i;
    s32 count = 0;
    struct Digimon *digimon;

    for (i = 0; i < 40; i++) {
        digimon = getDigimonAt(i);
        if (digimon->id != 0 && digimon->species == species) {
            count++;
        }
    }
    return count;
}

/* Counts the Digimon kept with a value of unk1D. */
s32 countDigimonWithUnk1D(s32 value) {
    s32 i;
    s32 count = 0;
    struct Digimon *digimon;

    for (i = 0; i < 40; i++) {
        digimon = getDigimonAt(i);
        if (digimon->id != 0 && digimon->unk1D == value) {
            count++;
        }
    }
    return count;
}

/* Counts the Digimon kept with a value of unk1A. */
s32 countDigimonWithUnk1A(s32 value) {
    s32 i;
    s32 count = 0;
    struct Digimon *digimon;

    for (i = 0; i < 40; i++) {
        digimon = getDigimonAt(i);
        if (digimon->id != 0 && digimon->unk1A == value) {
            count++;
        }
    }
    return count;
}

/* Counts the Digimon kept at a stage, Armor counting as Ultimate. */
s32 countDigimonAtStage(u8 stage) {
    s32 i;
    s32 count;
    struct Digimon *digimon;
    u8 digimonStage;

    if (stage == STAGE_ARMOR) {
        stage = STAGE_ULTIMATE;
    }
    for (count = 0, i = 0; i < 40; i++) {
        digimon      = getDigimonAt(i);
        digimonStage = digimon->stage;
        if (digimonStage == STAGE_ARMOR) {
            digimonStage = STAGE_ULTIMATE;
        }
        if (digimon->id != 0 && digimonStage == stage) {
            count++;
        }
    }
    return count;
}

/* Returns the key of a species (data_02111bf8): the forms of a species share
 * it, and findSpeciesByKey finds the first species with a key. */
s32 getSpeciesKey(s32 species) {
    return data_02111bfc[species][0];
}

/* Returns the first species with a key of getSpeciesKey, or -1. */
s32 findSpeciesByKey(s32 key) {
    s32 i;

    for (i = 0; i < SPECIES_COUNT; i++) {
        if (data_02111bf8[i][1] == key) {
            return i;
        }
    }
    return -1;
}

/* Returns the number of a species in data_02111bf8, 0 for a second form. */
s32 getSpeciesFormNumber(s32 species) {
    return data_02111c00[species][0];
}

/* Returns data_02111bf8's unkC of a species. */
s32 getSpeciesUnkC(s32 species) {
    return data_02111c04[species * 8];
}

/* Returns data_02111bf8's unkE of a species. */
u16 getSpeciesUnkE(s32 species) {
    return data_02111c06[species * 8];
}

/* Returns the stage of a species, by the ranges of the species ids. */
s32 getSpeciesStage(s32 species) {
    if (species >= 0 && species < 12) {
        return STAGE_IN_TRAINING;
    }
    if (species >= 12 && species < 66) {
        return STAGE_ROOKIE;
    }
    if (species >= 66 && species < 130) {
        return STAGE_CHAMPION;
    }
    if (species >= 130 && species < 144) {
        return STAGE_ARMOR;
    }
    if (species >= 144 && species < 228) {
        return STAGE_ULTIMATE;
    }
    if (species >= 228 && species < 426) {
        return STAGE_MEGA;
    }
    return STAGE_IN_TRAINING;
}

/* Returns the stage Armor counts as, or the stage itself; 3 for Armor, 4 for
 * Mega. */
s32 getSpeciesEffectiveStage(s32 stage) {
    switch (stage) {
        case STAGE_IN_TRAINING:
            return 0;
        case STAGE_ROOKIE:
            return 1;
        case STAGE_CHAMPION:
            return 2;
        case STAGE_ULTIMATE:
        case STAGE_ARMOR:
            return 3;
        case STAGE_MEGA:
            return 4;
    }
    /* Invalid stages never return. */
    for (;;) {
    }
}

/* Returns byte 3 of a species' record, or -1 for an id out of range. */
s32 getSpeciesRecordByte3(s32 species) {
    struct SpeciesData *record;

    if (species < 0 || species >= 426) {
        return -1;
    }
    record = loadSpeciesData(species);
    return record->unk3;
}
