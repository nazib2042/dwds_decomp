#include "battle/battle_mode/battle_end.h"
#include "battle/battle_mode/battle.h"
#include "battle/battle_mode/battle_bg.h"
#include "battle/battle_mode/data.h"
#include "battle/battle_mode/enemy_marks.h"
#include "battle/battle_mode/map_scroll.h"
#include "battle/battle_mode/movie.h"
/* match depends on the u8 index/flag parameters: the original callers widen
 * the panel or unit indices to bytes, which the header's s32 declarations
 * would not do. */
#define changeUnitPanelMp func_ov002_02246128_u8
#define changeUnitPanelHp func_ov002_02246314_u8
#define updateUnitPanelStatus func_ov002_02246520_u8
#define moveBattlePanel func_ov002_02246720_s32
#define isBattlePanelStill func_ov002_022466fc_s32
#include "battle/battle_mode/panels.h"
#undef changeUnitPanelMp
#undef changeUnitPanelHp
#undef updateUnitPanelStatus
#undef moveBattlePanel
#undef isBattlePanelStill
#define queueDelayedSound func_ov002_02247b34_s16
#define getUnitPanelUnit getUnitPanelUnit_s32
#include "battle/battle_mode/turn_order.h"
#undef queueDelayedSound
#undef getUnitPanelUnit
#include "battle/battle_state.h"
#include "battle/characters/bg_effect_files.h"
/* match depends on the u16 sequence parameters: chr.h declares them s16,
 * which would sign-extend the script's 16-bit sequence words before calls. */
#define playMainBattleChrSeq playMainBattleChrSeq_u16
#define playSubBattleChrSeq playSubBattleChrSeq_u16
#include "battle/characters/chr.h"
#undef playMainBattleChrSeq
#undef playSubBattleChrSeq
#include "battle/characters/chr_draw.h"
#include "battle/characters/chr_system.h"
#include "battle/characters/data.h"
#include "battle/characters/fade_sprite_slot.h"
#include "battle/characters/move_script.h"
#include "battle/exp_level_up.h"
#include "battle/sprite_slots.h"
#include "battle/unit_panel_draw.h"
#include "battle/unit_panels.h"
#include "engine/bg/bg_affine.h"
/* match depends on the u8 index/bg parameters of these four helpers, which
 * bg_layers.h declares as unprototyped s32 functions. */
#define popSubVramToMark func_02085710_u8
#define popMainVramToMark func_0208577c_u8
#define clearSubBgRect func_02086758_u8
#define clearMainBgRect func_020867fc_u8
#include "engine/bg/bg_layers.h"
#undef popSubVramToMark
#undef popMainVramToMark
#undef clearSubBgRect
#undef clearMainBgRect
#include "engine/gfx/gfx_files.h"
#include "engine/input/touch.h"
#include "engine/libs.h"
#include "engine/palette/palette_buffers.h"
#include "engine/palette/palette_fade.h"
#include "engine/palette/palette_upload.h"
#include "engine/save/game_state.h"
#include "engine/save/progress.h"
#include "engine/sprite/sprite.h"
#include "engine/sprite/sprite_draw.h"
#include "engine/system/display.h"
#include "engine/system/display_modes.h"
#include "engine/system/system.h"
#include "engine/text/font.h"
#include "engine/ui/buttons.h"
#include "engine/window/choice_dialog.h"
#include "engine/window/window.h"
#include "engine/window/window_draw.h"
#include "field/map/map_character.h"
#include "nitro/pad.h"

/* The parts of the battle's screen effects and the panel and screen helpers
 * that are not declared in their headers yet. */
void handleRangeMarkButtons(s32 state);
void drawRangeMarks(u8 units, u8 slots);
void clearBattlePanelSprites(void);
void initBattlePanelDisplay(void);
void changeUnitPanelMp(s8 unit, u8 flag, s32 value);
void changeUnitPanelHp(s8 unit, u8 flag, s32 value);
void updateUnitPanelStatus(s8 unit, u8 value);
s32 tickRangeMarkWindows(void);
void moveBattlePanel(s32 closeAfterMove, u8 index, union Fixed16 dx, union Fixed16 dy, u16 frames, u16 delay);
BOOL isBattlePanelStill(u8 index);
s8 getUnitPanelUnit(u8 index);
void moveFirstBattlePanel(s32 textAfterMove, union Fixed16 dx, union Fixed16 dy, u16 frames, u16 delay);
void setupBattlePanel(u8 index, s16 x, s16 y);
void setupFirstBattlePanel(s16 x, s16 y);
void showBattleMessage(u8 kind, u16 id);
u16 showSpriteNumber(s16 value, s16 x, s16 y, s32 halfWidth);
void setupBattleEndUnitSprites(void);
void setupBattleEndSubBgs(void);
void cleanupBattleSubScreen(void);
void addBattleUnitMp(struct Battle *battle, s8 unit, s16 value);
void addBattleUnitHp(struct Battle *battle, s8 unit, s16 value);

/* match depends on the u16 frames parameter: turn_order.h declares it s16,
 * which would sign-extend the callers' anonymous u16 frame counts instead. */
BOOL queueDelayedSound(s16 value, u16 frames);

/* The battle's background scroll state at Battle.unk6A52, which data.h has
 * only as bytes: the main and sub screens' four scroll entries, the auto
 * scroll delta, and the main and sub screens' four background offsets. */
struct BattleBgScroll {
    /* 0x0 */ s16 frames;
    /* 0x2 */ s16 delay;
    /* 0x4 */ union Fixed16 dx;
    /* 0x8 */ union Fixed16 dy;
};

struct BattleBgOffset {
    /* 0x0 */ union Fixed16 x;
    /* 0x4 */ union Fixed16 y;
};

struct BattleBgState {
    /* 0x6A54 */ struct BattleBgScroll main[4];
    /* 0x6A84 */ struct BattleBgScroll sub[4];
    /* 0x6AB4 */ u8 mainPalette[4];
    /* 0x6AB8 */ u8 subPalette[4];
    /* 0x6ABC */ u8 mainEffect[4];
    /* 0x6AC0 */ u8 subEffect[4];
    /* 0x6AC4 */ s32 scrollDx;
    /* 0x6AC8 */ s32 scrollDy;
    /* 0x6ACC */ u8 scrollFrames;
    /* 0x6ACD */ u8 unk6ACD[3];
    /* 0x6AD0 */ struct BattleBgOffset mainOffsets[4];
    /* 0x6AF0 */ struct BattleBgOffset subOffsets[4];
};

/* The battle's unk6A52 block as it is laid out; the pad reaches its start. */
struct BattleBgView {
    /* 0x0000 */ u8 unk0000[0x6A54];
    /* 0x6A54 */ struct BattleBgState state;
};

/* A battle unit's shake, one of the twelve entries in Battle.unk683C. It jitters
 * the unit's panel or enemy sprite and main battle character for its timer. */
struct BattleShake {
    /* 0x00 */ s8 unit; /* bit 0x80: not a party unit? */
    /* 0x01 */ u8 timer;
    /* 0x02 */ s8 unk2;
    /* 0x03 */ u8 unk3;
    /* 0x04 */ union Fixed16 panelX;
    /* 0x08 */ union Fixed16 panelY;
    /* 0x0C */ u8 unkC[4];
    /* 0x10 */ union Fixed16 spriteX;
    /* 0x14 */ union Fixed16 spriteY;
    /* 0x18 */ s8 unk18;
    /* 0x19 */ u8 unk19[3];
    /* 0x1C */ u32 chrHead; /* chr->unk00 and chr->x */
    /* 0x20 */ u32 chrBody; /* chr->unk04 and chr->y */
};

/* The battle's background and panel-position tables, not declared in data.h
 * yet. */
extern u16 data_ov002_02258a1c[];
extern s16 data_ov002_02258a58[];
extern struct TouchRect data_ov002_02258a88[1];
extern struct TouchRect data_ov002_02258a90[1];
extern s16 data_ov002_02258a70[];
extern s16 data_ov002_02258b28[][2];
extern struct Rect data_ov002_02258be4[4];
extern struct WindowParams data_ov002_02258dec[2];
extern s16 data_ov002_02258c2c[][2];
extern struct TouchRect data_ov002_02258c64[3];
extern struct TouchRect data_ov002_02258c7c[5];
extern s16 data_ov002_02258d6c[][2];
extern s32 data_ov002_02258e2c[];

struct BattleBgLoads {
    /* 0x0000 */ u8 pad0[0x1B88];
    /* 0x1B88 */ u8 mainLoaded[4];
    /* 0x1B8C */ struct BattleBg main[4];
    /* 0x23FC */ u8 subLoaded[4];
    /* 0x2400 */ struct BattleBg sub[4];
};

struct BattleEndScreenUnits {
    /* 0x0000 */ u8 pad0[0x6768];
    /* 0x6768 */ s8 main;
    /* 0x6769 */ s8 sub;
};

void playMainBattleChrSeq(u32 slot, u16 seq, s16 loopLimit);
void playSubBattleChrSeq(u32 slot, u16 seq, s16 loopLimit);
void popSubVramToMark(u8 index, u16 mark);
void popMainVramToMark(u8 index, u16 mark);
void clearSubBgRect(u8 bg, s16 x, s16 y, s16 width, s16 height, u16 data);
void clearMainBgRect(u8 bg, s16 x, s16 y, s16 width, s16 height, u16 data);

struct BattleTask16 {
    u8 pad0[0x1C];
    u8 phase;
    u8 pad1[0x7];
    s16 *unk24;
    u16 unk28;
};
#define T16 ((struct BattleTask16 *) task)

/* Runs one turn's action script: steps through its commands, moving and animating the battle
 * characters, backgrounds and effects, and returns 1 when it ends. */
