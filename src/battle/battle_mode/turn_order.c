#include "battle/battle_mode/turn_order.h"
#include "battle/battle_mode/battle.h"
#include "battle/battle_mode/battle_bg.h"
#include "battle/battle_mode/data.h"
#include "battle/battle_mode/map_scroll.h"
#include "battle/battle_state.h"
#include "battle/characters/chr.h"
#include "battle/equip_bonus.h"
#include "battle/exp_level_up.h"
#include "battle/link_party.h"
#define queueSlotSprite queueSlotSprite_s16
#include "battle/sprite_slots.h"
#undef queueSlotSprite
#include "battle/battle_mode/panels.h"
#include "battle/unit_panel_draw.h"
#include "battle/unit_panels.h"
#include "engine/bg/bg_affine.h"
#include "engine/bg/bg_layers.h"
#include "engine/digimon/game_data.h"
#include "engine/digimon/species_flags.h"
#include "engine/gfx/gfx_files.h"
#include "engine/input/touch.h"
#include "engine/libs.h"
#include "engine/palette/palette_fade.h"
#include "engine/save/game_state.h"
#include "engine/system/display.h"
#include "engine/system/display_modes.h"
#include "engine/system/system.h"
#include "engine/text/expand_text.h"
#include "engine/text/font.h"
#include "engine/text/print_text.h"
#include "engine/text/text_banks.h"
#include "engine/text/text_object.h"
#include "engine/text/window_text.h"
#include "engine/ui/gauge.h"
#include "link/link_screen.h"
#include "nitro/g2d.h"
#include "nitro/pad.h"

/* match depends on u16 sprite ids and palettes: the callers widen them from
 * int, as sprite_slots.h's s16 declaration would sign-extend them instead. */
s32 queueSlotSprite(u16 spriteId, s16 x, s16 y, u16 palette, u16 unk12, s32 handle);

/* The panels' helpers in panels.c, not declared in panels.h yet. */
void clearBattlePanelSprites(void);
void initBattlePanelDisplay(void);
void updateUnitPanelStatus(s8 unit, s32 unk);
void setupBattlePanel(u8 index, s16 x, s16 y);

/* The stat bonuses' declarations in ability_bonus.h take a Digimon pointer
 * these callers leave out; the functions look it up by kind. */
s32 getAttackBonus();
s32 getDefenseBonus();
s32 getSpiritBonus();
s32 getSpeedBonus();
s32 getHitRateBonus();
s32 getDodgeRateBonus();
s32 getCriticalRateBonus();
s32 getSkillDamageBonus();
s32 getStatusResistBonus();
s32 getSkillElementResistBonus();

/* The battle's other data, not declared in data.h yet. */
extern s32 data_ov002_02258a98[];
extern s32 data_ov002_02258ab8[];
extern s16 data_ov002_02258ac8[][2];
extern u16 data_ov002_02258ad8[];
extern s16 data_ov002_02258aa8[][2];
extern s16 data_ov002_02258ae8[][2];
extern s16 data_ov002_02258af8[][2];
extern u16 data_ov002_022589f4[];
extern s16 data_ov002_02258af8[][2];
extern s16 data_ov002_02258b3c[][2];
extern s16 data_ov002_02258b50[][2];
extern u16 data_ov002_022589ec[];
extern u16 data_ov002_02258e6c[];
extern s16 data_ov002_02258eb4[];
extern u16 data_ov002_02258efc[];
extern s32 data_ov002_02259d34[];
extern s16 data_ov002_0225a7b8[][2];
extern s16 data_ov002_02258a10[];
extern u8 data_ov002_0225a7b0[];
extern s16 data_ov002_02258c2c[][2];

/* match depends on these inline predicates returning BOOL: the original
 * materializes the flag tests. */
static inline BOOL isBattleFlag0x8Set(void) {
    if (getBattleFlags() & 0x8) {
        return TRUE;
    }
    return FALSE;
}

static inline BOOL isBattleFlag0x8Clear(void) {
    if (!(getBattleFlags() & 0x8)) {
        return TRUE;
    }
    return FALSE;
}

/* A battle skill slot's halfword range field at 0x20. BattleSkillSlot names
 * its last three bytes as unk3[3], but its code uses the halfword at +4. */
struct BattleSkillSlotView {
    s16 id;
    u8 unk2;
    u8 unk3;
    u16 unk4;
};

struct BattleStatsSkillsView {
    u8 pad[0x1C];
    struct BattleSkillSlotView skills[7];
};

/* Sets up the battle scene from the first enemy unit to act: places the
 * enemies' characters and sprites, scrolls to the first enemy's place, fills
 * the panels with the early turn order, and puts the battle's sprites in
 * place. */
void setupBattleScene(struct BattleTask *task) {
    s32 chr;
    s32 i;
    s32 j;
    s32 slot;
    u16 place;
    struct BattleUnit *unit;
    struct Turn *turn;
    u8 withSprite;
    s32 handle;
    u32 hide;

    withSprite = (BATTLE->unk4F08[0x551] == 0);
    slot       = 0;
    unit       = &BATTLE->units[FIRST_ENEMY_UNIT];
    for (i = FIRST_ENEMY_UNIT; i < BATTLE_UNIT_COUNT; unit++, i++) {
        if (unit->unk00 == -1) {
            continue;
        }
        for (j = 0; j < 5; j++) {
            if ((0x10 >> j) == unit->unk01) {
                place = j;
                break;
            }
        }
        chr = getSpeciesFormNumber(unit->stats.id);
        if (chr == 0xFFFF) {
            continue;
        }
        placeMainBattleChr((u16) chr, -1, -1, slot, slot, place, BATTLE->unk4F08[0x551], withSprite);
        playMainBattleChrSeq(slot, 0, -1);
        hide = (BATTLE->unk4F08[0x551] == 1 && unit->unk04 != getSpeciesGroupFirstId(unit->unk04));
        if (hide == 0) {
            handle = i + 0x8A;
            queueSlotSprite(getSpeciesUnkE(unit->stats.id), (s16) (data_ov002_02258b50[place][0] - 8),
                            data_ov002_02258b50[place][1], (u16) (i - FIRST_ENEMY_UNIT), 0, handle);
            if ((i - FIRST_ENEMY_UNIT) & 1) {
                setSlotSpriteUnk29(handle, 1);
            }
            addSpeciesFirstCount(unit->stats.id, 1);
        } else {
            clearMainBattleChrFlags(slot, 0x10);
        }
        slot = (u8) (slot + 1);
    }
    for (i = 0, unit = &BATTLE->units[FIRST_ENEMY_UNIT]; i < 6; i++, unit++) {
        if (unit->unk00 == -1) {
            continue;
        }
        if (BATTLE->unk4F08[0x551] != 0) {
            if (BATTLE->unk4F08[0x551] != 1) {
                continue;
            }
            if (unit->unk04 != getSpeciesGroupFirstId(unit->unk04)) {
                continue;
            }
        }
        for (j = 0; j < 5; j++) {
            if ((unit->unk01 & (0x10 >> j)) != 0) {
                break;
            }
        }
        break;
    }
    setMapScroll(data_ov002_02258a10[j], 0x3C);
    if (BATTLE->unk4F08[0x551] == 1) {
        BATTLE->unk4F08[0x553] = 1;
    } else {
        BATTLE->unk4F08[0x553] = slot;
    }
    task->turn = 0;
    turn       = &BATTLE->turns[0];
    for (i = 0; i < TURN_COUNT; i++, turn++) {
        if (turn->unit <= 2 || turn->unit >= 6) {
            setFirstUnitPanelUnit(turn->unit);
            break;
        }
        task->turn++;
    }
    for (i = 0; i < 5; i++, turn++) {
        if (turn->unit <= 2 || turn->unit >= 6) {
            setUnitPanelUnit((u8) i, turn->unit);
            data_ov002_0225a7b0[i] = turn->unit;
        } else {
            i--;
        }
    }
    queueSlotSprite(0x11D, (s16) -0x68, 0x80, 0xF, 0, 0x80);
    setBattleMainBlend(2, 0x38, 0x1F, 6);
    queueSlotSprite(0x3CA, 0x78, 0x30, 5, 0, 0x9B);
    queueSlotSprite(0x3CB, 0xBC, 0x30, 5, 0, 0x9C);
    queueSlotSprite(0x3CC, 0x78, 0x40, 5, 0, 0x9D);
    queueSlotSprite(0x14B, 0xBA, 0x40, 5, 0, 0x9E);
    for (i = 0; i < 8; i++) {
        queueSlotSprite(data_ov002_02258ad8[i], 0xE0, 0x40, 6, 0, i + 0x9F);
    }
    queueSlotSprite(0x3D2, 0x78, 0x10, 4, 0, 0xA7);
    if (isLinkBattle()) {
        showMainLinkIcon(7, 0xF);
    }
}

/* Fills the battle unit from the party member or enemy it stands for and
 * says whether it has one. */
u8 fillBattleUnitFromSource(u8 unit) {
    struct BattleUnit *battleUnit;
    s32 *party;
    s32 i;
    u8 count;
    u8 index;
    u8 result;
    s32 j;

    battleUnit = &BATTLE->units[unit];
    result     = 0;
    if (unit <= LAST_ALLY_UNIT) {
        if ((isLinkBattle() || isBattleFlag0x8Set()) && unit <= 2) {
            result = 1;
        } else if (isLocalBattle() && isBattleFlag0x8Clear()) {
            result = 1;
        }
    } else {
        if (isLinkBattle() && unit <= 8) {
            result = 3;
        } else {
            result = 2;
        }
    }
    if (result == 1) {
        party = getPartySlots();
        count = 0;
        for (i = 0; i < 10; i++, party++) {
            if (*party == 0) {
                continue;
            }
            if (unit == count) {
                battleUnit->unk00 = count;
                battleUnit->unk04 = *party;
                if (i < 5) {
                    battleUnit->unk01 = (u8) (0x10 >> i);
                } else {
                    battleUnit->unk01 = (u8) (4 >> (count - 3));
                }
                return 1;
            }
            count++;
        }
    } else if (result == 2) {
        index = 6;
        if (isLocalBattle()) {
            for (j = 0; j < 5; j++) {
                if (BATTLE->unk0004[j] != -1 && BATTLE->unk0004[j] != 0xFFFF) {
                    if (unit == index) {
                        battleUnit->unk00 = unit;
                        battleUnit->unk04 = BATTLE->unk0004[j];
                        battleUnit->unk01 = (u8) (0x10 >> j);
                        return 1;
                    }
                    index++;
                }
            }
        }
    } else if (result == 3) {
        party = getLinkPartyIds();
        index = 6;
        for (j = 0; j < 5; j++, party++) {
            if (*party == 0) {
                continue;
            }
            if (unit == index) {
                battleUnit->unk00 = index;
                battleUnit->unk04 = *party;
                battleUnit->unk01 = (u8) (0x10 >> j);
                return 1;
            }
            index++;
        }
    }
    battleUnit->unk00 = -1;
    return 0;
}

