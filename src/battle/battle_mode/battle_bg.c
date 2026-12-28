#include "battle/battle_mode/battle_bg.h"
#include "battle/ability_bonus.h"
#include "battle/battle_mode/battle.h"
#include "battle/battle_mode/battle_map.h"
#include "battle/battle_mode/data.h"
#include "battle/battle_mode/map_scroll.h"
#include "battle/battle_mode/panels.h"
#include "battle/battle_mode/turn_order.h"
#include "battle/battle_state.h"
#include "battle/characters/chr_system.h"
#include "battle/characters/fade_sprite_slot.h"
#include "battle/characters/move_script.h"
#include "battle/sprite_slots.h"
#include "battle/unit_panel_draw.h"
#include "battle/unit_panels.h"
#include "engine/bg/bg_layers.h"
#include "engine/data.h"
#include "engine/debug/debug_print.h"
#include "engine/digimon/game_data.h"
#include "engine/gfx/gfx_files.h"
#include "engine/libs.h"
#include "engine/palette/palette_fade.h"
#include "engine/system/display.h"
#include "engine/text/font.h"
#include "menus/widgets/text_list.h"
#include "nitro/g2.h"
#include "nitro/g2d.h"
#include "nitro/gx.h"
#include "title/title_menu.h"

/* Sets the sub screen's BG3 control and mode for subBg3Setup's three setups. */
void applySubBg3Setup(void) {
    if (BATTLE->subBg3Setup == 0) {
        GXS_SetGraphicsMode(0);
        REG_DB_BG3CNT = (u16) ((REG_DB_BG3CNT & 0x43) | 0x4);
    } else if (BATTLE->subBg3Setup == 1) {
        GXS_SetGraphicsMode(3);
        REG_DB_BG3CNT = (u16) ((REG_DB_BG3CNT & 0x43) | 0x4004);
    } else if (BATTLE->subBg3Setup == 2) {
        GXS_SetGraphicsMode(0);
        REG_DB_BG3CNT = (u16) ((REG_DB_BG3CNT & 0x43) | 0x84);
    }
}

/* Sets the main screen's blending from mainBlend, at the vblank. */
void applyBattleMainBlend(void) {
    G2_SetBlendAlpha(BATTLE->mainBlend.plane1, BATTLE->mainBlend.plane2, BATTLE->mainBlend.ev1, BATTLE->mainBlend.ev2);
}

/* Sets the sub screen's blending from subBlend, at the vblank. */
void applyBattleSubBlend(void) {
    G2S_SetBlendAlpha(BATTLE->subBlend.plane1, BATTLE->subBlend.plane2, BATTLE->subBlend.ev1, BATTLE->subBlend.ev2);
}

/* Changes the sub screen's blend weights to subBlend's, at the vblank. */
void applyBattleSubBlendWeights(void) {
    G2S_ChangeBlendAlpha(BATTLE->subBlend.ev1, BATTLE->subBlend.ev2);
}

/* Turns the main screen's blending off, at the vblank. */
void applyBattleMainBlendOff(void) {
    G2_BlendNone();
}

/* Turns the sub screen's blending off, at the vblank. */
void applyBattleSubBlendOff(void) {
    G2S_BlendNone();
}

/* Fills each of the five slots' adjacent abilities from the units before and
 * after it in units, when they are present and alive. */
void updateAdjacentAbilities(s8 *units) {
    struct BattleStats *stats;
    struct SpeciesData *species;
    s8 *slot;
    s32 i;

    for (i = 0; i < 5; i++) {
        slot                                    = &units[i];
        BATTLE->adjacentAbilities[i].effect     = 0;
        BATTLE->adjacentAbilities[i].value      = 0;
        BATTLE->adjacentAbilities[i].nextEffect = 0;
        BATTLE->adjacentAbilities[i].nextValue  = 0;
        if (units[i] == -1) {
            continue;
        }
        if (i > 0 && slot[-1] != -1) {
            stats = &BATTLE->units[slot[-1]].stats;
            if (stats->hp > 0) {
                species                             = loadSpeciesData(stats->id);
                BATTLE->adjacentAbilities[i].effect = getAbilityEffect(species->unk28);
                BATTLE->adjacentAbilities[i].value  = getAbilityValue(species->unk28, 0);
            }
        }
        if (i < 4 && slot[1] != -1) {
            stats = &BATTLE->units[slot[1]].stats;
            if (stats->hp > 0) {
                species                                 = loadSpeciesData(stats->id);
                BATTLE->adjacentAbilities[i].nextEffect = getAbilityEffect(species->unk28);
                BATTLE->adjacentAbilities[i].nextValue  = getAbilityValue(species->unk28, 0);
            }
        }
    }
}