s32 runBattleActionScript(struct BattleTask *task) {
    s32 result;
    s32 j;
    struct ScreenCopy copy;
    s32 sharedSlot;
    u8 sharedSel;
    /* match depends on these locals being shared between cases: seq between
     * cases 1 and 8, i between cases 0 and 8, enemy between cases 5 and 8.
     * Separate case-local copies give runBattleActionScript different coloring. */
    s16 seq;
    s32 i;
    struct BattleUnit *enemy;

    result = 0;
    if ((s16) T16->unk28 > 0) {
        T16->unk28 = (u16) ((s16) T16->unk28 - 1);
    } else {
        do {
            s16 op;

            op = *T16->unk24++;
            switch (op) {
                case 0: {
                    T16->unk24++;
                    BATTLE->messageTimer = 0;
                    for (i = 0; i < POPUP_COUNT; i++) {
                        BATTLE->popups[i].active                         = -1;
                        ((struct BattleShake *) BATTLE->unk683C)[i].unit = -1;
                        BATTLE->flashes[i].unit                          = -1;
                    }
                    for (i = 0; i < 6; i++) {
                        BATTLE->animResets[i]    = -1;
                        BATTLE->removals[i].unit = -1;
                    }
                    for (i = 0; i < 4; i++) {
                        ((struct BattleBgLoads *) BATTLE)->mainLoaded[i]               = 0xFF;
                        ((struct BattleBgLoads *) BATTLE)->subLoaded[i]                = 0xFF;
                        ((struct BattleBgView *) BATTLE)->state.mainPalette[i]         = 0xFF;
                        ((struct BattleBgView *) BATTLE)->state.mainEffect[i]          = 0xFF;
                        ((struct BattleBgView *) BATTLE)->state.subPalette[i]          = 0xFF;
                        ((struct BattleBgView *) BATTLE)->state.subEffect[i]           = 0xFF;
                        ((struct BattleBgView *) BATTLE)->state.mainOffsets[i].x.value = 0;
                        ((struct BattleBgView *) BATTLE)->state.mainOffsets[i].y.value = 0;
                        ((struct BattleBgView *) BATTLE)->state.subOffsets[i].x.value  = 0;
                        ((struct BattleBgView *) BATTLE)->state.subOffsets[i].y.value  = 0;
                        ((struct BattleBgView *) BATTLE)->state.main[i].frames         = 0;
                        ((struct BattleBgView *) BATTLE)->state.sub[i].frames          = 0;
                    }
                    BATTLE->unk545E                                      = 0xFF;
                    ((struct BattleBgView *) BATTLE)->state.scrollFrames = 0;
                    disableTouchScroll();
                    startMainBgEffectTask();
                    startSubBgEffectTask();
                    setEffectTileOffset(0, 0);
                    setMainBgOffset(0, 0, 0);
                    setMainBgPriorities(0, 1, 2, 3);
                    setMainSpritesBgPriority(1);
                    setMainBattleChrsPriority(3);
                    break;
                }
                case 1: {

                    seq = *T16->unk24++;
                    stopMainBgEffectTask();
                    stopSubBgEffectTask();
                    if (seq == 1) {
                        BATTLE->unk45A4[1] = 2;
                        BATTLE->unk45A4[2] = 5;
                        setMainBgPriorities(1, 2, 0, 3);
                        setMainSpritesBgPriority(0);
                    }
                    setMainBgPriorities(1, 2, 0, 3);
                    setMainBattleChrsPriority(2);
                    enableTouchScroll();
                    result = 2;
                    T16->phase++;
                    break;
                }
                case 2: {
                    s16 kind;
                    u16 id;

                    kind = *T16->unk24++;
                    id   = *(u16 *) T16->unk24++;
                    showBattleMessage((u8) kind, id);
                    BATTLE->messageTimer = 0x4B;
                    break;
                }
                case 3: {
                    s32 i;
                    s16 otherX;
                    s16 x;
                    s16 y;
                    u16 pairedSlot;
                    s16 targetX;
                    s16 targetY;
                    s32 flags;
                    s16 mask;
                    u8 found;
                    s16 sumY;
                    s16 sumX;
                    s32 weight;

                    T16->unk24++;
                    mask = *T16->unk24++;
                    T16->unk24++;
                    flags     = *(u16 *) T16->unk24++;
                    sharedSel = 0;
                    for (i = 0; i < 5; i++) {
                        if (mask & (0x10 >> i)) {
                            sharedSel++;
                        }
                    }
                    if (sharedSel == 2) {
                        if ((mask & 8) && (mask & 2)) {
                            mask |= 4;
                            sharedSel = 3;
                        }
                    } else if (sharedSel == 4 && !(mask & 4)) {
                        mask |= 4;
                        sharedSel = 5;
                    }
                    if (flags & 1) {
                        if (sharedSel == 2) {
                            for (i = 0; i < 5; i++) {
                                if (mask & (0x10 >> i)) {
                                    targetX = (s16) (i * 0x30 - 0x60);
                                    targetY = 0x28;
                                    break;
                                }
                            }
                        } else if (sharedSel == 4) {
                            found = 0;
                            for (i = 0; i < 5; i++) {
                                if (mask & (0x10 >> i)) {
                                    found = (u8) (found + 1);
                                    if (found == 2) {
                                        targetX = (s16) (i * 0x30 - 0x60);
                                        targetY = 0x28;
                                        break;
                                    }
                                }
                            }
                        } else {
                            sumY   = 0;
                            sumX   = 0;
                            weight = 0x20;
                            for (i = 0; i < 5; i++) {
                                if (mask & (0x10 >> i)) {
                                    sumX = (s16) (sumX + weight);
                                    sumY = (s16) (sumY + 0x98);
                                }
                                weight += 0x30;
                            }
                            targetX = (s16) (_s32_div_f(sumX, sharedSel) - 0x80);
                            targetY = (s16) (_s32_div_f(sumY, sharedSel) - 0x70);
                        }
                        targetX = (s16) (targetX / 8);
                        targetY = (s16) (targetY / 8);
                        setEffectTileOffset(targetX, -1);
                    } else {
                        struct BattleUnit *enemy;
                        u8 first;
                        u8 found;
                        s16 sumY;

                        if (BATTLE->unk4F08[0x551] == 1) {
                            enemy = &BATTLE->units[FIRST_ENEMY_UNIT];
                            for (i = FIRST_ENEMY_UNIT; i <= LAST_ENEMY_UNIT; i++, enemy++) {
                                if (enemy->unk00 != -1 && enemy->unk04 == getSpeciesGroupFirstId(enemy->unk04)) {
                                    for (j = 0; j < 5; j++) {
                                        if (enemy->unk01 & (0x10 >> j)) {
                                            pairedSlot = (u8) j;
                                            break;
                                        }
                                    }
                                }
                            }
                        }
                        if (sharedSel == 2) {
                            found      = 0;
                            sharedSlot = 0;
                            sumY       = 0;
                            for (i = 0; i < 5; i++) {
                                if (mask & (0x10 >> i)) {
                                    found++;
                                    first = findVisibleChrPlacePos((u16) i, &x, &y);
                                    if ((s32) first == 1) {
                                        if (BATTLE->unk4F08[0x551] == 1) {
                                            findVisibleChrPlacePos(pairedSlot, &otherX, &y);
                                        }
                                        sumY       = (s16) (sumY + y);
                                        sharedSlot = (u8) (sharedSlot + 1);
                                    }
                                    if (found == 1) {
                                        targetX = x;
                                    }
                                }
                            }
                            targetY = (s16) _s32_div_f(sumY, sharedSlot);
                        } else if (sharedSel == 4) {
                            found      = 0;
                            sharedSlot = 0;
                            sumY       = 0;
                            for (i = 0; i < 5; i++) {
                                if (mask & (0x10 >> i)) {
                                    found++;
                                    first = findVisibleChrPlacePos((u16) i, &x, &y);
                                    if ((s32) first == 1) {
                                        if (BATTLE->unk4F08[0x551] == 1) {
                                            findVisibleChrPlacePos(pairedSlot, &otherX, &y);
                                        }
                                        sumY       = (s16) (sumY + y);
                                        sharedSlot = (u8) (sharedSlot + 1);
                                    }
                                    if (found == 2) {
                                        targetX = x;
                                    }
                                }
                            }
                            targetY = (s16) _s32_div_f(sumY, sharedSlot);
                        } else {
                            sumY = 0;
                            sumX = 0;
                            for (i = 0; i < 5; i++) {
                                if (mask & (0x10 >> i)) {
                                    findVisibleChrPlacePos((u16) i, &x, &y);
                                    if (BATTLE->unk4F08[0x551] == 1) {
                                        findVisibleChrPlacePos(pairedSlot, &otherX, &y);
                                    }
                                    sumX = (s16) (sumX + x);
                                    sumY = (s16) (sumY + y);
                                }
                            }
                            targetX = (s16) _s32_div_f(sumX, sharedSel);
                            targetY = (s16) _s32_div_f(sumY, sharedSel);
                        }
                        {
                            s16 dx;
                            s16 dy;

                            dx      = (s16) (targetX - BATTLE_MAP_SCROLL.x[0].part.whole);
                            dy      = (s16) (targetY - BATTLE_MAP_SCROLL.y[0].part.whole);
                            targetX = (s16) (dx / 8);
                            targetY = (s16) (dy / 8);
                            setEffectTileOffset((s16) (targetX - 0x10), (s16) (targetY - 0xC));
                        }
                    }
                    runMoveScript(flags);
                    break;
                }
                case 4: {
                    s16 arg;

                    arg = *T16->unk24++;
                    queueDelayedSound(arg, 0);
                    break;
                }
                case 5: {
                    s32 i;
                    s16 unit;
                    s16 value;
                    struct Popup *popup;
                    struct SpriteSlot *slot;

                    unit  = *T16->unk24++;
                    value = *T16->unk24++;
                    popup = BATTLE->popups;
                    for (i = 0; i < POPUP_COUNT; i++, popup++) {
                        if (popup->active == -1) {
                            popup->active = (s8) unit;
                            if (value < 0x2712) {
                                popup->slow  = 0;
                                popup->timer = 0x1E;
                            } else {
                                popup->slow  = 1;
                                popup->timer = 0x3C;
                            }
                            popup->y.value = 0;
                            popup->x.value = popup->y.value;
                            if (unit <= 5) {
                                for (j = 0; j < 3; j++) {
                                    if (BATTLE->unitOrder[0][j] == unit) {
                                        break;
                                    }
                                }
                                slot                = findSpriteSlot(getUnitPanelPalette((s8) unit));
                                popup->x.part.whole = (s16) (slot->x.part.whole + 0x19);
                                popup->y.part.whole = (s16) (slot->y.part.whole - 0x1C);
                            } else if (unit >= 6 && unit <= 11) {
                                for (j = 6, enemy = &BATTLE->units[FIRST_ENEMY_UNIT]; j <= LAST_ENEMY_UNIT; j++, enemy++) {
                                    if (enemy->unk00 != -1) {
                                        if (enemy->unk00 == unit) {
                                            for (i = 0; i < 5; i++) {
                                                if ((0x10 >> i) == enemy->unk01) {
                                                    sharedSel = (u8) i;
                                                    break;
                                                }
                                            }
                                            break;
                                        }
                                        sharedSlot = (u8) (sharedSlot + 1);
                                    }
                                }
                                popup->x.part.whole = (s16) (sharedSel * 0x30 + 0x21);
                                popup->y.part.whole = 0x30;
                            }
                            popup->sprite = showSpriteNumber(value, popup->x.part.whole, popup->y.part.whole, 1);
                            break;
                        }
                    }
                    break;
                }
                case 6: {
                    s32 i;
                    s16 unit;
                    s32 exists;
                    s32 enemyIndex;
                    struct BattleShake *shake;
                    struct BattleUnit *enemy;
                    struct SpriteSlot *slot;
                    struct BattleChr *chr;

                    unit   = *T16->unk24++;
                    exists = 0;
                    if (unit >= 6 && unit <= 11 && BATTLE->unk4F08[0x551] == 1) {
                        shake = (struct BattleShake *) BATTLE->unk683C;
                        for (i = 0; i < 12; i++, shake++) {
                            if ((s8) (shake->unit & ~0x80) == (s8) unit) {
                                break;
                            }
                        }
                        if (i < 12) {
                            break;
                        }
                        exists = 1;
                    }
                    shake = (struct BattleShake *) BATTLE->unk683C;
                    if (!exists) {
                        for (i = 0; i < 12; i++, shake++) {
                            if (shake->unit == -1) {
                                shake->unit  = (s8) unit;
                                shake->timer = 0x1E;
                                if (unit <= 5) {
                                    slot                = findSpriteSlot(getUnitPanelPalette((s8) unit));
                                    shake->panelX.value = (s32) * ((s32 *) &slot->x);
                                    shake->panelY.value = (s32) * ((s32 *) &slot->y);
                                } else if (unit >= 6 && unit <= 11) {
                                    slot                 = findSpriteSlot(getUnitPanelPalette((s8) unit));
                                    shake->panelX.value  = (s32) * ((s32 *) &slot->x);
                                    shake->panelY.value  = (s32) * ((s32 *) &slot->y);
                                    slot                 = findSpriteSlot(unit + 0x8A);
                                    shake->spriteX.value = (s32) * ((s32 *) &slot->x);
                                    shake->spriteY.value = (s32) * ((s32 *) &slot->y);
                                    chr                  = getMainBattleChr(unit - 6);
                                    shake->chrHead       = *(u32 *) &chr->unk00;
                                    shake->chrBody       = *(u32 *) &chr->unk04;
                                }
                                break;
                            }
                        }
                    } else {
                        sharedSlot = 0;
                        enemy      = &BATTLE->units[FIRST_ENEMY_UNIT];
                        for (enemyIndex = FIRST_ENEMY_UNIT; enemyIndex < BATTLE_UNIT_COUNT; enemy++, enemyIndex++) {
                            if (enemy->unk00 != -1) {
                                shake = (struct BattleShake *) BATTLE->unk683C;
                                for (j = 0; j < 12; shake++, j++) {
                                    if (shake->unit == -1) {
                                        shake->unit  = (s8) enemyIndex;
                                        shake->timer = 0x1E;
                                        if (enemy->unk04 != getSpeciesGroupFirstId(enemy->unk04)) {
                                            shake->unit |= 0x80;
                                        } else {
                                            slot                 = findSpriteSlot(getUnitPanelPalette((s8) enemyIndex));
                                            shake->panelX.value  = (s32) * ((s32 *) &slot->x);
                                            shake->panelY.value  = (s32) * ((s32 *) &slot->y);
                                            slot                 = findSpriteSlot(enemyIndex + 0x8A);
                                            shake->spriteX.value = (s32) * ((s32 *) &slot->x);
                                            shake->spriteY.value = (s32) * ((s32 *) &slot->y);
                                        }
                                        chr            = getMainBattleChr(sharedSlot);
                                        shake->chrHead = *(u32 *) &chr->unk00;
                                        shake->chrBody = *(u32 *) &chr->unk04;
                                        sharedSlot     = (u8) (sharedSlot + 1);
                                        break;
                                    }
                                }
                            }
                        }
                    }
                    break;
                }
                case 7: {
                    s32 i;
                    s16 unit;
                    s16 green;
                    s16 red;
                    s16 blue;
                    s32 exists;
                    s32 k;
                    struct BattleUnit *enemy;
                    struct Flash *flash;

                    unit   = *T16->unk24++;
                    red    = *T16->unk24++;
                    green  = *T16->unk24++;
                    blue   = *T16->unk24++;
                    exists = 0;
                    if (unit >= FIRST_ENEMY_UNIT && unit <= LAST_ENEMY_UNIT && BATTLE->unk4F08[0x551] == 1) {
                        enemy = &BATTLE->units[FIRST_ENEMY_UNIT];
                        for (i = FIRST_ENEMY_UNIT; i <= LAST_ENEMY_UNIT; enemy++, i++) {
                            if (enemy->unk00 == -1) {
                                continue;
                            }
                            if (enemy->unk04 != getSpeciesGroupFirstId(enemy->unk04)) {
                                continue;
                            }
                            flash = BATTLE->flashes;
                            for (j = 0; j < FLASH_COUNT; j++, flash++) {
                                if (flash->unit == j) {
                                    break;
                                }
                            }
                            break;
                        }
                        if (j < FLASH_COUNT) {
                            break;
                        }
                        exists = 1;
                    }
                    if (!exists) {
                        flash = BATTLE->flashes;
                        for (i = 0; i < FLASH_COUNT; flash++, i++) {
                            if (flash->unit == -1) {
                                flash->unit  = (s8) unit;
                                flash->timer = 0x1E;
                                flash->color = (u16) (blue + ((red << 10) + (green << 5)));
                                break;
                            }
                        }
                    } else {
                        enemy = &BATTLE->units[FIRST_ENEMY_UNIT];
                        for (k = FIRST_ENEMY_UNIT; k < BATTLE_UNIT_COUNT; k++, enemy++) {
                            if (enemy->unk00 == -1) {
                                continue;
                            }
                            if (enemy->stats.id != getSpeciesGroupFirstId(enemy->stats.id)) {
                                continue;
                            }
                            flash = BATTLE->flashes;
                            for (j = 0; j < FLASH_COUNT; j++, flash++) {
                                if (flash->unit == -1) {
                                    flash->unit  = (s8) k;
                                    flash->timer = 0x1E;
                                    flash->color = (u16) (blue + ((red << 10) + (green << 5)));
                                    break;
                                }
                            }
                            break;
                        }
                    }
                    break;
                }
                case 8: {
                    s16 unit;
                    s16 loopLimit;
                    s32 exists;
                    s32 k;
                    s8 *reset;

                    unit      = *T16->unk24++;
                    seq       = *T16->unk24++;
                    loopLimit = *T16->unk24++;
                    exists    = 0;
                    if (unit >= FIRST_ENEMY_UNIT && unit <= LAST_ENEMY_UNIT && BATTLE->unk4F08[0x551] == 1) {
                        sharedSlot = 0;
                        enemy      = &BATTLE->units[FIRST_ENEMY_UNIT];
                        for (i = FIRST_ENEMY_UNIT; i <= LAST_ENEMY_UNIT; enemy++, i++) {
                            if (enemy->unk00 == -1) {
                                continue;
                            }
                            if (enemy->unk00 == unit) {
                                reset = BATTLE->animResets;
                                for (j = 0; j < 6; j++, reset++) {
                                    if (*reset == sharedSlot) {
                                        break;
                                    }
                                }
                                break;
                            }
                            sharedSlot = (u8) (sharedSlot + 1);
                        }
                        if (j < 6) {
                            break;
                        }
                        exists = 1;
                    }
                    if (!exists) {
                        reset = BATTLE->animResets;
                        for (i = 0; i < 6; reset++, i++) {
                            if (*reset == -1) {
                                /* match depends on the init order: the pointer
                                 * and bound load before sharedSlot is cleared. */
                                j          = FIRST_ENEMY_UNIT;
                                enemy      = &BATTLE->units[FIRST_ENEMY_UNIT];
                                sharedSlot = 0;
                                for (; j <= LAST_ENEMY_UNIT; j++, enemy++) {
                                    if (enemy->unk00 == -1) {
                                        continue;
                                    }
                                    if (enemy->unk00 == unit) {
                                        break;
                                    }
                                    sharedSlot = (u8) (sharedSlot + 1);
                                }
                                *reset = (s8) sharedSlot;
                                playMainBattleChrSeq(*reset, seq, loopLimit);
                                break;
                            }
                        }
                    } else {
                        sharedSlot = 0;
                        enemy      = &BATTLE->units[FIRST_ENEMY_UNIT];
                        for (k = FIRST_ENEMY_UNIT; k < BATTLE_UNIT_COUNT; enemy++, k++) {
                            if (enemy->unk00 == -1) {
                                continue;
                            }
                            reset = BATTLE->animResets;
                            for (j = 0; j < 6; reset++, j++) {
                                if (*reset == -1) {
                                    *reset = (s8) sharedSlot;
                                    playMainBattleChrSeq(*reset, seq, loopLimit);
                                    break;
                                }
                            }
                            sharedSlot = (u8) (sharedSlot + 1);
                        }
                    }
                    break;
                }
                case 9: {
                    s16 x;
                    s16 y;
                    s16 frames;
                    union Fixed16 scroll[2];

                    x                    = *T16->unk24++;
                    y                    = *T16->unk24++;
                    frames               = *T16->unk24++;
                    scroll[1].value      = 0;
                    scroll[1].part.whole = y - 0x60;
                    scroll[0].value      = 0;
                    scroll[0].part.whole = x - 0x80;
                    scroll[0].value -= BATTLE_MAP_SCROLL.x[0].value;
                    scroll[1].value -= BATTLE_MAP_SCROLL.y[0].value;
                    scroll[0].value                                      = _s32_div_f(scroll[0].value, frames);
                    scroll[1].value                                      = _s32_div_f(scroll[1].value, frames);
                    ((struct BattleBgView *) BATTLE)->state.scrollDx     = scroll[0].value;
                    ((struct BattleBgView *) BATTLE)->state.scrollDy     = scroll[1].value;
                    ((struct BattleBgView *) BATTLE)->state.scrollFrames = (u8) frames;
                    break;
                }

                case 0xA: {
                    s32 i;
                    s16 unit;
                    struct BattleUnit *enemy;
                    struct UnitWait *removal;

                    unit    = *T16->unk24++;
                    removal = BATTLE->removals;
                    for (i = 0; i < 6; i++, removal++) {
                        if (removal->unit == -1) {
                            enemy = &BATTLE->units[FIRST_ENEMY_UNIT];
                            if (BATTLE->unk4F08[0x551] == 1) {
                                j          = FIRST_ENEMY_UNIT;
                                sharedSlot = 0;
                                for (; j <= LAST_ENEMY_UNIT; j++, enemy++) {
                                    if (enemy->unk00 == -1) {
                                        continue;
                                    }
                                    if (enemy->stats.id == getSpeciesGroupFirstId(enemy->stats.id)) {
                                        break;
                                    }
                                    sharedSlot = (u8) (sharedSlot + 1);
                                }
                                for (j = 0; j < 6; j++) {
                                    if (removal->unit == sharedSlot) {
                                        break;
                                    }
                                }
                                if (j < 6) {
                                    goto caseA_exit;
                                }
                            } else {
                                j          = FIRST_ENEMY_UNIT;
                                sharedSlot = 0;
                                for (; j <= LAST_ENEMY_UNIT; j++, enemy++) {
                                    if (enemy->unk00 == -1) {
                                        continue;
                                    }
                                    if (enemy->unk00 == unit) {
                                        break;
                                    }
                                    sharedSlot = (u8) (sharedSlot + 1);
                                }
                            }
                            removal->unit   = (s8) sharedSlot;
                            removal->timer  = 0xF;
                            removal->effect = (u8) fadeOutMainPalette(
                                (s16) ((((struct BattleChr *) getMainBattleChr(sharedSlot))->palette << 8) + 0xA00), 0x100,
                                0x7FFF, 1, 1);
                            if (isLocalBattle()) {
                                addSpeciesSecondCount(enemy->stats.id, 1);
                            }
                            break;
                        }
                    }
                    queueDelayedSound(0x26, 0);
                caseA_exit:
                    break;
                }

                case 0xB: {
                    s32 i;
                    s16 unit;
                    struct UnitWait *reveal;
                    struct BattleUnit *enemy;
                    u8 localBattle;
                    BOOL shouldClear;
                    s32 chr;

                    unit   = *T16->unk24++;
                    reveal = BATTLE->reveals;
                    for (i = 0; i < 6; i++, reveal++) {
                        if (reveal->unit == -1) {
                            enemy = &BATTLE->units[FIRST_ENEMY_UNIT];
                            if (BATTLE->unk4F08[0x551] == 1) {
                                j          = FIRST_ENEMY_UNIT;
                                sharedSlot = 0;
                                for (; j <= LAST_ENEMY_UNIT; j++, enemy++) {
                                    if (enemy->unk00 == -1) {
                                        continue;
                                    }
                                    if (enemy->stats.id == getSpeciesGroupFirstId(enemy->stats.id)) {
                                        break;
                                    }
                                    sharedSlot = (u8) (sharedSlot + 1);
                                }
                                for (j = 0; j < 6; j++) {
                                    if (reveal->unit == sharedSlot) {
                                        break;
                                    }
                                }
                                if (j < 6) {
                                    goto caseB_exit;
                                }
                            } else {
                                j          = FIRST_ENEMY_UNIT;
                                sharedSlot = 0;
                                for (; j <= LAST_ENEMY_UNIT; j++, enemy++) {
                                    if (enemy->unk00 == -1) {
                                        continue;
                                    }
                                    if (enemy->unk00 == unit) {
                                        break;
                                    }
                                    sharedSlot = (u8) (sharedSlot + 1);
                                }
                            }
                            reveal->unit  = (s8) sharedSlot;
                            reveal->timer = 0;
                            localBattle   = (BATTLE->unk4F08[0x551] == 0);
                            chr           = getSpeciesFormNumber(enemy->stats.id);
                            if (chr != 0xFFFF) {
                                for (j = 0; j < 5; j++) {
                                    if ((0x10 >> j) == enemy->unk01) {
                                        sharedSel = (u8) j;
                                        break;
                                    }
                                }
                                placeMainBattleChr((u16) chr, -1, -1, (u16) sharedSlot, sharedSlot, sharedSel,
                                                   BATTLE->unk4F08[0x551], localBattle);
                                playMainBattleChrSeq(sharedSlot, 0, -1);
                                shouldClear =
                                    (BATTLE->unk4F08[0x551] == 1 && enemy->unk04 != getSpeciesGroupFirstId(enemy->unk04));
                                clearMainBattleChrFlags(sharedSlot, 0x10);
                                reveal->effect = (u8) fadeInMainPalette(
                                    (s16) ((((struct BattleChr *) getMainBattleChr(sharedSlot))->palette << 8) + 0xA00), 0x100,
                                    0x7FFF, 1, 1);
                                if (shouldClear) {
                                    clearMainBattleChrFlags(sharedSlot, 0x10);
                                }
                            }
                            break;
                        }
                    }
                    queueDelayedSound(0x27, 0);
                caseB_exit:
                    break;
                }
                case 0xC: {
                    s16 arg;

                    arg                = *T16->unk24++;
                    BATTLE->unk45A4[1] = 1;
                    BATTLE->unk45A4[2] = (s8) arg;
                    BATTLE->unk45A4[3] = 1;
                    if ((u8) BATTLE->unk4B91 == 1) {
                        setSlotSpritePriority(0x2A, 2);
                    }
                    break;
                }
                case 0xD: {
                    s16 arg;

                    arg                = *T16->unk24++;
                    BATTLE->unk45A4[1] = 2;
                    BATTLE->unk45A4[2] = (s8) arg;
                    BATTLE->unk45A4[3] = 8;
                    break;
                }
                case 0xE: {
                    s16 unit;
                    s16 value;

                    unit  = *T16->unk24++;
                    value = *T16->unk24++;
                    if (unit <= 5) {
                        initBattlePanelDisplay();
                        updateUnitPanelStatus((s8) unit, value);
                    } else if (BATTLE->unk4F08[0x551] == 1) {
                        s32 enemyIndex;
                        struct BattleUnit *enemy;

                        enemy = &BATTLE->units[FIRST_ENEMY_UNIT];
                        for (enemyIndex = FIRST_ENEMY_UNIT; enemyIndex <= LAST_ENEMY_UNIT; enemyIndex++, enemy++) {
                            if (enemy->unk00 != -1) {
                                updateUnitPanelStatus((s8) enemyIndex, value);
                            }
                        }
                    } else {
                        updateUnitPanelStatus((s8) unit, value);
                    }
                    break;
                }
                case 0xF: {
                    s16 unit;
                    s16 flag;
                    s16 value;

                    unit  = *T16->unk24++;
                    flag  = *T16->unk24++;
                    value = *T16->unk24++;
                    if (unit <= 5) {
                        initBattlePanelDisplay();
                        changeUnitPanelHp((s8) unit, flag, value);
                    } else if (BATTLE->unk4F08[0x551] == 1) {
                        s32 enemyIndex;
                        struct BattleUnit *enemy;

                        enemy = &BATTLE->units[FIRST_ENEMY_UNIT];
                        for (enemyIndex = FIRST_ENEMY_UNIT; enemyIndex <= LAST_ENEMY_UNIT; enemyIndex++, enemy++) {
                            if (enemy->unk00 != -1) {
                                changeUnitPanelHp((s8) enemyIndex, flag, value);
                            }
                        }
                    } else {
                        changeUnitPanelHp((s8) unit, flag, value);
                    }
                    break;
                }
                case 0x10: {
                    s16 unit;
                    s16 flag;
                    s16 value;

                    unit  = *T16->unk24++;
                    flag  = *T16->unk24++;
                    value = *T16->unk24++;
                    if (unit <= 5) {
                        initBattlePanelDisplay();
                        changeUnitPanelMp((s8) unit, flag, value);
                    } else if (BATTLE->unk4F08[0x551] == 1) {
                        s32 enemyIndex;
                        struct BattleUnit *enemy;

                        enemy = &BATTLE->units[FIRST_ENEMY_UNIT];
                        for (enemyIndex = FIRST_ENEMY_UNIT; enemyIndex <= LAST_ENEMY_UNIT; enemyIndex++, enemy++) {
                            if (enemy->unk00 != -1) {
                                changeUnitPanelMp((s8) enemyIndex, flag, value);
                            }
                        }
                    } else {
                        changeUnitPanelMp((s8) unit, flag, value);
                    }
                    break;
                }
                case 0x11: {
                    s16 unit;
                    s16 value;

                    unit  = *T16->unk24++;
                    value = *T16->unk24++;
                    addBattleUnitHp(BATTLE, (s8) unit, value);
                    break;
                }
                case 0x12: {
                    s16 unit;
                    s16 value;

                    unit  = *T16->unk24++;
                    value = *T16->unk24++;
                    addBattleUnitMp(BATTLE, (s8) unit, value);
                    break;
                }
                case 0x13:
                    BATTLE->unk6BE4 = 2;
                    BATTLE->unk6BE5 = 0;
                    break;
                case 0x14:
                    BATTLE->unk6BE4 = 1;
                    BATTLE->unk6BE5 = 0;
                    break;
                    {
                        s16 x16;
                        s16 x15;
                        s16 y16;
                        s16 y15;
                        case 0x15: {
                            s16 file;
                            s16 bg;
                            s16 palette;
                            struct BattleBg *data;
                            struct BgGraphics *gfx;

                            file                                              = *T16->unk24++;
                            bg                                                = *T16->unk24++;
                            x15                                               = *T16->unk24++;
                            y15                                               = *T16->unk24++;
                            palette                                           = *T16->unk24++;
                            ((struct BattleBgLoads *) BATTLE)->mainLoaded[bg] = (u8) file;
                            data                                              = &((struct BattleBgLoads *) BATTLE)->main[bg];
                            gfx                                               = &data->gfx;
                            loadBattleBgGraphics(file, gfx);
                            data->unk218 = loadMainBgChars((u8) bg, -1, (struct CharacterData *) gfx->chars);
                            loadMainPalette((u16) (palette << 4),
                                            (u16) (getPaletteSize((s32) gfx->paletteFile, gfx->palette) >> 1),
                                            (s32) ((struct BgGraphics *) gfx)->palette->pRawData);
                            copy.bg        = (u8) bg;
                            copy.unk2      = data->unk218;
                            copy.unk4      = palette;
                            copy.x         = x15;
                            copy.y         = y15;
                            copy.srcX      = 0;
                            copy.srcY      = 0;
                            copy.width     = gfx->screen->width / 8;
                            copy.height    = gfx->screen->height / 8;
                            copy.src       = gfx->screen->data;
                            copy.srcWidth  = gfx->screen->width / 8;
                            copy.srcHeight = gfx->screen->height / 8;
                            copyMainBgScreenAndFlush((u8 *) &copy);
                            ((struct BattleBgView *) BATTLE)->state.mainPalette[bg] = (u8) palette;
                            break;
                        }
                        case 0x16: {
                            s16 file;
                            s16 bg;
                            s16 palette;
                            struct BattleBg *data;
                            struct BgGraphics *gfx;

                            file                                             = *T16->unk24++;
                            bg                                               = *T16->unk24++;
                            x16                                              = *T16->unk24++;
                            y16                                              = *T16->unk24++;
                            palette                                          = *T16->unk24++;
                            ((struct BattleBgLoads *) BATTLE)->subLoaded[bg] = (u8) file;
                            data                                             = &((struct BattleBgLoads *) BATTLE)->sub[bg];
                            gfx                                              = &data->gfx;
                            loadBattleBgGraphics(file, gfx);
                            data->unk218 = loadSubBgChars((u8) bg, -1, (struct CharacterData *) gfx->chars);
                            loadSubPalette((u16) (palette << 4),
                                           (u16) (getPaletteSize((s32) gfx->paletteFile, gfx->palette) >> 1),
                                           (s32) ((struct BgGraphics *) gfx)->palette->pRawData);
                            copy.bg        = (u8) bg;
                            copy.unk2      = data->unk218;
                            copy.unk4      = palette;
                            copy.x         = x16;
                            copy.y         = y16;
                            copy.srcX      = 0;
                            copy.srcY      = 0;
                            copy.width     = gfx->screen->width / 8;
                            copy.height    = gfx->screen->height / 8;
                            copy.src       = gfx->screen->data;
                            copy.srcWidth  = gfx->screen->width / 8;
                            copy.srcHeight = gfx->screen->height / 8;
                            copySubBgScreenAndFlush((u8 *) &copy);
                            ((struct BattleBgView *) BATTLE)->state.subPalette[bg] = (u8) palette;
                            break;
                        }
                    }
                case 0x17: {
                    s16 bg;
                    struct BattleBg *data;
                    struct BgGraphics *gfx;

                    T16->unk24++;
                    bg   = *T16->unk24++;
                    data = &((struct BattleBgLoads *) BATTLE)->main[bg];
                    gfx  = &data->gfx;
                    clearMainBgRect(bg, 0, 0, 0x20, 0x18, 0);
                    popMainVramToMark(bg, data->unk218);
                    freeBattleBgGraphics(gfx);
                    ((struct BattleBgLoads *) BATTLE)->mainLoaded[bg]       = 0xFF;
                    ((struct BattleBgView *) BATTLE)->state.mainPalette[bg] = 0xFF;
                    ((struct BattleBgView *) BATTLE)->state.mainEffect[bg]  = 0xFF;
                    break;
                }
                case 0x18: {
                    s16 bg;
                    struct BattleBg *data;
                    struct BgGraphics *gfx;

                    T16->unk24++;
                    bg   = *T16->unk24++;
                    data = &((struct BattleBgLoads *) BATTLE)->sub[bg];
                    gfx  = &data->gfx;
                    clearSubBgRect(bg, 0, 0, 0x20, 0x18, 0);
                    popSubVramToMark(bg, data->unk218);
                    freeBattleBgGraphics(gfx);
                    ((struct BattleBgLoads *) BATTLE)->subLoaded[bg]       = 0xFF;
                    ((struct BattleBgView *) BATTLE)->state.subPalette[bg] = 0xFF;
                    ((struct BattleBgView *) BATTLE)->state.subEffect[bg]  = 0xFF;
                    break;
                }
                case 0x19: {
                    s16 sprite;
                    s16 handle;
                    s16 x;
                    s16 y;
                    s16 palette;
                    struct SpriteSlot *slot;

                    sprite  = *T16->unk24++;
                    handle  = *T16->unk24++;
                    x       = *T16->unk24++;
                    y       = *T16->unk24++;
                    palette = *T16->unk24++;
                    if (x == -1 && y == -1) {
                        slot = findSpriteSlot(getUnitPanelPalette(((struct BattleEndScreenUnits *) BATTLE)->main));
                        x    = (s16) (slot->x.part.whole + 0x20);
                        y    = (s16) (slot->y.part.whole - 0x20);
                    }
                    queueSlotSprite((u16) sprite, x, y, (u16) palette, 0, handle);
                    showSlotSprite(handle);
                    break;
                }
                case 0x1A: {
                    s16 handle;

                    handle = *T16->unk24++;
                    releaseSlotSprite(handle);
                    break;
                }
                case 0x1B: {
                    s16 handle;
                    u16 animation;

                    handle    = *T16->unk24++;
                    animation = *(u16 *) T16->unk24++;
                    setSlotSpriteAnimation(handle, animation);
                    break;
                }
                case 0x1C: {
                    s16 x;
                    s16 y;
                    struct BattleUnit *unit;

                    x    = *T16->unk24++;
                    y    = *T16->unk24++;
                    unit = (struct BattleUnit *) ((u8 *) BATTLE + 0x2C70);
                    unit = &unit[((struct BattleEndScreenUnits *) BATTLE)->main];
                    if (((struct BattleUnit *) unit)->stats.id == 0xF1) {
                        x = 0x80;
                        y = 0xBC;
                    }
                    placeSubBattleChr((u16) getSpeciesFormNumber(unit->stats.id), x, y, 0, 0, 0, 0, 0);
                    clearSubBattleChrFlags(0, 0x10);
                    break;
                }
                case 0x1D: {
                    s16 x;
                    s16 y;
                    struct BattleUnit *unit;

                    x    = *T16->unk24++;
                    y    = *T16->unk24++;
                    unit = &BATTLE->units[((struct BattleEndScreenUnits *) BATTLE)->main];
                    placeSubBattleChr((u16) getSpeciesFormNumber(unit->stats.id), x, y, 0, 0, 0, 0, 0);
                    clearSubBattleChrFlags(0, 0x10);
                    break;
                }
                case 0x1E:
                    removeSubBattleChr(0);
                    break;
                case 0x1F: {
                    s16 a;
                    s16 b;
                    s16 c;
                    s16 d;
                    s16 e;

                    a               = *T16->unk24++;
                    b               = *T16->unk24++;
                    c               = *T16->unk24++;
                    d               = *T16->unk24++;
                    e               = *T16->unk24++;
                    BATTLE->unk545E = (u8) fadeInSubPalette(0xA00, 0x100, (u16) ((a << 10) | (b << 5) | c), d, e);
                    break;
                }
                case 0x20: {
                    s16 a;
                    s16 b;
                    s16 c;
                    s16 d;
                    s16 e;

                    a               = *T16->unk24++;
                    b               = *T16->unk24++;
                    c               = *T16->unk24++;
                    d               = *T16->unk24++;
                    e               = *T16->unk24++;
                    BATTLE->unk545E = (u8) fadeOutSubPalette(0xA00, 0x100, (u16) ((a << 10) | (b << 5) | c), d, e);
                    break;
                }
                case 0x21: {
                    s8 unit;

                    unit = ((struct BattleEndScreenUnits *) BATTLE)->sub;
                    placeSubBattleChr((u16) getSpeciesFormNumber(data_ov002_02258e2c[unit]), data_ov002_02258d6c[unit][0],
                                      data_ov002_02258d6c[unit][1], 0, 0, 0, 0, 0);
                    clearSubBattleChrFlags(0, 0x10);
                    break;
                }
                case 0x22: {
                    u16 seq;

                    seq = *(u16 *) T16->unk24++;
                    playSubBattleChrSeq(0, seq, 1);
                    break;
                }
                case 0x23:
                    removeAllMainBattleChrs();
                    break;
                case 0x24: {
                    struct BattleUnit *enemy;
                    s32 unitIndex;
                    u8 localBattle = (BATTLE->unk4F08[0x551] == 0);
                    s32 seq;
                    s32 chr;

                    sharedSlot = 0;
                    enemy      = &BATTLE->units[FIRST_ENEMY_UNIT];
                    seq        = 0;
                    for (unitIndex = FIRST_ENEMY_UNIT; unitIndex < BATTLE_UNIT_COUNT; enemy++, unitIndex++) {
                        if (enemy->unk00 != -1) {
                            if (getUnitStatus(enemy->unk00)->unk2 != 0) {
                                for (j = 0; j < 5; j++) {
                                    if ((0x10 >> j) == enemy->unk01) {
                                        sharedSel = (u8) j;
                                        break;
                                    }
                                }
                                chr = getSpeciesFormNumber(enemy->stats.id);
                                if (chr != 0xFFFF) {
                                    placeMainBattleChr((u16) chr, -1, -1, (u16) sharedSlot, sharedSlot, sharedSel,
                                                       BATTLE->unk4F08[0x551], localBattle);
                                    playMainBattleChrSeq(sharedSlot, seq, -1);
                                    clearMainBattleChrFlags(sharedSlot, 0x10);
                                }
                            }
                            sharedSlot = (u8) (sharedSlot + 1);
                        }
                    }
                    break;
                }
                case 0x25: {
                    s16 index;
                    s16 x;
                    s16 y;

                    index = *T16->unk24++;
                    x     = *T16->unk24++;
                    y     = *T16->unk24++;
                    setMainBgOffset(index, x, y);
                    ((struct BattleBgView *) BATTLE)->state.mainOffsets[index].x.part.whole = x;
                    ((struct BattleBgView *) BATTLE)->state.mainOffsets[index].x.part.frac  = 0;
                    ((struct BattleBgView *) BATTLE)->state.mainOffsets[index].y.part.whole = y;
                    ((struct BattleBgView *) BATTLE)->state.mainOffsets[index].y.part.frac  = 0;
                    break;
                }
                case 0x26: {
                    s16 index;
                    s16 x;
                    s16 y;

                    index = *T16->unk24++;
                    x     = *T16->unk24++;
                    y     = *T16->unk24++;
                    setSubBgOffset(index, x, y);
                    ((struct BattleBgView *) BATTLE)->state.subOffsets[index].x.part.whole = x;
                    ((struct BattleBgView *) BATTLE)->state.subOffsets[index].x.part.frac  = 0;
                    ((struct BattleBgView *) BATTLE)->state.subOffsets[index].y.part.whole = y;
                    ((struct BattleBgView *) BATTLE)->state.subOffsets[index].y.part.frac  = 0;
                    break;
                }
                case 0x27: {
                    s16 handle;
                    s16 x;
                    s16 y;

                    handle = *T16->unk24++;
                    x      = *T16->unk24++;
                    y      = *T16->unk24++;
                    setSlotSpritePosition(handle, x, y);
                    break;
                }
                case 0x28: {
                    s16 index;
                    s16 dx;
                    s16 dy;
                    s16 frames;
                    s16 delay;
                    struct BattleBgScroll *scroll;

                    index                 = *T16->unk24++;
                    dx                    = *T16->unk24++;
                    dy                    = *T16->unk24++;
                    frames                = *T16->unk24++;
                    delay                 = *T16->unk24++;
                    scroll                = &((struct BattleBgView *) BATTLE)->state.main[index];
                    scroll->frames        = frames;
                    scroll->delay         = delay;
                    scroll->dx.part.whole = dx / 256;
                    scroll->dx.part.frac  = dx % 256;
                    scroll->dy.part.whole = dy / 256;
                    scroll->dy.part.frac  = dy % 256;
                    break;
                }
                case 0x29: {
                    s16 index;
                    s16 dx;
                    s16 dy;
                    s16 frames;
                    s16 delay;
                    struct BattleBgScroll *scroll;

                    index                 = *T16->unk24++;
                    dx                    = *T16->unk24++;
                    dy                    = *T16->unk24++;
                    frames                = *T16->unk24++;
                    delay                 = *T16->unk24++;
                    scroll                = &((struct BattleBgView *) BATTLE)->state.sub[index];
                    scroll->frames        = frames;
                    scroll->delay         = delay;
                    scroll->dx.part.whole = dx / 256;
                    scroll->dx.part.frac  = dx % 256;
                    scroll->dy.part.whole = dy / 256;
                    scroll->dy.part.frac  = dy % 256;
                    break;
                }
                case 0x2A: {
                    s16 handle;
                    s16 dxArg;
                    s16 dyArg;
                    u16 frames;
                    u16 delay;
                    union Fixed16 dx;
                    union Fixed16 dy;

                    handle        = *T16->unk24++;
                    dxArg         = *T16->unk24++;
                    dyArg         = *T16->unk24++;
                    frames        = *(u16 *) T16->unk24++;
                    delay         = *(u16 *) T16->unk24++;
                    dx.part.whole = dxArg / 256;
                    dx.part.frac  = dxArg % 256;
                    dy.part.whole = dyArg / 256;
                    dy.part.frac  = dyArg % 256;
                    moveSlotSprite(0, handle, dx, dy, frames, delay);
                    break;
                }
                case 0x2B: {
                    s16 a;
                    s16 b;
                    s16 c;
                    s16 d;

                    a = *T16->unk24++;
                    b = *T16->unk24++;
                    c = *T16->unk24++;
                    d = *T16->unk24++;
                    setMainBgPriorities(a, b, c, d);
                    break;
                }
                case 0x2C: {
                    s16 a;
                    s16 b;
                    s16 c;
                    s16 d;

                    a = *T16->unk24++;
                    b = *T16->unk24++;
                    c = *T16->unk24++;
                    d = *T16->unk24++;
                    setSubBgPriorities(a, b, c, d);
                    break;
                }
                case 0x2D: {
                    s16 handle;
                    s16 priority;

                    handle   = *T16->unk24++;
                    priority = *T16->unk24++;
                    setSlotSpritePriority(handle, (u8) priority);
                    break;
                }
                case 0x2E: {
                    s16 bg;
                    s16 r;
                    s16 g;
                    s16 b;
                    s16 interval;
                    s16 step;

                    bg       = *T16->unk24++;
                    r        = *T16->unk24++;
                    g        = *T16->unk24++;
                    b        = *T16->unk24++;
                    interval = *T16->unk24++;
                    step     = *T16->unk24++;
                    ((struct BattleBgView *) BATTLE)->state.mainEffect[bg] =
                        (u8) fadeInMainPalette((s16) (((struct BattleBgView *) BATTLE)->state.mainPalette[bg] << 4), 0x10,
                                               (u16) ((r << 10) | (g << 5) | b), interval, step);
                    break;
                }
                case 0x2F: {
                    s16 bg;
                    s16 r;
                    s16 g;
                    s16 b;
                    s16 interval;
                    s16 step;
                    u8 palette;
                    u16 color;

                    bg       = *T16->unk24++;
                    r        = *T16->unk24++;
                    g        = *T16->unk24++;
                    b        = *T16->unk24++;
                    interval = *T16->unk24++;
                    step     = *T16->unk24++;
                    palette  = ((struct BattleBgView *) BATTLE)->state.subPalette[bg];
                    color    = (u16) ((r << 10) | (g << 5) | b);
                    if (palette != 0xFF && (palette & 0x80)) {
                        ((struct BattleBgView *) BATTLE)->state.subEffect[bg] =
                            (u8) fadeInSubPalette((s16) (((palette & ~0x80) << 8) + 0x100), 0x100, color, interval, step);
                    } else {
                        ((struct BattleBgView *) BATTLE)->state.subEffect[bg] =
                            (u8) fadeInSubPalette((s16) (palette << 4), 0x10, color, interval, step);
                    }
                    break;
                }
                case 0x30: {
                    s16 bg;
                    s16 r;
                    s16 g;
                    s16 b;
                    s16 interval;
                    s16 step;

                    bg       = *T16->unk24++;
                    r        = *T16->unk24++;
                    g        = *T16->unk24++;
                    b        = *T16->unk24++;
                    interval = *T16->unk24++;
                    step     = *T16->unk24++;
                    ((struct BattleBgView *) BATTLE)->state.mainEffect[bg] =
                        (u8) fadeOutMainPalette((s16) (((struct BattleBgView *) BATTLE)->state.mainPalette[bg] << 4), 0x10,
                                                (u16) ((r << 10) | (g << 5) | b), interval, step);
                    break;
                }
                case 0x31: {
                    s16 bg;
                    s16 r;
                    s16 g;
                    s16 b;
                    s16 interval;
                    s16 step;
                    u8 palette;
                    u16 color;

                    bg       = *T16->unk24++;
                    r        = *T16->unk24++;
                    g        = *T16->unk24++;
                    b        = *T16->unk24++;
                    interval = *T16->unk24++;
                    step     = *T16->unk24++;
                    palette  = ((struct BattleBgView *) BATTLE)->state.subPalette[bg];
                    color    = (u16) ((r << 10) | (g << 5) | b);
                    if (palette != 0xFF && (palette & 0x80)) {
                        ((struct BattleBgView *) BATTLE)->state.subEffect[bg] =
                            (u8) fadeOutSubPalette((s16) (((palette & ~0x80) << 8) + 0x100), 0x100, color, interval, step);
                    } else {
                        ((struct BattleBgView *) BATTLE)->state.subEffect[bg] =
                            (u8) fadeOutSubPalette((s16) (palette << 4), 0x10, color, interval, step);
                    }
                    break;
                }
                case 0x32: {
                    s16 flag;
                    s16 speed;
                    s32 step;

                    flag  = *T16->unk24++;
                    speed = *T16->unk24++;
                    if (flag == 0) {
                        step = _s32_div_f(0x20, speed);
                        fadeInMainPalette(0, 0x100, 0, 0, step);
                        fadeInMainPalette(0x900, 0x100, 0, 0, step);
                        fadeInMainPalette(0xA00, 0x800, 0, 0, step);
                    } else {
                        step = _s32_div_f(0x20, speed);
                        fadeInMainPalette(0, 0x100, 0x7FFF, 0, step);
                        fadeInMainPalette(0x900, 0x100, 0x7FFF, 0, step);
                        fadeInMainPalette(0xA00, 0x800, 0x7FFF, 0, step);
                    }
                    break;
                }
                case 0x33: {
                    s16 flag;
                    s16 speed;
                    s32 step;

                    flag  = *T16->unk24++;
                    speed = *T16->unk24++;
                    if (flag == 0) {
                        step = _s32_div_f(0x20, speed);
                        fadeOutMainPalette(0, 0x100, 0, 0, step);
                        fadeOutMainPalette(0x900, 0x100, 0, 0, step);
                        fadeOutMainPalette(0xA00, 0x800, 0, 0, step);
                    } else {
                        step = _s32_div_f(0x20, speed);
                        fadeOutMainPalette(0, 0x100, 0x7FFF, 0, step);
                        fadeOutMainPalette(0x900, 0x100, 0x7FFF, 0, step);
                        fadeOutMainPalette(0xA00, 0x800, 0x7FFF, 0, step);
                    }
                    break;
                }
                case 0x34: {
                    s16 flag;
                    s16 speed;
                    s32 step;

                    flag  = *T16->unk24++;
                    speed = *T16->unk24++;
                    if (flag == 0) {
                        step = _s32_div_f(0x20, speed);
                        fadeInSubPalette(0, 0x100, 0, 0, step);
                        fadeInSubPalette(0x900, 0x100, 0, 0, step);
                        fadeInSubPalette(0xA00, 0x800, 0, 0, step);
                    } else {
                        step = _s32_div_f(0x20, speed);
                        fadeInSubPalette(0, 0x100, 0x7FFF, 0, step);
                        fadeInSubPalette(0x900, 0x100, 0x7FFF, 0, step);
                        fadeInSubPalette(0xA00, 0x800, 0x7FFF, 0, step);
                    }
                    break;
                }
                case 0x35: {
                    s16 flag;
                    s16 speed;
                    s32 step;

                    flag  = *T16->unk24++;
                    speed = *T16->unk24++;
                    if (flag == 0) {
                        step = _s32_div_f(0x20, speed);
                        fadeOutSubPalette(0, 0x100, 0, 0, step);
                        fadeOutSubPalette(0x900, 0x100, 0, 0, step);
                        fadeOutSubPalette(0xA00, 0x800, 0, 0, step);
                    } else {
                        step = _s32_div_f(0x20, speed);
                        fadeOutSubPalette(0, 0x100, 0x7FFF, 0, step);
                        fadeOutSubPalette(0x900, 0x100, 0x7FFF, 0, step);
                        fadeOutSubPalette(0xA00, 0x800, 0x7FFF, 0, step);
                    }
                    break;
                }
                case 0x36:
                    cleanupBattleSubScreen();
                    setBattleSubBg3Setup(3, 2);
                    setSubBgPriorities(0, 1, 2, 3);
                    break;
                case 0x37:
                    setBattleSubBg3Setup(3, 0);
                    break;
                case 0x38:
                    setupBattleEndSubBgs();
                    break;
                case 0x39: {
                    s32 i;
                    struct BattleBg *bg;

                    setupBattleEndUnitSprites();
                    bg = BATTLE->bg;
                    for (i = 0; i < 4; i++, bg++) {
                        freeBattleBgGraphics(&bg->gfx);
                        if (i < 3) {
                            popSubVramToMark(i, bg->unk218);
                        }
                    }
                    break;
                }
                case 0x3A: {
                    s16 movie;

                    movie = *T16->unk24++;
                    if (movie == 0) {
                        playBattleMovie(3, 0, 0x1D, -1);
                    } else if (movie == 1) {
                        queueNextBattleMovieRange(0x1E, 0xFFFF, -1);
                    } else if (movie == 2) {
                        queueAfterLoopBattleMovieRange(0, 0x1D, -1);
                    }
                    setSubBgOffset(3, 0, 0);
                    ((struct BattleBgView *) BATTLE)->state.subPalette[3] = 0x80;
                    break;
                }
                case 0x3B:
                    stopBattleMovie();
                    break;
                case 0x3C:
                    lockSubPalettes();
                    break;
                case 0x3D:
                    unlockSubPalettes();
                    break;
                case 0x3E: {
                    s16 layers;

                    layers = *T16->unk24++;
                    hideSubLayers((u8) layers);
                    break;
                }
                case 0x3F: {
                    s16 layers;

                    layers = *T16->unk24++;
                    showSubLayers((u8) layers);
                    break;
                }
                case 0x40: {
                    s16 select;

                    select = *T16->unk24++;
                    setBattleDispSelect(select);
                    break;
                }
                case 0x41: {
                    u16 script;

                    script = *(u16 *) T16->unk24++;
                    setEffectTileOffset(0, 0);
                    runMoveScript(script);
                    break;
                }
                case 0x42: {
                    s16 frames;

                    frames     = *T16->unk24++;
                    result     = 1;
                    T16->unk28 = (u16) frames;
                    break;
                }
                case 0x43: {
                    s32 i;
                    s8 *reset;

                    reset = BATTLE->animResets;
                    for (i = 0; i < 6; i++, reset++) {
                        if (*reset != -1) {
                            break;
                        }
                    }
                    if (i < 6) {
                        result = 1;
                        T16->unk24--;
                    }
                    break;
                }
                case 0x44: {
                    if (isMoveScriptDone() == 0) {
                        result = 1;
                        T16->unk24--;
                    } else {
                        clearMainBgRect(0, 0, 0, 0x20, 0x20, 0);
                    }
                    break;
                }
                case 0x45: {
                    if (isBattleMovieFrameShown() == 0) {
                        result = 1;
                        T16->unk24--;
                    }
                    break;
                }
                default:
                    break;
            }
        } while (result == 0);
    }
    updateBattleMessageTimer();
    updateBattlePopups();
    updateBattleShakes();
    updateBattlePaletteFlashes();
    updateBattleAnimResets();
    updateScriptedMapScroll();
    updateBattleRemovals();
    updateBattleReveals();
    if (BATTLE->unk545E != 0xFF && isSubPaletteEffectRunning(BATTLE->unk545E) == 0) {
        stopSubPaletteEffects(BATTLE->unk545E);
        BATTLE->unk545E = 0xFF;
    }
    {
        s32 i;
        for (i = 0; i < 4; i++) {
            if (((struct BattleBgView *) BATTLE)->state.mainEffect[i] != 0xFF &&
                isMainPaletteEffectRunning(((struct BattleBgView *) BATTLE)->state.mainEffect[i]) == 0) {
                stopMainPaletteEffects(((struct BattleBgView *) BATTLE)->state.mainEffect[i]);
                ((struct BattleBgView *) BATTLE)->state.mainEffect[i] = 0xFF;
            }
            if (((struct BattleBgView *) BATTLE)->state.subEffect[i] != 0xFF &&
                isSubPaletteEffectRunning(((struct BattleBgView *) BATTLE)->state.subEffect[i]) == 0) {
                stopSubPaletteEffects(((struct BattleBgView *) BATTLE)->state.subEffect[i]);
                ((struct BattleBgView *) BATTLE)->state.subEffect[i] = 0xFF;
            }
        }
    }
    updateBattleBgScrolls();
    if (result == 1) {
        return 0;
    }
    if (result == 2) {
        return 1;
    }
    return 0;
}