/* Sets up a battle unit's stats from the Digimon or enemy it stands for:
 * its levels, HP and MP, the four stats and their bonuses, hit and dodge
 * rates, element and status resistances, skills, abilities and link battle
 * adjustments. */
void initBattleUnitStats(u8 unit) {
    /* match depends on the declaration order and on the link branch's own
     * digimon, species and count variables, which give the original's
     * registers; scaled gives its division registers. */
    s32 scaled;
    u8 value;
    s32 factor;
    s32 i;
    struct BattleStats *stats;
    s32 count;
    struct Digimon *digimon;
    struct SkillData *skill;
    struct EnemyData *enemy;
    s32 roll;
    struct BattleUnit *battleUnit;
    struct SpeciesData *species;
    struct Digimon *linkDigimon;
    struct SpeciesData *linkSpecies;
    s32 linkCount;

    battleUnit   = &BATTLE->units[unit];
    stats        = &battleUnit->stats;
    stats->unk04 = 0;
    if (unit <= LAST_ALLY_UNIT) {
        digimon                = (struct Digimon *) getDigimon(battleUnit->unk04);
        species                = loadSpeciesData(digimon->species);
        stats->id              = digimon->species;
        stats->unk05           = digimon->unk1A;
        stats->unk06[0]        = digimon->level;
        stats->hp              = digimon->hp;
        stats->maxHp           = digimon->maxHp;
        stats->mp              = digimon->mp;
        stats->maxMp           = digimon->maxMp;
        stats->statParts[0][0] = digimon->attack;
        stats->statParts[0][0] += getAttackBonus(DIGIMON_KIND_OWN, battleUnit->unk04);
        stats->statParts[1][0] = digimon->defense;
        stats->statParts[1][0] += getDefenseBonus(DIGIMON_KIND_OWN, battleUnit->unk04);
        stats->statParts[2][0] = digimon->spirit;
        stats->statParts[2][0] += getSpiritBonus(DIGIMON_KIND_OWN, battleUnit->unk04);
        stats->statParts[3][0] = digimon->speed;
        stats->statParts[3][0] += getSpeedBonus(DIGIMON_KIND_OWN, battleUnit->unk04);
        if (isLinkBattle()) {
            value = getLinkBattleOption(0);
            if (value >= 1) {
                if (value == 1) {
                    factor = 0x5A;
                } else if (value == 2) {
                    factor = 0x46;
                } else if (value == 3) {
                    factor = 0x32;
                }
                scaled                 = stats->maxHp * factor;
                stats->maxHp           = scaled / 100;
                stats->hp              = stats->maxHp;
                scaled                 = stats->maxMp * factor;
                stats->maxMp           = scaled / 100;
                stats->mp              = stats->maxMp;
                scaled                 = stats->statParts[0][0] * factor;
                stats->statParts[0][0] = scaled / 100;
                scaled                 = stats->statParts[1][0] * factor;
                stats->statParts[1][0] = scaled / 100;
                scaled                 = stats->statParts[2][0] * factor;
                stats->statParts[2][0] = scaled / 100;
                scaled                 = stats->statParts[3][0] * factor;
                stats->statParts[3][0] = scaled / 100;
            }
        }
        stats->statParts[4][0] = 0;
        stats->statParts[4][0] += getHitRateBonus(DIGIMON_KIND_OWN, battleUnit->unk04);
        stats->statParts[5][0] = digimon->unk50;
        stats->statParts[5][0] += getDodgeRateBonus(DIGIMON_KIND_OWN, battleUnit->unk04);
        stats->unkBA              = digimon->unk70;
        stats->unk06[1]           = getCriticalRateBonus(DIGIMON_KIND_OWN, battleUnit->unk04);
        *(s16 *) &stats->unk06[2] = getSkillDamageBonus(DIGIMON_KIND_OWN, battleUnit->unk04);
        for (i = 1; i < 8; i++) {
            /* match depends on indexing from the row pointer: it gives the
             * original pointer induction at statParts[5] + i. */
            (&stats->statParts[5])[i][0] = ((s16 *) &digimon->history.unk50)[i];
            (&stats->statParts[5])[i][0] += getSkillElementResistBonus(DIGIMON_KIND_OWN, battleUnit->unk04, (u8) i);
        }
        for (i = 0; i < 6; i++) {
            ((s16 *) stats->unkAE)[i] = getStatusResistBonus(DIGIMON_KIND_OWN, battleUnit->unk04, (u8) i);
        }
        count = 0;
        for (i = 0; i < 7; i++) {
            skill = getSkillData(digimon->skills[i]);
            if (skill == NULL) {
                continue;
            }
            if (i < 4) {
                /* match depends on the two level checks: the original skips
                 * the second one only when the first finds the level too low. */
                if (((u8 *) &species->unk34)[i] <= stats->unk06[0]) {
                    goto addAllySkill;
                }
            }
            if (i < 4) {
                continue;
            }
        addAllySkill:
            ((struct BattleStatsSkillsView *) stats)->skills[count].id = digimon->skills[i];
            if (skill->mpCost <= stats->mp) {
                ((struct BattleStatsSkillsView *) stats)->skills[count].unk2 = 0;
            } else {
                ((struct BattleStatsSkillsView *) stats)->skills[count].unk2 = 1;
            }
            ((struct BattleStatsSkillsView *) stats)->skills[count].unk4 = skill->range.bytes[3];
            ((struct BattleStatsSkillsView *) stats)->skills[count].unk4 |= skill->range.bytes[2] << 8;
            if (skill->range.flags >> 31 == 0) {
                ((struct BattleStatsSkillsView *) stats)->skills[count].unk4 |= 0x80;
            } else {
                ((struct BattleStatsSkillsView *) stats)->skills[count].unk4 &= ~0x80;
            }
            count = (u8) (count + 1);
        }
        while (count < 7) {
            ((struct BattleStatsSkillsView *) stats)->skills[count].unk2 = 1;
            ((struct BattleStatsSkillsView *) stats)->skills[count].id   = -1;
            count++;
        }
        stats->unk58    = 0xFF;
        stats->unk59    = 0;
        stats->statKind = 0xFF;
        stats->statUnk  = 0;
        for (i = 0; i < 4; i++) {
            stats->abilities[i] = digimon->abilities[i];
        }
        stats->unkBC = digimon->unk72;
    } else {
        if (isLocalBattle()) {
            enemy     = getEnemyData(battleUnit->unk04);
            stats->id = ((struct SpeciesData *) enemy)->id;
            if (BATTLE->unk4F08[0x551] == 1) {
                if (((struct SpeciesData *) enemy)->id == getSpeciesGroupFirstId(((struct SpeciesData *) enemy)->id)) {
                    setSpeciesFlag7D0(((struct SpeciesData *) enemy)->id);
                }
            } else {
                setSpeciesFlag7D0(((struct SpeciesData *) enemy)->id);
            }
            stats->unk05           = enemy->unk03;
            stats->unk06[0]        = ((struct SpeciesData *) enemy)->level;
            stats->maxHp           = ((struct SpeciesData *) enemy)->hp;
            stats->hp              = stats->maxHp;
            stats->maxMp           = ((struct SpeciesData *) enemy)->mp;
            stats->mp              = stats->maxMp;
            stats->statParts[0][0] = enemy->attack;
            stats->statParts[0][0] += getAttackBonus(DIGIMON_KIND_ENEMY, battleUnit->unk04);
            stats->statParts[1][0] = enemy->defense;
            stats->statParts[1][0] += getDefenseBonus(DIGIMON_KIND_ENEMY, battleUnit->unk04);
            stats->statParts[2][0] = enemy->spirit;
            stats->statParts[2][0] += getSpiritBonus(DIGIMON_KIND_ENEMY, battleUnit->unk04);
            stats->statParts[3][0] = enemy->speed;
            stats->statParts[3][0] += getSpeedBonus(DIGIMON_KIND_ENEMY, battleUnit->unk04);
            if (stats->statParts[3][0] < 100) {
                roll = getRandomSigned(0xB);
            } else {
                roll = getRandomSigned(5);
            }
            /* match depends on this form: the original adds the percentage
             * increase, then subtracts and adds the old speed back. */
            stats->statParts[3][0] += stats->statParts[3][0] * (roll + 100) / 100 - stats->statParts[3][0];
            if (stats->statParts[3][0] <= 0) {
                stats->statParts[3][0] = 1;
            }
            stats->statParts[4][0] = 0;
            stats->statParts[4][0] += getHitRateBonus(DIGIMON_KIND_ENEMY, battleUnit->unk04);
            stats->statParts[5][0] = enemy->unk12;
            stats->statParts[5][0] += getDodgeRateBonus(DIGIMON_KIND_ENEMY, battleUnit->unk04);
            stats->unkBA              = 0x5A;
            stats->unk06[1]           = getCriticalRateBonus(DIGIMON_KIND_ENEMY, battleUnit->unk04);
            *(s16 *) &stats->unk06[2] = getSkillDamageBonus(DIGIMON_KIND_ENEMY, battleUnit->unk04);
            for (i = 1; i < 8; i++) {
                (&stats->statParts[5])[i][0] = enemy->skillResists[i];
                (&stats->statParts[5])[i][0] += getSkillElementResistBonus(DIGIMON_KIND_ENEMY, battleUnit->unk04, (u8) i);
            }
            for (i = 0; i < 6; i++) {
                ((s16 *) stats->unkAE)[i] = getStatusResistBonus(DIGIMON_KIND_ENEMY, battleUnit->unk04, (u8) i);
            }
            for (i = 0; i <= 4; i++) {
                ((struct BattleStatsSkillsView *) stats)->skills[i].unk2 = 1;
                if (enemy->skills[i] != 0xFFFF && enemy->skills[i] != -1) {
                    skill                                                    = getSkillData(enemy->skills[i]);
                    ((struct BattleStatsSkillsView *) stats)->skills[i].id   = enemy->skills[i];
                    ((struct BattleStatsSkillsView *) stats)->skills[i].unk2 = 0;
                    ((struct BattleStatsSkillsView *) stats)->skills[i].unk4 = skill->range.bytes[3];
                    ((struct BattleStatsSkillsView *) stats)->skills[i].unk4 |= skill->range.bytes[2] << 8;
                    if (skill->range.flags >> 31 == 0) {
                        ((struct BattleStatsSkillsView *) stats)->skills[i].unk4 |= 0x80;
                    } else {
                        ((struct BattleStatsSkillsView *) stats)->skills[i].unk4 &= ~0x80;
                    }
                }
            }
            stats->unk58    = 0xFF;
            stats->unk59    = 0;
            stats->statKind = 0xFF;
            stats->statUnk  = 0;
            for (i = 0; i < 4; i++) {
                stats->abilities[i] = enemy->abilities[i];
            }
        } else {
            linkDigimon            = getLinkPartyDigimon((s8) (unit - FIRST_ENEMY_UNIT));
            linkSpecies            = loadSpeciesData(linkDigimon->species);
            stats->id              = linkDigimon->species;
            stats->unk05           = linkDigimon->unk1A;
            stats->unk06[0]        = linkDigimon->level;
            stats->hp              = linkDigimon->hp;
            stats->maxHp           = linkDigimon->maxHp;
            stats->mp              = linkDigimon->mp;
            stats->maxMp           = linkDigimon->maxMp;
            stats->statParts[0][0] = linkDigimon->attack;
            stats->statParts[0][0] += getAttackBonus(DIGIMON_KIND_LINK, battleUnit->unk04);
            stats->statParts[1][0] = linkDigimon->defense;
            stats->statParts[1][0] += getDefenseBonus(DIGIMON_KIND_LINK, battleUnit->unk04);
            stats->statParts[2][0] = linkDigimon->spirit;
            stats->statParts[2][0] += getSpiritBonus(DIGIMON_KIND_LINK, battleUnit->unk04);
            stats->statParts[3][0] = linkDigimon->speed;
            stats->statParts[3][0] += getSpeedBonus(DIGIMON_KIND_LINK, battleUnit->unk04);
            value = getLinkBattleOption(1);
            if (value >= 1) {
                if (value == 1) {
                    factor = 0x5A;
                } else if (value == 2) {
                    factor = 0x46;
                } else if (value == 3) {
                    factor = 0x32;
                }
                scaled                 = stats->maxHp * factor;
                stats->maxHp           = scaled / 100;
                stats->hp              = stats->maxHp;
                scaled                 = stats->maxMp * factor;
                stats->maxMp           = scaled / 100;
                stats->mp              = stats->maxMp;
                scaled                 = stats->statParts[0][0] * factor;
                stats->statParts[0][0] = scaled / 100;
                scaled                 = stats->statParts[1][0] * factor;
                stats->statParts[1][0] = scaled / 100;
                scaled                 = stats->statParts[2][0] * factor;
                stats->statParts[2][0] = scaled / 100;
                scaled                 = stats->statParts[3][0] * factor;
                stats->statParts[3][0] = scaled / 100;
            }
            stats->statParts[4][0] = 0;
            stats->statParts[4][0] += getHitRateBonus(DIGIMON_KIND_LINK, battleUnit->unk04);
            stats->statParts[5][0] = linkDigimon->unk50;
            stats->statParts[5][0] += getDodgeRateBonus(DIGIMON_KIND_LINK, battleUnit->unk04);
            stats->unkBA              = linkDigimon->unk70;
            stats->unk06[1]           = getCriticalRateBonus(DIGIMON_KIND_LINK, battleUnit->unk04);
            *(s16 *) &stats->unk06[2] = getSkillDamageBonus(DIGIMON_KIND_LINK, battleUnit->unk04);
            for (i = 1; i < 8; i++) {
                (&stats->statParts[5])[i][0] = ((s16 *) &linkDigimon->history.unk50)[i];
                (&stats->statParts[5])[i][0] += getSkillElementResistBonus(DIGIMON_KIND_LINK, battleUnit->unk04, (u8) i);
            }
            for (i = 0; i < 6; i++) {
                ((s16 *) stats->unkAE)[i] = getStatusResistBonus(DIGIMON_KIND_LINK, battleUnit->unk04, (u8) i);
            }
            linkCount = 0;
            for (i = 0; i < 7; i++) {
                skill = getSkillData(linkDigimon->skills[i]);
                if (skill == NULL) {
                    continue;
                }
                if (i < 4) {
                    if (((u8 *) &linkSpecies->unk34)[i] <= stats->unk06[0]) {
                        goto addLinkSkill;
                    }
                }
                if (i < 4) {
                    continue;
                }
            addLinkSkill:
                ((struct BattleStatsSkillsView *) stats)->skills[linkCount].id = linkDigimon->skills[i];
                if (skill->mpCost <= stats->mp) {
                    ((struct BattleStatsSkillsView *) stats)->skills[linkCount].unk2 = 0;
                } else {
                    ((struct BattleStatsSkillsView *) stats)->skills[linkCount].unk2 = 1;
                }
                ((struct BattleStatsSkillsView *) stats)->skills[linkCount].unk4 = skill->range.bytes[3];
                ((struct BattleStatsSkillsView *) stats)->skills[linkCount].unk4 |= skill->range.bytes[2] << 8;
                if (skill->range.flags >> 31 == 0) {
                    ((struct BattleStatsSkillsView *) stats)->skills[linkCount].unk4 |= 0x80;
                } else {
                    ((struct BattleStatsSkillsView *) stats)->skills[linkCount].unk4 &= ~0x80;
                }
                linkCount = (u8) (linkCount + 1);
            }
            while (linkCount < 7) {
                ((struct BattleStatsSkillsView *) stats)->skills[linkCount].unk2 = 1;
                ((struct BattleStatsSkillsView *) stats)->skills[linkCount].id   = -1;
                linkCount++;
            }
            stats->unk58    = 0xFF;
            stats->unk59    = 0;
            stats->statKind = 0xFF;
            stats->statUnk  = 0;
            for (i = 0; i < 4; i++) {
                stats->abilities[i] = linkDigimon->abilities[i];
            }
            stats->unkBC = linkDigimon->unk72;
        }
    }
    updateUnitPanelStatus((s8) unit, 0);
    updateUnitPanelStatus((s8) unit, 0);
}