/* Clears the third part of each stat of the side's units, then adds the
 * adjacent slots' ability values to the matching stat of each unit. */
void applyAdjacentAbilityBonuses(s32 side) {
    struct BattleUnit *unit;
    struct BattleStats *stats;
    s32 unitIndex;
    s32 first;
    s32 i;
    long j;

    first = side == 0 ? 0 : FIRST_ENEMY_UNIT;
    for (i = 0, unitIndex = first; i < UNITS_PER_SIDE; i++, unitIndex++) {
        if ((&BATTLE->units[first])[i].unk00 != -1) {
            stats = &BATTLE->units[(u32) unitIndex].stats;
            for (j = 0; j <= 3; j++) {
                stats->statParts[j][2] = 0;
            }
        }
    }
    for (i = 0; i < 3; i++) {
        unitIndex = BATTLE->unitOrder[side][i];
        if (unitIndex == -1) {
            continue;
        }
        unit  = &BATTLE->units[unitIndex];
        stats = &unit->stats;
        for (j = 0; j < 5; j++) {
            if (unit->unk01 & (0x10 >> j)) {
                if (BATTLE->adjacentAbilities[j].effect != 0) {
                    stats->statParts[BATTLE->adjacentAbilities[j].effect - 1][2] += BATTLE->adjacentAbilities[j].value;
                }
                if (BATTLE->adjacentAbilities[j].nextEffect != 0) {
                    stats->statParts[BATTLE->adjacentAbilities[j].nextEffect - 1][2] += BATTLE->adjacentAbilities[j].nextValue;
                }
                break;
            }
        }
    }
}

/* Finds the units of one side in the first three slots of its order and
 * places each in the result slot of its mode bit in unk01, -1 for none. */
void fillUnitsByModeBit(s32 side, s8 *units) {
    struct BattleUnit *unit;
    s32 unitIndex;
    s32 i;
    s32 j;

    for (i = 0; i < 5; i++) {
        units[i] = -1;
    }
    for (i = 0; i < 3; i++) {
        unitIndex = BATTLE->unitOrder[side][i];
        if (unitIndex != -1) {
            unit = &BATTLE->units[unitIndex];
            if (unit->stats.hp > 0) {
                for (j = 0; j < 5; j++) {
                    if (unit->unk01 & (0x10 >> j)) {
                        units[j] = unitIndex;
                        break;
                    }
                }
            }
        }
    }
}

/* Updates the sprite slots. */
void updateBattleSpriteSlots(void) {
    updateSpriteSlots();
}

/* Sets up the sprite slots. */
void initBattleSpriteSlots(void) {
    initSpriteSlots();
}

/* Updates the unit panels. */
void updateBattleUnitPanels(void) {
    updateUnitPanels();
}

/* Sets up the unit panels. */
void initBattleUnitPanels(void) {
    initUnitPanels();
}

/* Frees the unit panels' texts. */
void freeBattleUnitPanelTexts(void) {
    freeUnitPanelTexts();
}

/* Hands a unit's panel to bindUnitPanel. */
void attachUnitPanel(s8 unit) {
    bindUnitPanel(unit);
}

/* Shows a unit's panel at (x, y). */
void showUnitPanel(s8 unit, s16 x, s16 y) {
    showUnitPanelAt(unit, x, y);
}

/* Takes a unit's panel off the screen. */
void takeUnitPanelOff(s8 unit) {
    hideUnitPanel(unit);
}

/* Moves a unit's panel to (x, y). */
void moveUnitPanelTo(s8 unit, s16 x, s16 y) {
    layoutUnitPanelAt(unit, x, y);
}