/* Closes the message window once its timer runs out. */
void updateBattleMessageTimer(void) {
    if (BATTLE->messageTimer == 0) {
        return;
    }
    BATTLE->messageTimer--;
    if (BATTLE->messageTimer != 0) {
        return;
    }
    closeBattleMessage();
}

/* Moves the popups up while their timers run, then removes their sprites. The
 * positions are read as u16 and passed as s16 (ldrh, then a sign extension). */
void updateBattlePopups(void) {
    s32 i;
    struct SpriteSlot *sprite;
    s32 j;
    u16 handle;
    struct Popup *popup;

    for (i = 0, popup = BATTLE->popups; i < POPUP_COUNT; i++, popup++) {
        if (popup->active == -1) {
            continue;
        }
        handle = popup->sprite;
        if (popup->timer != 0) {
            popup->timer--;
            if (popup->slow == 0) {
                popup->y.value -= 0x8000;
            } else {
                popup->y.value -= 0x4000;
            }
            for (j = 0; j < POPUP_SPRITE_COUNT; handle++, j++) {
                sprite = findSpriteSlot(handle);
                if (sprite == NULL) {
                    break;
                }
                setSlotSpritePosition(handle, (s16) (u16) sprite->x.part.whole, (s16) (u16) popup->y.part.whole);
            }
        } else {
            for (j = 0; j < POPUP_SPRITE_COUNT; handle++, j++) {
                if (findSpriteSlot(handle) == NULL) {
                    break;
                }
                releaseSlotSprite(handle);
            }
            popup->active = -1;
        }
    }
}