/* Gives each unit a turn interval from its speed: 200000 over its speed, or
 * stretched between the slowest and fastest units when they are far apart. */
void updateTurnIntervals(s32 reset) {
    s32 i;
    struct BattleUnit *unit;
    struct BattleStats *stats;
    s32 max;
    s32 speed;
    s32 scale;
    s32 min;
    s32 interval;
    s32 diff;

    /* match depends on unit being initialized before the scan loop. */
    unit = &BATTLE->units[0];
    min  = 10000;
    max  = 0;
    for (i = 0; i <= LAST_ENEMY_UNIT; i++, unit++) {
        if (unit->unk00 != -1) {
            stats = &unit->stats;
            speed = stats->statParts[3][0] + stats->statParts[3][1] + stats->statParts[3][2];
            if (speed <= 0) {
                speed = 1;
            }
            if (speed < min) {
                min = speed;
            }
            if (max < speed) {
                max = speed;
            }
        }
    }
    unit = &BATTLE->units[0];
    if (min * 5 <= max) {
        scale = _s32_div_f(min * 4000, max - min);
        for (i = 0; i <= LAST_ENEMY_UNIT; i++, unit++) {
            if (unit->unk00 != -1) {
                stats = &unit->stats;
                speed = stats->statParts[3][0] + stats->statParts[3][1] + stats->statParts[3][2];
                if (speed <= 0) {
                    speed = 1;
                }
                /* match depends on this form: the original computes the
                 * difference into a temporary, then subtracts the unscaled
                 * remainder from the old speed. */
                diff                = speed - min;
                speed               = speed - (diff - diff * scale / 1000);
                interval            = _s32_div_f(200000, speed);
                stats->turnInterval = interval;
                if (reset == 1) {
                    stats->nextTurn = stats->turnInterval;
                }
            }
        }
    } else {
        for (i = 0; i <= LAST_ENEMY_UNIT; i++, unit++) {
            if (unit->unk00 != -1) {
                stats = &unit->stats;
                speed = stats->statParts[3][0] + stats->statParts[3][1] + stats->statParts[3][2];
                if (speed <= 0) {
                    speed = 1;
                }
                interval            = _s32_div_f(200000, speed);
                stats->turnInterval = interval;
                if (reset == 1) {
                    stats->nextTurn = stats->turnInterval;
                }
            }
        }
    }
}

/* Picks the unit whose next turn is earliest among the battle's units,
 * skipping empty places and enemies with no HP, and gives it the turn and the
 * next time it plays. A link battle can put the enemies' units first. */
void selectNextTurn(struct Turn *turn) {
    s8 order[BATTLE_UNIT_COUNT];
    s32 i;
    s32 bestUnit;
    u32 time;
    struct BattleStats *stats;

    time = (u32) -1;
    if (isLocalBattle()) {
        for (i = 0; i < BATTLE_UNIT_COUNT; i++) {
            order[i] = (s8) i;
        }
    } else if (BATTLE->unk6C44[0x384] == 0) {
        for (i = 0; i < BATTLE_UNIT_COUNT; i++) {
            order[i] = (s8) i;
        }
    } else {
        /* match depends on the pointer arithmetic's association: order[i - 6]
         * and order[i + 6] compute the index before adding the array. */
        for (i = FIRST_ENEMY_UNIT; i < BATTLE_UNIT_COUNT; i++) {
            *(order + i - FIRST_ENEMY_UNIT) = (s8) i;
        }
        for (i = 0; i <= LAST_ALLY_UNIT; i++) {
            *(order + i + FIRST_ENEMY_UNIT) = (s8) i;
        }
    }
    for (i = 0; i < BATTLE_UNIT_COUNT; i++) {
        if (BATTLE->units[order[i]].unk00 != -1) {
            stats = &BATTLE->units[order[i]].stats;
            if (i < FIRST_ENEMY_UNIT || stats->hp != 0) {
                if (stats->nextTurn < time) {
                    time     = stats->nextTurn;
                    bestUnit = (u8) order[i];
                }
            }
        }
    }
    turn->unit = bestUnit;
    turn->time = time;
    stats      = &BATTLE->units[bestUnit].stats;
    stats->nextTurn += stats->turnInterval;
}

/* Rebuilds the turn order after the turn being played: takes back the turns
 * the order gave each unit, then gives them again. */
void rebuildTurnOrder(struct BattleTask *task) {
    struct BattleStats *stats;
    s32 i;
    u8 index;
    struct Turn *turn;

    index = task->turn + 1;
    if (index >= TURN_COUNT) {
        index = 0;
    }
    turn = &BATTLE->turns[index];
    for (i = 1; i < TURN_COUNT; i++) {
        stats = &BATTLE->units[turn->unit].stats;
        index++;
        stats->nextTurn -= stats->turnInterval;
        turn++;
        if (index >= TURN_COUNT) {
            index = 0;
            turn  = BATTLE->turns;
        }
    }
    updateTurnIntervals(0);
    index = task->turn + 1;
    if (index >= TURN_COUNT) {
        index = 0;
    }
    for (i = 1; i < TURN_COUNT; i++) {
        selectNextTurn(&BATTLE->turns[index]);
        index++;
        if (index >= TURN_COUNT) {
            index = 0;
        }
    }
}