/* Sets the priority of a unit's panel's sprites. */
void setUnitPanelPriority(s8 unit, s32 priority) {
    applyUnitPanelPriority(unit, priority);
}

/* Sets up a unit's panel for the Digimon id, with its maximum HP and MP. */
void setupUnitPanelStatus(s8 unit, s32 id, s16 maxHp, s16 maxMp) {
    initUnitPanelStatus(unit, id, maxHp, maxMp);
}

/* Sets up the battle's screens: the map and its scroll, the battle characters,
 * BG effects, list sprites and move scripts, the backgrounds and the map's
 * scroll limits. */
void initBattleScreens(void) {
    startBattleMapScroll();
    clearBattleChrState();
    initMainBattleChrs(0);
    initSubBattleChrs(0x280);
    loadBattleMap(getBattleBgId(), 0x87, 0x3C);
    initBgEffects();
    clearListSprites();
    initMoveScripts();
    initTextLists();
    stopDebugPrint();
    G2S_SetBG0Control(1, 0, 6, 6, 0);
    loadMainFontEntry(2, 1, 0xA);
    loadMainFontEntry(1, 2, 0x10);
    loadMainFontEntry(4, 3, 0x10);
    loadMainFontEntry(5, 4, 0x10);
    loadSubFontEntry(2, 5, 0xC);
    loadSubFontEntry(1, 6, 0xE);
    loadSubFontEntry(4, 7, 0xE);
    loadSubFontEntry(5, 8, 0xE);
    loadSubFontEntry(1, 9, 0x10);
    loadSubFontEntry(4, 0xA, 0x10);
    loadSubFontEntry(5, 0xB, 0x10);
    /* The map's size in pixels less the screen's. */
    BATTLE->maxScrollX = BATTLE_MAP_SCROLL.width[0] * 8 - 256;
    BATTLE->maxScrollY = BATTLE_MAP_SCROLL.height[0] * 8 - 192;
    BATTLE->unk4562    = 3;
    BATTLE->unk4563    = 1;
}

/* Loads the battle's backgrounds. */
void loadBattleBgs(void) {
    struct BattleBg *bg;
    s32 size;

    setMainWindowBackgrounds(1, 1);
    loadBattleBgGraphics(1, &BATTLE->unk088C.gfx);
    loadBattleBgGraphics(0x63, &BATTLE->unk0AA8.gfx);
    loadBattleBgGraphics(0, &BATTLE->unk0CC4.gfx);
    loadBattleBgGraphics(0xA, &BATTLE->unk0EE0.gfx);
    loadBattleBgGraphics(0x38, &BATTLE->unk1750.gfx);
    bg         = &BATTLE->unk1750;
    bg->unk218 = loadMainBgChars(1, -1, bg->gfx.chars);
    loadBattleBgGraphics(0x37, &BATTLE->unk10FC.gfx);
    bg         = &BATTLE->unk10FC;
    bg->unk218 = loadMainBgChars(1, -1, bg->gfx.chars);
    size       = getPaletteSize((s32) bg->gfx.paletteFile, bg->gfx.palette);
    loadMainPalette(0xF0, (u16) (size >> 1), (s32) bg->gfx.palette->pRawData);
    setMainBgOffset(1, 0, 0);
    setMainBgPriorities(2, 0, 1, 3);
    setupBattleSubBgs();
    initDisplayedUnitPanels();
    initBattlePanels();
}

/* The overlay 2 data object sections, in mwccarm's section order. */
struct WindowLayout data_ov002_02259d08 = {
    15, 8, {1, 3, 0, 0, 65535, 2, 0, 0, 13, 6, 0, 0, (void *) 0xffffffffu, (void *) 0xffffffffu, 0, 0}};
s32 data_ov002_02259d34[69] = {21, 21, 21, 22, 22, 22, 23, 23, 23, 24, 24, 24, 25, 26, 26, 26, 27, 27, 27, 28, 28, 28, 29,
                               29, 29, 30, 30, 30, 31, 31, 31, 32, 32, 32, 33, 33, 33, 34, 34, 34, 35, 35, 35, 36, 36, 36,
                               37, 38, 38, 38, 39, 39, 39, 40, 41, 41, 41, 42, 42, 42, 43, 43, 43, 44, 44, 44, 45, 46, 47};