/* Shakes the active units' panels and enemy sprites and characters: odd
 * frames jitter them by a random offset, even frames put them back. */
void updateBattleShakes(void) {
    u16 handle;
    s8 random;
    s8 unit;
    struct BattleShake *shake;
    struct BattleChr *chr;
    s32 i;
    s32 j;
    s32 slot;
    s32 linked;
    struct BattleUnit *enemy;

    linked = 0;
    i      = 0;
    shake  = (struct BattleShake *) BATTLE->unk683C;
    for (; i < 12; i++, shake++) {
        if (shake->unit == -1) {
            continue;
        }
        unit = shake->unit & ~0x80;
        if (unit <= LAST_ALLY_UNIT) {
            handle = getUnitPanelPalette(unit);
        } else {
            handle = (u16) (unit + 0x8a);
            enemy  = &BATTLE->units[FIRST_ENEMY_UNIT];
            slot   = 0;
            for (j = FIRST_ENEMY_UNIT; j <= LAST_ENEMY_UNIT; enemy++, j++) {
                if (enemy->unk00 == -1) {
                    continue;
                }
                if (enemy->unk00 == unit) {
                    chr = getMainBattleChr(slot);
                    break;
                }
                slot = (slot + 1) & 0xFF;
            }
        }
        shake->timer--;
        if (shake->timer & 1) {
            if (unit <= LAST_ALLY_UNIT) {
                union Fixed16 dx;
                union Fixed16 dy;
                s8 random;
                do {
                    random = getRandomSigned(4);
                } while (shake->unk18 == random);
                dy.value      = 0;
                dx.value      = 0;
                shake->unk2   = random;
                dx.part.whole = random;
                startUnitPanelMove(0, unit, dx, dy, 1, 0);
            } else {
                union Fixed16 dy;
                union Fixed16 dx;

                if (!linked) {
                    do {
                        random = getRandomSigned(4);
                    } while (shake->unk18 == random);
                    if (BATTLE->unk4F08[0x551] == 1) {
                        linked = 1;
                    }
                }
                dy.value     = 0;
                dx.value     = 0;
                shake->unk18 = random;
                chr->x       = chr->x + random;
                if (!(shake->unit & 0x80)) {
                    dx.part.whole = random;
                    moveSlotSprite(0, handle, dx, dy, 1, 0);
                    startUnitPanelMove(0, unit, dx, dy, 1, 0);
                }
            }
        } else {
            if (unit <= LAST_ALLY_UNIT) {
                layoutUnitPanelAt(unit, (s16) (u16) shake->panelX.part.whole, (s16) (u16) shake->panelY.part.whole);
            } else {
                *(u32 *) &chr->unk00 = shake->chrHead;
                *(u32 *) &chr->unk04 = shake->chrBody;
                if (!(shake->unit & 0x80)) {
                    setSlotSpritePosition(handle, (s16) (u16) shake->spriteX.part.whole,
                                          (s16) (u16) shake->spriteY.part.whole);
                    getUnitPanelPalette(unit);
                    layoutUnitPanelAt(unit, (s16) (u16) shake->panelX.part.whole, (s16) (u16) shake->panelY.part.whole);
                }
            }
        }
        if (shake->timer == 0) {
            shake->unit = -1;
        }
    }
}