/* The setters below change the display at the next vblank. */
void setBattleDispSelect(enum GXDispSelect sel) {
    BATTLE->dispSelect = sel;
    addVBlankCallback(&applyBattleDispSelect);
}

/* Picks one of the three setups of the sub screen's BG3 (subBg3Setup) and sets
 * unk4533. */
void setBattleSubBg3Setup(s8 value, s8 subBg3Setup) {
    BATTLE->unk4533     = value;
    BATTLE->subBg3Setup = subBg3Setup;
    addVBlankCallback(&applySubBg3Setup);
}

/* Sets the main screen's blending. */
void setBattleMainBlend(s32 plane1, s32 plane2, s32 ev1, s32 ev2) {
    BATTLE->mainBlend.plane1 = plane1;
    BATTLE->mainBlend.plane2 = plane2;
    BATTLE->mainBlend.ev1    = ev1;
    BATTLE->mainBlend.ev2    = ev2;
    addVBlankCallback(&applyBattleMainBlend);
}

/* Sets the sub screen's blending. */
void setBattleSubBlend(s32 plane1, s32 plane2, s32 ev1, s32 ev2) {
    BATTLE->subBlend.plane1 = plane1;
    BATTLE->subBlend.plane2 = plane2;
    BATTLE->subBlend.ev1    = ev1;
    BATTLE->subBlend.ev2    = ev2;
    addVBlankCallback(&applyBattleSubBlend);
}

/* Changes the sub screen's blend weights. */
void changeBattleSubBlendWeights(s32 ev1, s32 ev2) {
    BATTLE->subBlend.ev1 = ev1;
    BATTLE->subBlend.ev2 = ev2;
    addVBlankCallback(&applyBattleSubBlendWeights);
}

/* Turns the main screen's blending off. */
void disableBattleMainBlend(void) {
    addVBlankCallback(&applyBattleMainBlendOff);
}

/* Turns the sub screen's blending off. */
void disableBattleSubBlend(void) {
    addVBlankCallback(&applyBattleSubBlendOff);
}

/* Sets up the battle map's four sub screen backgrounds, the fourth being the
 * sub screen's affine BG3 with its rotation, center and blend. */
void setupBattleSubBgs(void) {
    struct ScreenCopy copy;
    struct VramCopy transfer;
    s32 i;
    u32 color;
    u32 paletteSize;
    struct BattleBg *bg;

    color = 0;
    for (i = 0; i < 4; i++) {
        clearSubBgRect((u8) i, 0, 0, 0x20, 0x20, 0);
        bg = &BATTLE->bg[i];
        if (i < 3) {
            loadBattleBgGraphics(data_ov002_02258a98[i], &bg->gfx);
            bg->unk218  = loadSubBgChars((u8) i, -1, bg->gfx.chars);
            paletteSize = getPaletteSize((s32) bg->gfx.paletteFile, bg->gfx.palette) >> 1;
            loadSubPalette((u16) color, (u16) paletteSize, (s32) bg->gfx.palette->pRawData);
        } else {
            if (getEncounterBattleMode() == 0) {
                loadBattleBgGraphics(0xB1, &bg->gfx);
            } else {
                loadBattleBgGraphics(0x31, &bg->gfx);
            }
            transfer.src  = ((struct CharacterData *) bg->gfx.chars)->data;
            transfer.dest = (void *) G2S_GetBG3CharPtr();
            transfer.size = ((struct CharacterData *) bg->gfx.chars)->size;
            queueVramTransfer(&transfer);
            bg->unk218 = 0;
            loadSubPalette((u16) ((data_ov002_022589f4[i] << 8) + 0x100), 0x100, (s32) bg->gfx.palette->pRawData);
            scrollSubBg3(0, 0x20);
            setSubBg3Center(0x80, 0x80);
            rotateSubBg3(0x500, 0);
            setBattleSubBlend(8, 0x37, 0, 0x10);
        }
        if (i >= 2) {
            copy.bg        = (u8) i;
            copy.unk2      = bg->unk218;
            copy.unk4      = data_ov002_022589f4[i];
            copy.x         = data_ov002_02258ae8[i][0];
            copy.y         = data_ov002_02258ae8[i][1];
            copy.srcX      = 0;
            copy.srcY      = 0;
            copy.width     = data_ov002_02258aa8[i][0];
            copy.height    = data_ov002_02258aa8[i][1];
            copy.src       = bg->gfx.screen->data;
            copy.srcWidth  = bg->gfx.screen->width / 8;
            copy.srcHeight = bg->gfx.screen->height / 8;
            copySubBgScreenAndFlush((u8 *) &copy);
        }
        setSubBgOffset(i, data_ov002_0225a7b8[i][0], data_ov002_0225a7b8[i][1]);
        color = (u16) (color + paletteSize);
    }
    setSubBgPriorities(1, 2, 3, 0);
    setBattleSubBg3Setup(3, 1);
}

/* Clears the battle's sub screen backgrounds and panels, then marks the
 * enemies whose sprites are shown and releases the battle's sprite blocks and
 * fonts. */
void cleanupBattleSubScreen(void) {
    struct SpriteSlot *slot;
    s32 i;
    s32 handle;

    for (i = 0; i < 4; i++) {
        if (i >= 2) {
            popSubVramToMark((u8) i, BATTLE->bg[i].unk218);
        }
        clearSubBgRect((u8) i, 0, 0, 0x20, 0x20, 0);
    }
    for (i = 4; i >= 0; i--) {
        closeUnitPanel((u8) i);
    }
    clearBattlePanelSprites();
    BATTLE->unk676B[1] = 0;
    for (i = 0; i < 5; i++) {
        slot = findSpriteSlot(0x90 + i);
        if (slot != NULL && (slot->flags & SPRITE_SLOT_SHOWN)) {
            BATTLE->unk676B[1] |= 1 << i;
        }
    }
    for (handle = 0x80; handle < 0xA8; handle++) {
        releaseSlotSprite(handle);
    }
    releaseSubGfxSlot(5);
    releaseSubGfxSlot(6);
    releaseSubGfxSlot(7);
    releaseSubGfxSlot(8);
    releaseSubGfxSlot(9);
    releaseSubGfxSlot(10);
    releaseSubGfxSlot(11);
    BATTLE->unk4568[0xB] = 2;
}

/* Sets up the battle map's four sub screen backgrounds: their fonts, graphics,
 * characters, palettes and screen areas. */
void setupBattleEndSubBgs(void) {
    struct ScreenCopy copy;
    s32 i;
    u32 color;
    u32 colors;
    struct BattleBg *bg;

    loadSubFontEntry(2, 5, 0xC);
    loadSubFontEntry(1, 6, 0xE);
    loadSubFontEntry(4, 7, 0xE);
    loadSubFontEntry(5, 8, 0xE);
    loadSubFontEntry(1, 9, 0x10);
    loadSubFontEntry(4, 0xA, 0x10);
    loadSubFontEntry(5, 0xB, 0x10);
    color = 0;
    for (i = 0; i < 4; i++) {
        clearSubBgRect((u8) i, 0, 0, 0x20, 0x20, 0);
        bg = &BATTLE->bg[i];
        if (i <= 2) {
            loadBattleBgGraphics(data_ov002_02258ab8[i], &bg->gfx);
        } else {
            loadBattleBgGraphics(data_ov002_02259d34[getBattleBgId()], &bg->gfx);
        }
        bg->unk218 = loadSubBgChars((u8) i, -1, bg->gfx.chars);
        colors     = getPaletteSize((s32) bg->gfx.paletteFile, bg->gfx.palette) >> 1;
        loadSubPalette((u16) color, (u16) colors, (s32) bg->gfx.palette->pRawData);
        copy.bg        = (u8) i;
        copy.unk2      = bg->unk218;
        copy.unk4      = data_ov002_022589ec[i];
        copy.x         = data_ov002_02258ac8[i][0];
        copy.y         = data_ov002_02258ac8[i][1];
        copy.srcX      = 0;
        copy.srcY      = 0;
        copy.width     = data_ov002_02258af8[i][0];
        copy.height    = data_ov002_02258af8[i][1];
        copy.src       = bg->gfx.screen->data;
        copy.srcWidth  = bg->gfx.screen->width / 8;
        copy.srcHeight = bg->gfx.screen->height / 8;
        copySubBgScreenAndFlush((u8 *) &copy);
        setSubBgOffset(i, 0, 0);
        color = (u16) (color + colors);
    }
    setSubBgPriorities(1, 2, 3, 0);
}

/* Places the five battle units' panels and sprites and the enemies' sprites,
 * marks the enemies shown in the battle's bit mask, and puts the bottom
 * screen's sprites in place. */
void setupBattleEndUnitSprites(void) {
    s32 i;
    s32 j;
    u8 bit;
    u8 slot;
    struct BattleUnit *unit;
    s32 handle;

    initBattlePanelDisplay();
    for (i = 0; i < 5; i++) {
        setupBattlePanel((u8) i, data_ov002_02258b3c[i][0], data_ov002_02258b3c[i][1]);
    }
    queueSlotSprite(0x11D, 8, 0x80, 0xF, 0, 0x80);
    showSlotSprite(0x80);
    unit = &BATTLE->units[FIRST_ENEMY_UNIT];
    bit  = 0;
    for (i = FIRST_ENEMY_UNIT; i < BATTLE_UNIT_COUNT; i++, unit++) {
        if (unit->unk00 == -1) {
            continue;
        }
        for (j = 0; j < 5; j++) {
            if ((0x10 >> j) == unit->unk01) {
                slot = j;
                break;
            }
        }
        if (BATTLE->unk676B[1] & (1 << bit)) {
            handle = i + 0x8A;
            queueSlotSprite(getSpeciesUnkE(unit->stats.id), (s16) (data_ov002_02258b50[slot][0] - 8),
                            data_ov002_02258b50[slot][1], (u16) (i - FIRST_ENEMY_UNIT), 0, handle);
            showSlotSprite(handle);
            if ((i - FIRST_ENEMY_UNIT) & 1) {
                setSlotSpriteUnk29(handle, 1);
            }
        }
        bit++;
    }
    queueSlotSprite(0x3CA, 0x78, 0x30, 5, 0, 0x9B);
    queueSlotSprite(0x3CB, 0xBC, 0x30, 5, 0, 0x9C);
    queueSlotSprite(0x3CC, 0x78, 0x40, 5, 0, 0x9D);
    queueSlotSprite(0x14B, 0xBA, 0x40, 5, 0, 0x9E);
    for (i = 0; i < 8; i++) {
        queueSlotSprite(data_ov002_02258ad8[i], 0xE0, 0x40, 6, 0, i + 0x9F);
    }
    queueSlotSprite(0x3D2, 0x78, 0x10, 4, 0, 0xA7);
    BATTLE->unk4568[0xB] = 0;
}