/* Flashes the palettes of the enemies' sprite and character toward a color
 * every few frames while their timers run. */
void updateBattlePaletteFlashes(void) {
    s32 i;
    struct Flash *flash;
    s16 palette;
    u16 *dst;

    for (i = 0, flash = BATTLE->flashes; i < FLASH_COUNT; i++, flash++) {
        if (flash->unit != -1) {
            flash->timer--;
            if (flash->unit > LAST_ALLY_UNIT) {
                palette = (u16) ((findSpriteSlot(flash->unit + 0x8A)->palette << 8) + 0xA00);
                dst     = getSubPaletteBase(palette);
                MI_CpuCopy8(dst, getSubPaletteColor(palette), 0x200);
                blendColorsToward(flash->color, 0x100, (s16) ((flash->timer & 3) * 3), getSubPaletteColor(palette));
                palette =
                    (u16) ((((struct BattleChr *) getMainBattleChr(flash->unit - FIRST_ENEMY_UNIT))->palette << 8) + 0xA00);
                dst = getMainPaletteBase(palette);
                MI_CpuCopy8(dst, getMainPaletteColor(palette), 0x200);
                blendColorsToward(flash->color, 0x100, (s16) ((flash->timer & 3) * 3), getMainPaletteColor(palette));
                markMainPalettesDirty();
                markSubPalettesDirty();
            }
            if (flash->timer == 0) {
                flash->unit = -1;
            }
        }
    }
}

/* Sets the characters in animResets back to sequence 0 once their sequence is
 * done. */
void updateBattleAnimResets(void) {
    s32 i;
    s8 *slot;

    slot = BATTLE->animResets;
    for (i = 0; i < 6; i++) {
        if (*slot != -1 && isMainBattleChrSeqDone(*slot) == 1) {
            playMainBattleChrSeq(*slot, 0, -1);
            *slot = -1;
        }
        slot++;
    }
}

/* Scrolls the battle map by the delta it was given for the frames left, as
 * far as the map's bounds allow. */
void updateScriptedMapScroll(void) {
    union Fixed16 nextX;
    union Fixed16 nextY;
    union Fixed16 dx;
    union Fixed16 dy;
    s32 deltaX;
    s32 deltaY;

    if (((struct BattleBgView *) BATTLE)->state.scrollFrames == 0) {
        return;
    }
    deltaX      = ((struct BattleBgView *) BATTLE)->state.scrollDx;
    nextX.value = BATTLE_MAP_SCROLL.x[0].value + deltaX;
    deltaY      = ((struct BattleBgView *) BATTLE)->state.scrollDy;
    nextY.value = BATTLE_MAP_SCROLL.y[0].value + deltaY;
    if (nextX.part.whole < 0 || *(u16 *) &BATTLE->maxScrollX < nextX.part.whole) {
        dx.value = 0;
    } else {
        dx.value = deltaX;
    }
    if (nextY.part.whole < 0 || *(u16 *) &BATTLE->maxScrollY < nextY.part.whole) {
        dy.value = 0;
    } else {
        dy.value = deltaY;
    }
    scrollMapBy(dx, dy);
    ((struct BattleBgView *) BATTLE)->state.scrollFrames--;
}

/* Once a removal's palette effect has ended and its timer runs out, stops the
 * effect, removes the unit's character and hides its sprite. */
void updateBattleRemovals(void) {
    s32 i;
    struct UnitWait *wait;

    wait = BATTLE->removals;
    for (i = 0; i < 6; i++) {
        if (wait->unit != -1 && isMainPaletteEffectRunning(wait->effect) == 0) {
            if (--wait->timer == 0) {
                stopMainPaletteEffects(wait->effect);
                removeMainBattleChr(wait->unit);
                hideSlotSprite(wait->unit + 0x90);
                wait->unit = -1;
            }
        }
        wait++;
    }
}

/* Once a reveal's palette effect has ended, stops the palette effects of
 * unk545E and shows the unit's sprite again. */
void updateBattleReveals(void) {
    s32 i;
    struct UnitWait *wait;

    wait = BATTLE->reveals;
    for (i = 0; i < 6; i++) {
        if (wait->unit != -1 && isMainPaletteEffectRunning(wait->effect) == 0) {
            stopMainPaletteEffects(BATTLE->unk545E);
            showSlotSprite(wait->unit + 0x90);
            wait->unit = -1;
        }
        wait++;
    }
}

/* Counts down the four background scroll entries of each screen; while an
 * entry runs, its delta moves the background's offset and the offset is set. */
void updateBattleBgScrolls(void) {
    s32 i;
    struct BattleBgScroll *scroll;

    scroll = ((struct BattleBgView *) BATTLE)->state.main;
    for (i = 0; i < 4; i++, scroll++) {
        if (scroll->frames > 0) {
            if (scroll->delay > 0) {
                scroll->delay--;
            } else {
                ((struct BattleBgView *) BATTLE)->state.mainOffsets[i].x.value += scroll->dx.value;
                ((struct BattleBgView *) BATTLE)->state.mainOffsets[i].y.value += scroll->dy.value;
                scroll->frames--;
            }
            setMainBgOffset(i, ((struct BattleBgView *) BATTLE)->state.mainOffsets[i].x.part.whole,
                            ((struct BattleBgView *) BATTLE)->state.mainOffsets[i].y.part.whole);
        }
    }
    scroll = ((struct BattleBgView *) BATTLE)->state.sub;
    for (i = 0; i < 4; i++, scroll++) {
        if (scroll->frames > 0) {
            if (scroll->delay > 0) {
                scroll->delay--;
            } else {
                ((struct BattleBgView *) BATTLE)->state.subOffsets[i].x.value += scroll->dx.value;
                ((struct BattleBgView *) BATTLE)->state.subOffsets[i].y.value += scroll->dy.value;
                scroll->frames--;
            }
            setSubBgOffset(i, ((struct BattleBgView *) BATTLE)->state.subOffsets[i].x.part.whole,
                           ((struct BattleBgView *) BATTLE)->state.subOffsets[i].y.part.whole);
        }
    }
}

/* Whether the battle is over: the party fled, or one side has no unit left
 * standing. Unless dryRun, records the result and, in a link battle, what
 * addLinkWins and addLinkLosses return for each side. */
BOOL checkBattleEnd(BOOL dryRun) {
    s8 actor;
    u8 count;
    s32 i;
    struct BattleUnit *remaining;
    struct BattleUnit *enemy;
    struct BattleUnit *ally;

    actor = BATTLE->actor;
    if (actor <= LAST_ALLY_UNIT && BATTLE->unk3DFE == 0xFFFF && BATTLE->unk3E43 == 7) {
        if (!dryRun) {
            BATTLE->result = BATTLE_FLED;
        }
        return TRUE;
    }
    if (actor >= FIRST_ENEMY_UNIT && BATTLE->unk3DFE == 0xFFFF) {
        BATTLE->units[actor].unk00 = -1;
        for (i = FIRST_ENEMY_UNIT, remaining = &BATTLE->units[FIRST_ENEMY_UNIT]; i <= LAST_ENEMY_UNIT; i++, remaining++) {
            if (remaining->unk00 != -1) {
                break;
            }
        }
        if (i == BATTLE_UNIT_COUNT) {
            if (!dryRun) {
                BATTLE->result = BATTLE_WON;
            }
            return TRUE;
        }
    }
    count = 0;
    for (i = 0, ally = &BATTLE->units[0]; i <= LAST_ALLY_UNIT; i++, ally++) {
        if (ally->unk00 != -1 && ally->stats.hp > 0) {
            count++;
        }
    }
    if (count == 0) {
        if (!dryRun) {
            BATTLE->result = BATTLE_LOST;
            if (isLinkBattle()) {
                BATTLE->wins           = addLinkWins(0);
                BATTLE->losses         = addLinkLosses(1);
                BATTLE->linkBattleLost = 1;
            }
        }
        return TRUE;
    }
    count = 0;
    for (i = FIRST_ENEMY_UNIT, enemy = &BATTLE->units[FIRST_ENEMY_UNIT]; i <= LAST_ENEMY_UNIT; i++, enemy++) {
        if (enemy->unk00 != -1 && enemy->stats.hp > 0) {
            count++;
        }
    }
    if (count == 0) {
        if (!dryRun) {
            BATTLE->result = BATTLE_WON;
            if (isLinkBattle()) {
                BATTLE->wins           = addLinkWins(1);
                BATTLE->losses         = addLinkLosses(0);
                BATTLE->linkBattleLost = 0;
            }
        }
        return TRUE;
    }
    return FALSE;
}

/* Whether the first three units of the party's order are all down. */
BOOL areActivePartyDown(void) {
    s32 i;
    s8 unit;
    struct BattleUnit *units;

    for (i = 0; i < 3; i++) {
        unit  = BATTLE->unitOrder[0][i];
        units = BATTLE->units;
        if (unit != -1 && units[unit].unk00 != -1 && units[unit].stats.hp > 0) {
            return FALSE;
        }
    }
    return TRUE;
}

struct BattleEndScreen {
    u8 pad0[0x6358];
    s8 wait;
    u8 pad1[3];
    s32 sprite;
    u8 flashCount;
    u8 flashTimer;
    u8 pad2[9];
    u8 touchScroll;
};

struct BattleSelect {
    u8 pad0[0x6B12];
    s8 unitA;
    s8 unitB;
    u8 slot;
    u8 flag;
};

#define BATTLE_END_SCREEN ((struct BattleEndScreen *) BATTLE)
#define BATTLE_SELECT ((struct BattleSelect *) BATTLE)

struct MarkWindow {
    u8 window;
    u8 mode;
    u8 timer;
};

/* The battle's unit choice when the active party is down: lets the player pick a living bench
 * Digimon to swap into the three active slots, with a confirmation prompt. */
void runBenchUnitChoice(struct BattleTask *task) {
    s32 changed;
    s32 touchedLow;
    struct BattleUnit *unit;
    struct MarkWindow *mark;
    struct Window *window;
    union Fixed16 dx;
    union Fixed16 dy;
    s32 action;
    s32 i;
    s32 j;
    u8 slot;
    s8 unitIndex;
    u16 touched;

    switch (task->step) {
        case 0:
            BATTLE_END_SCREEN->wait        = 0xC;
            task->step                     = 1;
            BATTLE_END_SCREEN->touchScroll = 0;
            queueSlotSprite(0xB, 0x100, 0x20, 0xD, 0, 0x23);
            /* fall through */
        case 1:
            if (BATTLE_END_SCREEN->wait > 0) {
                BATTLE_END_SCREEN->wait--;
                break;
            }
            showBattleMessage(0x13, 0);
            setMainBgPriorities(0, 1, 2, 3);
            setMainBattleChrsPriority(3);
            BATTLE_END_SCREEN->wait = 0x78;
            loadMainSpritePalette(0x23, 0xE);
            task->step = 2;
            /* fall through */
        case 2: {
            if (BATTLE_END_SCREEN->wait > 0) {
                BATTLE_END_SCREEN->wait--;
                break;
            }
            closeBattleMessage();
            unitIndex = BATTLE->unitOrder[0][0];
            unit      = &BATTLE->units[unitIndex];
            for (i = 0; i < 5; i++) {
                if (unit->unk01 & (0x10 >> i)) {
                    BATTLE_SELECT->slot  = i;
                    BATTLE_SELECT->unitA = unitIndex;
                    break;
                }
            }
            BATTLE_SELECT->unitB = BATTLE->unitOrder[0][3];
            BATTLE_SELECT->flag  = 0;
            setMainBgPriorities(0, 1, 2, 3);
            setMainBattleChrsPriority(3);
            setBattleMainBlend(1, 0x32, 0xA, 0xC);
            BATTLE->unk45A4[1]      = 1;
            BATTLE->unk45A4[2]      = 6;
            BATTLE->unk45A4[3]      = 0;
            BATTLE_END_SCREEN->wait = 0x10;
            task->step              = 3;
            break;
        }
        case 3: {

            if (BATTLE_END_SCREEN->wait > 0) {
                BATTLE_END_SCREEN->wait--;
                if (BATTLE_END_SCREEN->wait != 0) {
                    break;
                }
                unit = &BATTLE->units[BATTLE_SELECT->unitA];
                clearRangeMarks();
                drawRangeMarks(0, unit->unk01);
                break;
            }
            changed = 0;
            action  = 0;
            slot    = BATTLE_SELECT->slot;
            if (BATTLE_SELECT->flag == 1 && (getTouchedRects(data_ov002_02258a88, 1) >> 8) != NO_RECT) {
                action                         = 4;
                BATTLE_END_SCREEN->touchScroll = 1;
            }
            touched = getTouchedRects(data_ov002_02258c7c, 5);
            if ((touched >> 8) != NO_RECT) {
                for (i = 0; i < 3; i++) {
                    unitIndex = BATTLE->unitOrder[0][i];
                    if (unitIndex == -1) {
                        continue;
                    }
                    unit = &BATTLE->units[unitIndex];
                    if (unit->unk00 == -1) {
                        continue;
                    }
                    if (unit->unk01 & (0x10 >> (touched >> 8))) {
                        BATTLE_SELECT->unitA = unitIndex;
                        action               = 1;
                        break;
                    }
                }
                BATTLE_END_SCREEN->touchScroll = 1;
            } else if ((u8) touched != NO_RECT) {
                touchedLow = (u8) touched;
                for (i = 0; i < 3; i++) {
                    unitIndex = BATTLE->unitOrder[0][i];
                    if (unitIndex == -1) {
                        continue;
                    }
                    unit = &BATTLE->units[unitIndex];
                    if (unit->unk00 == -1) {
                        continue;
                    }
                    if ((unit->unk01 & (0x10 >> touchedLow)) && BATTLE_SELECT->unitA != unitIndex) {
                        BATTLE_SELECT->unitA           = unitIndex;
                        changed                        = 1;
                        BATTLE_END_SCREEN->touchScroll = 1;
                        slot                           = touchedLow;
                        break;
                    }
                }
                BATTLE_END_SCREEN->touchScroll = 1;
            }
            if (getPadPressed() & (PAD_BUTTON_A | 0x200)) {
                action = 1;
            } else if (BATTLE_SELECT->flag == 1 && (getPadPressed() & PAD_BUTTON_X)) {
                action = 4;
            } else if ((getPadRepeat() & PAD_KEY_LEFT) || (getPadRepeat() & PAD_KEY_RIGHT)) {
                for (i = 0; i < 5; i++) {
                    if (getPadRepeat() & PAD_KEY_LEFT) {
                        if (slot == 0) {
                            slot = 5;
                        }
                        slot = (u8) (slot - 1);
                    } else if (getPadRepeat() & PAD_KEY_RIGHT) {
                        slot = (u8) (slot + 1);
                        if (slot >= 5) {
                            slot = 0;
                        }
                    }
                    for (j = 0; j < 3; j++) {
                        unitIndex = BATTLE->unitOrder[0][j];
                        if (unitIndex == -1) {
                            continue;
                        }
                        unit = &BATTLE->units[unitIndex];
                        if (unit->unk00 == -1) {
                            continue;
                        }
                        if (unit->unk01 & (0x10 >> slot)) {
                            BATTLE_SELECT->slot  = slot;
                            changed              = 1;
                            BATTLE_SELECT->unitA = unitIndex;
                            break;
                        }
                    }
                    if (changed == 1) {
                        break;
                    }
                }
            }
            if (action == 1) {
                queueDelayedSound(1, 0);
                clearRangeMarks();
                drawRangeMarks(0, BATTLE->units[BATTLE_SELECT->unitA].unk01);
                dy.value = 0;
                dx.value = 0;
                if (BATTLE_SELECT->flag == 1) {
                    dx.part.whole = 8;
                    moveSlotSprite(0, 0x23, dx, dy, 8, 0xC);
                }
                queueSlotSprite(9, 0x100, 0x38, 0xD, 0, 0x24);
                showSlotSprite(0x24);
                dx.part.whole = -8;
                moveSlotSprite(0, 0x24, dx, dy, 8, 0xC);
                task->step = 4;
            } else if (action == 4) {
                struct SpriteSlot *sprite;

                queueDelayedSound(1, 0);
                clearRangeMarks();
                sprite = findSpriteSlot(0x23);
                setSlotSpritePosition(0x23, (s16) (sprite->x.part.whole - 0x10), sprite->y.part.whole);
                dx.value      = 0;
                dx.part.whole = 8;
                dy.value      = 0;
                moveSlotSprite(0, 0x23, dx, dy, 0xA, 0xC);
                BATTLE_END_SCREEN->wait       = 0xA;
                BATTLE_END_SCREEN->sprite     = 0x23;
                BATTLE_END_SCREEN->flashTimer = 0xC;
                task->unk1E[1]                = 8;
                task->step                    = 0xE;
            } else if (changed == 1) {
                queueDelayedSound(0, 0);
                clearRangeMarks();
                drawRangeMarks(0, BATTLE->units[BATTLE_SELECT->unitA].unk01);
            }
            break;
        }
        case 4: {
            unit = &BATTLE->units[BATTLE_SELECT->unitB];
            clearRangeMarks();
            drawRangeMarks(BATTLE->units[BATTLE_SELECT->unitB].unk01, BATTLE->units[BATTLE_SELECT->unitA].unk01);
            for (i = 0; i < 5; i++) {
                if (unit->unk01 & (0x10 >> i)) {
                    BATTLE_SELECT->slot = i;
                    break;
                }
            }
            task->step = 5;
        }
            /* fall through */
        case 5: {
            s32 changed;

            changed = 0;
            action  = 0;
            slot    = BATTLE_SELECT->slot;
            if ((getTouchedRects(data_ov002_02258a90, 1) >> 8) != NO_RECT) {
                action                         = 2;
                BATTLE_END_SCREEN->touchScroll = 1;
            }
            touched = getTouchedRects(data_ov002_02258c64, 3);
            if ((touched >> 8) != NO_RECT) {
                for (i = 3; i < 6; i++) {
                    unitIndex = BATTLE->unitOrder[0][i];
                    if (unitIndex == -1) {
                        continue;
                    }
                    unit = &BATTLE->units[unitIndex];
                    if (unit->unk00 == -1) {
                        continue;
                    }
                    if (unit->unk01 & (0x10 >> ((touched >> 8) + 2))) {
                        BATTLE_SELECT->unitB = unitIndex;
                        slot                 = (u8) ((touched >> 8) + 2);
                        BATTLE_SELECT->slot  = slot;
                        action               = 1;
                        break;
                    }
                }
                BATTLE_END_SCREEN->touchScroll = 1;
            } else if ((u8) touched != NO_RECT) {
                for (i = 3; i < 6; i++) {
                    unitIndex = BATTLE->unitOrder[0][i];
                    if (unitIndex == -1) {
                        continue;
                    }
                    unit = &BATTLE->units[unitIndex];
                    if (unit->unk00 == -1) {
                        continue;
                    }
                    if ((unit->unk01 & (0x10 >> ((u8) touched + 2))) && BATTLE_SELECT->unitB != unitIndex) {
                        BATTLE_SELECT->unitB = unitIndex;
                        slot                 = (u8) ((u8) touched + 2);
                        BATTLE_SELECT->slot  = slot;
                        changed              = 1;
                        break;
                    }
                }
                BATTLE_END_SCREEN->touchScroll = 1;
            }
            if (getPadPressed() & (PAD_BUTTON_A | 0x200)) {
                action = 1;
            } else if (getPadPressed() & PAD_BUTTON_B) {
                action = 2;
            } else if ((getPadRepeat() & PAD_KEY_LEFT) || (getPadRepeat() & PAD_KEY_RIGHT)) {
                for (i = 0; i < 5; i++) {
                    if (getPadRepeat() & PAD_KEY_LEFT) {
                        if (slot == 0) {
                            slot = 5;
                        }
                        slot = (u8) (slot - 1);
                    } else if (getPadRepeat() & PAD_KEY_RIGHT) {
                        slot = (u8) (slot + 1);
                        if (slot >= 5) {
                            slot = 0;
                        }
                    }
                    for (j = 3; j < 6; j++) {
                        unitIndex = BATTLE->unitOrder[0][j];
                        if (unitIndex == -1) {
                            continue;
                        }
                        unit = &BATTLE->units[unitIndex];
                        if (unit->unk00 == -1) {
                            continue;
                        }
                        if (unit->unk01 & (0x10 >> slot)) {
                            BATTLE_SELECT->slot  = slot;
                            changed              = 1;
                            BATTLE_SELECT->unitB = unitIndex;
                            break;
                        }
                    }
                    if (changed == 1) {
                        break;
                    }
                }
            }
            if (action == 1) {
                queueDelayedSound(1, 0);
                clearRangeMarks();
                drawRangeMarks(BATTLE->units[BATTLE_SELECT->unitB].unk01, BATTLE->units[BATTLE_SELECT->unitA].unk01);
                dy.value      = 0;
                dy.part.whole = 4;
                dx.value      = 0;
                startUnitPanelMove(0, BATTLE_SELECT->unitA, dx, dy, 0x10, 0);
                dy.part.whole = -4;
                startUnitPanelMove(0, BATTLE_SELECT->unitB, dx, dy, 0x10, 0);
                dx.part.whole = 8;
                dy.value      = 0;
                moveSlotSprite(1, 0x24, dx, dy, 8, 0xC);
                task->step = 6;
            } else if (action == 2) {
                struct SpriteSlot *sprite;

                queueDelayedSound(3, 0);
                clearRangeMarks();
                drawRangeMarks(0, BATTLE->units[BATTLE_SELECT->unitA].unk01);
                dy.value = 0;
                dx.value = 0;
                sprite   = findSpriteSlot(0x24);
                setSlotSpritePosition(0x24, (s16) (sprite->x.part.whole - 0x10), sprite->y.part.whole);
                dx.part.whole = 8;
                moveSlotSprite(1, 0x24, dx, dy, 0xA, 0xC);
                BATTLE_END_SCREEN->wait       = 0xA;
                BATTLE_END_SCREEN->sprite     = 0x24;
                BATTLE_END_SCREEN->flashTimer = 0xC;
                task->unk1E[1]                = 0xD;
                task->step                    = 0xE;
            } else if (changed == 1) {
                queueDelayedSound(0, 0);
                clearRangeMarks();
                drawRangeMarks(BATTLE->units[BATTLE_SELECT->unitB].unk01, BATTLE->units[BATTLE_SELECT->unitA].unk01);
            }
            break;
        }
        case 6: {
            u8 slotB;
            u8 slotA;
            s32 diff;

            if (isUnitPanelStill(BATTLE_SELECT->unitA) != 1) {
                break;
            }
            unit = &BATTLE->units[BATTLE_SELECT->unitA];
            for (i = 0; i < 5; i++) {
                if (unit->unk01 & (0x10 >> i)) {
                    slotA = (u8) i;
                    break;
                }
            }
            unit = &BATTLE->units[BATTLE_SELECT->unitB];
            for (i = 0; i < 5; i++) {
                if (unit->unk01 & (0x10 >> i)) {
                    slotB = (u8) i;
                    break;
                }
            }
            if (slotA != slotB) {
                if (slotB < slotA) {
                    dx.part.whole = -4;
                } else {
                    dx.part.whole = 4;
                }
                dx.part.frac = 0;
                dy.value     = 0;
                diff         = data_ov002_02258c2c[slotB][0] - data_ov002_02258c2c[slotA][0];
                if (diff < 0) {
                    diff = -diff;
                }
                startUnitPanelMove(0, BATTLE_SELECT->unitA, dx, dy, (u16) (diff / 4), 0);
                dx.part.whole *= -1;
                diff = data_ov002_02258c2c[slotB][0] - data_ov002_02258c2c[slotA][0];
                if (diff < 0) {
                    diff = -diff;
                }
                startUnitPanelMove(0, BATTLE_SELECT->unitB, dx, dy, (u16) (diff / 4), 0);
            }
            task->step = 7;
            break;
        }
        case 7: {
            s8 pos;
            u8 modes;

            if (isUnitPanelStill(BATTLE_SELECT->unitA) != 1) {
                break;
            }
            for (i = 0; i < 3; i++) {
                if (BATTLE->unitOrder[0][i] == BATTLE_SELECT->unitA) {
                    pos = (s8) i;
                    break;
                }
            }
            for (j = 3; j < 6; j++) {
                if (BATTLE->unitOrder[0][j] == BATTLE_SELECT->unitB) {
                    s8 temp = BATTLE->unitOrder[0][pos];

                    unitIndex                                 = BATTLE->unitOrder[0][j];
                    BATTLE->unitOrder[0][j]                   = temp;
                    BATTLE->unitOrder[0][pos]                 = unitIndex;
                    modes                                     = BATTLE->units[unitIndex].unk01;
                    BATTLE->units[unitIndex].unk01            = BATTLE->units[BATTLE_SELECT->unitA].unk01;
                    BATTLE->units[BATTLE_SELECT->unitA].unk01 = modes;
                    break;
                }
            }
            unitIndex            = BATTLE_SELECT->unitA;
            BATTLE_SELECT->unitA = BATTLE_SELECT->unitB;
            BATTLE_SELECT->unitB = unitIndex;
            unit                 = &BATTLE->units[BATTLE_SELECT->unitA];
            for (i = 0; i < 5; i++) {
                if (unit->unk01 & (0x10 >> i)) {
                    BATTLE_SELECT->slot = i;
                    break;
                }
            }
            for (i = 0; i <= 2; i++) {
                unitIndex = BATTLE->unitOrder[0][i];
                if (unitIndex != -1 && BATTLE->units[unitIndex].stats.hp > 0) {
                    break;
                }
            }
            if (i > 2) {
                BATTLE_SELECT->flag = 0;
            } else {
                dx.value      = 0;
                dy.value      = 0;
                dx.part.whole = -8;
                showSlotSprite(0x23);
                moveSlotSprite(0, 0x23, dx, dy, 8, 0);
                BATTLE_SELECT->flag = 1;
            }
            clearRangeMarks();
            drawRangeMarks(0, BATTLE->units[BATTLE_SELECT->unitA].unk01);
            BATTLE_END_SCREEN->wait = 8;
            task->step              = 3;
            break;
        }
        case 8: {
            struct WindowParams params;

            if (BATTLE_END_SCREEN->wait > 0) {
                BATTLE_END_SCREEN->wait--;
                break;
            }
            loadMainGfxFileOnCurrentBg(getBgGraphicsFiles(0xB0), 0, -1, 0xD);
            mark = (struct MarkWindow *) (BATTLE->unk675C + 4);
            {
                struct WindowParams *src = data_ov002_02258dec;
                for (i = 0; i < 2; i++, mark++, src++) {
                    params.flags    = src->flags;
                    params.x        = src->x;
                    params.y        = src->y;
                    params.gfxSlot  = *(u8 *) &src->gfxSlot;
                    params.unk8     = src->unk8;
                    params.unkA     = src->unkA;
                    params.width    = src->width;
                    params.height   = src->height;
                    params.unk10    = src->unk10;
                    params.unk12    = src->unk12;
                    params.unk14    = src->unk14;
                    params.unk16    = src->unk16;
                    params.unk18    = src->unk18;
                    params.callback = src->callback;
                    mark->window    = createWindow(&params);
                    window          = getWindow(mark->window);
                    window->flags &= ~0xC000;
                }
            }
            task->step = 9;
            break;
        }
        case 9: {
            mark = (struct MarkWindow *) (BATTLE->unk675C + 4);
            for (i = 0; i < 2; i++, mark++) {
                mark->mode  = 1;
                mark->timer = 0xA;
                window      = getWindow(mark->window);
                revealTileMap(window->unk20, window->width, window->height, 0, 0);
                redrawWindow(mark->window);
            }
            task->step = 0xA;
            break;
        }
        case 10:
            if (tickRangeMarkWindows() == 0) {
                break;
            }
            *(s32 *) BATTLE->unk675C = createButtonGroup(0, 1, handleRangeMarkButtons);
            addRectButton((s16) (data_ov002_02258dec[0].x * 8), (s16) (data_ov002_02258dec[0].y * 8),
                          (s16) (data_ov002_02258dec[0].width * 8), (s16) (data_ov002_02258dec[0].height * 8), 0,
                          *(s32 *) BATTLE->unk675C);
            addRectButton((s16) (data_ov002_02258dec[1].x * 8), (s16) (data_ov002_02258dec[1].y * 8),
                          (s16) (data_ov002_02258dec[1].width * 8), (s16) (data_ov002_02258dec[1].height * 8), 0,
                          *(s32 *) BATTLE->unk675C);
            BATTLE->unk675C[0xB] = 1;
            setButtonGroupCursor(BATTLE->unk675C[0xB], *(s32 *) BATTLE->unk675C);
            drawWindowFrame20(BATTLE->unk675C[7], 0, data_ov002_02258be4[3], 0, 0);
            redrawWindow(BATTLE->unk675C[7]);
            task->step           = 0xB;
            BATTLE->unk675C[0xA] = 0;
            break;
        case 11: {
            if (BATTLE->unk675C[0xA] == 0) {
                break;
            }
            closeButtonGroup(*(s32 *) BATTLE->unk675C);
            mark = (struct MarkWindow *) (BATTLE->unk675C + 4);
            for (i = 0; i < 2; i++, mark++) {
                mark->mode  = 2;
                mark->timer = 0xA;
                window      = getWindow(mark->window);
                revealTileMap(window->unk20, window->width, window->height, 0, 0x64);
                redrawWindow(mark->window);
            }
            task->step = 0xC;
            break;
        }
        case 12: {
            if (tickRangeMarkWindows() == 0) {
                break;
            }
            closeWindow(BATTLE->unk675C[4]);
            closeWindow(BATTLE->unk675C[7]);
            releaseGfxSlot(0);
            if (BATTLE->unk675C[0xA] == 1) {
                action = 1;
            }
            if (BATTLE->unk675C[0xA] == 2) {
                action = 2;
            }
            if (action == 1) {
                BATTLE->unk45A4[1] = 2;
                BATTLE->unk45A4[2] = 6;
                BATTLE->unk6BE4    = 1;
                BATTLE->unk6BE5    = 0;
                clearBattlePanelSprites();
                initBattlePanelDisplay();
                BATTLE_END_SCREEN->wait = 0x10;
                task->step              = 0xF;
            } else if (action == 2) {
                clearRangeMarks();
                drawRangeMarks(0, BATTLE->units[BATTLE_SELECT->unitA].unk01);
                BATTLE_END_SCREEN->wait = 0;
                task->step              = 0xD;
            }
            break;
        }
        case 13: {
            if (BATTLE_END_SCREEN->wait > 0) {
                BATTLE_END_SCREEN->wait--;
                break;
            }
            if (BATTLE_SELECT->flag == 1) {
                dx.value      = 0;
                dx.part.whole = -8;
                dy.value      = 0;
                moveSlotSprite(0, 0x23, dx, dy, 8, 0);
                BATTLE_END_SCREEN->wait = 8;
            }
            task->step = 3;
            break;
        }
        case 14:
            if (BATTLE_END_SCREEN->flashTimer == 0) {
                break;
            }
            BATTLE_END_SCREEN->flashTimer--;
            if (BATTLE_END_SCREEN->flashTimer % 3 == 0) {
                BATTLE_END_SCREEN->flashCount++;
                setSlotSpritePalette(BATTLE_END_SCREEN->sprite, 0xE, 0);
                if (BATTLE_END_SCREEN->flashCount & 1) {
                    shiftMainPalette(0x9E0, 0x10, 0xF);
                } else {
                    shiftMainPalette(0x9E0, 0x10, 0);
                }
                markMainPalettesDirty();
            }
            if (BATTLE_END_SCREEN->flashTimer == 0) {
                setSlotSpritePalette(BATTLE_END_SCREEN->sprite, 0xD, 0);
                task->step = task->unk1E[1];
            }
            break;
        case 15:
            if (BATTLE_END_SCREEN->wait > 0) {
                BATTLE_END_SCREEN->wait--;
                break;
            }
            if (BATTLE->unk6BE4 == 0) {
                setMainBgPriorities(1, 2, 0, 3);
                setMainBattleChrsPriority(2);
                releaseSlotSprite(0x23);
                disableBattleMainBlend();
                task->phase = 0xF;
                task->step  = 0;
            }
            break;
    }
    if (BATTLE_END_SCREEN->touchScroll == 1) {
        disableTouchScroll();
        BATTLE_END_SCREEN->touchScroll = 2;
        return;
    }
    if (BATTLE_END_SCREEN->touchScroll == 2) {
        enableTouchScroll();
        BATTLE_END_SCREEN->touchScroll = 0;
    }
}