/* Updates the battle's automatic map scroll and sub screen effects each
 * frame: the scroll speed and ping-pong in states 0, the stylus and pad's
 * speeds in state 1, a countdown back to state 3 in state 2 and a stop in
 * state 3, then the map's scroll and the backgrounds' offsets. */
void updateBattleAutoScroll(void) {
    union Fixed16 nextX;
    union Fixed16 nextY;
    union Fixed16 dx;
    union Fixed16 dy;
    u16 touchX;
    u16 touchY;

    switch ((u8) BATTLE->unk4562) {
        case 0:
            if ((u8) BATTLE->unk4563 == 1 && *(u16 *) &BATTLE->maxScrollX <= BATTLE_MAP_SCROLL.x[0].part.whole) {
                BATTLE->unk4563 = 0;
            } else if ((u8) BATTLE->unk4563 == 0 && BATTLE_MAP_SCROLL.x[0].part.whole <= 0) {
                BATTLE->unk4563 = 1;
            }
            if ((u8) BATTLE->unk4563 == 1) {
                *(s32 *) (BATTLE->unk4568 + 0) = 0x8000;
            } else {
                *(s32 *) (BATTLE->unk4568 + 0) = -0x8000;
            }
            break;
        case 1:
            *(s32 *) (BATTLE->unk4568 + 4) = 0;
            *(s32 *) (BATTLE->unk4568 + 0) = *(s32 *) (BATTLE->unk4568 + 4);
            if (getTouchHeld() != 0) {
                touchX = getTouchX();
                touchY = getTouchY();
            } else {
                touchX = 0xFFFF;
                touchY = 0xFFFF;
            }
            if (touchX < 120 || (getPadHeld() & PAD_KEY_LEFT) != 0) {
                *(s16 *) (BATTLE->unk4568 + 2) = -2;
            } else if ((touchX != 0xFFFF && touchX >= 136) || (getPadHeld() & PAD_KEY_RIGHT)) {
                *(s16 *) (BATTLE->unk4568 + 2) = 2;
            }
            if (touchY < 90 || (getPadHeld() & PAD_KEY_UP) != 0) {
                *(s16 *) (BATTLE->unk4568 + 6) = -2;
            } else if ((touchY != 0xFFFF && touchY >= 102) || (getPadHeld() & PAD_KEY_DOWN)) {
                *(s16 *) (BATTLE->unk4568 + 6) = 2;
            }
            break;
        case 2:
            if (*(u16 *) (BATTLE->unk4568 + 8) != 0) {
                *(u16 *) (BATTLE->unk4568 + 8) = *(u16 *) (BATTLE->unk4568 + 8) - 1;
            } else {
                *(s32 *) (BATTLE->unk4568 + 4) = 0;
                *(s32 *) (BATTLE->unk4568 + 0) = *(s32 *) (BATTLE->unk4568 + 4);
                BATTLE->unk4562                = 3;
            }
            break;
        case 3:
            *(s32 *) (BATTLE->unk4568 + 4) = 0;
            *(s32 *) (BATTLE->unk4568 + 0) = *(s32 *) (BATTLE->unk4568 + 4);
            break;
    }
    nextX.value = BATTLE_MAP_SCROLL.x[0].value + *(s32 *) (BATTLE->unk4568 + 0);
    nextY.value = BATTLE_MAP_SCROLL.y[0].value + *(s32 *) (BATTLE->unk4568 + 4);
    if (nextX.part.whole < 0 || *(u16 *) &BATTLE->maxScrollX < nextX.part.whole) {
        dx.value = 0;
    } else {
        dx.value = *(s32 *) (BATTLE->unk4568 + 0);
    }
    if (nextY.part.whole < 0 || *(u16 *) &BATTLE->maxScrollY < nextY.part.whole) {
        dy.value = 0;
    } else {
        dy.value = *(s32 *) (BATTLE->unk4568 + 4);
    }
    scrollMapBy(dx, dy);
    if (BATTLE->unk4568[0xA] == 1) {
        setMainBgOffset(0, (s16) (BATTLE_MAP_SCROLL.x[0].part.whole - dx.part.whole),
                        (s16) (BATTLE_MAP_SCROLL.y[0].part.whole - dy.part.whole));
    }
    if (BATTLE->unk4568[0xB] == 0) {
        *(s32 *) (BATTLE->unk4568 + 0xC) = *(s32 *) (BATTLE->unk4568 + 0xC) + 0x4000;
        setSubBgOffset(0, 0, *(s16 *) (BATTLE->unk4568 + 0xE));
        *(s32 *) (BATTLE->unk4568 + 0x10) = *(s32 *) (BATTLE->unk4568 + 0x10) + 0x10000;
        setSubBgOffset(1, *(s16 *) (BATTLE->unk4568 + 0x12), 0);
    } else if (BATTLE->unk4568[0xB] == 1) {
        setSubBgOffset(0, 0, 0);
        setSubBgOffset(1, 0, 0);
    }
}

/* Moves the battle's panels and draws the main screen's background strips as
 * the battle opens and closes their panels. match depends on the declaration
 * order of the locals and the Fixed16 offsets, the separate loop counter j and
 * u8 slot, and the order of the enemy copy's fields. */
void updateBattlePanelAnimation(void) {
    s32 allyState;
    s32 spareState;
    s32 enemyState;
    s32 allyPalette;
    s32 sparePalette;
    s32 enemyPalette;
    struct BattleBg *mainBg;
    struct BattleBg *spareBg;
    s32 i;
    s32 j;
    s8 unitIndex;
    u8 slot;
    struct BattleUnit *unit;
    s8 rows;
    union Fixed16 dx0;
    union Fixed16 dy0;
    union Fixed16 dy7;
    union Fixed16 dy6;
    union Fixed16 dy5;
    union Fixed16 dy4;
    union Fixed16 dy3;
    union Fixed16 dy2;
    union Fixed16 dy1;
    union Fixed16 dx7;
    union Fixed16 dx6;
    union Fixed16 dx5;
    union Fixed16 dx4;
    union Fixed16 dx3;
    union Fixed16 dx2;
    union Fixed16 dx1;
    struct ScreenCopy copy;

    mainBg  = &BATTLE->unk0CC4;
    spareBg = &BATTLE->unk0EE0;
    if (BATTLE->unk45A4[1] == 2 && BATTLE->unk45A4[3] == 0) {
        popMainVramToMark(1, mainBg->unk218);
        clearMainBgRect(1, 0, 0, 0x20, 0x20, 0);
        BATTLE->unk45A4[1] = 0;
        BATTLE->unk45A4[0] = 0;
        return;
    }
    enemyState = 0;
    spareState = 0;
    allyState  = 0;
    switch (BATTLE->unk45A4[2]) {
        case 0:
            if (BATTLE->unk45A4[1] == 1) {
                allyPalette  = 0xB;
                sparePalette = 0xB;
                enemyPalette = 0xB;
                allyState    = 1;
            } else if (BATTLE->unk45A4[1] == 2) {
                allyPalette  = 0xB;
                sparePalette = 0xB;
                enemyPalette = 0xB;
                allyState    = 2;
            }
            break;
        case 1:
            if (BATTLE->unk45A4[1] == 1) {
                allyState    = 1;
                allyPalette  = 0xB;
                enemyState   = allyState;
                sparePalette = allyPalette;
                enemyPalette = 0xC;
            } else if (BATTLE->unk45A4[1] == 2) {
                allyState    = 2;
                allyPalette  = 0xB;
                enemyState   = allyState;
                sparePalette = allyPalette;
                enemyPalette = 0xC;
            }
            break;
        case 2:
            if (BATTLE->unk45A4[1] == 1) {
                allyState    = 1;
                sparePalette = 0xC;
                spareState   = allyState;
                enemyPalette = sparePalette;
                allyPalette  = 0xB;
            } else if (BATTLE->unk45A4[1] == 2) {
                allyState    = 2;
                sparePalette = 0xC;
                spareState   = allyState;
                enemyPalette = sparePalette;
                allyPalette  = 0xB;
            }
            break;
        case 3:
            allyState    = 2;
            sparePalette = 0xC;
            spareState   = allyState;
            enemyPalette = sparePalette;
            allyPalette  = 0xB;
            break;
        case 4:
            if (BATTLE->unk45A4[1] == 1) {
                allyPalette  = 0xC;
                sparePalette = 0xC;
                enemyPalette = 0xC;
                enemyState   = 1;
            } else if (BATTLE->unk45A4[1] == 2) {
                allyPalette  = 0xC;
                sparePalette = 0xC;
                enemyPalette = 0xC;
                enemyState   = 2;
            }
            break;
        case 5:
            if (BATTLE->unk45A4[1] == 1) {
                allyPalette  = 0xB;
                allyState    = 1;
                enemyState   = 1;
                sparePalette = allyPalette;
                enemyPalette = allyPalette;
            } else if (BATTLE->unk45A4[1] == 2) {
                allyPalette  = 0xB;
                allyState    = 2;
                enemyState   = 2;
                sparePalette = allyPalette;
                enemyPalette = allyPalette;
            }
            break;
        case 6:
            if (BATTLE->unk45A4[1] == 1) {
                allyState    = 1;
                sparePalette = 0xC;
                spareState   = allyState;
                enemyPalette = sparePalette;
                allyPalette  = 0xB;
            } else {
                allyState    = 2;
                sparePalette = 0xC;
                spareState   = allyState;
                enemyPalette = sparePalette;
                allyPalette  = 0xB;
            }
            break;
    }
    if (BATTLE->unk45A4[1] == 1 && BATTLE->unk45A4[3] == 1) {
        setMainBgOffset(1, 0, 0);
        if (!(BATTLE->unk45A4[0] & 1)) {
            mainBg->unk218 = loadMainBgChars(1, -1, mainBg->gfx.chars);
            BATTLE->unk45A4[0] |= 1;
        }
        if (!(BATTLE->unk45A4[0] & 2)) {
            spareBg->unk218 = loadMainBgChars(1, -1, spareBg->gfx.chars);
            BATTLE->unk45A4[0] |= 2;
        }
    }
    if (allyState != 0) {
        if (allyState == 1 && BATTLE->unk45A4[3] == 1) {
            loadMainPalette((u16) (allyPalette << 4), 0x10, (s32) mainBg->gfx.palette->pRawData);
            dx0.value      = 0;
            dy0.value      = 0;
            dy0.part.whole = -8;
            for (i = 0; i < 3; i++) {
                unitIndex = BATTLE->unitOrder[0][i];
                if (unitIndex == -1) {
                    continue;
                }
                unit = &BATTLE->units[unitIndex];
                if (unit->unk00 == -1) {
                    continue;
                }
                for (j = 0; j < 5; j++) {
                    if ((0x10 >> j) == unit->unk01) {
                        slot = j;
                        break;
                    }
                }
                bindUnitPanel(unit->unk00);
                {
                    s16 y;

                    if (BATTLE->unk45A4[2] == 1 || BATTLE->unk45A4[2] == 6) {
                        y = (s16) (data_ov002_02258c2c[slot][1] - 8);
                    } else {
                        y = data_ov002_02258c2c[slot][1];
                    }
                    showUnitPanelAt(unit->unk00, data_ov002_02258c2c[slot][0], y);
                }
                startUnitPanelMove(0, unit->unk00, dx0, dy0, 7, 0);
                if (BATTLE->unk45A4[2] == 0 || BATTLE->unk45A4[2] == 5 || BATTLE->unk45A4[2] == 6 || BATTLE->unk45A4[2] == 2) {
                    applyUnitPanelPriority(unitIndex, 1);
                } else {
                    applyUnitPanelPriority(unitIndex, 0);
                }
            }
        }
        if (allyState == 1 && BATTLE->unk45A4[3] == 8) {
            dx1.value      = 0;
            dy1.value      = 0;
            dy1.part.whole = -8;
            for (i = 0; i < 3; i++) {
                unitIndex = BATTLE->unitOrder[0][i];
                if (unitIndex == -1) {
                    continue;
                }
                if (findUnitPanel(unitIndex) == -1) {
                    continue;
                }
                startUnitPanelMove(0, unitIndex, dx1, dy1, 7, 0);
                applyUnitPanelPriority(unitIndex, 1);
            }
        }
        if (allyState == 2 && BATTLE->unk45A4[3] == 0xF) {
            dx2.value      = 0;
            dy2.value      = 0;
            dy2.part.whole = 8;
            for (i = 0; i < 3; i++) {
                unitIndex = BATTLE->unitOrder[0][i];
                if (unitIndex == -1) {
                    continue;
                }
                if (findUnitPanel(unitIndex) == -1) {
                    continue;
                }
                startUnitPanelMove(0, unitIndex, dx2, dy2, 7, 0);
            }
        }
        if (allyState == 2 && BATTLE->unk45A4[3] == 7) {
            dx3.value      = 0;
            dy3.value      = 0;
            dy3.part.whole = 8;
            for (i = 0; i < 3; i++) {
                unitIndex = BATTLE->unitOrder[0][i];
                if (unitIndex == -1) {
                    continue;
                }
                if (findUnitPanel(unitIndex) == -1) {
                    continue;
                }
                startUnitPanelMove(1, unitIndex, dx3, dy3, 7, 1);
            }
        }
        clearMainBgRect(1, 0, 9, 0x20, 0xF, 0);
        rows = (s8) BATTLE->unk45A4[3];
        if (allyState == 1) {
            if (BATTLE->unk45A4[3] > 0xE) {
                rows = 0xE;
            }
        } else if (allyState == 2 && rows >= 8) {
            rows = (s8) (rows - 2);
        }
        copy.bg   = 1;
        copy.unk2 = mainBg->unk218;
        copy.unk4 = allyPalette;
        copy.x    = 0;
        if (BATTLE->unk45A4[2] == 1 || BATTLE->unk45A4[2] == 2 || BATTLE->unk45A4[2] == 6 || BATTLE->unk45A4[2] == 3) {
            copy.y = (s16) (0x17 - rows);
        } else {
            copy.y = (s16) (0x18 - rows);
        }
        copy.srcX  = 0;
        copy.srcY  = 0;
        copy.width = 0x20;
        rows       = (s8) BATTLE->unk45A4[3];
        if (BATTLE->unk45A4[3] > 6) {
            rows = 6;
        }
        copy.height    = rows;
        copy.src       = mainBg->gfx.screen->data;
        copy.srcWidth  = 0x20;
        copy.srcHeight = 0x20;
        copyMainBgScreenAndFlush((u8 *) &copy);
    }
    if (spareState != 0) {
        if (spareState == 1 && BATTLE->unk45A4[3] == 8) {
            loadMainPalette((u16) (sparePalette << 4), 0x10, (s32) spareBg->gfx.palette->pRawData);
            dx4.value      = 0;
            dy4.value      = 0;
            dy4.part.whole = -8;
            for (i = 3; i < 6; i++) {
                unitIndex = BATTLE->unitOrder[0][i];
                if (unitIndex == -1) {
                    continue;
                }
                unit = &BATTLE->units[unitIndex];
                if (unit->unk00 == -1) {
                    continue;
                }
                for (j = 0; j < 5; j++) {
                    if ((0x10 >> j) == unit->unk01) {
                        slot = j;
                        break;
                    }
                }
                bindUnitPanel(unit->unk00);
                showUnitPanelAt(unit->unk00, data_ov002_02258c2c[slot][0], data_ov002_02258c2c[slot][1]);
                startUnitPanelMove(0, unit->unk00, dx4, dy4, 7, 0);
                applyUnitPanelPriority(unitIndex, 1);
            }
        }
        if (spareState == 2 && BATTLE->unk45A4[3] == 0xF) {
            dx5.value      = 0;
            dy5.value      = 0;
            dy5.part.whole = 8;
            for (i = 3; i < 6; i++) {
                unitIndex = BATTLE->unitOrder[0][i];
                if (unitIndex == -1) {
                    continue;
                }
                if (findUnitPanel(unitIndex) == -1) {
                    continue;
                }
                startUnitPanelMove(1, unitIndex, dx5, dy5, 7, 0);
            }
        }
        if (allyState == 1) {
            rows = (s8) (BATTLE->unk45A4[3] - 8);
        } else if (allyState == 2) {
            rows = (s8) (BATTLE->unk45A4[3] - 9);
        }
        rows -= 3;
        if (rows > 0) {
            copy.bg    = 1;
            copy.unk2  = spareBg->unk218;
            copy.unk4  = sparePalette;
            copy.x     = 3;
            copy.y     = (s16) (0x17 - rows);
            copy.srcX  = 0;
            copy.srcY  = 0;
            copy.width = 0x1C;
            if (rows > 4) {
                rows = 4;
            }
            copy.height    = rows;
            copy.src       = spareBg->gfx.screen->data;
            copy.srcWidth  = 0x20;
            copy.srcHeight = 0x20;
            copyMainBgScreenAndFlush((u8 *) &copy);
        }
    }
    if (enemyState != 0) {
        if (enemyState == 1 && (BATTLE->unk45A4[3] == 2 || BATTLE->unk45A4[3] == 0xF)) {
            loadMainPalette((u16) (enemyPalette << 4), 0x10, (s32) mainBg->gfx.palette->pRawData);
            dx6.value      = 0;
            dy6.value      = 0;
            dy6.part.whole = 8;
            for (i = 0; i < 6; i++) {
                unitIndex = BATTLE->unitOrder[1][i];
                if (unitIndex == -1) {
                    continue;
                }
                unit = &BATTLE->units[unitIndex];
                if (unit->unk00 == -1) {
                    continue;
                }
                if (unit->stats.maxHp <= 0) {
                    continue;
                }
                for (j = 0; j < 5; j++) {
                    if ((0x10 >> j) == unit->unk01) {
                        slot = j;
                        break;
                    }
                }
                bindUnitPanel(unit->unk00);
                showUnitPanelAt(unit->unk00, data_ov002_02258c2c[slot + 5][0], data_ov002_02258c2c[slot + 5][1]);
                startUnitPanelMove(0, unit->unk00, dx6, dy6, 6, 1);
                if (BATTLE->unk45A4[2] == 4) {
                    applyUnitPanelPriority(unitIndex, 1);
                } else {
                    applyUnitPanelPriority(unitIndex, 0);
                }
            }
        }
        if ((enemyState == 2 && BATTLE->unk45A4[3] == 7) || (enemyState == 3 && BATTLE->unk45A4[3] == 8)) {
            dx7.value      = 0;
            dy7.value      = 0;
            dy7.part.whole = -8;
            for (i = 0; i < 6; i++) {
                unitIndex = BATTLE->unitOrder[1][i];
                if (unitIndex == -1) {
                    continue;
                }
                if (findUnitPanel(unitIndex) == -1) {
                    continue;
                }
                startUnitPanelMove(1, unitIndex, dx7, dy7, 6, 0);
            }
        }
        clearMainBgRect(1, 0, 0, 0x20, 7, 0);
        rows = (s8) BATTLE->unk45A4[3];
        if (enemyState == 1) {
            if (rows >= 8) {
                rows = (s8) (0x10 - rows);
            }
        } else if ((u8) (enemyState + 0xFE) <= 1) {
            if (rows >= 8) {
                rows = (s8) (0xE - rows);
            }
        }
        if (rows >= 2) {
            copy.bg        = 1;
            copy.unk2      = mainBg->unk218;
            copy.unk4      = enemyPalette;
            copy.x         = 0;
            copy.y         = 0;
            copy.srcX      = 0;
            copy.srcY      = (s16) (6 - (rows - 1));
            copy.width     = 0x20;
            copy.height    = (s16) (rows - 1);
            copy.src       = mainBg->gfx.screen->data;
            copy.srcWidth  = 0x20;
            copy.srcHeight = 0x20;
            copyMainBgScreenAndFlush((u8 *) &copy);
        }
    }
    if (BATTLE->unk45A4[1] == 1) {
        BATTLE->unk45A4[3]++;
        if (BATTLE->unk45A4[2] == 2 || BATTLE->unk45A4[2] == 6) {
            if (BATTLE->unk45A4[3] >= 0x10) {
                BATTLE->unk45A4[3] = 0xF;
                BATTLE->unk45A4[1] = 0;
            }
        } else if (BATTLE->unk45A4[3] >= 8) {
            BATTLE->unk45A4[3] = 7;
            BATTLE->unk45A4[1] = 0;
        }
    } else if (BATTLE->unk45A4[1] == 2) {
        BATTLE->unk45A4[3]--;
        if (BATTLE->unk45A4[2] == 2 && BATTLE->unk45A4[3] <= 8) {
            BATTLE->unk45A4[3] = 7;
            BATTLE->unk45A4[1] = 0;
            popMainVramToMark(1, spareBg->unk218);
            BATTLE->unk45A4[0] &= ~2;
        }
    }
}

/* Shows a number with sprite digits starting at (x, y), and returns the sprite
 * handle of its block: four or fewer digits on the first sprite, or the big
 * value's sprite from the tables at 10000 and over. */