/* Advances the panel display to the next turns after a turn ends. match
 * depends on sharing x, y and the Fixed16 variables across the cases, on the
 * declaration order of the case's locals, and on writing the turn advances as
 * turn++: together they give the original's stack slots and registers. */
void advanceNextTurnPanels(struct BattleTask *task) {
    s16 x;
    s16 y;
    union Fixed16 dx;
    union Fixed16 dy;
    union Fixed16 panelDy;
    union Fixed16 phase2Dy;
    union Fixed16 phase1Dy;
    union Fixed16 panelDx;
    union Fixed16 phase2Dx;
    union Fixed16 phase1Dx;

    switch (task->step) {
        case 0: {
            u16 frames;

            y             = data_ov002_0225a9e8[0].pos.y.part.whole;
            dy.value      = 0;
            dy.part.whole = 4;
            dx.value      = 0;
            frames        = (u16) _s32_div_f(data_ov002_02258a58[0] - y, dy.part.whole);
            moveBattlePanel(0, (u8) * (s32 *) ((u8 *) BATTLE + 0x6BE0), dx, dy, frames, 0);
            task->step = 3;
            break;
        }
        case 3: {
            u8 panel;
            s32 j;
            s32 i;
            u8 turn;
            u16 frames;
            u16 delay;
            u8 oldTurn;
            s32 skip;
            struct BattleUnit *enemy;
            s32 scan;
            s32 random;
            s32 distance;

            if (isBattlePanelStill(0) != 1) {
                return;
            }
            oldTurn = task->turn;
            turn    = (u8) (oldTurn + 1);
            if (turn >= TURN_COUNT) {
                turn = 0;
            }
            for (i = 0; i < TURN_COUNT; i++) {
                for (j = 3; j < 6; j++) {
                    if (BATTLE->turns[turn].unit == BATTLE->unitOrder[0][j]) {
                        break;
                    }
                }
                if (j < 6 || (BATTLE->units[BATTLE->turns[turn].unit].stats.hp <= 0 &&
                              BATTLE->units[BATTLE->turns[turn].unit].stats.maxHp > 0)) {
                    turn++;
                    if (turn >= TURN_COUNT) {
                        turn = 0;
                    }
                    continue;
                }
                setFirstUnitPanelUnit(BATTLE->turns[turn].unit);
                setupFirstBattlePanel(0, -0x10);
                phase1Dx.value = 0;
                phase1Dy.value = 0x80000;
                moveFirstBattlePanel(2, phase1Dx, phase1Dy, 0x16, 0);
                queueSlotSprite(0x163, -0x60, 0xc0, 0xf, 0, 0x1d);
                showSlotSprite(0x1d);
                phase2Dx.value = 0x80000;
                phase2Dy.value = 0;
                moveSlotSprite(0, 0x1d, phase2Dx, phase2Dy, 0xc, 0);
                queueDelayedSound(0xe, 0);
                queueDelayedSound(0x2c, 0x14);
                *((s8 *) BATTLE + 0x6B16) = -1;
                task->turn                = turn;
                break;
            }
            if (turn < oldTurn) {
                distance = (u8) (turn + TURN_COUNT - oldTurn);
            } else {
                distance = (u8) (turn - oldTurn);
            }
            for (i = 0; i < distance; i++) {
                selectNextTurn(&BATTLE->turns[oldTurn]);
                oldTurn++;
                if (oldTurn >= TURN_COUNT) {
                    oldTurn = 0;
                }
            }
            turn++;
            if (turn >= TURN_COUNT) {
                turn = 0;
            }
            for (i = 4; i >= 0; i--) {
                closeUnitPanel((u8) i);
            }
            panel = 0;
            delay = 1;
            scan  = 0;
            skip  = 0;
            for (; scan < TURN_COUNT; scan++) {
                for (j = 3; j < 6; j++) {
                    if (BATTLE->turns[turn].unit == BATTLE->unitOrder[0][j]) {
                        break;
                    }
                }
                if (j >= 6) {
                    if (BATTLE->units[BATTLE->turns[turn].unit].stats.hp > 0 ||
                        BATTLE->units[BATTLE->turns[turn].unit].stats.maxHp < 0) {
                        skip = 0;
                        if (BATTLE->unk4F08[0x551] == 1) {
                            random = getSpeciesGroupFirstId(BATTLE->units[BATTLE->turns[turn].unit].stats.id);
                            enemy  = &BATTLE->units[FIRST_ENEMY_UNIT];
                            for (j = FIRST_ENEMY_UNIT; j <= LAST_ENEMY_UNIT; enemy++, j++) {
                                if (enemy->unk00 == -1) {
                                    continue;
                                }
                                if (enemy->stats.id == random) {
                                    if (enemy->stats.hp <= 0) {
                                        skip = 1;
                                    }
                                    break;
                                }
                            }
                        }
                        if (skip == 0) {
                            x = data_ov002_02258b28[panel][0];
                            y = data_ov002_02258b28[panel][1];
                            setUnitPanelUnit(panel, BATTLE->turns[turn].unit);
                            setupBattlePanel(panel, x, y);
                            panelDy.value      = 0;
                            panelDx.value      = 0;
                            panelDy.part.whole = 4;
                            frames             = (u16) _s32_div_f(data_ov002_02258a58[panel + 1] - y, panelDy.part.whole);
                            moveBattlePanel(0, panel, panelDx, panelDy, frames, delay);
                            queueDelayedSound(0x2c, (u16) (delay + frames));
                            delay = (u16) (delay + frames / 2);
                            panel++;
                        }
                    }
                }
                turn++;
                if (turn >= TURN_COUNT) {
                    turn = 0;
                }
                if (panel == 5) {
                    break;
                }
            }
            for (;;) {
                turn = task->turn;
                for (j = 3; j < 6; j++) {
                    if (BATTLE->turns[turn].unit == BATTLE->unitOrder[0][j]) {
                        break;
                    }
                }
                if (j == 6) {
                    if (BATTLE->units[BATTLE->turns[task->turn].unit].stats.hp > 0 ||
                        BATTLE->units[BATTLE->turns[task->turn].unit].stats.maxHp < 0) {
                        break;
                    }
                }
                task->turn++;
            }
            if (BATTLE->turns[turn].unit >= FIRST_ENEMY_UNIT) {
                enemy = &BATTLE->units[FIRST_ENEMY_UNIT];
                if (BATTLE->unk4F08[0x551] == 1) {
                    for (i = FIRST_ENEMY_UNIT; i <= LAST_ENEMY_UNIT; i++, enemy++) {
                        if (enemy->unk00 == -1) {
                            continue;
                        }
                        if (enemy->unk04 != getSpeciesGroupFirstId(enemy->unk04)) {
                            continue;
                        }
                        for (j = 0; j < 5; j++) {
                            if (enemy->unk01 & (0x10 >> j)) {
                                getChrPlacePosWithUnk1COffset((u16) j, &x, &y);
                                break;
                            }
                        }
                        break;
                    }
                } else {
                    for (i = FIRST_ENEMY_UNIT; i <= LAST_ENEMY_UNIT; i++, enemy++) {
                        if (enemy->unk00 == -1) {
                            continue;
                        }
                        if (enemy->unk00 != BATTLE->turns[turn].unit) {
                            continue;
                        }
                        for (j = 0; j < 5; j++) {
                            if (enemy->unk01 & (0x10 >> j)) {
                                getChrPlacePosWithUnk1COffset((u16) j, &x, &y);
                                break;
                            }
                        }
                        break;
                    }
                }
                *(s32 *) (BATTLE->unk4568 + 4) = 0;
                *(s32 *) (BATTLE->unk4568 + 0) = *(s32 *) (BATTLE->unk4568 + 4);
                *(s16 *) (BATTLE->unk4568 + 2) = (s16) (x - 0x80);
                *(s32 *) (BATTLE->unk4568 + 0) -= BATTLE_MAP_SCROLL.x[0].value;
                *(s32 *) (BATTLE->unk4568 + 0) /= 22;
                *(s16 *) (BATTLE->unk4568 + 6) = (s16) (y - 0x60);
                *(s32 *) (BATTLE->unk4568 + 4) -= BATTLE_MAP_SCROLL.y[0].value;
                *(s32 *) (BATTLE->unk4568 + 4) /= 22;
                *(u16 *) (BATTLE->unk4568 + 8) = 0x16;
                BATTLE->unk4562                = 2;
                disableTouchScroll();
            }
            task->step = 4;
            break;
        }
        case 4:
            if (isBattlePanelStill(4) == 1) {
                task->phase = 2;
                task->step  = 0;
            }
            break;
    }
}