u16 showSpriteNumber(s16 value, s16 x, s16 y, s32 flag) {
    u8 digits[4];
    s32 digitCount;
    s32 i;
    s32 count;
    u16 divisor;
    u16 slot;
    u16 handle;
    u8 *digit;
    s32 spriteId;
    BOOL negative;

    negative = FALSE;
    if (value < 0) {
        negative = TRUE;
        value    = (value < 0 ? -value : value) - 1;
    }
    if (value < 10000) {
        digitCount = 0;
        divisor    = 1000;
        digit      = &digits[4];
        for (i = 4; i > 0; i--) {
            digit[-1] = value / divisor;
            value     = value % divisor;
            if (digit[-1] != 0) {
                if (digitCount == 0) {
                    digitCount = (u8) i;
                }
            }
            if (digit[-1] == 0 && i == 1) {
                if (digitCount == 0) {
                    digitCount = 1;
                }
            }
            divisor /= 10;
            digit--;
        }
    } else {
        digitCount = 1;
    }
    handle = 0x2B;
    for (count = 0; count < 4; count++) {
        if (findSpriteSlot(handle) == NULL) {
            break;
        }
        handle = (u16) (handle + 5);
    }
    if (flag == 0) {
        x = x - (digitCount - 1) * 10;
    } else {
        x = x - (digitCount - 1) * 5;
    }
    slot = handle;
    if (value < 10000) {
        spriteId = !negative ? 0x11C : 0x166;
        if (digitCount > 0) {
            digit = digits + digitCount;
            do {
                queueSlotSprite(spriteId, x, y, 0xF, 0, slot);
                showSlotSprite(slot);
                setSlotSpriteAnimation(slot, digit[-1]);
                setSlotSpritePriority(slot, 0);
                setSlotSpriteUnk29(slot, 10);
                x    = x + 10;
                slot = (u16) (slot + 1);
                digit--;
            } while (--digitCount > 0);
        }
    } else {
        queueSlotSprite(data_ov002_02258e6c[value - 10000], x, y, data_ov002_02258efc[value - 10000], 0, handle);
        showSlotSprite(handle);
        if (data_ov002_02258eb4[value - 10000] >= 0) {
            queueDelayedSound(data_ov002_02258eb4[value - 10000], 0);
        }
    }
    return handle;
}

/* Copies a layout's setup into a text window. */
void copyWindowLayout(struct WindowLayout *layout, struct TextWindow *window) {
    window->unk4   = layout->window.unk4;
    window->unkA   = layout->window.unkA;
    window->font   = layout->window.font;
    window->width  = layout->window.width;
    window->height = layout->window.height;
    window->unk1C  = layout->window.unk1C;
    window->unk20  = layout->window.unk20;
    window->flags  = layout->window.flags;
}

/* Shows a battle message: the skill's name for kind 0x14, else the expanded
 * text of kind, in the first window with sprite 0x122 or 0x123. */
void showBattleMessage(u8 kind, u16 id) {
    void *text;
    struct TextWindow *window;
    u16 sprite;

    setMainBgOffset(1, 0, 0);
    clearMainBgRect(1, 0, 2, 0x20, 4, 0);
    if (kind == 0x14) {
        text = getSkillName((s16) id);
    } else {
        loadTextBank(7);
        text = expandText(getTextBankText(kind));
    }
    window = &BATTLE->windows[0];
    freeWindowImage(window);
    window->unk4   = 1;
    window->unkA   = 0xFFFF;
    window->font   = 2;
    window->width  = 0xE;
    window->height = 4;
    window->unk1C  = (void *) -1;
    window->unk20  = (void *) -1;
    window->flags  = 0x84;
    initTextCanvas(window);
    printTextToCanvas(window, text, 0, 0x270F);
    drawWindowImage(9, 2, window);
    if (kind <= 8 || kind == 0x13) {
        sprite = 0x123;
    } else {
        sprite = 0x122;
    }
    queueSlotSprite(sprite, 0x80, 0x28, 0xF, 0, 0x2A);
    showSlotSprite(0x2A);
    setSlotSpritePriority(0x2A, 2);
    BATTLE->unk4B91 = 1;
}

/* Closes the message window. */
void closeBattleMessage(void) {
    clearMainBgRect(1, 0, 2, 0x20, 4, 0);
    freeWindowImage(&BATTLE->windows[0]);
    releaseSlotSprite(0x2A);
    BATTLE->unk4B91 = 0;
}

/* Counts down the delayed values and hands each to playSound once its
 * frames have run out. */
void updateDelayedSounds(void) {
    s32 i;
    struct DelayedValue *delayed;

    delayed = BATTLE->delayedValues;
    for (i = 0; i < DELAYED_VALUE_COUNT; i++) {
        if (delayed->value != -1) {
            if (delayed->frames != 0) {
                delayed->frames--;
            } else {
                playSound(delayed->value);
                delayed->value = -1;
            }
        }
        delayed++;
    }
}

/* Queues a value for playSound in so many frames; FALSE when the queue is
 * full. */
BOOL queueDelayedSound(s16 value, s16 frames) {
    s32 i;
    struct DelayedValue *delayed;

    delayed = BATTLE->delayedValues;
    for (i = 0; i < DELAYED_VALUE_COUNT; i++) {
        if (delayed->value == -1) {
            delayed->value  = value;
            delayed->frames = frames;
            return TRUE;
        }
        delayed++;
    }
    return FALSE;
}

/* Updates the panels: marks their units changed, moves them, redraws their
 * numbers and texts, and closes them when their movement ends. */
void updateDisplayedUnitPanels(void) {
    s32 i;
    struct UnitPanel *panel;
    s32 offset;

    updateUnitPanels();
    for (i = 0, offset = 0; i < 6; i++, offset += sizeof(struct UnitPanel)) {
        if (i == 0) {
            panel = &data_ov002_0225a7c8;
        } else if (i < 6) {
            panel = (struct UnitPanel *) ((u8 *) data_ov002_0225a9e8 + (offset - sizeof(struct UnitPanel)));
        }
        if (panel->flags & UNIT_PANEL_MARK_CHANGED) {
            if (isUnitChanged(panel->unit) == 0) {
                markUnitChanged(panel->unit);
            }
            panel->flags &= ~UNIT_PANEL_MARK_CHANGED;
        }
        if (panel->flags & UNIT_PANEL_USED) {
            if (panel->flags & UNIT_PANEL_MOVING) {
                if (panel->moveDelay != 0) {
                    panel->moveDelay--;
                } else if (panel->moveFrames != 0) {
                    panel->pos.x.value += panel->velocity.x.value;
                    panel->pos.y.value += panel->velocity.y.value;
                    setSlotSpritePosition(panel->sprites[0], panel->pos.x.part.whole, panel->pos.y.part.whole);
                    panel->numberPos0.x.value += panel->velocity.x.value;
                    panel->numberPos0.y.value += panel->velocity.y.value;
                    panel->numberPos1.x.value += panel->velocity.x.value;
                    panel->numberPos1.y.value += panel->velocity.y.value;
                    if (panel->sprites[1] != 0xFF) {
                        panel->spritePos1.x.value += panel->velocity.x.value;
                        panel->spritePos1.y.value += panel->velocity.y.value;
                        setSlotSpritePosition(panel->sprites[1], panel->spritePos1.x.part.whole,
                                              panel->spritePos1.y.part.whole);
                    }
                    panel->spritePos2.x.value += panel->velocity.x.value;
                    panel->spritePos2.y.value += panel->velocity.y.value;
                    setSlotSpritePosition(panel->sprites[2], panel->spritePos2.x.part.whole, panel->spritePos2.y.part.whole);
                    /* match depends on keeping the bound test, which gives the
                     * original's i < 6 check. */
                    if (i < 6) {
                        panel->unk210.x.value += panel->velocity.x.value;
                        panel->unk210.y.value += panel->velocity.y.value;
                    }
                    if (i == 0) {
                        panel->unk1D8.x.value += panel->velocity.x.value;
                        panel->unk1D8.y.value += panel->velocity.y.value;
                        panel->unk1E8.x.value += panel->velocity.x.value;
                        panel->unk1E8.y.value += panel->velocity.y.value;
                    }
                    if (i == 0) {
                        panel->textPos.x.value += panel->velocity.x.value;
                        panel->textPos.y.value += panel->velocity.y.value;
                        setSlotSpritePosition(4, panel->textPos.x.part.whole - 0x18, panel->textPos.y.part.whole + 0x8);
                    }
                    panel->moveFrames--;
                    if (panel->moveFrames == 0) {
                        panel->flags &= ~UNIT_PANEL_MOVING;
                        panel->flags &= ~UNIT_PANEL_TEXT_AFTER_MOVE;
                        if (panel->flags & UNIT_PANEL_CLOSE_AFTER_MOVE) {
                            if (i == 0) {
                                closeFirstUnitPanel();
                            } else if (i < 6) {
                                closeUnitPanel((u8) (i - 1));
                            }
                        }
                    }
                }
            }
            if (panel->flags & UNIT_PANEL_USED) {
                if (i == 0) {
                    if (isUnitChanged(panel->unit) == 1) {
                        refreshFirstUnitPanel();
                    }
                } else if (i < 6) {
                    if (isUnitChanged(panel->unit) == 1) {
                        refreshUnitPanel((u8) (i - 1));
                    }
                }
                if (!(panel->flags & UNIT_PANEL_SKIP_DRAW)) {
                    setNumberPosition(&panel->numbers[0], panel->numberPos0.x.part.whole, panel->numberPos0.y.part.whole);
                    if (panel->unit <= 5) {
                        setNumberPosition(&panel->numbers[1], panel->numberPos1.x.part.whole, panel->numberPos1.y.part.whole);
                    }
                    if (!(panel->flags & UNIT_PANEL_TEXT_AFTER_MOVE)) {
                        setSpriteTextPosition(panel->unk8, panel->unk210.x, panel->unk210.y);
                    }
                    if (i == 0 && panel->unit <= 5) {
                        repositionTextCanvasSprites(&panel->unkC[0], panel->unk1D8.x.part.whole, panel->unk1D8.y.part.whole);
                        repositionTextCanvasSprites(&panel->unkC[0x28], panel->unk1E8.x.part.whole,
                                                    panel->unk1E8.y.part.whole);
                    }
                    if (i == 0 && !(panel->flags & UNIT_PANEL_TEXT_AFTER_MOVE)) {
                        repositionTextCanvasSprites(&panel->text, panel->textPos.x.part.whole, panel->textPos.y.part.whole);
                    }
                } else {
                    panel->flags &= ~UNIT_PANEL_SKIP_DRAW;
                }
            }
        }
    }
}

/* Sets up the panels: the first panel's three text windows and the five after
 * it their two numbers each. */
void initDisplayedUnitPanels(void) {
    s32 i;
    struct UnitPanel *panel;
    s32 offset;
    struct NumberSprite *number;
    struct Font *font;
    struct TextWindow *text;

    initUnitPanels();
    for (i = 0, offset = 0; i < 6; i++) {
        if (i == 0) {
            panel = &data_ov002_0225a7c8;
        } else if (i < 6) {
            panel = (struct UnitPanel *) ((u8 *) data_ov002_0225a9e8 + (offset - sizeof(struct UnitPanel)));
        }
        panel->flags = 0;
        if (i > 0) {
            number          = &panel->numbers[0];
            number->unk00   = 0;
            number->unk01   = 4;
            number->unk02   = 0xFFFF;
            number->palette = 1;
            number->unk05   = 0;
            number->digits  = 4;
            number->value   = 0;
            number->unk0C   = 0;
            number->unk10   = 1;
            number->unk14   = 0;
            number->unk16   = 0;
            /* match depends on keeping the redundant range test: it picks
             * initNumberSprite for the first panel and initNumberSpriteAlt for the rest. */
            if (i == 0 || i >= 6) {
                initNumberSprite(number);
            } else {
                initNumberSpriteAlt(number);
            }
            number          = &panel->numbers[1];
            number->unk00   = 1;
            number->unk01   = 4;
            number->unk02   = 0xFFFF;
            number->palette = 1;
            number->unk05   = 0;
            number->digits  = 4;
            number->value   = 0;
            number->unk0C   = 0;
            number->unk10   = 1;
            number->unk14   = 0;
            number->unk16   = 0;
            if (i == 0 || i >= 6) {
                initNumberSprite(number);
            } else {
                initNumberSpriteAlt(number);
            }
        }
        if (i == 0) {
            font         = getMainCharGfxSlot(4);
            text         = (struct TextWindow *) panel->unkC;
            text->unk4   = 4;
            text->unk6   = 0;
            text->unkA   = 0xFFFF;
            text->font   = 4;
            text->width  = (font->charWidth * 10 + 8) / 8;
            text->height = 1;
            text->unk1C  = (void *) -1;
            text->unk20  = (void *) -1;
            text->unk24  = 0;
            text->unk26  = 0;
            text->flags  = 2;
            initTextCanvas(text);
            text         = (struct TextWindow *) &panel->unkC[0x28];
            text->unk4   = 4;
            text->unk6   = 0;
            text->unkA   = 0xFFFF;
            text->font   = 4;
            text->width  = (font->charWidth * 10 + 8) / 8;
            text->height = 1;
            text->unk1C  = (void *) -1;
            text->unk20  = (void *) -1;
            text->unk24  = 0;
            text->unk26  = 0;
            text->flags  = 2;
            initTextCanvas(text);
            font         = getMainCharGfxSlot(5);
            text         = &panel->text;
            text->unk4   = 4;
            text->unk6   = 0;
            text->unkA   = 0xFFFF;
            text->font   = 5;
            text->width  = (font->charWidth * 2 + 8) / 8;
            text->height = 1;
            text->unk1C  = (void *) -1;
            text->unk20  = (void *) -1;
            text->unk24  = 0;
            text->unk26  = 0;
            text->flags  = 2;
            initTextCanvas(text);
        }
        offset += sizeof(struct UnitPanel);
    }
}

/* Frees the panels' numbers and text windows. */
void freeDisplayedUnitPanels(void) {
    s32 i;
    struct UnitPanel *panel;
    s32 offset;

    freeUnitPanelTexts();
    for (i = 0, offset = 0; i < 6; i++) {
        if (i == 0) {
            panel = &data_ov002_0225a7c8;
        } else if (i < 6) {
            panel = (struct UnitPanel *) ((u8 *) data_ov002_0225a9e8 + (offset - sizeof(struct UnitPanel)));
        }
        if (i > 0) {
            freeNumberTiles(&panel->numbers[0]);
            freeNumberTiles(&panel->numbers[1]);
        }
        if (i == 0) {
            freeWindowImage(&panel->unkC[0]);
            freeWindowImage(&panel->unkC[0x28]);
            freeWindowImage(&panel->text);
        }
        offset += sizeof(struct UnitPanel);
    }
}

/* Puts a unit in the first panel, with no icon sprite yet (0xFF). */
void setFirstUnitPanelUnit(s8 unit) {
    data_ov002_0225a7c8.unit       = unit;
    data_ov002_0225a7c8.sprites[1] = 0xFF;
}

/* The unit in one of the panels after the first. */
s8 getUnitPanelUnit(s32 index) {
    struct UnitPanel *panel = &data_ov002_0225a9e8[index];

    return panel->unit;
}

/* Puts a unit in one of the panels after the first, with no icon sprite yet
 * (0xFF). */
void setUnitPanelUnit(s32 index, s8 unit) {
    struct UnitPanel *panel = &data_ov002_0225a9e8[index];

    panel->unit       = unit;
    panel->sprites[1] = 0xFF;
}

/* Redraws the first panel's numbers and icon from its unit's status. */
void refreshFirstUnitPanel(void) {
    struct UnitPanel *panel;
    struct UnitStatus *status;
    u8 icon;

    panel                   = &data_ov002_0225a7c8;
    status                  = getUnitStatus(panel->unit);
    panel->numbers[0].value = status->shown0;
    redrawNumberSprites(&panel->numbers[0]);
    if (panel->unit <= 5) {
        panel->numbers[1].value = status->shown1;
        redrawNumberSprites(&panel->numbers[1]);
    }
    panel->flags |= 0x10;
    if (panel->unit <= 5) {
        icon = ((struct Digimon *) getDigimon(status->unk14))->unk1A;
    } else if (isLocalBattle()) {
        icon = (getEnemyData(status->unk14))->unk03;
    } else {
        icon = ((struct Digimon *) findLinkPartyDigimon(status->unk14))->unk1A;
    }
    if (status->unk10 == 0xFF) {
        setSlotSpriteAnimation(panel->sprites[1], (u16) icon);
        return;
    }
    setSlotSpriteAnimation(panel->sprites[1], (u16) (status->unk10 + 9));
}

/* The same as refreshFirstUnitPanel for one of the panels after the first. */
void refreshUnitPanel(s32 index) {
    struct UnitPanel *panel;
    struct UnitStatus *status;
    u8 icon;

    panel                   = &data_ov002_0225a9e8[index];
    status                  = getUnitStatus(panel->unit);
    panel->numbers[0].value = status->shown0;
    redrawNumberSprites(&panel->numbers[0]);
    if (panel->unit <= 5) {
        panel->numbers[1].value = status->shown1;
        redrawNumberSprites(&panel->numbers[1]);
    }
    panel->flags |= 0x10;
    if (panel->unit <= 5) {
        icon = ((struct Digimon *) getDigimon(status->unk14))->unk1A;
    } else if (isLocalBattle()) {
        icon = (getEnemyData(status->unk14))->unk03;
    } else {
        icon = ((struct Digimon *) findLinkPartyDigimon(status->unk14))->unk1A;
    }
    if (status->unk10 == 0xFF) {
        setSlotSpriteAnimation(panel->sprites[1], (u16) icon);
        return;
    }
    setSlotSpriteAnimation(panel->sprites[1], (u16) (status->unk10 + 9));
}

/* The overlay 2 data object sections, in mwccarm's section order. */
extern s16 data_ov002_022595ec[];
extern s16 data_ov002_022596a0[];
extern s16 data_ov002_02259754[];
extern s16 data_ov002_02259808[];
extern s16 data_ov002_022598bc[];
extern s16 data_ov002_02259970[];
extern s16 data_ov002_02259a24[];
extern s16 data_ov002_02259ad8[];
extern s16 data_ov002_0225904c[];
extern s16 data_ov002_02259100[];
extern s16 data_ov002_022591b4[];
extern s16 data_ov002_02259268[];
extern s16 data_ov002_0225931c[];
extern s16 data_ov002_022593d0[];
extern s16 data_ov002_02259484[];
extern s16 data_ov002_02259538[];

struct TouchRect data_ov002_02258d2c[1] = {
    {208, 28, 256, 48},
};
struct TouchRect data_ov002_02258d34[7] = {
    {208, 28, 256, 48}, {208, 52, 256, 72}, {208, 76, 256, 96}, {208, 100, 256, 120},
    {208, 49, 256, 51}, {208, 73, 256, 75}, {208, 97, 256, 99},
};
s32 data_ov002_02258e2c[16]    = {243, 238, 239, 254, 288, 291, 235, 289, 228, 237, 295, 290, 310, 262, 242, 245};
s16 data_ov002_02258d6c[16][2] = {{128, 144}, {128, 144}, {128, 144}, {128, 196}, {128, 176}, {128, 152},
                                  {128, 168}, {128, 144}, {128, 144}, {128, 144}, {128, 144}, {128, 144},
                                  {128, 160}, {128, 160}, {128, 168}, {128, 160}};
s16 *data_ov002_02258dac[16]   = {
    (s16 *) data_ov002_022595ec, (s16 *) data_ov002_022596a0, (s16 *) data_ov002_02259754, (s16 *) data_ov002_02259808,
    (s16 *) data_ov002_022598bc, (s16 *) data_ov002_02259970, (s16 *) data_ov002_02259a24, (s16 *) data_ov002_02259ad8,
    (s16 *) data_ov002_0225904c, (s16 *) data_ov002_02259100, (s16 *) data_ov002_022591b4, (s16 *) data_ov002_02259268,
    (s16 *) data_ov002_0225931c, (s16 *) data_ov002_022593d0, (s16 *) data_ov002_02259484, (s16 *) data_ov002_02259538,
};
struct WindowParams data_ov002_02258dec[2] = {
    {2, 6, 2, 0, 0, 0, 10, 4, 0, 0, 0, 0, 0, 0},
    {2, 16, 2, 0, 10, 0, 10, 4, 0, 0, 0, 0, 0, 0},
};
u16 data_ov002_02258e6c[35] = {292, 293, 294, 295, 296, 297, 298, 299, 300, 301, 302, 303, 304, 305, 306, 307, 308, 309,
                               310, 311, 312, 313, 314, 315, 316, 317, 318, 325, 326, 327, 320, 321, 322, 323, 324};
s16 data_ov002_02258eb4[35] = {131, 53, 46, 46, 46, 45, 46, 45, 46, 45, 46, 45, 46, 45, 46, 45, 46, 45,
                               46,  45, 46, 45, 46, 45, 46, 45, 46, 45, 46, 45, 46, 46, 46, 46, 46};
u16 data_ov002_02258efc[35] = {13, 13, 15, 13, 13, 15, 15, 15, 15, 15, 15, 15, 15, 3, 3, 3, 3, 3,
                               3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3, 3, 3, 3};