/* Advances the five units' panels to the next turns when a battle's turn ends
 * without the battle ending. match depends on reusing i for the close loop
 * and enemy scan, k for the turn scan and random id, and remaining for both
 * unit checks: they give the original's registers. */
void advanceTurnEndPanels(struct BattleTask *task) {
    switch (BATTLE->unk6BE5) {
        case 0: {
            union Fixed16 dx;
            union Fixed16 dy;
            s32 i;
            u16 delay;

            dx.value      = 0;
            dy.value      = 0;
            dx.part.whole = -8;
            delay         = 0;
            for (i = 0; i < 5; i++) {
                moveBattlePanel(0, (u8) i, dx, dy, 0x11, delay);
                queueDelayedSound(0xE, delay);
                delay = (u16) (delay + 2);
            }
            BATTLE->unk6BE5 = 1;
            break;
        }
        case 1: {
            s32 i;
            s32 k;
            u8 panel;
            u8 turn;
            u16 frames;
            u16 delay;
            s32 scanned;
            s32 skip;
            struct BattleUnit *remaining;
            struct BattleStats *stats;

            if (isBattlePanelStill(4) != 1) {
                return;
            }
            rebuildTurnOrder(task);
            for (i = 4; i >= 0; i--) {
                closeUnitPanel((u8) i);
            }
            turn    = task->turn;
            delay   = 0;
            panel   = 0;
            scanned = 0;
            for (; scanned < TURN_COUNT; scanned++) {
                turn = (u8) (turn + 1);
                if (turn >= TURN_COUNT) {
                    turn = 0;
                }
                for (k = 3; k < 6; k++) {
                    if (BATTLE->turns[turn].unit == BATTLE->unitOrder[0][k]) {
                        break;
                    }
                }
                if (k < 6) {
                    continue;
                }
                remaining = &BATTLE->units[BATTLE->turns[turn].unit];
                if (remaining->unk00 != -1) {
                    stats = &remaining->stats;
                    if (stats->hp > 0 || stats->maxHp < 0) {
                        skip = 0;
                        if (remaining->unk00 >= FIRST_ENEMY_UNIT && BATTLE->unk4F08[0x551] == 1) {
                            k         = getSpeciesGroupFirstId(BATTLE->units[BATTLE->turns[turn].unit].stats.id);
                            remaining = &BATTLE->units[FIRST_ENEMY_UNIT];
                            for (i = FIRST_ENEMY_UNIT; i <= LAST_ENEMY_UNIT; remaining++, i++) {
                                if (remaining->unk00 == -1) {
                                    continue;
                                }
                                if (remaining->stats.id == k) {
                                    if (remaining->stats.hp <= 0) {
                                        skip = 1;
                                    }
                                    break;
                                }
                            }
                        }
                        if (!skip) {
                            setUnitPanelUnit(panel, BATTLE->turns[turn].unit);
                            setupBattlePanel(panel, data_ov002_02258b28[4][0], data_ov002_02258b28[4][1]);
                            {
                                union Fixed16 dy;
                                union Fixed16 dx;

                                dy.value      = 0;
                                dx.value      = 0;
                                dy.part.whole = 4;
                                frames        = (u16) _s32_div_f(data_ov002_02258a1c[panel + 1] - data_ov002_02258b28[4][1],
                                                                 dy.part.whole);
                                moveBattlePanel(0, panel, dx, dy, frames, delay);
                                queueDelayedSound(0x2C, (u16) (delay + frames));
                                delay = (u16) (delay + frames / 2);
                            }
                            panel++;
                        }
                    }
                }
                if (panel == 5) {
                    break;
                }
            }
            BATTLE->unk6BE5 = 2;
            break;
        }
        case 2:
            if (isBattlePanelStill(4) != 1) {
                return;
            }
            BATTLE->unk6BE4 = 0;
            BATTLE->unk6BE5 = 0xFF;
            break;
    }
}

/* Rebuilds the unit panels after the units of their first slots have fallen.
 * data.h's unk6BE6 bytes are signed in the original, which reads them through
 * a BATTLE-based byte pointer. match depends on the declaration order of each
 * case's locals and on reusing i for the wait loop and the turn scans: they
 * give the original's registers. */
void rebuildFallenUnitPanels(struct BattleTask *task) {
    switch (BATTLE->unk6BE5) {
        case 0: {
            union Fixed16 dx;
            union Fixed16 dy;
            s32 i;
            u8 unit;
            s32 enemyIndex;
            struct BattleUnit *enemy;
            struct BattleStats *stats;
            struct UnitStatus *status;
            s8 signedUnit;
            u16 delay;
            s32 moved;

            dx.value      = 0;
            dy.value      = 0;
            dx.part.whole = -8;
            delay         = 0;
            moved         = 0;
            for (i = 0; i < 5; i++) {
                unit       = getUnitPanelUnit(i);
                enemy      = &BATTLE->units[unit];
                stats      = &enemy->stats;
                signedUnit = (s8) unit;
                status     = getUnitStatus(signedUnit);
                if (unit >= FIRST_ENEMY_UNIT && BATTLE->unk4F08[0x551] == 1) {
                    enemy = &BATTLE->units[FIRST_ENEMY_UNIT];
                    for (enemyIndex = FIRST_ENEMY_UNIT; enemyIndex <= LAST_ENEMY_UNIT; enemy++, enemyIndex++) {
                        if (enemy->unk00 == -1) {
                            continue;
                        }
                        stats = &enemy->stats;
                        if (getSpeciesGroupFirstId(stats->id) != stats->id) {
                            continue;
                        }
                        status = getUnitStatus(enemy->unk00);
                        break;
                    }
                }
                if (stats->hp == 0 && status->unk2 == 0) {
                    moveBattlePanel(0, i, dx, dy, 0x11, delay);
                    moved                           = 1;
                    *((s8 *) BATTLE + 0x6BE6 + (i)) = -1;
                } else {
                    *((s8 *) BATTLE + 0x6BE6 + (i)) = signedUnit;
                }
            }
            if (moved == 0) {
                BATTLE->unk6BE4 = 0;
                BATTLE->unk6BE5 = 0xFF;
            } else {
                queueDelayedSound(0xE, 2);
            }
            /* The original stores 0xFF above and then overwrites it. */
            BATTLE->unk6BE5 = 1;
            break;
        }
        case 1: {
            union Fixed16 dy;
            union Fixed16 dx;
            u8 panel;
            u16 frames;
            struct BattleUnit *remaining;
            s16 x;
            struct BattleStats *stats;
            s32 j;
            u16 delay;
            s16 y;
            s32 next;
            s16 targetX;
            s32 skip;
            s32 found;
            s32 scan;
            struct BattleUnit *enemy;
            s32 i;
            u8 counter;
            s32 started;
            s32 random;

            found = 0;
            for (i = 0; i < 5; i++) {
                if (isBattlePanelStill(i) == 0) {
                    found = 1;
                    break;
                }
            }
            if (found) {
                return;
            }
            /* match depends on initializing delay before started: it orders
             * the frame setup constants as the original. */
            delay   = 0;
            started = 0;
            for (panel = 0; panel < 5; panel++) {
                if (*((s8 *) BATTLE + 0x6BE6 + (panel)) != -1 && started != 1) {
                    continue;
                }
                findSpriteSlot(panel + 0x81);
                closeUnitPanel(panel);
                counter = 0;
                next    = panel + 1;
                j       = next;
                for (; j < 5; j++) {
                    if (*((s8 *) BATTLE + 0x6BE6 + (j)) != -1) {
                        break;
                    }
                }
                if (j < 5) {
                    /* match depends on indexing data_ov002_02258b28 from j
                     * backwards: it gives the original's negative offsets. */
                    x = data_ov002_02258b28[j][-2];
                    y = data_ov002_02258b28[j][-1];
                    setUnitPanelUnit(panel, *((s8 *) BATTLE + 0x6BE6 + (j)));
                    setupBattlePanel(panel, x, y);
                    *((s8 *) BATTLE + 0x6BE6 + (j)) = -1;
                } else {
                    *((s8 *) BATTLE + 0x6BE6 + (j)) = -1;
                    targetX                         = data_ov002_02258b28[4][0];
                    y                               = data_ov002_02258b28[4][1];
                    scan                            = task->turn + 1;
                    for (; scan < TURN_COUNT; scan++) {
                        for (i = 3; i < 6; i++) {
                            if (BATTLE->turns[scan].unit == BATTLE->unitOrder[0][i]) {
                                break;
                            }
                        }
                        if (i < 6) {
                            continue;
                        }
                        remaining = &BATTLE->units[BATTLE->turns[scan].unit];
                        stats     = &remaining->stats;
                        if (stats->hp <= 0 && stats->maxHp >= 0) {
                            continue;
                        }
                        skip = 0;
                        if (remaining->unk00 >= FIRST_ENEMY_UNIT && BATTLE->unk4F08[0x551] == 1) {
                            random = getSpeciesGroupFirstId(remaining->stats.id);
                            enemy  = &BATTLE->units[FIRST_ENEMY_UNIT];
                            for (i = FIRST_ENEMY_UNIT; i <= LAST_ENEMY_UNIT; enemy++, i++) {
                                if (enemy->unk00 == -1) {
                                    continue;
                                }
                                if (enemy->stats.id == random) {
                                    if (enemy->stats.hp <= 0) {
                                        skip = 1;
                                    }
                                    break;
                                }
                            }
                        }
                        if (skip) {
                            continue;
                        }
                        if (counter == panel) {
                            break;
                        }
                        counter++;
                    }
                    setUnitPanelUnit(panel, BATTLE->turns[scan].unit);
                    setupBattlePanel(panel, targetX, y);
                }
                dy.value      = 0;
                dx.value      = 0;
                dy.part.whole = 4;
                frames        = (u16) _s32_div_f(data_ov002_02258a70[next] - y, dy.part.whole);
                moveBattlePanel(0, panel, dx, dy, frames, delay);
                queueDelayedSound(0x2C, (u16) (delay + frames));
                delay   = (u16) (delay + frames / 2);
                started = 1;
            }
            BATTLE->unk6BE5 = 2;
            break;
        }
        case 2:
            if (isBattlePanelStill(4) != 1) {
                return;
            }
            BATTLE->unk6BE4 = 0;
            BATTLE->unk6BE5 = 0xFF;
            break;
    }
}

/* The overlay 2 data object sections, in mwccarm's section order. */
struct TouchRect data_ov002_02258a88[1] = {
    {208, 12, 256, 31},
};
struct TouchRect data_ov002_02258a90[1] = {
    {208, 36, 256, 55},
};
s16 data_ov002_02258af8[4][2]           = {{17, 32}, {32, 8}, {32, 24}, {17, 32}};
s32 data_ov002_02258a98[4]              = {18, 19, 16, 49};
u16 data_ov002_02258b18[8]              = {346, 351, 347, 353, 352, 348, 350, 349};
s16 data_ov002_02258b08[8]              = {256, 48, 256, 72, 256, 96, 256, 120};
s16 data_ov002_02258aa8[4][2]           = {{17, 32}, {32, 8}, {32, 24}, {32, 32}};
u16 data_ov002_02258ad8[8]              = {461, 460, 459, 458, 454, 455, 457, 456};
s16 data_ov002_02258ae8[4][2]           = {{14, 0}, {0, 16}, {0, 0}, {0, 0}};
s16 data_ov002_02258ac8[4][2]           = {{14, 0}, {0, 16}, {0, 0}, {14, 0}};
s32 data_ov002_02258ab8[4]              = {18, 19, 16, 21};
s16 data_ov002_02258b3c[5][2]           = {{0, 176}, {0, 128}, {0, 96}, {0, 64}, {0, 32}};
s16 data_ov002_02258b50[5][2]           = {{147, 167}, {163, 175}, {183, 167}, {203, 175}, {219, 167}};
s16 data_ov002_02258b28[5][2]           = {{0, 128}, {0, 96}, {0, 64}, {0, 32}, {0, 0}};
struct TouchRect data_ov002_02258b64[3] = {
    {112, 128, 236, 143},
    {112, 144, 236, 159},
    {112, 160, 236, 175},
};
struct TouchRect data_ov002_02258b7c[3] = {
    {16, 128, 176, 143},
    {16, 144, 176, 159},
    {16, 160, 176, 175},
};
