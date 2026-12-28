#include "battle/battle_mode/enemy_marks.h"
#include "battle/battle_mode/battle_end.h"
#include "battle/battle_mode/data.h"
#include "battle/characters/chr_draw.h"
#include "battle/sprite_slots.h"
#include "battle/unit_panels.h"
#include "engine/save/game_state.h"
#define getUnitPanelUnit getUnitPanelUnit_s32
#include "battle/battle_mode/turn_order.h"
#undef getUnitPanelUnit
#include "battle/battle_mode/battle_bg.h"
#include "battle/battle_state.h"
#include "battle/characters/chr.h"
#include "battle/characters/data.h"
#include "battle/exp_level_up.h"
#include "battle/unit_panel_draw.h"
#include "battle/unit_panels.h"
#include "engine/bg/bg_layers.h"
#include "engine/data.h"
#include "engine/digimon/game_data.h"
#include "engine/gfx/gfx_files.h"
#include "engine/libs.h"
#include "engine/palette/palette_fade.h"
#include "engine/palette/palette_upload.h"
#include "engine/sprite/sprite.h"
#include "engine/system/display.h"
#include "engine/system/display_modes.h"
#include "engine/system/system.h"
#include "engine/text/print_text.h"
#include "engine/text/text_banks.h"
#include "engine/text/text_object.h"
#include "engine/text/window_text.h"
#include "engine/ui/buttons.h"
#include "engine/ui/gauge.h"
#include "engine/window/choice_dialog.h"
#include "engine/window/window.h"
#include "engine/window/window_draw.h"
#include "nitro/g2d.h"
#include "nitro/pad.h"

s8 getUnitPanelUnit(u8 index);
void setBattlePanelPalette(u8 index, u16 palette, u16 unk12);

/* match depends on these byte-view copies and the held stack address: they
 * reproduce the original's two word-sized palette copies and keep a layout
 * address in a callee-saved register across calls. */
struct Bytes12 {
    u8 bytes[12];
};
struct Bytes20 {
    u8 bytes[20];
};

struct MarkWindow {
    u8 window;
    u8 mode;
    u8 timer;
};

struct MarkControls {
    u8 pad0[0x675C];
    s32 buttons;
    struct MarkWindow marks[2];
    u8 selection;
    u8 state;
    u8 unkC[2];
};

struct Pair {
    u16 a;
    u16 b;
};

struct BattleTextWindows {
    u8 pad[0x4B98];
    struct TextWindow windows[24];
};
#define BATTLE_WINDOWS(battle) (((struct BattleTextWindows *) (battle))->windows)

/* The end-of-battle fields past the typed Battle fields. */
struct BattleEndFields {
    u8 pad[0x6358];
    s8 counter;
};
#define BATTLE_END_FIELDS(battle) ((struct BattleEndFields *) (battle))

extern u8 data_ov002_022589dc[];
extern struct Rect data_ov002_02258be4[4];
extern struct Pair data_ov002_022589e4;
extern u16 data_ov002_022589fc[];
extern struct WindowLayout data_ov002_02258ff4;
extern struct WindowLayout data_ov002_02259020;
extern struct WindowLayout data_ov002_02259c58;
extern struct WindowLayout data_ov002_02259c84;
extern struct WindowLayout data_ov002_02259cb0;
extern struct WindowLayout data_ov002_02259d08;
extern struct WindowLayout data_ov002_02258f9c;
extern struct WindowLayout data_ov002_02258fc8;
extern struct WindowLayout data_ov002_02258f44;
extern struct WindowLayout data_ov002_02258f70;
extern s16 data_ov002_02258b50[][2];
extern s16 data_ov002_02258c2c[][2];

struct BattleActionWork {
    s8 unk0;
    u8 unk1;
    s16 hp;
    s16 mp;
    u8 status;
    u8 unk7;
    s16 statusValue;
    u8 cure;
    u8 statKind;
    s16 statValue;
    u8 unkE;
    u8 unkF;
};

struct BattleActionResults {
    s8 actor;
    u8 unk1;
    u16 actionId;
    u8 masks[5];
    s16 valuesA[5];
    s16 valuesB[5];
    s16 valuesC[5];
    s8 lists[5][6];
    struct BattleActionWork actions[5][8];
};

extern s16 data_ov002_02258bc4[];
extern s16 *data_ov002_02258dac[];
extern s16 data_ov002_02259b8c[];

/* Extra headers and types used by the final action UI function. match
 * depends on the cast call forms for the different prototypes: the shared
 * headers declare moveSlotSprite and disableBattleMainBlend void, the
 * one-argument setItemRangeColors and setSkillRangeColors u32, and
 * getSkillData's index u32, while the calls here need s32 returns, two
 * arguments, and u16 conversions. */
#define setBattlePanelPalette func_ov002_022466d4_hdr
#include "battle/battle_mode/battle.h"
#include "battle/battle_mode/battle_special_actions.h"
#include "battle/battle_mode/map_scroll.h"
#include "battle/battle_mode/panels.h"
#include "engine/input/touch.h"
#include "engine/text/font.h"
#include "engine/ui/digimon_list.h"
#include "menus/widgets/text_list.h"
#undef setBattlePanelPalette

void *getBgGraphicsFiles(s32 index);

struct BattleCount {
    u16 id;
    u8 count;
    u8 unk3;
};

struct BattleCounts {
    u8 pad0[0x3614];
    struct BattleCount counts[50];
    struct BattleCount copies[50];
};

struct BattleExtraFields {
    u8 pad0[0x5458];
    u8 unk5458;
    u8 pad1[0x13];
    u8 unk546C;
    u8 unk546D;
    u8 unk546E;
    u8 pad2;
    u16 textRows[50][0x23];
    void *texts[50];
    s16 ids[50];
};

struct BattleScrollFields {
    u8 pad0[0x4562];
    s8 unk4562;
    u8 pad1[5];
    union Fixed16 x;
    union Fixed16 y;
    u16 frames;
    s8 unk4572;
};

struct BattleActionUi {
    u8 pad0[0x6348];
    s32 textList;
    s8 cursor;
    s8 selected;
    u8 masks[5];
    u8 maskIndex;
    u8 maskCount;
    u8 side;
    u8 kind;
    u8 repeatFrames;
    s8 timer;
    u8 pad6360[3];
    s32 spriteHandle;
    u8 unk6360;
    u8 paletteTimer;
    u8 unk6362;
    u8 unk6363;
    u8 unk6364;
    u8 pad6365;
    u8 listRow;
    u8 listPos;
    u8 leftAnim;
    u8 rightAnim;
    u8 unk636A;
    u8 touchState;
};

struct BattleListImages {
    u8 pad0[0x4F58];
    struct WindowImage images[3];
};

struct EnemyMarksBattleTextWindows {
    u8 pad[0x4B98];
    struct WindowImage windows[27];
};

struct BattleTargetState {
    u8 pad0[0x6B12];
    s8 unit;
    s8 target;
    u8 slot;
    u8 active;
};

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

struct ActionResult {
    s8 unit;
    u8 masks[5];
    u16 action;
    s8 effect;
    u8 pad[3];
};

struct WindowParamsSrc {
    u16 flags;
    s16 x;
    s16 y;
    u8 gfxSlot;
    s16 unk8;
    s16 unkA;
    s16 width;
    s16 height;
    u16 unk10;
    u16 unk12;
    u16 unk14;
    u16 unk16;
    u16 unk18;
    void (*callback)(u16 flags, struct Window *window);
};

#undef BATTLE_WINDOWS
#define BATTLE_WINDOWS(battle) (((struct EnemyMarksBattleTextWindows *) (battle))->windows)
#define BATTLE_UI ((struct BattleActionUi *) BATTLE)
#define BATTLE_EXTRA ((struct BattleExtraFields *) BATTLE)
#define BATTLE_COUNTS ((struct BattleCounts *) BATTLE)
#define BATTLE_SCROLL ((struct BattleScrollFields *) BATTLE)
#define BATTLE_LIST_IMAGES ((struct BattleListImages *) BATTLE)
#define BATTLE_MARKS ((struct MarkControls *) BATTLE)
#define BATTLE_TARGET ((struct BattleTargetState *) BATTLE)
#define BATTLE_SKILLS(stats) ((struct BattleStatsSkillsView *) (stats))

extern s16 data_ov002_02258a04[];
extern s16 data_ov002_02258a28[];
#define data_ov002_02258a2a ((s16 *) ((u8 *) data_ov002_02258a28 + 2))
extern u8 data_ov002_02258a40[];
extern s16 data_ov002_02258a64[];
#define data_ov002_02258a66 ((s16 *) ((u8 *) data_ov002_02258a64 + 2))
extern u8 data_ov002_02258a7c[];
extern s16 data_ov002_02258b08[];
extern struct TouchRect data_ov002_02258b64[];
extern struct TouchRect data_ov002_02258b7c[];
extern s16 data_ov002_02258b94[][2];
extern struct TouchRect data_ov002_02258c04[];
extern struct TouchRect data_ov002_02258c64[];
extern struct TouchRect data_ov002_02258c7c[];
extern struct TouchRect data_ov002_02258cfc[];
extern struct TouchRect data_ov002_02258d14[];
extern struct TouchRect data_ov002_02258d2c[];
extern struct TouchRect data_ov002_02258d34[];
extern struct WindowParamsSrc data_ov002_02258dec[];

/* The battle's target-selection screen: shows the range marks and lets the player pick the units
 * and slots for a skill or an item on the touch screen and the pad. */
void tickBattleActionSelect(struct BattleTask *task) {
    /* match depends on these declared forms: slotPtr, count3_3, maskValue_3,
     * sel26_late, detailBg and rowOffset_2 keep the original pointer/scalar
     * types and shared lifetimes across cases. result_init is also shared
     * with the case-26 result uses below, which extends its live range next
     * to sel26_late and picks r8 for both the early flag and case-26. */
    u8 *slotPtr;
    s32 oldSelected;
    struct BattleUnit *unit;
    struct BattleStats *stats;
    struct BattleBg *bg;
    struct BattleBg *detailBg;
    s32 i;
    s32 result;
    s32 k_3late;
    s32 result_c20;
    s32 result_init;
    s32 changed;
    s32 limit;
    s32 base;
    s32 start;
    s32 maskStart;
    s32 j_26;
    s32 off3;
    s32 off35;
    s32 found;
    union Fixed16 dx;
    union Fixed16 dy;
    s8 order[5];
    s8 units[5];
    struct ScreenCopy copy;
    struct WindowParams params;
    struct TextListParams list;
    struct BattleUnit *enemy;
    struct SpriteSlot *slot;
    struct GfxSlot *gfx;
    u8 *record;
    s16 sum;
    u8 sumCount;
    u16 color;
    u16 palB;
    u16 palG;
    s32 count8;
    s32 i_late;
    u8 count3;
    u8 bestMask;
    u8 mask2;
    s32 tempMask;
    s32 anim;
    s32 keyDir;
    s32 k;
    struct SkillData *skill;
    struct Window *window;
    struct MarkWindow *mark;
    struct WindowParamsSrc *windowParams;
    s8 oldCursor;
    u8 slotValue;
    s8 activeUnit;
    u16 touched;
    u16 touchX;
    s32 touchY;
    s32 rowOffset;
    s32 rowOffset_2;
    struct BattleCount *count;
    struct BattleSkillSlotView *skillSlot;
    struct ActionResult *action;
    struct BattleUnit *u2;
    struct BattleStats *s2;
    struct Battle *sumBattle;

    u8 maskValue_3;
    u8 maskValue_5;
    u8 maskValue_26;
    s32 selected_0;
    s32 selected_2;
    s32 selected_3;
    s32 selected_14;
    s32 selected_18;
    s32 sel26_first;
    s32 sel26_late;
    s32 selected_35;
    s32 selected_41;
    s32 unitIdx_18;
    s32 unitIdx_20;
    s32 unitIdx_26;
    s32 unitIdx_35;
    s32 i_2;
    s32 k_3;
    s32 found_35;
    s32 count3_3;
    s32 j;
    s32 touchY_35;
    s32 k3_scroll;
    s32 j__35;
    unit     = &BATTLE->units[BATTLE->turns[task->turn].unit];
    stats    = &unit->stats;
    bg       = &BATTLE->unk088C;
    detailBg = &BATTLE->unk0CC4;

    switch (task->step) {
        case 0:
            dy.value      = 0;
            dx.value      = 0;
            dx.part.whole = -8;
            queueSlotSprite(3, 0x100, 0x18, 0xD, 0, 0x1E);
            showSlotSprite(0x1E);
            ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(0, 0x1E, dx, dy, 0xA, 0);
            queueSlotSprite(4, data_ov002_02258b08[0], data_ov002_02258b08[1], 0xD, 0, 0x1F);
            showSlotSprite(0x1F);
            ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(0, 0x1F, dx, dy, 8, 2);
            queueSlotSprite(0xA, data_ov002_02258b08[2], data_ov002_02258b08[3], 0xD, 0, 0x20);
            showSlotSprite(0x20);
            ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(0, 0x20, dx, dy, 6, 4);
            queueSlotSprite(6, data_ov002_02258b08[4], data_ov002_02258b08[5], 0xD, 0, 0x21);
            showSlotSprite(0x21);
            ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(0, 0x21, dx, dy, 6, 6);
            queueSlotSprite(7, data_ov002_02258b08[6], data_ov002_02258b08[7], 0xD, 0, 0x22);
            showSlotSprite(0x22);
            ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(0, 0x22, dx, dy, 6, 8);
            i                  = 0;
            BATTLE_UI->unk6362 = 0;
            do {
                selected_0 = BATTLE->unitOrder[0][i];
                if (selected_0 != -1) {
                    BATTLE_UI->unk6362 |= BATTLE->units[selected_0].unk01;
                }
                i++;
            } while (i < 3);
            BATTLE->unk3DF8 = 0;
            if (BATTLE_EXTRA->unk5458 >= 4) {
                loadMainGfxFileOnCurrentBg(getBgGraphicsFiles(9), 0, -1, 0xD);
            }
            BATTLE_UI->cursor    = 0;
            BATTLE_UI->selected  = 0;
            BATTLE_UI->leftAnim  = 0;
            BATTLE_UI->rightAnim = 0;
            BATTLE_UI->listRow   = 0;
            BATTLE_UI->listPos   = 0;
            BATTLE_UI->kind      = 2;
            BATTLE_UI->unk636A   = 0;
            BATTLE_UI->unk6360   = 0;
            enableTouchScroll();
            BATTLE_UI->touchState = 0;
            BATTLE_UI->timer      = 2;
            setMainBgPriorities(1, 2, 0, 3);
            initBattlePanelDisplay();
            task->step++;
            break;
        case 1:
            if (BATTLE_UI->timer > 0) {
                BATTLE_UI->timer--;
                break;
            }
            loadMainSpritePalette(0x1F, 0xE);
            BATTLE_UI->timer = 0xD;
            task->step++;
            /* fall through */
        case 2:
            if (BATTLE_UI->timer > 0) {
                BATTLE_UI->timer--;
                break;
            }
            oldCursor   = BATTLE_UI->cursor;
            result_init = 0;
            touched     = getTouchedRects(data_ov002_02258d34, 7);
            touchY      = touched >> 8;
            if (touchY != 0xFF) {
                if ((s32) touchY < 4) {
                    result_init       = 1;
                    BATTLE_UI->cursor = (s8) touchY;
                }
                BATTLE_UI->touchState = 1;
            } else if ((u8) touched != 0xFF) {
                if ((s32) (u8) touched < 4) {
                    BATTLE_UI->cursor = (s8) (u8) touched;
                    if (BATTLE_UI->cursor != oldCursor) {
                        BATTLE_UI->selected = 0;
                        BATTLE_UI->listPos  = 0;
                        BATTLE_UI->listRow  = 0;
                    }
                }
                BATTLE_UI->touchState = 1;
            }
            if ((getPadPressed() & 0x201) != 0) {
                result_init = 1;
            } else if (getPadPressed() & 2) {
                result_init = 2;
            } else if (touchY == 0xFF && (u8) touched == 0xFF) {
                if (getPadRepeat() & 0x80) {
                    BATTLE_UI->cursor = (s8) (BATTLE_UI->cursor + 1);
                }
                if (getPadRepeat() & 0x40) {
                    BATTLE_UI->cursor = (s8) (BATTLE_UI->cursor - 1);
                }
            }
            if (result_init == 1) {
                if (BATTLE_UI->cursor == 0) {
                    BATTLE_UI->maskIndex  = 0;
                    u2                    = &BATTLE->units[BATTLE->turns[task->turn].unit];
                    s2                    = &u2->stats;
                    BATTLE_EXTRA->unk546C = 0;
                    j                     = BATTLE_EXTRA->unk546C;
                    if (j < 7) {
                        slotPtr  = (u8 *) s2 + j * 6;
                        count3_3 = j * 0x46;
                        do {
                            if (*(s16 *) (slotPtr + 0x1C) != -1) {
                                copyText((const u16 *) getSkillName(*(s16 *) (slotPtr + 0x1C)),
                                         (u16 *) ((u8 *) BATTLE + 0x5472 + count3_3));
                                if (*(u8 *) (slotPtr + 0x1E) == 0) {
                                    i_2                                          = 1;
                                    *(u16 *) ((u8 *) BATTLE + count3_3 + 0x5470) = 0xFFE9;
                                    if (*(u16 *) ((u8 *) BATTLE + count3_3 + 0x5472) != 0xFFFF) {
                                        do {
                                            i_2++;
                                        } while (*(u16 *) ((u8 *) BATTLE + count3_3 + (u32) i_2 * 2 + 0x5470) != 0xFFFF);
                                    }
                                    *(u16 *) ((u8 *) BATTLE + count3_3 + (u32) i_2 * 2 + 0x5470) = 0xFFE9;
                                    *(u16 *) ((u8 *) BATTLE + count3_3 + (u32) i_2 * 2 + 0x5472) = 0xFFFF;
                                } else {
                                    i_2                                          = 1;
                                    *(u16 *) ((u8 *) BATTLE + count3_3 + 0x5470) = 0xFFEB;
                                    if (*(u16 *) ((u8 *) BATTLE + count3_3 + 0x5472) != 0xFFFF) {
                                        do {
                                            i_2++;
                                        } while (*(u16 *) ((u8 *) BATTLE + count3_3 + (u32) i_2 * 2 + 0x5470) != 0xFFFF);
                                    }
                                    *(u16 *) ((u8 *) BATTLE + count3_3 + (u32) i_2 * 2 + 0x5470) = 0xFFEB;
                                    *(u16 *) ((u8 *) BATTLE + count3_3 + (u32) i_2 * 2 + 0x5472) = 0xFFFF;
                                }
                                BATTLE_EXTRA->texts[j] = (void *) ((u8 *) BATTLE + 0x5470 + count3_3);
                                BATTLE_EXTRA->ids[j]   = (s16) j;
                                BATTLE_EXTRA->unk546C++;
                            }
                            j++;
                            slotPtr += 6;
                            count3_3 += 0x46;
                        } while (j < 7);
                    }
                    queueSlotSprite(0xC, data_ov002_02258a64[BATTLE_UI->listRow * 2],
                                    data_ov002_02258a66[BATTLE_UI->listRow * 2], 0xF, 0, 0);
                    setSlotSpriteUnk29(0, 0);
                    queueSlotSprite(0x11F, 0x6C, 0x100, 0xF, 0, 0x26);
                    showSlotSprite(0x26);
                    queueSlotSprite(0x120, 0xC8, 0x100, 0xF, 0, 0x27);
                    showSlotSprite(0x27);
                    dy.value      = 0;
                    dy.part.whole = -8;
                    dx.value      = 0;
                    ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(0, 0x26, dx, dy, 9, 3);
                    ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(0, 0x27, dx, dy, 9, 3);
                    setSlotSpritePriority(0x26, 1);
                    setSlotSpritePriority(0x27, 1);
                    BATTLE_UI->timer = 1;
                    setMainBgPriorities(2, 0, 1, 3);
                    queueDelayedSound(1, 0);
                    BATTLE_UI->spriteHandle = 0x1F;
                    BATTLE_UI->paletteTimer = 0xC;
                    task->unk1E[1]          = 3;
                    task->step              = 0x28;
                } else if (BATTLE_UI->cursor == 1) {
                    BATTLE_UI->unk6364 = 0x1F;
                    i_2                = 0;
                    do {
                        selected_2 = BATTLE->unitOrder[0][i_2];
                        if (selected_2 != -1) {
                            enemy = &BATTLE->units[selected_2];
                            if (enemy->unk00 != -1) {
                                BATTLE_UI->unk6364 &= ~enemy->unk01;
                            }
                        }
                        i_2++;
                    } while (i_2 < 3);
                    for (j = 0; j < 5; j++) {
                        tempMask = 0x10 >> j;
                        if (BATTLE_UI->unk6364 & tempMask) {
                            BATTLE_UI->unk6363 = tempMask;
                            break;
                        }
                    }
                    dx.value      = 0;
                    dy.value      = 0;
                    dx.part.whole = -8;
                    moveFirstBattlePanel(1, dx, dy, 0x11, 0x22);
                    ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(1, 0x1D, dx, dy, 0x10, 0x22);
                    dx.value      = 0;
                    dy.value      = 0;
                    dx.part.whole = 8;
                    ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(1, 0x1E, dx, dy, 0xA, 0x16);
                    ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(1, 0x1F, dx, dy, 6, 0x14);
                    ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(1, 0x20, dx, dy, 8, 0x10);
                    ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(1, 0x21, dx, dy, 6, 0xE);
                    ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(1, 0x22, dx, dy, 6, 0xC);
                    setMainBgPriorities(2, 0, 1, 3);
                    setBattleMainBlend(2, 0x38, 0x10, 8);
                    queueDelayedSound(1, 0);
                    BATTLE_UI->timer        = 0x28;
                    BATTLE->unk45A4[2]      = 1;
                    BATTLE_UI->spriteHandle = 0x20;
                    BATTLE_UI->paletteTimer = 0xC;
                    task->unk1E[1]          = 0xA;
                    task->step              = 0x28;
                } else if (BATTLE_UI->cursor == 2) {
                    j                     = 0;
                    BATTLE_UI->maskIndex  = 0;
                    count                 = &BATTLE_COUNTS->counts[0];
                    BATTLE_EXTRA->unk546D = 0;
                    BATTLE_EXTRA->unk546E = BATTLE_EXTRA->unk546D;
                    if (count->id != 0xFFFF) {
                        rowOffset = 0;
                        for (; j < 0x32; j++, count++) {
                            if (count->id == 0xFFFF) {
                                break;
                            }
                            copyText((const u16 *) getItemName((s16) count->id), (u16 *) ((u8 *) BATTLE + 0x5470 + rowOffset));
                            for (i_2 = 0; i_2 < 0x20; i_2++) {
                                if (*(u16 *) ((u8 *) BATTLE + rowOffset + (u32) i_2 * 2 + 0x5470) == 0xFFFF) {
                                    break;
                                }
                            }
                            BATTLE_EXTRA->unk546D++;
                            BATTLE_EXTRA->unk546E++;
                            BATTLE_EXTRA->texts[j] = (void *) ((u8 *) BATTLE + 0x5470 + rowOffset);
                            rowOffset += 0x46;
                            BATTLE_EXTRA->ids[j] = (s16) j;
                        }
                        dx.value      = 0;
                        dy.value      = 0;
                        dx.part.whole = -8;
                        moveFirstBattlePanel(1, dx, dy, 0x11, 0);
                        ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(1, 0x1D, dx, dy, 0x10, 0);
                        BATTLE_UI->timer = 0x11;
                        queueDelayedSound(1, 0);
                        setMainBgPriorities(2, 0, 1, 3);
                        BATTLE_UI->spriteHandle = 0x21;
                        BATTLE_UI->paletteTimer = 0xC;
                        task->unk1E[1]          = 0x22;
                        task->step              = 0x28;
                    } else {
                        queueDelayedSound(4, 0);
                    }
                } else if (BATTLE_UI->cursor == 3) {
                    if (getBattleFlags() & 0x40) {
                        result = 1;
                    } else {
                        result = 0;
                    }
                    if (result != 0) {
                        queueDelayedSound(4, 0);
                    } else {
                        dx.value      = 0;
                        dy.value      = 0;
                        dx.part.whole = 8;
                        ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(1, 0x1E, dx, dy, 0xA, 0xC);
                        ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(1, 0x1F, dx, dy, 6, 0xE);
                        ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(1, 0x20, dx, dy, 6, 0x10);
                        ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(1, 0x21, dx, dy, 6, 0x12);
                        ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(1, 0x22, dx, dy, 8, 0x14);
                        dy.value      = 0;
                        dx.value      = 0;
                        dx.part.whole = -8;
                        moveFirstBattlePanel(1, dx, dy, 0x11, 0xC);
                        ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(1, 0x1D, dx, dy, 0x10,
                                                                                                    0xC);
                        BATTLE_UI->spriteHandle = 0x22;
                        BATTLE_UI->paletteTimer = 0xC;
                        task->unk1E[1]          = 0x27;
                        task->step              = 0x28;
                        queueDelayedSound(1, 0);
                        BATTLE_UI->timer = 9;
                    }
                }
                BATTLE_UI->rightAnim = 0;
                BATTLE_UI->leftAnim  = BATTLE_UI->rightAnim;
            } else if (BATTLE_UI->cursor != oldCursor) {
                queueDelayedSound(0, 0);
                selected_2 = BATTLE_UI->cursor;
                if (selected_2 < 0) {
                    BATTLE_UI->cursor = 3;
                } else if (selected_2 >= 4) {
                    BATTLE_UI->cursor = 0;
                }
                BATTLE_UI->selected = 0;
                BATTLE_UI->listPos  = 0;
                BATTLE_UI->listRow  = 0;
                dx.value            = 0;
                dy.value            = 0;
                dx.part.whole       = -0x10;
                ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(0, BATTLE_UI->cursor + 0x1F, dx,
                                                                                            dy, 1, 0);
                dx.part.whole = 0x10;
                ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(0, oldCursor + 0x1F, dx, dy, 1, 0);
            }
            break;
        case 3:
            if (BATTLE_UI->timer > 0) {
                BATTLE_UI->timer--;
                if (BATTLE_UI->timer == 0) {
                    setMainBgOffset(1, 0, 0);
                    clearMainBgRect(1, 0, 0, 0x40, 0x20, 0);
                    setTextFlags(0);
                    setTextUnkC8(0);
                    gfx       = (struct GfxSlot *) getMainCharGfxSlot(2);
                    list.unk0 = (void *) &BATTLE_EXTRA->texts[0];
                    list.unk4 = (void *) &BATTLE_EXTRA->ids[0];
                    list.unk8 = 1;
                    list.unk9 = 0xB;
                    list.unkA = 0x96;
                    list.unkC = *(u16 *) &gfx->file;
                    list.unkE = -1;
                    k_3       = BATTLE_EXTRA->unk546C;
                    if ((u32) k_3 >= 3U) {
                        k_3 = 3;
                    }
                    list.unk10 = (s16) k_3;
                    list.unk12 = (s16) BATTLE_EXTRA->unk546C;
                    list.unk14 = (void *) data_ov002_02258a40;
                    list.unk18 = 0;
                    list.unk1C = (s16) BATTLE_UI->listPos;
                    list.unk20 = (void *) &BATTLE_WINDOWS(BATTLE)[24];
                    list.unk24 = 0xFF;
                    i          = 0;
                    do {
                        list.unk25[i] = 0;
                        i++;
                    } while (i < 8);
                    BATTLE_UI->textList = createTextList(&list);
                    showSlotSprite(0);
                    if ((u32) BATTLE_EXTRA->unk546C > 3U) {
                        queueSlotSprite(0xD, 0x90, 0x87, 0xF, 0, 0x28);
                        queueSlotSprite(0xE, 0x90, 0xBA, 0xF, 0, 0x29);
                    }
                    if (BATTLE_UI->listPos != 0) {
                        showSlotSprite(0x28);
                    }
                    k3_scroll = (s8) (BATTLE_EXTRA->unk546C - 3);
                    if ((s32) k3_scroll < 0) {
                        k3_scroll = 0;
                    }
                    if ((s32) BATTLE_UI->listPos < (s32) k3_scroll) {
                        showSlotSprite(0x29);
                    }
                    u2 = &BATTLE->units[BATTLE->turns[task->turn].unit];
                    s2 = &u2->stats;
                    setSkillRangeColors((u16) BATTLE_SKILLS(s2)->skills[BATTLE_UI->selected].id);
                    showMainSkillCost(BATTLE_SKILLS(s2)->skills[BATTLE_UI->selected].id);
                    clearBattlePanelSprites();
                    showSubSkillDetail(BATTLE_SKILLS(s2)->skills[BATTLE_UI->selected].id);
                }
            } else {
                result = 0;
                keyDir = 0;
                touchY = (u8) getTouchedRects(data_ov002_02258d34, 7);
                if (touchY != 0xFF) {
                    if ((s32) touchY < 4 && BATTLE_UI->cursor != touchY) {
                        result = 2;
                        queueDelayedSound(0, 0);
                        dx.part.whole = 0x10;
                        dy.value      = 0;
                        ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(
                            0, BATTLE_UI->cursor + 0x1F, dx, dy, 1, 0);
                        dx.part.whole = -0x10;
                        ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(0, touchY + 0x1F, dx, dy,
                                                                                                    1, 0);
                        BATTLE_UI->cursor   = (s8) touchY;
                        BATTLE_UI->selected = 0;
                        BATTLE_UI->listPos  = 0;
                        BATTLE_UI->listRow  = 0;
                    }
                    BATTLE_UI->touchState = 1;
                }
                oldSelected = BATTLE_UI->selected;
                touched     = getTouchedRects(data_ov002_02258b64, 3);
                touchY      = touched >> 8;
                if (touchY != 0xFF) {
                    if (BATTLE_SKILLS(stats)->skills[touchY].unk2 == 0) {
                        result              = 1;
                        BATTLE_UI->selected = (s8) (touchY + BATTLE_UI->listPos);
                        BATTLE_UI->listRow  = touchY;
                    } else {
                        queueDelayedSound(4, 0);
                    }
                    BATTLE_UI->touchState = 1;
                } else if ((u8) touched != 0xFF) {
                    if ((s32) (u8) touched < (s32) BATTLE_EXTRA->unk546C) {
                        BATTLE_UI->selected = (s8) ((u8) touched + BATTLE_UI->listPos);
                        BATTLE_UI->listRow  = (u8) touched;
                    }
                    BATTLE_UI->touchState = 1;
                } else {
                    if ((u32) BATTLE_UI->listPos >= 1U && isSlotSpriteCreated(0x28) == 1 && isSpriteRepeatTapped(0x28) == 1) {
                        BATTLE_UI->listPos--;
                        BATTLE_UI->selected--;
                    }
                    if ((s32) BATTLE_UI->listPos < (s32) (BATTLE_EXTRA->unk546C - 3) && isSlotSpriteCreated(0x29) == 1 &&
                        isSpriteRepeatTapped(0x29) == 1) {
                        BATTLE_UI->listPos++;
                        BATTLE_UI->selected++;
                    }
                }
                if ((getPadPressed() & 0x201) != 0) {
                    if (BATTLE_SKILLS(stats)->skills[BATTLE_UI->selected].unk2 == 0) {
                        result = 1;
                    } else {
                        queueDelayedSound(4, 0);
                    }
                } else if (getPadPressed() & 2) {
                    result = 2;
                } else if (touchY == 0xFF && (u8) touched == 0xFF) {
                    if (getPadRepeat() & 0x40) {
                        keyDir = 0x40;
                        if (BATTLE_UI->selected == 0) {
                            BATTLE_UI->selected = (s8) BATTLE_EXTRA->unk546C;
                        }
                        BATTLE_UI->selected--;
                    } else if (getPadRepeat() & 0x80) {
                        keyDir = 0x80;
                        BATTLE_UI->selected++;
                        if ((s32) BATTLE_EXTRA->unk546C <= (s32) BATTLE_UI->selected) {
                            BATTLE_UI->selected = 0;
                        }
                    }
                }
                if (result == 1) {
                    queueDelayedSound(1, 0);
                    maskValue_3 = (u8) (BATTLE_SKILLS(stats)->skills[BATTLE_UI->selected].unk4 & 0x1F);
                    BATTLE_UI->maskCount =
                        (u8) ((s32) ((BATTLE_SKILLS(stats)->skills[BATTLE_UI->selected].unk4 & 0x700)) >> 8);
                    BATTLE_UI->maskIndex = 0;
                    i                    = 0;
                    do {
                        BATTLE_UI->masks[i] = 0;
                        i++;
                    } while (i < 5);
                    count8 = 0;
                    if (BATTLE_SKILLS(stats)->skills[BATTLE_UI->selected].unk4 & 0x40) {
                        BATTLE_UI->side = 0;
                        if (BATTLE_SKILLS(stats)->skills[BATTLE_UI->selected].unk4 & 0x80) {
                            BATTLE_UI->kind = 1;
                            i               = 0;
                            do {
                                selected_3 = BATTLE->unitOrder[0][i];
                                if (selected_3 != -1) {
                                    enemy = &BATTLE->units[selected_3];
                                    if (enemy->unk00 != -1 && (enemy->unk01 & maskValue_3)) {
                                        count8 = (u8) (count8 + 1);
                                    }
                                }
                                i++;
                            } while (i < 3);
                            bestMask = maskValue_3;
                            while (1) {
                                if (maskValue_3 & 0x10) {
                                    break;
                                }
                                maskValue_3 *= 2;
                            }
                            while (1) {
                                count3_3 = 0;
                                j        = 0;
                                do {
                                    selected_3 = BATTLE->unitOrder[0][j];
                                    if (selected_3 != -1) {
                                        enemy = &BATTLE->units[selected_3];
                                        if (enemy->unk00 != -1 && (enemy->unk01 & maskValue_3)) {
                                            count3_3 = (u8) (count3_3 + 1);
                                        }
                                    }
                                    j++;
                                } while (j < 3);
                                if ((u32) count8 < (u32) count3_3) {
                                    count8   = count3_3;
                                    bestMask = maskValue_3;
                                }
                                if (maskValue_3 & 1) {
                                    break;
                                }
                                maskValue_3 = (u8) ((s32) maskValue_3 >> 1);
                            }
                            BATTLE_UI->masks[BATTLE_UI->maskIndex] = bestMask;
                            BATTLE_UI->repeatFrames                = 0;
                        } else {
                            BATTLE_UI->kind = 0;
                            skill           = getSkillData((u16) BATTLE_SKILLS(stats)->skills[BATTLE_UI->selected].id);
                            color           = *(u16 *) ((u8 *) skill + 0x10);
                            if (color == 0) {
                                BATTLE_UI->masks[BATTLE_UI->maskIndex] = maskValue_3;
                            } else if (color == 1) {
                                BATTLE_UI->masks[BATTLE_UI->maskIndex] = unit->unk01;
                            } else if (color == 2) {
                                sel26_late = (u8) unit->unk01;
                                if (!(sel26_late & 0x10)) {
                                    sel26_late = (u8) (sel26_late | (sel26_late * 2));
                                }
                                if (!(sel26_late & 1)) {
                                    sel26_late = (u8) (sel26_late | ((s32) sel26_late >> 1));
                                }
                                BATTLE_UI->masks[BATTLE_UI->maskIndex] = (u8) sel26_late;
                            }
                        }
                    } else {
                        BATTLE_UI->side = 1;
                        if (BATTLE_SKILLS(stats)->skills[BATTLE_UI->selected].unk4 & 0x80) {
                            BATTLE_UI->kind = 1;
                            result          = 0;
                            k_3late         = 0;
                            do {
                                if (k_3late & 1) {
                                    for (j = 0; j < k_3late; j++) {
                                        if (maskValue_3 & 0x10) {
                                            break;
                                        }
                                        maskValue_3 *= 2;
                                    }
                                } else {
                                    for (j = 0; j < k_3late; j++) {
                                        if (maskValue_3 & 1) {
                                            break;
                                        }
                                        maskValue_3 = (u8) ((s32) maskValue_3 >> 1);
                                    }
                                }
                                result_init = 0;
                                enemy       = &BATTLE->units[FIRST_ENEMY_UNIT];
                                i_late      = FIRST_ENEMY_UNIT;
                                do {
                                    if ((enemy->unk00 != -1) && (enemy->unk01 & maskValue_3) && enemy->stats.hp > 0) {
                                        result_init = (u8) (result_init + 1);
                                    }
                                    enemy++;
                                    i_late++;
                                } while (i_late < BATTLE_UNIT_COUNT);
                                k_3late++;
                                if (result < (u32) result_init) {
                                    result = (u32) result_init;
                                    count8 = maskValue_3;
                                }
                            } while (k_3late < 5);
                            BATTLE_UI->masks[BATTLE_UI->maskIndex] = count8;
                            BATTLE_UI->repeatFrames                = 0;
                        } else {
                            BATTLE_UI->masks[BATTLE_UI->maskIndex] = maskValue_3;
                            BATTLE_UI->kind                        = 0;
                        }
                        detailBg = (void *) BATTLE;
                        sumCount = 0;
                        sum      = 0;
                        for (i = 0; i < 5; i++) {
                            if (((struct BattleActionUi *) detailBg)->masks[((struct BattleActionUi *) detailBg)->maskIndex] &
                                (0x10 >> i)) {
                                sumCount++;
                                sum = (s16) (sum + data_ov002_02258a04[i]);
                            }
                        }
                        sum                                               = _s32_div_f(sum, sumCount);
                        ((struct BattleScrollFields *) detailBg)->y.value = 0;
                        BATTLE_SCROLL->x.value                            = BATTLE_SCROLL->y.value;
                        BATTLE_SCROLL->x.part.whole                       = (s16) (sum - BATTLE_MAP_SCROLL.x[0].part.whole);
                        BATTLE_SCROLL->x.value /= 10;
                        BATTLE_SCROLL->y.part.whole = (s16) (0x3C - BATTLE_MAP_SCROLL.y[0].part.whole);
                        BATTLE_SCROLL->y.value /= 10;
                        BATTLE_SCROLL->frames  = 10;
                        BATTLE_SCROLL->unk4562 = 2;
                        bg->unk218             = loadMainBgChars(0, -1, (struct CharacterData *) bg->gfx.chars);
                        copy.bg                = 0;
                        copy.unk2              = bg->unk218;
                        copy.unk4              = 0xF;
                        copy.x                 = 0;
                        copy.y                 = 0;
                        copy.srcX              = 0;
                        copy.srcY              = 0;
                        copy.width             = 0x40;
                        copy.height            = 0x20;
                        copy.src               = (u16 *) bg->gfx.screen->data;
                        copy.srcWidth          = 0x40;
                        copy.srcHeight         = 0x20;
                        copyMainBgScreenAndFlush((u8 *) &copy);
                        setBattleMainBlend(1, 0x38, 0x10, 8);
                        BATTLE_SCROLL->unk4572 = 1;
                    }
                    dx.value      = 0;
                    dx.part.whole = 8;
                    dy.value      = 0;
                    ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(1, 0x1E, dx, dy, 0xA, 0);
                    ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(1, 0x1F, dx, dy, 8, 2);
                    ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(1, 0x20, dx, dy, 6, 4);
                    ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(1, 0x21, dx, dy, 6, 6);
                    ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(1, 0x22, dx, dy, 6, 8);
                    releaseSlotSprite(0);
                    dy.value      = 0;
                    dy.part.whole = 8;
                    dx.value      = 0;
                    ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(1, 0x26, dx, dy, 9, 0);
                    ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(1, 0x27, dx, dy, 9, 0);
                    if ((u32) BATTLE_EXTRA->unk546C > 3U) {
                        releaseSlotSprite(0x28);
                        releaseSlotSprite(0x29);
                    }
                    closeTextList(BATTLE_UI->textList);
                    clearMainBgRect(1, 0, 0, 0x20, 0x20, 0);
                    clearMainInfoWindow();
                    dx.value      = 0;
                    dx.part.whole = -8;
                    dy.value      = 0;
                    moveFirstBattlePanel(1, dx, dy, 0x11, 0);
                    ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(1, 0x1D, dx, dy, 0x10, 0);
                    BATTLE_UI->timer = 0x11;
                    task->step       = 4;
                } else if (result == 2) {
                    queueDelayedSound(3, 0);
                    releaseSlotSprite(0);
                    dx.value      = 0;
                    dy.value      = 0;
                    dy.part.whole = 8;
                    ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(1, 0x26, dx, dy, 9, 0);
                    ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(1, 0x27, dx, dy, 9, 0);
                    if ((u32) BATTLE_EXTRA->unk546C > 3U) {
                        releaseSlotSprite(0x28);
                        releaseSlotSprite(0x29);
                    }
                    closeTextList(BATTLE_UI->textList);
                    clearMainBgRect(1, 0, 0, 0x40, 0x20, 0);
                    clearSubInfoWindows();
                    clearMainInfoWindow();
                    initBattlePanelDisplay();
                    BATTLE_UI->timer = 9;
                    task->step       = 6;
                } else {
                    if (BATTLE_UI->selected != oldSelected) {
                        queueDelayedSound(0, 0);
                        for (i = 0, off3 = 0; i < 3; i++, off3 += 0x28) {
                            freeWindowImage((struct WindowImage *) ((u8 *) BATTLE_WINDOWS(BATTLE) + (off3 + 0x3C0)));
                        }
                        if (keyDir == 0x40) {
                            if ((s32) oldSelected < (s32) BATTLE_UI->selected) {
                                count8 = BATTLE_EXTRA->unk546C;
                                if ((u32) count8 < 3U) {
                                    BATTLE_UI->listRow = (u8) (count8 - 1);
                                } else {
                                    BATTLE_UI->listRow = 2;
                                    k_3                = BATTLE_EXTRA->unk546C - 3;
                                    if (k_3 > 0) {
                                        BATTLE_UI->listPos = (u8) k_3;
                                    }
                                }
                            } else {
                                if (BATTLE_UI->listRow == 0) {
                                    BATTLE_UI->listPos--;
                                } else if (BATTLE_UI->listRow != 0) {
                                    BATTLE_UI->listRow--;
                                }
                            }
                        } else if (keyDir == 0x80) {
                            if ((s32) BATTLE_UI->selected < (s32) oldSelected) {
                                BATTLE_UI->listRow = 0;
                                BATTLE_UI->listPos = 0;
                            } else {
                                if (BATTLE_UI->listRow == 2) {
                                    BATTLE_UI->listPos++;
                                } else if ((u32) BATTLE_UI->listRow < 2U) {
                                    BATTLE_UI->listRow++;
                                }
                            }
                        }
                        setSlotSpritePosition(0, data_ov002_02258a64[BATTLE_UI->listRow * 2],
                                              data_ov002_02258a66[BATTLE_UI->listRow * 2]);
                        BATTLE_UI->leftAnim = 0;
                        setTextListPos(BATTLE_UI->textList, BATTLE_UI->listPos);
                        redrawTextList(BATTLE_UI->textList);
                        if (BATTLE_UI->listPos != 0) {
                            showSlotSprite(0x28);
                        } else {
                            hideSlotSprite(0x28);
                        }
                        k_3 = (s8) (BATTLE_EXTRA->unk546C - 3);
                        if ((s32) k_3 < 0) {
                            k_3 = 0;
                        }
                        if ((s32) BATTLE_UI->listPos < (s32) k_3) {
                            showSlotSprite(0x29);
                        } else {
                            hideSlotSprite(0x29);
                        }
                        u2 = &BATTLE->units[BATTLE->turns[task->turn].unit];
                        s2 = &u2->stats;
                        setSkillRangeColors((u16) BATTLE_SKILLS(s2)->skills[BATTLE_UI->selected].id);
                        showMainSkillCost(BATTLE_SKILLS(s2)->skills[BATTLE_UI->selected].id);
                        showSubSkillDetail(BATTLE_SKILLS(s2)->skills[BATTLE_UI->selected].id);
                    }
                    showSlotSprite(0);
                }
                if (BATTLE_UI->leftAnim & 0x80) {
                    BATTLE_UI->leftAnim -= 1;
                    dx.value = -0x4000;
                    anim     = BATTLE_UI->leftAnim & ~0x80;
                    if (anim == 0) {
                        BATTLE_UI->leftAnim = anim;
                    }
                } else {
                    BATTLE_UI->leftAnim += 1;
                    dx.value = 0x4000;
                    anim     = BATTLE_UI->leftAnim;
                    if ((u32) anim > 0xFU) {
                        BATTLE_UI->leftAnim = anim | 0x80;
                    }
                }
                dy.value = 0;
                ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(0, 0, dx, dy, 1, 0);
                if (BATTLE_UI->rightAnim & 0x80) {
                    BATTLE_UI->rightAnim -= 1;
                    dy.value = 0x4000;
                    anim     = BATTLE_UI->rightAnim & ~0x80;
                    if (anim == 0) {
                        BATTLE_UI->rightAnim = anim;
                    }
                } else {
                    BATTLE_UI->rightAnim += 1;
                    dy.value = -0x4000;
                    anim     = BATTLE_UI->rightAnim;
                    if ((u32) anim > 0xFU) {
                        BATTLE_UI->rightAnim = anim | 0x80;
                    }
                }
                dx.value = 0;
                ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(0, 0x28, dx, dy, 1, 0);
                dy.value *= -1;
                ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(0, 0x29, dx, dy, 1, 0);
            }
            break;
        case 4:
            if (BATTLE_UI->timer > 0) {
                BATTLE_UI->timer--;
                if (BATTLE_UI->timer == 0) {
                    dx.value      = 0;
                    dx.part.whole = -8;
                    dy.value      = 0;
                    queueSlotSprite(8, 0x100, 0x18, 0xD, 0, 0x23);
                    showSlotSprite(0x23);
                    ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(0, 0x23, dx, dy, 8, 0);
                    queueSlotSprite(9, 0x100, 0x30, 0xD, 0, 0x24);
                    showSlotSprite(0x24);
                    ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(0, 0x24, dx, dy, 8, 2);
                    BATTLE_UI->timer = 8;
                    if (BATTLE_UI->side == 0) {
                        setMainBgPriorities(0, 1, 2, 3);
                        setMainBattleChrsPriority(3);
                        setBattleMainBlend(1, 0x32, 0xA, 0xC);
                        BATTLE->unk45A4[1] = 1;
                        BATTLE->unk45A4[2] = 0;
                        BATTLE->unk45A4[3] = 1;
                        BATTLE_UI->timer   = 8;
                    } else {
                        initEnemyUnitNumbers();
                    }
                    task->step = 5;
                }
            }
            break;
        case 5:
            if ((u32) BATTLE_UI->maskCount >= 2U && *(u8 *) &BATTLE->unk4B91 == 0) {
                showBattleMessage((u8) ((0x13 - BATTLE_UI->maskCount) + BATTLE_UI->maskIndex), 0);
                setSlotSpritePriority(0x2A, 1);
            }
            changed     = 0;
            maskValue_5 = BATTLE_UI->masks[BATTLE_UI->maskIndex];
            if (BATTLE_UI->kind == 1) {
                if (BATTLE_UI->side == 0) {
                    touched = (u8) getTouchedRects(data_ov002_02258c04, 5);
                    if (touched != 0xFF) {
                        if (!(maskValue_5 & (0x10 >> touched))) {
                            for (j = 0; j < 5; j++) {
                                if (maskValue_5 & (0x10 >> j)) {
                                    selected_0 = (u8) j;
                                    break;
                                }
                            }
                            do {
                                if ((s32) touched < (s32) selected_0) {
                                    maskValue_5 *= 2;
                                } else if ((s32) selected_0 < (s32) touched) {
                                    maskValue_5 = (u8) ((s32) maskValue_5 >> 1);
                                }
                            } while (!(maskValue_5 & (0x10 >> (s32) touched)));
                            changed = 1;
                        }
                        BATTLE_UI->touchState = 1;
                    }
                    if (getPadRepeat() & 0x20) {
                        if (!(maskValue_5 & 0x10)) {
                            maskValue_5 *= 2;
                            changed = 1;
                        }
                    } else if (getPadRepeat() & 0x10) {
                        if (!(maskValue_5 & 1)) {
                            maskValue_5 = (u8) ((s32) maskValue_5 >> 1);
                            changed     = 1;
                        }
                    }
                } else if ((getPadRepeat() & 0x20) ||
                           ((getTouchRepeat() != 0) && (getTouchX() < 0x80U) && (getTouchY() > 0x30U))) {
                    if (getPadRepeat() & 0x20) {
                        BATTLE_UI->repeatFrames = 0;
                    }
                    if (!(maskValue_5 & 0x10) && !(BATTLE_UI->repeatFrames & 3)) {
                        maskValue_5 *= 2;
                        changed = 1;
                    }
                    BATTLE_UI->repeatFrames++;
                } else if ((getPadRepeat() & 0x10) ||
                           ((getTouchRepeat() != 0) && (getTouchX() > 0x80U) && (getTouchY() > 0x30U))) {
                    if (getPadRepeat() & 0x10) {
                        BATTLE_UI->repeatFrames = 0;
                    }
                    if (!(maskValue_5 & 1) && !(BATTLE_UI->repeatFrames & 3)) {
                        maskValue_5 = (u8) ((s32) maskValue_5 >> 1);
                        changed     = 1;
                    }
                    BATTLE_UI->repeatFrames++;
                }
            }
            result  = 0;
            touched = getTouchedRects(data_ov002_02258cfc, 3);
            touchY  = touched >> 8;
            if (touchY != 0xFF) {
                if (touchY < 2) {
                    if (touchY == 0) {
                        result = 1;
                    } else {
                        result = 2;
                    }
                }
                BATTLE_UI->touchState = 1;
            }
            if ((u8) touched != 0xFF) {
                BATTLE_UI->touchState = 1;
            }
            if ((getPadPressed() & 0x201) != 0) {
                result = 1;
            } else if (getPadPressed() & 2) {
                result = 2;
            }
            if (BATTLE_UI->timer > 0) {
                BATTLE_UI->timer--;
                result = 0;
                if (BATTLE_UI->timer == 0) {
                    if (BATTLE_UI->side == 0) {
                        drawRangeMarks(BATTLE_UI->masks[BATTLE_UI->maskIndex], 0);
                    }
                    if (BATTLE_UI->kind == 0) {
                        BATTLE_SCROLL->unk4562 = 3;
                    }
                }
            }
            if (result == 1) {
                maskValue_3 = BATTLE_UI->masks[BATTLE_UI->maskIndex];
                selected_0  = BATTLE_UI->side;
                limit       = (selected_0 == 0) ? 3 : 6;
                keyDir      = 0;
                j           = keyDir;
                for (; j < limit; j++) {
                    if (selected_0 == 0) {
                        k = BATTLE->unitOrder[0][j];
                    } else {
                        k = BATTLE->unitOrder[1][j];
                    }
                    if (k != -1) {
                        enemy = &BATTLE->units[k];
                        if (enemy->unk00 != -1 && (enemy->unk01 & maskValue_3)) {
                            if (selected_0 == 1) {
                                if (enemy->stats.hp > 0 || enemy->stats.maxHp < 0) {
                                    keyDir = 1;
                                    break;
                                }
                            } else {
                                keyDir = 1;
                                break;
                            }
                        }
                    }
                }
                if (keyDir == 1) {
                    BATTLE_UI->maskIndex++;
                    if ((u32) BATTLE_UI->maskCount <= (u32) BATTLE_UI->maskIndex) {
                        task->unk1E[1] = 9;
                        if (BATTLE_UI->side == 0) {
                            clearRangeMarks();
                        } else {
                            hideEnemyUnitNumbers();
                        }
                    } else {
                        task->unk1E[1]                         = 5;
                        BATTLE_UI->masks[BATTLE_UI->maskIndex] = maskValue_3;
                        dx.value                               = 0;
                        dx.part.whole                          = 0x10;
                        dy.value                               = 0;
                        ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(0, 0x23, dx, dy, 1, 0xC);
                        BATTLE_UI->timer = 0xC;
                    }
                    queueDelayedSound(1, 0);
                    closeBattleMessage();
                    slot = findSpriteSlot(0x23);
                    setSlotSpritePosition(0x23, (s16) (slot->x.part.whole - 0x10), slot->y.part.whole);
                    BATTLE_UI->spriteHandle = 0x23;
                    BATTLE_UI->paletteTimer = 0xC;
                    task->step              = 0x28;
                }
            } else if (result == 2) {
                queueDelayedSound(3, 0);
                slot = findSpriteSlot(0x24);
                setSlotSpritePosition(0x24, (s16) (slot->x.part.whole - 0x10), slot->y.part.whole);
                if ((u32) BATTLE_UI->maskCount >= 2U) {
                    closeBattleMessage();
                }
                selected_0 = BATTLE_UI->cursor;
                if (selected_0 == 0) {
                    task->unk1E[1] = 7;
                } else if (selected_0 == 2) {
                    task->unk1E[1] = 0x24;
                }
                if (BATTLE_UI->side == 1) {
                    hideEnemyUnitNumbers();
                }
                BATTLE_UI->spriteHandle = 0x24;
                BATTLE_UI->paletteTimer = 0xC;
                task->step              = 0x28;
            } else if (changed == 1) {
                queueDelayedSound(0xD, 0);
                BATTLE_UI->masks[BATTLE_UI->maskIndex] = maskValue_5;
                if (BATTLE_UI->side == 1) {
                    sumBattle = BATTLE;
                    sumCount  = 0;
                    sum       = 0;
                    for (i = 0; i < 5; i++) {
                        if (((struct BattleActionUi *) sumBattle)->masks[((struct BattleActionUi *) sumBattle)->maskIndex] &
                            (0x10 >> i)) {
                            sumCount++;
                            sum = (s16) (sum + data_ov002_02258a04[i]);
                        }
                    }
                    sum                                                = _s32_div_f(sum, sumCount);
                    ((struct BattleScrollFields *) sumBattle)->y.value = 0;
                    BATTLE_SCROLL->x.value                             = BATTLE_SCROLL->y.value;
                    BATTLE_SCROLL->x.part.whole                        = (s16) (sum - BATTLE_MAP_SCROLL.x[0].part.whole);
                    BATTLE_SCROLL->x.value /= 10;
                    BATTLE_SCROLL->frames  = 10;
                    BATTLE_SCROLL->unk4562 = 2;
                } else if (BATTLE_UI->side == 0) {
                    clearRangeMarks();
                    drawRangeMarks(BATTLE_UI->masks[BATTLE_UI->maskIndex], 0);
                }
            } else {
                if ((getPadHeld() & 0x30) == 0) {
                    if (getPadHeld() & 0x40) {
                        BATTLE_SCROLL->y.value      = 0;
                        BATTLE_SCROLL->x.value      = BATTLE_SCROLL->y.value;
                        BATTLE_SCROLL->y.part.whole = -2;
                        BATTLE_SCROLL->frames       = 1;
                        BATTLE_SCROLL->unk4562      = 2;
                    } else if (getPadHeld() & 0x80) {
                        BATTLE_SCROLL->y.value      = 0;
                        BATTLE_SCROLL->x.value      = BATTLE_SCROLL->y.value;
                        BATTLE_SCROLL->y.part.whole = 2;
                        BATTLE_SCROLL->frames       = 1;
                        BATTLE_SCROLL->unk4562      = 2;
                    }
                } else if (BATTLE_UI->kind == 0 && BATTLE_UI->side == 1) {
                    if (getPadHeld() & 0x20) {
                        BATTLE_SCROLL->y.value      = 0;
                        BATTLE_SCROLL->x.value      = BATTLE_SCROLL->y.value;
                        BATTLE_SCROLL->x.part.whole = -2;
                        BATTLE_SCROLL->frames       = 1;
                        BATTLE_SCROLL->unk4562      = 2;
                    } else if (getPadHeld() & 0x10) {
                        BATTLE_SCROLL->y.value      = 0;
                        BATTLE_SCROLL->x.value      = BATTLE_SCROLL->y.value;
                        BATTLE_SCROLL->x.part.whole = 2;
                        BATTLE_SCROLL->frames       = 1;
                        BATTLE_SCROLL->unk4562      = 2;
                    }
                }
            }
            break;
        case 6:
            BATTLE_UI->timer--;
            if (BATTLE_UI->timer <= 0) {
                task->step = 2;
            }
            break;
        case 7:
            dx.value      = 0;
            dx.part.whole = 8;
            dy.value      = 0;
            ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(1, 0x23, dx, dy, 8, 0);
            ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(1, 0x24, dx, dy, 0xA, 2);
            BATTLE_SCROLL->unk4562 = 0;
            BATTLE_SCROLL->unk4572 = 0;
            if (BATTLE_UI->side == 0) {
                setMainBgPriorities(2, 0, 1, 3);
                setMainBattleChrsPriority(2);
                clearRangeMarks();
                BATTLE->unk45A4[1] = 2;
                BATTLE->unk45A4[2] = 0;
                BATTLE->unk45A4[3] = 8;
            } else {
                popMainVram(0);
                clearMainBgRect(0, 0, 0, 0x40, 0x20, 0);
            }
            refreshRangeMarks(0, task->turn);
            ((s32(*)(void)) disableBattleMainBlend)();
            BATTLE_UI->kind  = 2;
            BATTLE_UI->timer = 0xA;
            task->step       = 8;
            break;
        case 8:
            if (BATTLE_UI->timer > 0) {
                BATTLE_UI->timer--;
                if (BATTLE_UI->timer == 0) {
                    dx.value      = 0;
                    dx.part.whole = -8;
                    dy.value      = 0;
                    queueSlotSprite(3, 0x100, 0x18, 0xD, 0, 0x1E);
                    showSlotSprite(0x1E);
                    ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(0, 0x1E, dx, dy, 0xA, 0);
                    queueSlotSprite(4, data_ov002_02258b08[0], data_ov002_02258b08[1], 0xD, 0, 0x1F);
                    showSlotSprite(0x1F);
                    ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(0, 0x1F, dx, dy, 8, 2);
                    queueSlotSprite(0xA, data_ov002_02258b08[2], data_ov002_02258b08[3], 0xD, 0, 0x20);
                    showSlotSprite(0x20);
                    ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(0, 0x20, dx, dy, 6, 4);
                    queueSlotSprite(6, data_ov002_02258b08[4], data_ov002_02258b08[5], 0xD, 0, 0x21);
                    showSlotSprite(0x21);
                    ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(0, 0x21, dx, dy, 6, 6);
                    queueSlotSprite(7, data_ov002_02258b08[6], data_ov002_02258b08[7], 0xD, 0, 0x22);
                    showSlotSprite(0x22);
                    ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(0, 0x22, dx, dy, 6, 8);
                    queueSlotSprite(0xC, data_ov002_02258a64[BATTLE_UI->listRow * 2],
                                    data_ov002_02258a66[BATTLE_UI->listRow * 2], 0xF, 0, 0);
                    BATTLE_UI->rightAnim = 0;
                    BATTLE_UI->leftAnim  = BATTLE_UI->rightAnim;
                    setupFirstBattlePanel(-0x88, 0xA0);
                    dx.value      = 0;
                    dx.part.whole = 8;
                    dy.value      = 0;
                    moveFirstBattlePanel(0, dx, dy, 0x11, 0);
                    queueSlotSprite(0x163, -0x88, 0xC0, 0xF, 0, 0x1D);
                    showSlotSprite(0x1D);
                    ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(0, 0x1D, dx, dy, 0x11, 0);
                    queueSlotSprite(0x11F, 0x6C, 0x100, 0xF, 0, 0x26);
                    showSlotSprite(0x26);
                    queueSlotSprite(0x120, 0xC8, 0x100, 0xF, 0, 0x27);
                    showSlotSprite(0x27);
                    dy.value      = 0;
                    dy.part.whole = -8;
                    dx.value      = 0;
                    ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(0, 0x26, dx, dy, 9, 0);
                    ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(0, 0x27, dx, dy, 9, 0);
                    setSlotSpritePriority(0x26, 1);
                    setSlotSpritePriority(0x27, 1);
                    BATTLE_UI->timer = 0x11;
                    task->step       = 3;
                }
            }
            break;
        case 9:
            if (BATTLE_UI->side == 0) {
                clearRangeMarks();
            } else {
                popMainVram(0);
                clearMainBgRect(0, 0, 0, 0x40, 0x20, 0);
            }
            BATTLE_UI->kind = 2;
            refreshRangeMarks(0, task->turn);
            ((s32(*)(void)) disableBattleMainBlend)();
            dx.value      = 0;
            dx.part.whole = 8;
            dy.value      = 0;
            ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(1, 0x23, dx, dy, 9, 0);
            ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(1, 0x24, dx, dy, 8, 2);
            BATTLE_UI->timer = 0xA;
            task->step       = 0x29;
            break;
        case 10:
            if (BATTLE_UI->timer > 0) {
                BATTLE_UI->timer--;
                if (BATTLE_UI->timer == 0) {
                    if (BATTLE->unk45A4[2] != 4) {
                        BATTLE->unk45A4[1] = 1;
                        BATTLE->unk45A4[2] = 1;
                        BATTLE->unk45A4[3] = 1;
                        setMainBgPriorities(0, 1, 2, 3);
                        setMainBattleChrsPriority(3);
                        queueSlotSprite(9, 0x100, 0x48, 0xD, 0, 0x24);
                        showSlotSprite(0x24);
                        dx.value      = 0;
                        dx.part.whole = -8;
                        dy.value      = 0;
                        ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(0, 0x24, dx, dy, 8, 0);
                        if ((u32) BATTLE_EXTRA->unk5458 >= 4U) {
                            queueSlotSprite(5, 0x100, 0x60, 0xD, 0, 0x25);
                            showSlotSprite(0x25);
                            ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(0, 0x25, dx, dy, 8, 2);
                        }
                        BATTLE_UI->timer = 8;
                    } else {
                        BATTLE_UI->timer = 1;
                    }
                    task->step = 0xB;
                }
            }
            break;
        case 11:
            if (BATTLE_UI->timer > 0) {
                BATTLE_UI->timer--;
                if (BATTLE_UI->timer <= 0) {
                    fillUnitsByModeBit(0, units);
                    updateAdjacentAbilities(units);
                    placeAdjacentAbilitySprites(BATTLE->unitOrder[0][0]);
                } else {
                    break;
                }
            }
        block_442:
            changed = 0;
            result  = 0;
            mask2   = BATTLE_UI->unk6363;
            touchY  = getTouchedRects(data_ov002_02258d14, 3) >> 8;
            if (touchY != 0xFF) {
                if (touchY < 2) {
                    if (touchY == 0) {
                        result = 2;
                    } else if ((u32) BATTLE_EXTRA->unk5458 >= 4U) {
                        result = 3;
                    }
                }
                BATTLE_UI->touchState = 1;
            }
            touched = getTouchedRects(data_ov002_02258c04, 5);
            touchY  = touched >> 8;
            if (touchY != 0xFF) {
                tempMask = 0x10 >> touchY;
                if (BATTLE_UI->unk6364 & tempMask) {
                    BATTLE_UI->unk6363 = tempMask;
                    result             = 1;
                }
                BATTLE_UI->touchState = 1;
            } else if ((u8) touched != 0xFF) {
                tempMask = 0x10 >> (u8) touched;
                if ((BATTLE_UI->unk6364 & tempMask) && tempMask != mask2) {
                    mask2   = tempMask;
                    changed = 1;
                }
                BATTLE_UI->touchState = 1;
            }
            if ((getPadPressed() & 0x201) != 0) {
                result = 1;
            } else if (getPadPressed() & 2) {
                result = 2;
            } else if ((getPadPressed() & 0x400) && (u32) BATTLE_EXTRA->unk5458 >= 4U) {
                result = 3;
            } else if (touchY == 0xFF && (u8) touched == 0xFF) {
                if (getPadRepeat() & 0x20) {
                    if (!(mask2 & 0x10)) {
                        do {
                            mask2 *= 2;
                            if (BATTLE_UI->unk6364 & mask2) {
                                changed = 1;
                                break;
                            }
                            if (mask2 & 0x10) {
                                break;
                            }
                        } while (1);
                    }
                } else if ((getPadRepeat() & 0x10) && !(mask2 & 1)) {
                    do {
                        mask2 = (u8) ((s32) mask2 >> 1);
                        if (BATTLE_UI->unk6364 & mask2) {
                            changed = 1;
                            break;
                        }
                    } while (!(mask2 & 1));
                }
            }
            if (result == 1) {
                queueDelayedSound(1, 0);
                dy.part.whole = -3;
                dx.value      = 0;
                dy.part.frac  = 0;
                startUnitPanelMove(0, unit->unk00, dx, dy, 0x10, 0);
                BATTLE_UI->unk636A = 0x1E;
                task->step         = 0xC;
                releaseAdjacentAbilitySprites();
            } else if (result == 2) {
                queueDelayedSound(3, 0);
                slot = findSpriteSlot(0x24);
                setSlotSpritePosition(0x24, (s16) (slot->x.part.whole - 0x10), slot->y.part.whole);
                BATTLE_UI->spriteHandle = 0x24;
                BATTLE_UI->paletteTimer = 0xC;
                task->unk1E[1]          = 0x1D;
                task->step              = 0x28;
            } else if (result == 3) {
                queueDelayedSound(1, 0);
                BATTLE_TARGET->unit   = unit->unk00;
                BATTLE_TARGET->target = BATTLE->unitOrder[0][3];
                slot                  = findSpriteSlot(0x25);
                setSlotSpritePosition(0x25, (s16) (slot->x.part.whole - 0x10), slot->y.part.whole);
                dy.value      = 0;
                dx.value      = 0;
                dx.part.whole = 8;
                ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(1, 0x25, dx, dy, 0xA, 0xC);
                ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(1, 0x24, dx, dy, 8, 0xA);
                BATTLE_UI->timer        = 9;
                BATTLE_UI->spriteHandle = 0x25;
                BATTLE_UI->paletteTimer = 0xC;
                task->unk1E[1]          = 0x10;
                task->step              = 0x28;
                releaseAdjacentAbilitySprites();
            } else {
                if (changed == 1) {
                    queueDelayedSound(0, 0);
                    BATTLE_UI->unk6363 = mask2;
                }
            }
            memcpy((void *) detailBg->colors, (const void *) detailBg->gfx.palette->pRawData, 0x20);
            if (result != 3) {
                for (i = 0; i < 5; i++) {
                    if (mask2 & (0x10 >> i)) {
                        color                                     = *(u16 *) ((u8 *) detailBg + i * 4 + 0x24);
                        palB                                      = (color & 0x7C00) >> 0xA;
                        palG                                      = (color & 0x3E0) >> 5;
                        *(u16 *) ((u8 *) detailBg + i * 4 + 0x24) = (u16) ((palB << 0xA) | (palG << 5) | 0x1E);
                        break;
                    }
                }
            }
            loadMainPalette(0xB0, 0x10, (s32) detailBg->colors);
            if (BATTLE_UI->unk636A & 0x80) {
                BATTLE_UI->unk636A -= 2;
                anim = BATTLE_UI->unk636A & ~0x80;
                if (anim == 0) {
                    BATTLE_UI->unk636A = anim;
                }
            } else {
                BATTLE_UI->unk636A += 2;
                if ((u32) BATTLE_UI->unk636A >= 0x20U) {
                    BATTLE_UI->unk636A = 0x9C;
                }
            }
            break;
        case 12:
            if (isUnitPanelStill(unit->unk00) == 1) {
                for (j = 0; j < 5; j++) {
                    if (unit->unk01 & (0x10 >> j)) {
                        rowOffset = (u8) j;
                        break;
                    }
                }
                for (i = 0; i < 5; i++) {
                    if (BATTLE_UI->unk6363 & (0x10 >> i)) {
                        k = (u8) i;
                        break;
                    }
                }
                if ((u32) k < (u32) rowOffset) {
                    dx.part.whole = -4;
                } else {
                    dx.part.whole = 4;
                }
                dx.part.frac = 0;
                dy.value     = 0;
                found        = data_ov002_02258c2c[k][0] - data_ov002_02258c2c[rowOffset][0];
                if (found < 0) {
                    found = -found;
                }
                startUnitPanelMove(0, unit->unk00, dx, dy, (u16) (found / 4), 0);
                task->step = 0xD;
            }
            break;
        case 13:
            if (isUnitPanelStill(unit->unk00) == 1) {
                dy.part.whole = 3;
                dx.value      = 0;
                dy.part.frac  = 0;
                startUnitPanelMove(0, unit->unk00, dx, dy, 0x10, 0);
                task->step = 0xE;
            }
            break;
        case 14:
            if (isUnitPanelStill(unit->unk00) == 1) {
                unit->unk01 = BATTLE_UI->unk6363;
                fillUnitsByModeBit(0, units);
                updateAdjacentAbilities(units);
                applyAdjacentAbilityBonuses(0);
                placeAdjacentAbilitySprites(BATTLE->unitOrder[0][0]);
                i                  = 0;
                BATTLE_UI->unk6364 = 0x1F;
                do {
                    selected_14 = BATTLE->unitOrder[0][i];
                    if (selected_14 != -1) {
                        enemy = &BATTLE->units[selected_14];
                        if (enemy->unk00 != -1) {
                            BATTLE_UI->unk6364 &= ~enemy->unk01;
                        }
                    }
                    i++;
                } while (i <= 2);
                for (j = 0; j < 5; j++) {
                    tempMask = 0x10 >> j;
                    if (BATTLE_UI->unk6364 & tempMask) {
                        BATTLE_UI->unk6363 = tempMask;
                        break;
                    }
                }
                for (i = 0; i < 5; i++) {
                    order[i] = BATTLE->turns[task->turn + i].unit;
                }
                rebuildTurnOrder(task);
                for (i = 0; i < 5; i++) {
                    if (order[i] != (BATTLE->turns + task->turn)[i].unit) {
                        break;
                    }
                }
                if (i < 5) {
                    BATTLE->unk6BE4 = 1;
                    BATTLE->unk6BE5 = 0;
                }
                task->step = 0xF;
            }
            break;
        case 15:
            if (BATTLE->unk6BE4 == 0) {
                task->step = 0xB;
            }
            break;
        case 16:
            if (BATTLE_UI->timer > 0) {
                BATTLE_UI->timer--;
                break;
            }
            BATTLE->unk45A4[1] = 2;
            BATTLE->unk45A4[2] = 4;
            BATTLE->unk45A4[3] = 8;
            BATTLE_UI->timer   = 9;
            queueSlotSprite(9, 0x100, 0x30, 0xD, 0, 0x24);
            showSlotSprite(0x24);
            dx.value      = 0;
            dx.part.whole = -8;
            dy.value      = 0;
            ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(0, 0x24, dx, dy, 8, 0);
            task->step = 0x11;
            /* fall through */
        case 17:
            if (BATTLE_UI->timer > 0) {
                BATTLE_UI->timer--;
            } else {
                BATTLE->unk45A4[1] = 1;
                BATTLE->unk45A4[2] = 2;
                BATTLE->unk45A4[3] = 8;
                for (i = 0; i < 5; i++) {
                    if (unit->unk01 & (0x10 >> i)) {
                        BATTLE_TARGET->slot = (u8) i;
                        break;
                    }
                }
                setBattleMainBlend(1, 0x32, 0xA, 0xC);
                BATTLE_UI->timer = 9;
                task->step       = 0x12;
            }
            break;
        case 18:
            if (BATTLE_UI->timer > 0) {
                BATTLE_UI->timer--;
                if (BATTLE_UI->timer == 0) {
                    enemy = &BATTLE->units[BATTLE_TARGET->unit];
                    clearRangeMarks();
                    drawRangeMarks(0, enemy->unk01);
                    for (i = 3; i < 6; i++) {
                        selected_18 = BATTLE->unitOrder[0][i];
                        if (selected_18 != -1 && BATTLE->units[selected_18].stats.hp > 0) {
                            BATTLE_TARGET->target = selected_18;
                            break;
                        }
                    }
                    if (i < 6) {
                        BATTLE_TARGET->active = 1;
                    } else {
                        BATTLE_TARGET->active = 0;
                    }
                    placeAdjacentAbilitySprites(BATTLE->unitOrder[0][0]);
                }
            } else {
                changed   = 0;
                result    = 0;
                slotValue = BATTLE_TARGET->slot;
                if (BATTLE_TARGET->active == 1) {
                    if ((getTouchedRects(data_ov002_02258d2c, 1) >> 8) != 0xFF) {
                        result = 2;
                    }
                    BATTLE_UI->touchState = 1;
                }
                touched = getTouchedRects(data_ov002_02258c7c, 5);
                touchY  = touched >> 8;
                if (touchY != 0xFF) {
                    for (j = 0; j < 3; j++) {
                        selected_18 = BATTLE->unitOrder[0][j];
                        if (selected_18 != -1) {
                            enemy = &BATTLE->units[selected_18];
                            if (enemy->unk00 != -1 && (enemy->unk01 & (0x10 >> touchY))) {
                                BATTLE_TARGET->unit = selected_18;
                                slotValue           = touchY;
                                BATTLE_TARGET->slot = slotValue;
                                result              = 1;
                                break;
                            }
                        }
                    }
                    BATTLE_UI->touchState = 1;
                } else if ((u8) touched != 0xFF) {
                    touchX = (u8) touched;
                    for (j = 0; j < 3; j++) {
                        selected_18 = BATTLE->unitOrder[0][j];
                        if (selected_18 != -1) {
                            enemy = &BATTLE->units[selected_18];
                            if (enemy->unk00 != -1 && (enemy->unk01 & (0x10 >> touchX))) {
                                if (BATTLE_TARGET->unit != selected_18) {
                                    BATTLE_TARGET->unit = selected_18;
                                    slotValue           = touchX;
                                    BATTLE_TARGET->slot = slotValue;
                                    changed             = 1;
                                }
                                break;
                            }
                        }
                    }
                    BATTLE_UI->touchState = 1;
                }
                if ((getPadPressed() & 0x201) != 0) {
                    if (BATTLE_TARGET->active == 1) {
                        result = 1;
                    }
                } else if (getPadPressed() & 2) {
                    result = 2;
                } else if ((getPadRepeat() & 0x20) || (getPadRepeat() & 0x10)) {
                    i         = 0;
                    j         = 0;
                    base      = 0;
                    start     = 0;
                    found     = 1;
                    limit     = 5;
                    maskStart = 0x10;
                    for (; i < 5; i++) {
                        if (getPadRepeat() & 0x20) {
                            if (slotValue == 0) {
                                slotValue = (u8) limit;
                            }
                            slotValue--;
                        } else if (getPadRepeat() & 0x10) {
                            slotValue++;
                            if ((u32) slotValue >= 5U) {
                                slotValue = (u8) base;
                            }
                        }
                        for (k = start; k < 5; k++) {
                            for (unitIdx_18 = j; unitIdx_18 < 3; unitIdx_18++) {
                                selected_18 = BATTLE->unitOrder[0][unitIdx_18];
                                if (selected_18 != -1) {
                                    enemy = &BATTLE->units[selected_18];
                                    if (enemy->unk00 != -1 && (enemy->unk01 & (maskStart >> slotValue))) {
                                        BATTLE_TARGET->slot = slotValue;
                                        changed             = found;
                                        BATTLE_TARGET->unit = selected_18;
                                        break;
                                    }
                                }
                            }
                            if (changed == 1) {
                                break;
                            }
                        }
                        if (changed == 1) {
                            break;
                        }
                    }
                }
                if (result == 1) {
                    queueDelayedSound(1, 0);
                    clearRangeMarks();
                    drawRangeMarks(0, BATTLE->units[BATTLE_TARGET->unit].unk01);
                    for (i = 3; i < 6; i++) {
                        selected_18 = BATTLE->unitOrder[0][i];
                        if (selected_18 != -1 && (BATTLE->units[selected_18].unk01 & 4)) {
                            BATTLE_TARGET->target = selected_18;
                            break;
                        }
                    }
                    task->step = 0x13;
                } else if (result == 2) {
                    queueDelayedSound(3, 0);
                    for (j = 0; j < 5; j++) {
                        tempMask = 0x10 >> j;
                        if (BATTLE_UI->unk6364 & tempMask) {
                            BATTLE_UI->unk6363 = tempMask;
                            break;
                        }
                    }
                    slot = findSpriteSlot(0x24);
                    setSlotSpritePosition(0x24, (s16) (slot->x.part.whole - 0x10), slot->y.part.whole);
                    clearRangeMarks();
                    dy.value      = 0;
                    dx.value      = 0;
                    dx.part.whole = 8;
                    ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(1, 0x24, dx, dy, 0xA, 0xC);
                    BATTLE_UI->spriteHandle = 0x24;
                    BATTLE_UI->paletteTimer = 0xC;
                    task->unk1E[1]          = 0x1F;
                    task->step              = 0x28;
                    releaseAdjacentAbilitySprites();
                    BATTLE_UI->timer = 9;
                } else if (changed == 1) {
                    queueDelayedSound(0, 0);
                    clearRangeMarks();
                    drawRangeMarks(0, BATTLE->units[BATTLE_TARGET->unit].unk01);
                }
            }
            break;
        case 19:
            clearRangeMarks();
            drawRangeMarks(BATTLE->units[BATTLE_TARGET->target].unk01, BATTLE->units[BATTLE_TARGET->unit].unk01);
            task->step = 0x14;
            /* fall through */
        case 20:
            k = 3;
            for (; k < 6; k++) {
                rowOffset_2 = BATTLE->unitOrder[0][k];
                if (rowOffset_2 == BATTLE_TARGET->target) {
                    rowOffset = (u8) k;
                    break;
                }
            }
            changed = 0;
            found   = changed;
            if ((getTouchedRects(data_ov002_02258d2c, 1) >> 8) != 0xFF) {
                found                 = 2;
                BATTLE_UI->touchState = 1;
            }
            touched = getTouchedRects(data_ov002_02258c64, 3);
            touchY  = touched >> 8;
            if (touchY != 0xFF) {
                unitIdx_20 = BATTLE->unitOrder[0][touchY + 3];
                if (unitIdx_20 != -1) {
                    enemy = &BATTLE->units[unitIdx_20];
                    if (enemy->unk00 != -1 && enemy->stats.hp > 0) {
                        BATTLE_TARGET->target = unitIdx_20;
                        found                 = 1;
                    }
                }
                BATTLE_UI->touchState = 1;
            } else if ((u8) touched != 0xFF) {
                unitIdx_20 = BATTLE->unitOrder[0][(u8) touched + 3];
                if (unitIdx_20 != -1) {
                    enemy = &BATTLE->units[unitIdx_20];
                    if (enemy->unk00 != -1 && enemy->stats.hp > 0 && BATTLE_TARGET->target != unitIdx_20) {
                        BATTLE_TARGET->target = unitIdx_20;
                        rowOffset             = (u8) ((u8) touched + 2);
                        changed               = 1;
                    }
                }
                BATTLE_UI->touchState = 1;
            }
            if ((getPadPressed() & 0x201) != 0) {
                found = 1;
            } else if (getPadPressed() & 2) {
                found = 2;
            } else if (touchY == 0xFF && (u8) touched == 0xFF) {
                if (getPadRepeat() & 0x20) {
                    k = 3;
                    do {
                        rowOffset = (u8) (rowOffset - 1);
                        if ((u32) rowOffset < 3U) {
                            rowOffset = 5;
                        }
                        unitIdx_20 = BATTLE->unitOrder[0][rowOffset];
                        if (unitIdx_20 != -1) {
                            enemy = &BATTLE->units[unitIdx_20];
                            if (enemy->unk00 != -1 && enemy->stats.hp > 0) {
                                BATTLE_TARGET->target = unitIdx_20;
                                changed               = 1;
                                break;
                            }
                        }
                        k++;
                    } while (k < 6);
                } else if (getPadRepeat() & 0x10) {
                    k = 3;
                    do {
                        rowOffset = (u8) (rowOffset + 1);
                        if ((u32) rowOffset >= 6U) {
                            rowOffset = 3;
                        }
                        unitIdx_20 = BATTLE->unitOrder[0][rowOffset];
                        if (unitIdx_20 != -1) {
                            enemy = &BATTLE->units[unitIdx_20];
                            if (enemy->unk00 != -1 && enemy->stats.hp > 0) {
                                BATTLE_TARGET->target = unitIdx_20;
                                changed               = 1;
                                break;
                            }
                        }
                        k++;
                    } while (k < 6);
                }
            }
            if (found == 1) {
                queueDelayedSound(1, 0);
                dx.value      = 0;
                dx.part.whole = 8;
                dy.value      = 0;
                ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(1, 0x24, dx, dy, 8, 0);
                clearRangeMarks();
                drawRangeMarks(BATTLE->units[BATTLE_TARGET->target].unk01, BATTLE->units[BATTLE_TARGET->unit].unk01);
                dy.value      = 0;
                dy.part.whole = 4;
                dx.value      = 0;
                startUnitPanelMove(0, BATTLE_TARGET->unit, dx, dy, 0x10, 0);
                dy.part.whole = -4;
                startUnitPanelMove(0, BATTLE_TARGET->target, dx, dy, 0x10, 0);
                task->step = 0x15;
                releaseAdjacentAbilitySprites();
            } else if (found == 2) {
                queueDelayedSound(3, 0);
                slot = findSpriteSlot(0x24);
                setSlotSpritePosition(0x24, (s16) (slot->x.part.whole - 0x10), slot->y.part.whole);
                clearRangeMarks();
                drawRangeMarks(0, BATTLE->units[BATTLE_TARGET->unit].unk01);
                dx.value      = 0;
                dx.part.whole = 0x10;
                dy.value      = 0;
                ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(0, 0x24, dx, dy, 1, 0xC);
                BATTLE_UI->spriteHandle = 0x24;
                BATTLE_UI->paletteTimer = 0xC;
                task->unk1E[1]          = 0x12;
                task->step              = 0x28;
            } else if (changed == 1) {
                queueDelayedSound(0, 0);
                clearRangeMarks();
                drawRangeMarks(BATTLE->units[BATTLE_TARGET->target].unk01, BATTLE->units[BATTLE_TARGET->unit].unk01);
            }
            break;
        case 21:
            if (isUnitPanelStill(BATTLE_TARGET->unit) == 1) {
                activeUnit = BATTLE_TARGET->unit;
                tempMask   = BATTLE->units[activeUnit].unk01;
                for (i = 0; i < 5; i++) {
                    if (tempMask & (0x10 >> i)) {
                        rowOffset = (u8) i;
                        break;
                    }
                }
                tempMask = BATTLE->units[BATTLE_TARGET->target].unk01;
                for (j = 0; j < 5; j++) {
                    if (tempMask & (0x10 >> j)) {
                        k = (u8) j;
                        break;
                    }
                }
                if (rowOffset != k) {
                    if ((u32) k < (u32) rowOffset) {
                        dx.part.whole = -4;
                    } else {
                        dx.part.whole = 4;
                    }
                    dx.part.frac = 0;
                    dy.value     = 0;
                    found        = data_ov002_02258c2c[k][0] - data_ov002_02258c2c[rowOffset][0];
                    if (found < 0) {
                        found = -found;
                    }
                    startUnitPanelMove(0, activeUnit, dx, dy, (u16) (found / 4), 0);
                    dx.part.whole *= -1;
                    found = data_ov002_02258c2c[k][0] - data_ov002_02258c2c[rowOffset][0];
                    if (found < 0) {
                        found = -found;
                    }
                    startUnitPanelMove(0, BATTLE_TARGET->target, dx, dy, (u16) (found / 4), 0);
                }
                task->step = 0x16;
            }
            break;
        case 22:
            if (isUnitPanelStill(BATTLE_TARGET->unit) == 1) {
                windowParams = data_ov002_02258dec;
                mark         = &BATTLE_MARKS->marks[0];
                i            = 0;
                do {
                    params.flags    = windowParams->flags;
                    params.x        = windowParams->x;
                    params.y        = windowParams->y;
                    params.gfxSlot  = windowParams->gfxSlot;
                    params.unk8     = windowParams->unk8;
                    params.unkA     = windowParams->unkA;
                    params.width    = windowParams->width;
                    params.height   = windowParams->height;
                    params.unk10    = windowParams->unk10;
                    params.unk12    = windowParams->unk12;
                    params.unk14    = windowParams->unk14;
                    params.unk16    = windowParams->unk16;
                    params.unk18    = windowParams->unk18;
                    params.callback = windowParams->callback;
                    mark->window    = (u8) createWindow(&params);
                    window          = (struct Window *) getWindow(mark->window);
                    window->flags &= ~0xC000;
                    i++;
                    mark++;
                    windowParams++;
                } while (i < 2);
                fillUnitsByModeBit(0, units);
                for (i = 0; i < 5; i++) {
                    if (units[i] == BATTLE_TARGET->unit) {
                        units[i] = BATTLE_TARGET->target;
                        break;
                    }
                }
                updateAdjacentAbilities(units);
                placeAdjacentAbilitySprites(BATTLE_TARGET->target);
                task->step = 0x17;
            }
            break;
        case 23:
            mark = &BATTLE_MARKS->marks[0];
            i    = 0;
            do {
                mark->mode  = 1;
                mark->timer = 0xA;
                window      = (struct Window *) getWindow(mark->window);
                revealTileMap(window->unk20, window->width, window->height, 0, 0);
                redrawWindow(mark->window);
                i++;
                mark++;
            } while (i < 2);
            task->step = 0x18;
            break;
        case 24:
            if (tickRangeMarkWindows() != 0) {
                BATTLE_MARKS->buttons = createButtonGroup(0, 1, handleRangeMarkButtons);
                addRectButton((s16) (data_ov002_02258dec[0].x * 8), (s16) (data_ov002_02258dec[0].y * 8),
                              (s16) (data_ov002_02258dec[0].width * 8), (s16) (data_ov002_02258dec[0].height * 8), 0,
                              BATTLE_MARKS->buttons);
                addRectButton((s16) (data_ov002_02258dec[1].x * 8), (s16) (data_ov002_02258dec[1].y * 8),
                              (s16) (data_ov002_02258dec[1].width * 8), (s16) (data_ov002_02258dec[1].height * 8), 0,
                              BATTLE_MARKS->buttons);
                BATTLE_MARKS->state = 1;
                setButtonGroupCursor(BATTLE_MARKS->state, BATTLE_MARKS->buttons);
                drawWindowFrame20(BATTLE_MARKS->marks[1].window, 0, data_ov002_02258be4[3], 0, 0);
                redrawWindow(BATTLE_MARKS->marks[1].window);
                task->step              = 0x19;
                BATTLE_MARKS->selection = 0;
            }
            break;
        case 25:
            if (BATTLE_MARKS->selection != 0) {
                closeButtonGroup(BATTLE_MARKS->buttons);
                mark = &BATTLE_MARKS->marks[0];
                i    = 0;
                do {
                    mark->mode  = 2;
                    mark->timer = 0xA;
                    window      = (struct Window *) getWindow(mark->window);
                    revealTileMap(window->unk20, window->width, window->height, 0, 0x64);
                    redrawWindow(mark->window);
                    i++;
                    mark++;
                } while (i < 2);
                task->step = 0x1A;
            }
            break;
        case 26:
            if (tickRangeMarkWindows() != 0) {
                closeWindow(BATTLE_MARKS->marks[0].window);
                closeWindow(BATTLE_MARKS->marks[1].window);
                sel26_first = BATTLE_MARKS->selection;
                if (sel26_first == 1) {
                    result_init = 1;
                }
                if (sel26_first == 2) {
                    result_init = 2;
                }
                releaseAdjacentAbilitySprites();
                if (result_init == 1) {
                    for (i = 0; i < 3; i++) {
                        if (BATTLE_TARGET->unit == BATTLE->unitOrder[0][i]) {
                            k = (s8) i;
                            break;
                        }
                    }
                    for (j = 3; j < 6; j++) {
                        if (BATTLE_TARGET->target == BATTLE->unitOrder[0][j]) {
                            unitIdx_26                               = BATTLE->unitOrder[0][j];
                            BATTLE->unitOrder[0][j]                  = BATTLE->unitOrder[0][k];
                            BATTLE->unitOrder[0][k]                  = (s8) unitIdx_26;
                            maskValue_26                             = BATTLE->units[unitIdx_26].unk01;
                            BATTLE->units[unitIdx_26].unk01          = BATTLE->units[BATTLE_TARGET->unit].unk01;
                            BATTLE->units[BATTLE_TARGET->unit].unk01 = maskValue_26;
                            break;
                        }
                    }
                    task->step = 0x21;
                } else if (result_init == 2) {
                    activeUnit = BATTLE_TARGET->unit;
                    tempMask   = BATTLE->units[activeUnit].unk01;
                    for (i = 0; i < 5; i++) {
                        if (tempMask & (0x10 >> i)) {
                            sel26_late = (u8) i;
                            break;
                        }
                    }
                    tempMask = BATTLE->units[BATTLE_TARGET->target].unk01;
                    for (j_26 = 0; j_26 < 5; j_26++) {
                        if (tempMask & (0x10 >> j_26)) {
                            k = (u8) j_26;
                            break;
                        }
                    }
                    if (sel26_late != k) {
                        if ((u32) k < (u32) sel26_late) {
                            dx.part.whole = -4;
                        } else {
                            dx.part.whole = 4;
                        }
                        dx.part.frac = 0;
                        dy.value     = 0;
                        dx.part.whole *= -1;
                        found = data_ov002_02258c2c[k][0] - data_ov002_02258c2c[sel26_late][0];
                        if (found < 0) {
                            found = -found;
                        }
                        startUnitPanelMove(0, activeUnit, dx, dy, (u16) (found / 4), 0xC);
                        dx.part.whole *= -1;
                        found = data_ov002_02258c2c[k][0] - data_ov002_02258c2c[sel26_late][0];
                        if (found < 0) {
                            found = -found;
                        }
                        startUnitPanelMove(0, BATTLE_TARGET->target, dx, dy, (u16) (found / 4), 0xC);
                    }
                    task->step = 0x1B;
                }
            }
            break;
        case 27:
            if (isUnitPanelStill(BATTLE_TARGET->unit) == 1) {
                dy.value      = 0;
                dy.part.whole = -4;
                dx.value      = 0;
                startUnitPanelMove(0, BATTLE_TARGET->unit, dx, dy, 0x10, 0);
                dy.part.whole = 4;
                startUnitPanelMove(0, BATTLE_TARGET->target, dx, dy, 0x10, 0);
                task->step = 0x1C;
            }
            break;
        case 28:
            if (isUnitPanelStill(BATTLE_TARGET->unit) == 1) {
                clearRangeMarks();
                BATTLE_UI->timer = 1;
                task->step       = 0x1F;
            }
            break;
        case 29:
            BATTLE->unk45A4[1] = 2;
            BATTLE->unk45A4[2] = 1;
            dx.value           = 0;
            dx.part.whole      = 8;
            dy.value           = 0;
            ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(1, 0x24, dx, dy, 0xA, 0);
            if ((u32) BATTLE_EXTRA->unk5458 >= 4U) {
                ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(1, 0x25, dx, dy, 8, 2);
            }
            BATTLE_UI->timer = 0xB;
            releaseAdjacentAbilitySprites();
            task->step = 0x1E;
            break;
        case 30:
            oldCursor        = BATTLE_UI->timer;
            BATTLE_UI->timer = oldCursor - 1;
            if (oldCursor <= 0) {
                ((s32(*)(void)) disableBattleMainBlend)();
                dx.value      = 0;
                dx.part.whole = -8;
                dy.value      = 0;
                queueSlotSprite(3, 0x100, 0x18, 0xD, 0, 0x1E);
                showSlotSprite(0x1E);
                ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(0, 0x1E, dx, dy, 0xA, 0);
                queueSlotSprite(4, data_ov002_02258b08[0], data_ov002_02258b08[1], 0xD, 0, 0x1F);
                showSlotSprite(0x1F);
                ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(0, 0x1F, dx, dy, 6, 2);
                queueSlotSprite(0xA, data_ov002_02258b08[2], data_ov002_02258b08[3], 0xD, 0, 0x20);
                showSlotSprite(0x20);
                ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(0, 0x20, dx, dy, 8, 4);
                queueSlotSprite(6, data_ov002_02258b08[4], data_ov002_02258b08[5], 0xD, 0, 0x21);
                showSlotSprite(0x21);
                ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(0, 0x21, dx, dy, 6, 6);
                queueSlotSprite(7, data_ov002_02258b08[6], data_ov002_02258b08[7], 0xD, 0, 0x22);
                showSlotSprite(0x22);
                ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(0, 0x22, dx, dy, 6, 8);
                setMainBgPriorities(1, 2, 0, 3);
                setMainBattleChrsPriority(2);
                setupFirstBattlePanel(-0x88, 0xA0);
                dx.value      = 0;
                dx.part.whole = 8;
                dy.value      = 0;
                moveFirstBattlePanel(0, dx, dy, 0x11, 0);
                queueSlotSprite(0x163, -0x88, 0xC0, 0xF, 0, 0x1D);
                showSlotSprite(0x1D);
                ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(0, 0x1D, dx, dy, 0x11, 0);
                dy.value      = 0;
                dy.part.whole = -8;
                dx.value      = 0;
                ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(0, 0x26, dx, dy, 9, 0);
                BATTLE_UI->timer = 0x29;
                task->step       = 2;
            }
            break;
        case 31:
            if (BATTLE_UI->timer > 0) {
                BATTLE_UI->timer--;
            } else {
                BATTLE->unk45A4[1] = 2;
                BATTLE->unk45A4[2] = 2;
                dx.value           = 0;
                dx.part.whole      = -8;
                dy.value           = 0;
                queueSlotSprite(9, 0x100, 0x48, 0xD, 0, 0x24);
                showSlotSprite(0x24);
                ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(0, 0x24, dx, dy, 8, 0);
                queueSlotSprite(5, 0x100, 0x60, 0xD, 0, 0x25);
                showSlotSprite(0x25);
                ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(0, 0x25, dx, dy, 8, 2);
                setBattleMainBlend(2, 0x38, 0x10, 8);
                BATTLE_UI->timer = 9;
                task->step       = 0x20;
            }
            break;
        case 32:
            if (BATTLE_UI->timer > 0) {
                BATTLE_UI->timer--;
            } else {
                BATTLE->unk45A4[1] = 1;
                BATTLE->unk45A4[2] = 4;
                BATTLE->unk45A4[3] = 0;
                BATTLE_UI->timer   = 7;
                task->step         = 0xA;
            }
            break;
        case 33:
            BATTLE->unk45A4[1] = 2;
            BATTLE->unk45A4[2] = 3;
            dx.value           = 0;
            dx.part.whole      = 8;
            dy.value           = 0;
            ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(1, 0x23, dx, dy, 0xA, 0);
            ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(1, 0x24, dx, dy, 8, 2);
            clearBattlePanelSprites();
            initBattlePanelDisplay();
            clearRangeMarks();
            BATTLE_UI->timer = 0x10;
            task->step       = 0x29;
            break;
        case 34:
            oldCursor = BATTLE_UI->timer;
            if ((s32) oldCursor >= 0) {
                if (oldCursor != 0) {
                    BATTLE_UI->timer = oldCursor - 1;
                } else {
                    queueSlotSprite(0xC, data_ov002_02258a28[BATTLE_UI->listRow * 2],
                                    data_ov002_02258a2a[BATTLE_UI->listRow * 2], 0xF, 0, 0);
                    queueSlotSprite(0x121, 0, 0xFF, 0xF, 0, 0x26);
                    showSlotSprite(0x26);
                    queueSlotSprite(0x120, 0xC8, 0xFF, 0xF, 0, 0x27);
                    showSlotSprite(0x27);
                    dy.value      = 0;
                    dy.part.whole = -8;
                    dx.value      = 0;
                    ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(0, 0x26, dx, dy, 9, 0);
                    ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(0, 0x27, dx, dy, 9, 0);
                    setSlotSpritePriority(0x26, 1);
                    setSlotSpritePriority(0x27, 1);
                    BATTLE_UI->timer = 9;
                    task->step       = 0x23;
                }
            }
            break;
        case 35:
            oldCursor = BATTLE_UI->timer;
            if ((s32) oldCursor >= 0) {
                if (oldCursor == 0) {
                    setMainBgOffset(1, 0, 0);
                    setMainBgPriorities(2, 0, 1, 3);
                    clearMainBgRect(1, 0, 0, 0x40, 0x20, 0);
                    setTextFlags(0);
                    setTextUnkC8(0);
                    gfx       = (struct GfxSlot *) getMainCharGfxSlot(2);
                    list.unk0 = (void *) &BATTLE_EXTRA->texts[0];
                    list.unk4 = (void *) &BATTLE_EXTRA->ids[0];
                    list.unk8 = 1;
                    list.unk9 = 0x13;
                    list.unkA = 0x96;
                    list.unkC = *(u16 *) &gfx->file;
                    list.unkE = -1;
                    k         = BATTLE_EXTRA->unk546E;
                    if ((u32) k >= 3U) {
                        k = 3;
                    }
                    list.unk10 = (s16) k;
                    list.unk12 = (s16) BATTLE_EXTRA->unk546E;
                    list.unk14 = (void *) data_ov002_02258a7c;
                    list.unk18 = 0x80;
                    list.unk1C = (s16) BATTLE_UI->listPos;
                    list.unk20 = (void *) &BATTLE_WINDOWS(BATTLE)[24];
                    list.unk24 = 0xFF;
                    i          = 0;
                    do {
                        list.unk25[i] = 0;
                        i++;
                    } while (i < 8);
                    BATTLE_UI->textList = createTextList(&list);
                    showSlotSprite(0);
                    if ((u32) BATTLE_EXTRA->unk546E > 3U) {
                        queueSlotSprite(0xD, 0x58, 0x87, 0xF, 0, 0x28);
                        queueSlotSprite(0xE, 0x58, 0xBA, 0xF, 0, 0x29);
                    }
                    if (BATTLE_UI->listPos != 0) {
                        showSlotSprite(0x28);
                    } else {
                        hideSlotSprite(0x28);
                    }
                    k = (s8) (BATTLE_EXTRA->unk546E - 3);
                    if ((s32) k < 0) {
                        k = 0;
                    }
                    if ((s32) BATTLE_UI->listPos < (s32) k) {
                        showSlotSprite(0x29);
                    } else {
                        hideSlotSprite(0x29);
                    }
                    for (i = 0; i < 3; i++) {
                        unitIdx_35 = i + 0x2B;
                        queueSlotSprite(0x3D2, data_ov002_02258b94[i][0], data_ov002_02258b94[i][1], 3, 0, unitIdx_35);
                        if ((s32) (i + BATTLE_UI->listPos) < (s32) BATTLE_EXTRA->unk546D) {
                            showSlotSprite(unitIdx_35);
                        }
                    }
                    selected_35 = BATTLE_UI->selected;
                    count       = &BATTLE_COUNTS->counts[selected_35];
                    ((void (*)(u32, u8)) setItemRangeColors)(count->id, unit->unk01);
                    showMainItemQuantity(count->count);
                    clearBattlePanelSprites();
                    showSubItemDetail(count->id);
                }
                BATTLE_UI->timer--;
            } else {
                found_35 = 0;
                result   = 0;
                touched  = (u8) getTouchedRects(data_ov002_02258d34, 7);
                if (touched != 0xFF) {
                    if ((s32) touched < 4 && BATTLE_UI->cursor != touched) {
                        result = 2;
                        queueDelayedSound(0, 0);
                        dx.part.whole = 0x10;
                        dy.value      = 0;
                        ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(
                            0, BATTLE_UI->cursor + 0x1F, dx, dy, 1, 0);
                        dx.part.whole = -0x10;
                        ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(0, touched + 0x1F, dx, dy,
                                                                                                    1, 0);
                        BATTLE_UI->cursor   = touched;
                        BATTLE_UI->selected = 0;
                        BATTLE_UI->listPos  = 0;
                        BATTLE_UI->listRow  = 0;
                    }
                    BATTLE_UI->touchState = 1;
                }
                oldSelected = BATTLE_UI->selected;
                touched     = getTouchedRects(data_ov002_02258b7c, 6);
                touchY_35   = touched >> 8;
                if (touchY_35 != 0xFF) {
                    k = BATTLE_UI->listPos + touchY_35;
                    if (BATTLE_COUNTS->counts[k].id != 0xFFFF) {
                        BATTLE_UI->selected = (s8) k;
                        BATTLE_UI->listRow  = touchY_35;
                        result              = 1;
                    }
                    BATTLE_UI->touchState = 1;
                } else if ((u8) touched != 0xFF) {
                    k = BATTLE_UI->listPos + (u8) touched;
                    if (BATTLE_COUNTS->counts[k].id != 0xFFFF) {
                        BATTLE_UI->selected = (s8) k;
                        BATTLE_UI->listRow  = (s8) ((u32) touched & 0xFFU);
                    }
                    BATTLE_UI->touchState = 1;
                } else {
                    if ((u32) BATTLE_UI->listPos >= 1U && !(getPadPressed() & 0x201) && isSlotSpriteCreated(0x28) == 1 &&
                        isSpriteRepeatTapped(0x28) == 1) {
                        found_35 = 1;
                        BATTLE_UI->listPos--;
                        BATTLE_UI->selected--;
                    }
                    k = BATTLE_EXTRA->unk546E - 3;
                    if ((s32) BATTLE_UI->listPos < (s32) k) {
                        if (!(getPadPressed() & 0x201) && isSlotSpriteCreated(0x29) == 1 && isSpriteRepeatTapped(0x29) == 1) {
                            found_35 = 1;
                            BATTLE_UI->listPos++;
                            k = BATTLE_EXTRA->unk546E - 3;
                            if (k <= (s32) BATTLE_UI->listPos) {
                                BATTLE_UI->listPos = (u8) k;
                            }
                            BATTLE_UI->selected++;
                        }
                    }
                }
                if ((getPadPressed() & 0x201) != 0) {
                    if (found_35 == 0) {
                        result = 1;
                    }
                } else if (getPadPressed() & 2) {
                    result = 2;
                } else if (touchY_35 == 0xFF && (u8) touched == 0xFF) {
                    keyDir = 0;
                    if (getPadRepeat() & 0x40) {
                        keyDir = 0x40;
                        BATTLE_UI->selected--;
                    } else if (getPadRepeat() & 0x80) {
                        keyDir = 0x80;
                        BATTLE_UI->selected++;
                    }
                }
                if (result == 1) {
                    queueDelayedSound(1, 0);
                    selected_35 = BATTLE_UI->selected;
                    count       = &BATTLE_COUNTS->counts[selected_35];
                    record      = (u8 *) getConsumableItemData(count->id);
                    j__35       = 0;
                    do {
                        BATTLE_UI->masks[j__35] = 0;
                        j__35++;
                    } while (j__35 < 5);
                    if (count->id != 0x31) {
                        BATTLE_UI->masks[0] = (u8) (record[0x17] & 0x1F);
                        BATTLE_UI->kind     = 1;
                    } else {
                        BATTLE_UI->masks[0] = unit->unk01;
                        BATTLE_UI->kind     = 0;
                    }
                    BATTLE_UI->side      = 0;
                    task->step           = 4;
                    BATTLE_UI->maskCount = 1;
                    dx.value             = 0;
                    dx.part.whole        = 8;
                    dy.value             = 0;
                    ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(1, 0x1E, dx, dy, 0xA, 0);
                    ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(1, 0x1F, dx, dy, 6, 2);
                    ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(1, 0x20, dx, dy, 6, 4);
                    ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(1, 0x21, dx, dy, 8, 6);
                    ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(1, 0x22, dx, dy, 6, 8);
                    releaseSlotSprite(0);
                    dy.value      = 0;
                    dy.part.whole = 8;
                    dx.value      = 0;
                    ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(1, 0x26, dx, dy, 9, 0);
                    ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(1, 0x27, dx, dy, 9, 0);
                    if ((u32) BATTLE_EXTRA->unk546E > 3U) {
                        releaseSlotSprite(0x28);
                        releaseSlotSprite(0x29);
                    }
                    for (j__35 = 2; j__35 >= 0; j__35--) {
                        releaseSlotSprite(j__35 + 0x2B);
                    }
                    closeTextList(BATTLE_UI->textList);
                    clearMainBgRect(1, 0, 0, 0x20, 0x20, 0);
                    BATTLE_UI->timer = 9;
                } else if (result == 2) {
                    queueDelayedSound(3, 0);
                    releaseSlotSprite(0);
                    dy.value      = 0;
                    dy.part.whole = 8;
                    dx.value      = 0;
                    ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(1, 0x26, dx, dy, 9, 0);
                    ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(1, 0x27, dx, dy, 9, 0);
                    if ((u32) BATTLE_EXTRA->unk546E > 3U) {
                        releaseSlotSprite(0x28);
                        releaseSlotSprite(0x29);
                    }
                    for (j__35 = 2; j__35 >= 0; j__35--) {
                        releaseSlotSprite(j__35 + 0x2B);
                    }
                    closeTextList(BATTLE_UI->textList);
                    clearMainBgRect(1, 0, 0, 0x40, 0x20, 0);
                    clearSubInfoWindows();
                    clearMainInfoWindow();
                    initBattlePanelDisplay();
                    BATTLE_UI->timer = 9;
                    task->step       = 0x26;
                } else {
                    if (BATTLE_UI->selected != oldSelected) {
                        j__35 = 0;
                        off35 = 0;
                        for (; j__35 < 3; j__35++, off35 += 0x28) {
                            freeWindowImage((struct WindowImage *) ((u8 *) BATTLE_WINDOWS(BATTLE) + (off35 + 0x3C0)));
                        }
                        selected_35 = BATTLE_UI->selected;
                        if ((s32) selected_35 < 0 || (s32) BATTLE_EXTRA->unk546D <= (s32) selected_35) {
                            BATTLE_UI->selected = oldSelected;
                        }
                        if (BATTLE_UI->selected != oldSelected) {
                            queueDelayedSound(0, 0);
                            if (keyDir == 0x40) {
                                k = BATTLE_UI->listRow;
                                if (k == 0) {
                                    if ((u32) BATTLE_UI->listPos >= 1U) {
                                        BATTLE_UI->listPos--;
                                    }
                                } else if ((u32) k >= 1U) {
                                    BATTLE_UI->listRow--;
                                }
                            } else if (keyDir == 0x80) {
                                k = BATTLE_UI->listRow;
                                if ((u32) k >= 2U) {
                                    BATTLE_UI->listPos++;
                                    k = BATTLE_EXTRA->unk546E - 3;
                                    if (k <= (s32) BATTLE_UI->listPos) {
                                        BATTLE_UI->listPos = (u8) k;
                                    }
                                } else if ((u32) k < 2U) {
                                    BATTLE_UI->listRow++;
                                }
                            }
                            setSlotSpritePosition(0, data_ov002_02258a28[BATTLE_UI->listRow * 2],
                                                  data_ov002_02258a2a[BATTLE_UI->listRow * 2]);
                            BATTLE_UI->leftAnim = 0;
                            setTextListPos(BATTLE_UI->textList, BATTLE_UI->listPos);
                            redrawTextList(BATTLE_UI->textList);
                            if (BATTLE_UI->listPos != 0) {
                                showSlotSprite(0x28);
                            } else {
                                hideSlotSprite(0x28);
                            }
                            k = (s8) (BATTLE_EXTRA->unk546E - 3);
                            if ((s32) k < 0) {
                                k = 0;
                            }
                            if ((s32) BATTLE_UI->listPos < (s32) k) {
                                showSlotSprite(0x29);
                            } else {
                                hideSlotSprite(0x29);
                            }
                            for (j__35 = 0; j__35 < 3; j__35++) {
                                if ((s32) (j__35 + BATTLE_UI->listPos) < (s32) BATTLE_EXTRA->unk546D) {
                                    showSlotSprite(j__35 + 0x2B);
                                } else {
                                    hideSlotSprite(j__35 + 0x2B);
                                }
                            }
                            selected_35 = BATTLE_UI->selected;
                            count       = &BATTLE_COUNTS->counts[selected_35];
                            ((void (*)(u32, u8)) setItemRangeColors)(count->id, unit->unk01);
                            showMainItemQuantity(count->count);
                            showSubItemDetail(count->id);
                        }
                    }
                    showSlotSprite(0);
                }
                if (BATTLE_UI->leftAnim & 0x80) {
                    BATTLE_UI->leftAnim -= 1;
                    dx.value = -0x4000;
                    anim     = BATTLE_UI->leftAnim & ~0x80;
                    if (anim == 0) {
                        BATTLE_UI->leftAnim = anim;
                    }
                } else {
                    BATTLE_UI->leftAnim += 1;
                    dx.value = 0x4000;
                    anim     = BATTLE_UI->leftAnim;
                    if ((u32) anim > 0xFU) {
                        BATTLE_UI->leftAnim = anim | 0x80;
                    }
                }
                dy.value = 0;
                ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(0, 0, dx, dy, 1, 0);
                if (BATTLE_UI->rightAnim & 0x80) {
                    BATTLE_UI->rightAnim -= 1;
                    dy.value = 0x4000;
                    anim     = BATTLE_UI->rightAnim & ~0x80;
                    if (anim == 0) {
                        BATTLE_UI->rightAnim = anim;
                    }
                } else {
                    BATTLE_UI->rightAnim += 1;
                    dy.value = -0x4000;
                    anim     = BATTLE_UI->rightAnim;
                    if ((u32) anim > 0xFU) {
                        BATTLE_UI->rightAnim = anim | 0x80;
                    }
                }
                dx.value = 0;
                ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(0, 0x28, dx, dy, 1, 0);
                dy.value *= -1;
                ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(0, 0x29, dx, dy, 1, 0);
            }
            break;
        case 36:
            dx.value      = 0;
            dx.part.whole = 8;
            dy.value      = 0;
            ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(1, 0x23, dx, dy, 8, 0);
            ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(1, 0x24, dx, dy, 0xA, 2);
            BATTLE_SCROLL->unk4562 = 0;
            BATTLE_SCROLL->unk4572 = 0;
            setMainBattleChrsPriority(2);
            clearRangeMarks();
            BATTLE->unk45A4[1] = 2;
            BATTLE->unk45A4[2] = 0;
            BATTLE->unk45A4[3] = 8;
            refreshRangeMarks(0, task->turn);
            ((s32(*)(void)) disableBattleMainBlend)();
            BATTLE_UI->kind  = 2;
            BATTLE_UI->timer = 0xD;
            task->step       = 0x25;
            break;
        case 37:
            if (BATTLE_UI->timer > 0) {
                BATTLE_UI->timer--;
            } else {
                dx.value      = 0;
                dx.part.whole = -8;
                dy.value      = 0;
                queueSlotSprite(3, 0x100, 0x18, 0xD, 0, 0x1E);
                showSlotSprite(0x1E);
                ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(0, 0x1E, dx, dy, 0xA, 0xA);
                queueSlotSprite(4, data_ov002_02258b08[0], data_ov002_02258b08[1], 0xD, 0, 0x1F);
                showSlotSprite(0x1F);
                ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(0, 0x1F, dx, dy, 6, 0xC);
                queueSlotSprite(0xA, data_ov002_02258b08[2], data_ov002_02258b08[3], 0xD, 0, 0x20);
                showSlotSprite(0x20);
                ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(0, 0x20, dx, dy, 6, 0xE);
                queueSlotSprite(6, data_ov002_02258b08[4], data_ov002_02258b08[5], 0xD, 0, 0x21);
                showSlotSprite(0x21);
                ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(0, 0x21, dx, dy, 8, 0x10);
                queueSlotSprite(7, data_ov002_02258b08[6], data_ov002_02258b08[7], 0xD, 0, 0x22);
                showSlotSprite(0x22);
                ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(0, 0x22, dx, dy, 6, 0x12);
                queueSlotSprite(0xC, data_ov002_02258a28[BATTLE_UI->listRow * 2], data_ov002_02258a2a[BATTLE_UI->listRow * 2],
                                0xF, 0, 0);
                BATTLE_UI->rightAnim = 0;
                BATTLE_UI->leftAnim  = BATTLE_UI->rightAnim;
                queueSlotSprite(0x121, 0, 0xFF, 0xF, 0, 0x26);
                showSlotSprite(0x26);
                queueSlotSprite(0x120, 0xC8, 0xFF, 0xF, 0, 0x27);
                showSlotSprite(0x27);
                dy.value      = 0;
                dy.part.whole = -8;
                dx.value      = 0;
                ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(0, 0x26, dx, dy, 9, 8);
                ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(0, 0x27, dx, dy, 9, 8);
                setSlotSpritePriority(0x26, 1);
                setSlotSpritePriority(0x27, 1);
                BATTLE_UI->timer = 0x13;
                task->step       = 0x23;
            }
            break;
        case 38:
            oldCursor = BATTLE_UI->timer;
            if ((s32) oldCursor >= 0) {
                if (oldCursor != 0) {
                    BATTLE_UI->timer = oldCursor - 1;
                } else {
                    setupFirstBattlePanel(-0x88, 0xA0);
                    dx.value      = 0;
                    dx.part.whole = 8;
                    dy.value      = 0;
                    moveFirstBattlePanel(0, dx, dy, 0x11, 0);
                    queueSlotSprite(0x163, -0x88, 0xC0, 0xF, 0, 0x1D);
                    showSlotSprite(0x1D);
                    ((s32(*)(s32, s32, union Fixed16, union Fixed16, u16, u16)) moveSlotSprite)(0, 0x1D, dx, dy, 0x11, 0);
                    BATTLE_UI->timer = 0x11;
                    task->step       = 6;
                }
            }
            break;
        case 39:
            oldCursor = BATTLE_UI->timer;
            if ((s32) oldCursor > 0) {
                BATTLE_UI->timer = oldCursor - 1;
            } else {
                task->step = 0x29;
            }
            break;
        case 40:
            if (BATTLE_UI->paletteTimer != 0) {
                BATTLE_UI->paletteTimer--;
                if (BATTLE_UI->paletteTimer % 3 == 0) {
                    BATTLE_UI->unk6360++;
                    setSlotSpritePalette(BATTLE_UI->spriteHandle, 0xE, 0);
                    if (BATTLE_UI->unk6360 & 1) {
                        shiftMainPalette(0x9E0, 0x10, 0xF);
                    } else {
                        shiftMainPalette(0x9E0, 0x10, 0);
                    }
                    markMainPalettesDirty();
                }
                if (BATTLE_UI->paletteTimer == 0) {
                    setSlotSpritePalette(BATTLE_UI->spriteHandle, 0xD, 0);
                    task->step = task->unk1E[1];
                }
            }
            break;
        case 41:
            BATTLE_UI->timer--;
            if (BATTLE_UI->timer <= 0) {
                if ((u32) BATTLE_EXTRA->unk5458 >= 4U) {
                    releaseGfxSlot(0);
                }
                selected_41 = BATTLE_UI->cursor;
                action      = (struct ActionResult *) &BATTLE->unk3DF0Unit;
                switch (selected_41) {
                    case 0:
                    case 2:
                        action->unit = BATTLE->turns[task->turn].unit;
                        changed      = getHighStageSpecialAction(BATTLE, BATTLE->turns[task->turn].unit);
                        if (changed == 0xFFFE) {
                            action->unit   = BATTLE->turns[task->turn].unit;
                            action->action = (u16) changed;
                        } else {
                            result = getLowUnkBAAction(BATTLE, BATTLE->turns[task->turn].unit);
                            if (result == 0) {
                                if (BATTLE_UI->cursor == 0) {
                                    action->action = (s16) BATTLE_SKILLS(stats)->skills[BATTLE_UI->selected].id;
                                } else {
                                    action->action = (s16) (BATTLE_COUNTS->counts[BATTLE_UI->selected].id | 0x8000);
                                }
                                for (k = 0; k < 5; k++) {
                                    action->masks[k] = BATTLE_UI->masks[k];
                                    if (action->masks[k] != 0 && BATTLE_UI->side == 0) {
                                        action->masks[k] |= 0x40;
                                    }
                                }
                            } else {
                                action->unit   = BATTLE->turns[task->turn].unit;
                                action->action = (u16) result;
                            }
                        }
                        clearSubInfoWindows();
                        break;
                    case 3:
                        action->unit   = BATTLE->turns[task->turn].unit;
                        action->action = -1;
                        break;
                }
                for (k = 0x1E; k <= 0x24; k++) {
                    releaseSlotSprite(k);
                }
                BATTLE_SCROLL->unk4572 = 0;
                BATTLE_UI->kind        = 2;
                if (BATTLE_UI->cursor != 1) {
                    if (isLocalBattle()) {
                        task->phase = 0xB;
                    } else {
                        found = 0;
                        for (i = 0; i < 3; i++) {
                            selected_41 = BATTLE->unitOrder[0][i];
                            if (selected_41 != -1) {
                                found |= BATTLE->units[selected_41].unk01;
                            }
                        }
                        if (found != BATTLE_UI->unk6362) {
                            action->effect = (s8) (~BATTLE_UI->unk6362 & found);
                        }
                        task->unk2A = 2;
                        task->phase = 6;
                    }
                } else {
                    task->phase = 0xF;
                    task->step  = 0;
                    setMainBgPriorities(1, 2, 0, 3);
                    setMainBattleChrsPriority(2);
                }
                initBattlePanelDisplay();
            }
            break;
    }
    if ((u32) (u8) (task->step + 0xFC) <= 1U) {
        refreshRangeMarks(BATTLE_UI->masks[BATTLE_UI->maskIndex], task->turn);
    }
    anim = BATTLE_UI->touchState;
    if (anim == 1) {
        disableTouchScroll();
        BATTLE_UI->touchState = 2;
        return;
    }
    if (anim == 2) {
        enableTouchScroll();
        BATTLE_UI->touchState = 0;
        return;
    }
}

#undef BATTLE_WINDOWS
#define BATTLE_WINDOWS(battle) (((struct BattleTextWindows *) (battle))->windows)
#undef BATTLE_UI
#undef BATTLE_EXTRA
#undef BATTLE_COUNTS
#undef BATTLE_SCROLL
#undef BATTLE_LIST_IMAGES
#undef BATTLE_MARKS
#undef BATTLE_TARGET
#undef BATTLE_SKILLS

/* Colors the five marks of a skill's range: a zone it reaches orange, or blue
 * for a fixed range, and the others grey. */
void setSkillRangeColors(u32 id) {
    struct SkillData *skill;
    s32 i;
    struct BattleBg *copy;
    struct BattleBg *bg;
    u8 lit;

    skill = getSkillData(id);
    copy  = &BATTLE->unk1750;
    bg    = &BATTLE->unk196C;
    lit   = skill->range.bytes[3] & 0x1F;
    for (i = 0; i < 5; i++) {
        if (lit & (0x10 >> i)) {
            if (skill->range.flags >> 31 == 0) {
                copy->colors[i][0] = bg->colors[i][0] = 0x31F;
                copy->colors[i][1] = bg->colors[i][1] = 0x115F;
            } else {
                copy->colors[i][0] = bg->colors[i][0] = 0x7F46;
                copy->colors[i][1] = bg->colors[i][1] = 0x7D00;
            }
        } else {
            copy->colors[i][0] = bg->colors[i][0] = 0x1CE7;
            copy->colors[i][1] = bg->colors[i][1] = 0x4E73;
        }
    }
}

/* Shows a skill's MP cost and secondary value in the battle's two lower
 * windows and sets up their sprites and palette. */
void showMainSkillCost(u16 skillId) {
    s32 i;
    struct TextWindow *window;
    struct SkillData *skill;
    u32 addr;
    struct BattleBg *bg;
    struct ScreenCopy copy;
    u16 text[10];
    u16 palette[16];

    clearMainBgRect(1, 0x1A, 0x10, 5, 6, 0);
    for (i = 0x16; i <= 0x17; i++) {
        freeWindowImage(&BATTLE_WINDOWS(BATTLE)[i]);
    }
    skill = getSkillData(skillId);
    loadTextBank(7);
    queueSlotSprite(0x149, 0xCA, 0xB1, 3, 0, 0x2B);
    showSlotSprite(0x2B);
    window = &BATTLE_WINDOWS(BATTLE)[0x16];
    copyWindowLayout(&data_ov002_02258f44, window);
    initTextCanvas(window);
    formatNumber(skill->mpCost, 3, text, 0);
    printTextToCanvas(window, text, 0, 0x270F);
    drawWindowImage(data_ov002_02258f44.x, data_ov002_02258f44.y, window);
    queueSlotSprite(0x164, 0xCA, 0xA0, 3, 0, 0x2C);
    showSlotSprite(0x2C);
    window = &BATTLE_WINDOWS(BATTLE)[0x17];
    addr   = (u32) &data_ov002_02258f70;
    copyWindowLayout((struct WindowLayout *) addr, window);
    initTextCanvas(window);
    if (skill->unk06[0] == 1) {
        formatNumber(((s16 *) skill->unk06)[1], 3, text, 0);
        printTextToCanvas(window, text, 0, 0x270F);
    } else {
        printTextToCanvas(window, getTextBankText(0x38), 0, 0x270F);
    }
    drawWindowImage(((struct WindowLayout *) addr)->x, ((struct WindowLayout *) addr)->y, window);
    bg                                           = &BATTLE->unk1750;
    *(struct Bytes12 *) (s32) (u8 *) palette     = *(struct Bytes12 *) bg->gfx.palette->pRawData;
    *(struct Bytes20 *) (s32) (u8 *) &palette[6] = *(struct Bytes20 *) &bg->colors[0];
    loadMainPalette(0xF0, 0x10, (s32) palette);
    copy.bg        = 1;
    copy.unk2      = bg->unk218;
    copy.unk4      = 0xF;
    copy.x         = 0x1A;
    copy.y         = 0x10;
    copy.srcX      = 0;
    copy.srcY      = 0;
    copy.width     = 4;
    copy.height    = 2;
    copy.src       = bg->gfx.screen->data;
    copy.srcWidth  = (u32) bg->gfx.screen->width >> 3;
    copy.srcHeight = (u32) bg->gfx.screen->height >> 3;
    copyMainBgScreenAndFlush((u8 *) &copy);
}

/* The same for an item of getConsumableItemData's table, the 50 of item_dik_hlp.sdb,
 * whose range is laid out as a skill's but four bytes further. The table's
 * records are not typed yet. */
void setItemRangeColors(u32 id) {
    struct BattleBg *copy;
    struct BattleBg *bg;
    u8 *record;
    s32 i;
    u8 lit;

    copy   = &BATTLE->unk1750;
    bg     = &BATTLE->unk196C;
    record = (u8 *) getConsumableItemData(id);
    lit    = record[0x17] & 0x1F;
    for (i = 0; i < 5; i++) {
        if (lit & (0x10 >> i)) {
            if (*(u32 *) &record[0x14] >> 31 == 0) {
                copy->colors[i][0] = bg->colors[i][0] = 0x31F;
                copy->colors[i][1] = bg->colors[i][1] = 0x115F;
            } else {
                copy->colors[i][0] = bg->colors[i][0] = 0x7F46;
                copy->colors[i][1] = bg->colors[i][1] = 0x7D00;
            }
        } else {
            copy->colors[i][0] = bg->colors[i][0] = 0x1CE7;
            copy->colors[i][1] = bg->colors[i][1] = 0x4E73;
        }
    }
}

/* Shows the battle's item quantity in the lower window and sets up its
 * sprite and palette. */
void showMainItemQuantity(u8 value) {
    s32 i;
    struct TextWindow *window;
    u32 addr;
    struct BattleBg *bg;
    struct ScreenCopy copy;
    u16 text[10];
    u16 palette[16];

    clearMainBgRect(1, 0x1B, 0x10, 4, 6, 0);
    for (i = 0x16; i <= 0x17; i++) {
        freeWindowImage(&BATTLE_WINDOWS(BATTLE)[i]);
    }
    loadTextBank(7);
    window = &BATTLE_WINDOWS(BATTLE)[0x16];
    copyWindowLayout(&data_ov002_02258f9c, window);
    initTextCanvas(window);
    printTextToCanvas(window, getTextBankText(0x37), 0, 0x270F);
    drawWindowImage(data_ov002_02258f9c.x, data_ov002_02258f9c.y, window);
    window = &BATTLE_WINDOWS(BATTLE)[0x17];
    addr   = (u32) &data_ov002_02258fc8;
    copyWindowLayout((struct WindowLayout *) addr, window);
    initTextCanvas(window);
    text[0] = 0x81;
    formatNumber(value, 2, &text[1], 0);
    printTextToCanvas(window, text, 0, 0x270F);
    drawWindowImage(((struct WindowLayout *) addr)->x, ((struct WindowLayout *) addr)->y, window);
    bg                                           = &BATTLE->unk1750;
    *(struct Bytes12 *) (s32) (u8 *) palette     = *(struct Bytes12 *) bg->gfx.palette->pRawData;
    *(struct Bytes20 *) (s32) (u8 *) &palette[6] = *(struct Bytes20 *) &bg->colors[0];
    loadMainPalette(0xF0, 0x10, (s32) palette);
    copy.bg        = 1;
    copy.unk2      = bg->unk218;
    copy.unk4      = 0xF;
    copy.x         = 0x1A;
    copy.y         = 0x10;
    copy.srcX      = 0;
    copy.srcY      = 0;
    copy.width     = 4;
    copy.height    = 2;
    copy.src       = bg->gfx.screen->data;
    copy.srcWidth  = (u32) bg->gfx.screen->width >> 3;
    copy.srcHeight = (u32) bg->gfx.screen->height >> 3;
    copyMainBgScreenAndFlush((u8 *) &copy);
}

/* Clears four by two tiles of the main screen's background 1 and releases the
 * sprites 0x2B and 0x2C. */
void clearMainInfoWindow(void) {
    clearMainBgRect(1, 0x1B, 0x15, 4, 2, 0);
    releaseSlotSprite(0x2B);
    releaseSlotSprite(0x2C);
}

/* Shows a skill's MP cost, secondary value and help in the lower windows and
 * sets up their sprites and palette. */
void showSubSkillDetail(u16 skillId) {
    s32 i;
    struct TextWindow *window;
    struct SkillData *skill;
    u32 addr;
    struct BattleBg *bg;
    struct ScreenCopy copy;
    u16 text[10];
    u16 palette[16];

    clearSubBgRect(3, 0xF, 2, 0x11, 0xC, 0);
    setTextFlags(0);
    for (i = 0x9B; i <= 0xA6; i++) {
        hideSlotSprite(i);
    }
    for (i = 1; i <= 0x15; i++) {
        freeWindowImage(&BATTLE->windows[i]);
    }
    skill  = getSkillData(skillId);
    window = &BATTLE->windows[1];
    copyWindowLayout(&data_ov002_02259c58, window);
    initTextCanvas(window);
    printTextToCanvas(window, getSkillName((s16) skillId), 0, 0x270F);
    drawWindowImage(data_ov002_02259c58.x, data_ov002_02259c58.y, window);
    loadTextBank(7);
    showSlotSprite(0x9B);
    showSlotSprite(0x9C);
    window = &BATTLE->windows[2];
    addr   = (u32) &data_ov002_02259c84;
    copyWindowLayout((struct WindowLayout *) addr, window);
    initTextCanvas(window);
    formatNumber(skill->mpCost, 3, text, 0);
    printTextToCanvas(window, text, 0, 0x270F);
    drawWindowImage(((struct WindowLayout *) addr)->x, ((struct WindowLayout *) addr)->y, window);
    showSlotSprite(0x9D);
    window = &BATTLE->windows[3];
    addr   = (u32) &data_ov002_02259cb0;
    copyWindowLayout((struct WindowLayout *) addr, window);
    initTextCanvas(window);
    if (skill->unk06[0] == 1) {
        formatNumber(((s16 *) skill->unk06)[1], 3, text, 0);
        printTextToCanvas(window, text, 0, 0x270F);
    } else {
        printTextToCanvas(window, getTextBankText(0x38), 0, 0x270F);
    }
    drawWindowImage(((struct WindowLayout *) addr)->x, ((struct WindowLayout *) addr)->y, window);
    showSlotSprite(0x9E);
    showSlotSprite(skill->unk04 + 0x9F);
    window = &BATTLE->windows[5];
    addr   = (u32) &data_ov002_02259d08;
    copyWindowLayout((struct WindowLayout *) addr, window);
    initTextCanvas(window);
    printTextToCanvas(window, getSkillHelp((s16) skillId), 0, 0x270F);
    drawWindowImage(((struct WindowLayout *) addr)->x, ((struct WindowLayout *) addr)->y, window);
    bg                                           = &BATTLE->unk196C;
    bg->unk218                                   = loadSubBgChars(3, -1, BATTLE->unk1750.gfx.chars);
    *(struct Bytes12 *) (s32) (u8 *) palette     = *(struct Bytes12 *) BATTLE->unk1750.gfx.palette->pRawData;
    *(struct Bytes20 *) (s32) (u8 *) &palette[6] = *(struct Bytes20 *) &bg->colors[0];
    loadSubPalette(0xF0, 0x10, (s32) palette);
    copy.bg        = 3;
    copy.unk2      = bg->unk218;
    copy.unk4      = 0xF;
    copy.x         = 0x13;
    copy.y         = 4;
    copy.srcX      = 0;
    copy.srcY      = 0;
    copy.width     = 4;
    copy.height    = 2;
    copy.src       = BATTLE->unk1750.gfx.screen->data;
    copy.srcWidth  = (u32) BATTLE->unk1750.gfx.screen->width >> 3;
    copy.srcHeight = (u32) BATTLE->unk1750.gfx.screen->height >> 3;
    copySubBgScreenAndFlush((u8 *) &copy);
}

/* Shows an item's description in the battle's lower window and sets up its
 * sprite and palette. */
void showSubItemDetail(u16 item) {
    s32 i;
    u32 addr;
    struct TextWindow *window;
    struct BattleBg *bg;
    struct ScreenCopy copy;
    u16 palette[16];

    clearSubBgRect(3, 0xF, 2, 0x11, 0xC, 0);
    for (i = 0x9B; i <= 0xA7; i++) {
        hideSlotSprite(i);
    }
    for (i = 1; i <= 0x15; i++) {
        freeWindowImage(&BATTLE->windows[i]);
    }
    showSlotSprite(0xA7);
    window = &BATTLE->windows[1];
    copyWindowLayout(&data_ov002_02258ff4, window);
    initTextCanvas(window);
    printTextToCanvas(window, getItemName((s16) item), 0, 0x270F);
    drawWindowImage(data_ov002_02258ff4.x, data_ov002_02258ff4.y, window);
    showSlotSprite(0x9B);
    window = &BATTLE->windows[2];
    addr   = (u32) &data_ov002_02259020;
    copyWindowLayout((struct WindowLayout *) addr, window);
    initTextCanvas(window);
    printTextToCanvas(window, getItemHelp((s16) item), 0, 0x270F);
    drawWindowImage(((struct WindowLayout *) addr)->x, ((struct WindowLayout *) addr)->y, window);
    bg                                           = &BATTLE->unk196C;
    bg->unk218                                   = loadSubBgChars(3, -1, BATTLE->unk1750.gfx.chars);
    *(struct Bytes12 *) (s32) (u8 *) palette     = *(struct Bytes12 *) BATTLE->unk1750.gfx.palette->pRawData;
    *(struct Bytes20 *) (s32) (u8 *) &palette[6] = *(struct Bytes20 *) &bg->colors[0];
    loadSubPalette(0xF0, 0x10, (s32) palette);
    copy.bg        = 3;
    copy.unk2      = bg->unk218;
    copy.unk4      = 0xF;
    copy.x         = 0x13;
    copy.y         = 4;
    copy.srcX      = 0;
    copy.srcY      = 0;
    copy.width     = 4;
    copy.height    = 2;
    copy.src       = BATTLE->unk1750.gfx.screen->data;
    copy.srcWidth  = (u32) BATTLE->unk1750.gfx.screen->width >> 3;
    copy.srcHeight = (u32) BATTLE->unk1750.gfx.screen->height >> 3;
    copySubBgScreenAndFlush((u8 *) &copy);
}

/* Clears a part of the sub screen's background 3, hides the sprites 0x9B to
 * 0xA7, closes the text windows after the first and frees background 3's
 * characters. */
void clearSubInfoWindows(void) {
    s32 i;

    clearSubBgRect(3, 0xF, 2, 0x11, 0xC, 0);
    for (i = 0x9B; i <= 0xA7; i++) {
        hideSlotSprite(i);
    }
    for (i = 1; i <= 21; i++) {
        freeWindowImage(&BATTLE->windows[i]);
    }
    popSubVramToMark(3, BATTLE->unk196C.unk218);
}

/* Places the adjacent-ability effect sprites around the unit's panel. */
void placeAdjacentAbilitySprites(s8 unit) {
    s32 group;
    s32 i;
    u8 count;
    s16 y;
    s32 base;
    s32 handle;
    struct SpriteSlot *slot;
    u8 effect;

    slot = findSpriteSlot(getUnitPanelPalette(unit));
    for (group = 0; group < 2; group++) {
        if (group == 0) {
            base = 0x2B;
            y    = slot->y.part.whole - 0x30;
        } else {
            base = 0x2D;
            y    = slot->y.part.whole + 0x10;
        }
        count = 0;
        for (i = 0; i < 5; i++) {
            /* match depends on indexing the adjacent-ability bytes as
             * [group][i * sizeof(struct BattleAdjacentAbility)]. */
            effect = ((u8(*)[2]) BATTLE->adjacentAbilities)[group][i * sizeof(struct BattleAdjacentAbility)];
            if (effect != 0) {
                handle = base + count;
                queueSlotSprite(data_ov002_022589fc[effect - 1], (i + group) * 0x30 + 8, y, 3, 0, handle);
                setSlotSpriteAnimation(handle, group);
                showSlotSprite(handle);
                count++;
            }
        }
    }
}

/* Releases the sprites 0x2B to 0x2E that are in use. */
void releaseAdjacentAbilitySprites(void) {
    s32 sprite;

    for (sprite = 0x2E; sprite >= 0x2B; sprite--) {
        if (findSpriteSlot(sprite) != NULL) {
            releaseSlotSprite(sprite);
        }
    }
}

/* Draws the range marks of the action's units and slots on the main screen.
 * match depends on the Pair view: the original copies the three palette
 * halfwords as one pair and one halfword. */
void drawRangeMarks(u8 units, u8 slots) {
    struct ScreenCopy copy;
    u16 palette[16];
    u16 *pal;
    u16 *src;
    s32 colors;
    s32 i;
    struct BattleBg *bg;
    s32 x;
    s32 y;
    s32 j;

    bg = &BATTLE->unk0AA8;
    clearMainBgRect(0, 0, 0, 0x20, 0x18, 0);
    bg->unk218 = loadMainBgChars(0, -1, bg->gfx.chars);
    colors     = getPaletteSize((s32) bg->gfx.paletteFile, bg->gfx.palette) >> 1;
    memcpy(palette, bg->gfx.palette->pRawData, 0x20);
    if (BATTLE->unk6356[0] == 0) {
        pal                  = &palette[1];
        src                  = (u16 *) &data_ov002_022589e4;
        *(struct Pair *) pal = *(struct Pair *) src;
        pal[2]               = src[2];
    }
    loadMainPalette(0xF0, (u16) colors, (s32) palette);
    if (units != 0) {
        for (i = 0, x = 1; i < 5; i++, x += 6) {
            if (units & (0x10 >> i)) {
                copy.bg        = 0;
                copy.unk2      = bg->unk218;
                copy.unk4      = 0xF;
                copy.x         = x;
                copy.y         = 0x10;
                copy.srcX      = 0;
                copy.srcY      = 0;
                copy.width     = 6;
                copy.height    = 8;
                copy.src       = bg->gfx.screen->data;
                copy.srcWidth  = (u32) bg->gfx.screen->width >> 3;
                copy.srcHeight = (u32) bg->gfx.screen->height >> 3;
                copyMainBgScreenAndFlush((u8 *) &copy);
            }
        }
    }
    if (slots != 0) {
        for (j = 0, y = 1; j < 5; j++, y += 6) {
            if (slots & (0x10 >> j)) {
                copy.bg        = 0;
                copy.unk2      = bg->unk218;
                copy.unk4      = 0xF;
                copy.x         = y;
                copy.y         = 8;
                copy.srcX      = 0;
                copy.srcY      = 0;
                copy.width     = 6;
                copy.height    = 8;
                copy.src       = bg->gfx.screen->data;
                copy.srcWidth  = (u32) bg->gfx.screen->width >> 3;
                copy.srcHeight = (u32) bg->gfx.screen->height >> 3;
                copyMainBgScreenAndFlush((u8 *) &copy);
            }
        }
    }
    setMainBgOffset(0, 0, 0);
}

/* Clears the main screen's background 0 and frees its characters. */
void clearRangeMarks(void) {
    struct BattleBg *bg = &BATTLE->unk0AA8;

    clearMainBgRect(0, 0, 0, 0x20, 0x18, 0);
    popMainVramToMark(0, bg->unk218);
}

/* Refreshes the unit panels' range marks and fades the sub screen's range
 * palette. */
void refreshRangeMarks(u32 units, s32 turn) {
    s32 i;
    struct BattleBg *bg;
    u16 color;
    u16 r;
    u16 g;
    u16 b;
    s32 modes;
    s32 found;
    struct BattleUnit *unit;
    s32 j;

    bg = &BATTLE->unk088C;
    if (BATTLE->unk6355 != 0) {
        memcpy(bg->colors, bg->gfx.palette->pRawData, 0x20);
        for (i = 0; i < 5; i++) {
            if (units & (0x10 >> i)) {
                color = (&bg->colors[3])[i][0];
                r     = color & PALETTE_R_MASK;
                g     = (color & PALETTE_G_MASK) >> 5;
                b     = (color & PALETTE_B_MASK) >> 10;
                if (BATTLE->unk6356[0] != 0) {
                    r = BATTLE->unk6356[0x14] & ~0x80;
                } else {
                    b = BATTLE->unk6356[0x14] & ~0x80;
                }
                (&bg->colors[3])[i][0] = (b << 10) | (g << 5) | r;
            }
        }
        loadMainPalette(0xF0, 0x10, (s32) bg->colors);
    }
    if (BATTLE->unk4F08[0x551] == 1 && BATTLE->turns[turn].unit <= LAST_ALLY_UNIT && BATTLE->unk6355 == 1) {
        modes = 0;
        found = 0;
        unit  = &BATTLE->units[FIRST_ENEMY_UNIT];
        for (j = FIRST_ENEMY_UNIT; j <= LAST_ENEMY_UNIT; j++, unit++) {
            if (unit->unk00 != -1) {
                modes |= unit->unk01;
                if (unit->unk01 & units) {
                    found = 1;
                }
            }
        }
        if (found == 1) {
            units = modes;
        }
    }
    for (i = 0; i < 5; i++) {
        unit = &BATTLE->units[getUnitPanelUnit(i)];
        if ((BATTLE->unk6355 == 0 && unit->unk00 >= FIRST_ENEMY_UNIT) ||
            (BATTLE->unk6355 == 1 && unit->unk00 <= LAST_ALLY_UNIT)) {
            setBattlePanelPalette(i, 7, 0);
        } else if (unit->unk00 != -1) {
            if (unit->unk01 & units) {
                setBattlePanelPalette(i, 8, 0);
                shiftSubPalette(0x980, 0x10, (s16) (0xE - ((BATTLE->unk6356[0x14] & ~0x80) / 2)));
                markSubPalettesDirty();
            } else {
                setBattlePanelPalette(i, 7, 0);
            }
        }
    }
    if (BATTLE->unk6356[0x14] & 0x80) {
        BATTLE->unk6356[0x14] -= 2;
        if ((BATTLE->unk6356[0x14] & ~0x80) == 0) {
            BATTLE->unk6356[0x14] &= ~0x80;
        }
        return;
    }
    BATTLE->unk6356[0x14] += 2;
    if (BATTLE->unk6356[0x14] >= 0x20) {
        BATTLE->unk6356[0x14] = 0x9C;
    }
}

/* Advances the two range-mark windows and returns whether both have ended. */
s32 tickRangeMarkWindows(void) {
    s32 i;
    s16 value;
    struct MarkWindow *mark;
    struct Window *window;
    struct GfxSlot *gfx;
    struct GfxSlotFrame *frame;

    mark = (struct MarkWindow *) (BATTLE->unk675C + 4);
    for (i = 0; i < 2; i++) {
        window = getWindow(mark->window);
        gfx    = getGfxSlot(window->gfxSlot);
        frame  = gfx->unk28;
        if (frame == NULL) {
            mark++;
            continue;
        }
        copyBgTilesRectFromParams(window->unk2A, window->unk2C, window->width, window->height, 0x20, frame->data,
                                  window->unk20, 0, (u16) ((s16) gfx->unk6 | (gfx->palette << 12)));
        mark->timer--;
        if (mark->mode == 1) {
            value = (0xA - mark->timer) * 0xA;
        } else if (mark->mode == 2) {
            value = mark->timer * 0xA;
        }
        revealTileMap(window->unk20, window->width, window->height, 0, value);
        redrawWindow(mark->window);
        if (mark->timer == 0) {
            mark->mode = 0;
        }
        mark++;
    }
    mark = (struct MarkWindow *) (BATTLE->unk675C + 4);
    for (i = 0; i < 2; i++) {
        if (mark->mode != 0) {
            return 0;
        }
    }
    return 1;
}

/* Handles the range-mark control's state, redrawing its two windows. match
 * depends on the raw unk675C bytes: the fields are not typed yet, and the
 * original accesses them as bytes and one word. */
void handleRangeMarkButtons(s32 state) {
    switch (state) {
        case 0:
            if (state != BATTLE->unk675C[0xB]) {
                drawWindowFrame20(BATTLE->unk675C[4], 0, data_ov002_02258be4[1], 0, 0);
                drawWindowFrame20(BATTLE->unk675C[7], 0, data_ov002_02258be4[2], 0, 0);
                redrawWindow(BATTLE->unk675C[4]);
                redrawWindow(BATTLE->unk675C[7]);
                BATTLE->unk675C[0xB] = state;
            }
            break;
        case 1:
            if (state != BATTLE->unk675C[0xB]) {
                drawWindowFrame20(BATTLE->unk675C[4], 0, data_ov002_02258be4[0], 0, 0);
                drawWindowFrame20(BATTLE->unk675C[7], 0, data_ov002_02258be4[3], 0, 0);
                redrawWindow(BATTLE->unk675C[4]);
                redrawWindow(BATTLE->unk675C[7]);
                BATTLE->unk675C[0xB] = state;
            }
            break;
    }
    if (getPadPressed() & PAD_BUTTON_B) {
        BATTLE->unk675C[0xA] = 2;
    }
    if (!(getPadPressed() & (PAD_BUTTON_A | 0x200)) && takeButtonGroupTap(*(s32 *) BATTLE->unk675C) == 0) {
        return;
    }
    if (BATTLE->unk675C[0xB] == 0) {
        BATTLE->unk675C[0xA] = 1;
    } else {
        BATTLE->unk675C[0xA] = 2;
    }
}

/* Moves the shown enemy numbers with their enemies; one shown from the next
 * frame is shown from now on. */
void updateEnemyUnitNumbers(void) {
    s32 i;
    struct UnitNumber *number;

    number = BATTLE->unitNumbers;
    for (i = 6; i <= 11; i++) {
        if (number->state == 1) {
            positionEnemyUnitNumber(number);
            setNumberPosition(&number->number, number->number.x, number->number.y);
            setSlotSpritePosition(number->unit + 0x2B, number->number.x, number->number.y);
        } else if (number->state == 2) {
            number->state = 1;
        }
        number++;
    }
}

/* Initializes the enemy unit numbers from the units' status values. */
void initEnemyUnitNumbers(void) {
    s32 kind;
    s32 i;
    u8 count;
    struct NumberSprite *sprite;
    struct BattleUnit *unit;
    struct UnitNumber *number;
    struct UnitStatus *status;

    unit   = &BATTLE->units[FIRST_ENEMY_UNIT];
    number = BATTLE->unitNumbers;
    count  = 0;
    for (i = FIRST_ENEMY_UNIT; i <= LAST_ENEMY_UNIT; i++, unit++, number++) {
        number->state = 0;
        if (unit->unk00 == -1) {
            continue;
        }
        if (unit->stats.hp > 0) {
            status = getUnitStatus(unit->unk00);
            if (!(getBattleFlags() & BATTLE_FLAG_LINK)) {
                kind = getSpeciesGroupCount(status->unk14);
                if (kind == -1) {
                    kind = 1;
                }
            } else {
                kind = 1;
            }
            number->state   = 2;
            number->unit    = count;
            number->unk2    = *(data_ov002_022589dc + kind - 1);
            sprite          = &number->number;
            sprite->unk00   = 0;
            sprite->unk01   = 4;
            sprite->unk02   = 0xFFFF;
            sprite->palette = 1;
            sprite->unk05   = 0;
            sprite->digits  = number->unk2;
            sprite->value   = status->shown0;
            sprite->unk0C   = status->unk6;
            sprite->unk10   = status->unk6;
            sprite->unk14   = 0;
            sprite->unk16   = 0;
            positionEnemyUnitNumber(number);
            initNumberSprite(&number->number);
            redrawNumberSprites(&number->number);
            queueSlotSprite(0x43F, number->number.x, number->number.y, 2, 0, number->unit + 0x2B);
            showSlotSprite(number->unit + 0x2B);
        }
        count++;
    }
}

/* Hides the enemy numbers. */
void hideEnemyUnitNumbers(void) {
    s32 i;
    struct UnitNumber *number;

    number = BATTLE->unitNumbers;
    for (i = 11; i >= 6; i--) {
        if (number->state != 0) {
            releaseSlotSprite(number->unit + 0x2B);
            freeNumberTiles(&number->number);
            number->state = 0;
        }
        number++;
    }
}

/* Places an enemy's number over it on the screen. */
void positionEnemyUnitNumber(struct UnitNumber *number) {
    struct NumberSprite *sprite;
    struct BattleChr *chr;
    u32 kind;

    sprite = &number->number;
    chr    = getMainBattleChr(number->unit);
    kind   = number->unk2;
    if (kind == 4 || kind == 16 || kind == 28) {
        sprite->x = chr->x - (kind >> 1) * 8 - BATTLE_MAP_SCROLL.x[0].part.whole;
    } else {
        sprite->x = chr->x - BATTLE_MAP_SCROLL.x[0].part.whole;
    }
    sprite->y = chr->y + 0x60 - BATTLE_MAP_SCROLL.y[0].part.whole;
}

/* Advances the enemy action's steps: places its target and character, checks
 * the turn order, and waits for the action to finish. match depends on reusing
 * j and ownSlot across the steps: the original allocator gives the shared
 * variables the same registers. */
s32 tickEnemyAction(struct BattleTask *task) {
    struct FixedPos delta;
    s8 order[5];
    s8 slots[5];
    union Fixed16 dx2;
    struct FixedPos move;
    s32 i;
    s32 j;
    struct BattleUnit *enemy;
    s8 unit;
    u32 slot;
    u16 ownSlot;
    u16 actionSlot;
    u8 frames;
    s32 diff;
    u8 *action;

    unit = BATTLE->turns[task->turn].unit;
    switch (task->step) {
        case 0:
            BATTLE->unk45A4[1]                 = 1;
            BATTLE->unk45A4[2]                 = 4;
            BATTLE->unk45A4[3]                 = 1;
            BATTLE_END_FIELDS(BATTLE)->counter = 8;
            task->step                         = 1;
            break;
        case 1:
            if (BATTLE_END_FIELDS(BATTLE)->counter > 0) {
                BATTLE_END_FIELDS(BATTLE)->counter--;
            } else {
                for (enemy = &BATTLE->units[FIRST_ENEMY_UNIT], i = FIRST_ENEMY_UNIT; i <= LAST_ENEMY_UNIT; i++, enemy++) {
                    if (enemy->unk00 != -1 && enemy->unk00 == unit) {
                        delta.x.value      = 0;
                        delta.y.part.frac  = 0;
                        delta.y.part.whole = 3;
                        startUnitPanelMove(0, unit, delta.x, delta.y, 0x10, 0);
                        break;
                    }
                }
                task->step = 2;
            }
            break;
        case 2:
            slot = 0;
            for (enemy = &BATTLE->units[FIRST_ENEMY_UNIT], i = FIRST_ENEMY_UNIT; i <= LAST_ENEMY_UNIT; i++, enemy++) {
                if (enemy->unk00 == -1) {
                    continue;
                }
                if (enemy->unk00 == unit && isUnitPanelStill(unit) == 1) {
                    for (j = 0; j < 5; j++) {
                        if (enemy->unk01 & (0x10 >> j)) {
                            ownSlot = (u8) j;
                            break;
                        }
                    }
                    action = (u8 *) BATTLE->unk3DF0;
                    for (j = 0; j < 5; j++) {
                        if (action[8] & (0x10 >> j)) {
                            actionSlot = (u8) j;
                            break;
                        }
                    }
                    if (actionSlot < ownSlot) {
                        delta.x.part.whole = -4;
                    } else {
                        delta.x.part.whole = 4;
                    }
                    delta.x.part.frac = 0;
                    delta.y.value     = 0;
                    diff = data_ov002_02258c2c[(u8) (actionSlot + 5)][0] - data_ov002_02258c2c[(u8) (ownSlot + 5)][0];
                    if (diff < 0) {
                        diff = -diff;
                    }
                    frames = diff / 4;
                    startUnitPanelMove(0, unit, delta.x, delta.y, frames, 0);
                    move.x.value      = 0;
                    move.y.value      = 0;
                    move.x.part.whole = data_ov002_02258b50[(u8) actionSlot][0] - data_ov002_02258b50[(u8) ownSlot][0];
                    move.y.part.whole = data_ov002_02258b50[(u8) actionSlot][1] - data_ov002_02258b50[(u8) ownSlot][1];
                    move.x.value      = _s32_div_f(move.x.value, frames);
                    move.y.value      = _s32_div_f(move.y.value, frames);
                    moveSlotSprite(0, slot + 0x90, move.x, move.y, frames, 0);
                    task->step = 3;
                    break;
                }
                slot = (u8) (slot + 1);
            }
            break;
        case 3:
            slot = 0;
            for (enemy = &BATTLE->units[FIRST_ENEMY_UNIT], j = FIRST_ENEMY_UNIT; j <= LAST_ENEMY_UNIT; j++, enemy++) {
                if (enemy->unk00 == -1) {
                    continue;
                }
                if (enemy->unk00 == unit && isUnitPanelStill(unit) == 1) {
                    dx2.value          = 0;
                    delta.y.part.frac  = 0;
                    delta.y.part.whole = -3;
                    startUnitPanelMove(0, unit, dx2, delta.y, 0x10, 0);
                    task->step = 4;
                    break;
                }
                slot = (u8) (slot + 1);
            }
            break;
        case 4:
            slot = 0;
            for (enemy = &BATTLE->units[FIRST_ENEMY_UNIT], j = FIRST_ENEMY_UNIT; j <= LAST_ENEMY_UNIT; j++, enemy++) {
                if (enemy->unk00 == -1) {
                    continue;
                }
                if (enemy->unk00 == unit && isUnitPanelStill(unit) == 1) {
                    enemy->unk01 = BATTLE->unk3DF8;
                    for (j = 0; j < 5; j++) {
                        if (enemy->unk01 & (0x10 >> j)) {
                            ownSlot = (u8) j;
                            break;
                        }
                    }
                    removeMainBattleChr(slot);
                    placeMainBattleChr((u16) getSpeciesFormNumber(enemy->stats.id), -1, -1, (u16) slot, slot, ownSlot, 0, 1);
                    playMainBattleChrSeq(slot, 0, -1);
                    clearMainBattleChrFlags(slot, 0x10);
                    fillUnitsByModeBit(1, slots);
                    updateAdjacentAbilities(slots);
                    applyAdjacentAbilityBonuses(1);
                    for (j = 0; j < 5; j++) {
                        order[j] = BATTLE->turns[task->turn + j].unit;
                    }
                    rebuildTurnOrder(task);
                    for (j = 0; j < 5; j++) {
                        if (order[j] != (&BATTLE->turns[task->turn])[j].unit) {
                            break;
                        }
                    }
                    if (j < 5) {
                        BATTLE->unk6BE4 = 1;
                        BATTLE->unk6BE5 = 0;
                    }
                    task->step = 5;
                    break;
                }
                slot = (u8) (slot + 1);
            }
            break;
        case 5:
            if (BATTLE->unk6BE4 == 0) {
                BATTLE->unk45A4[1]                 = 2;
                BATTLE->unk45A4[2]                 = 4;
                BATTLE->unk45A4[3]                 = 7;
                BATTLE_END_FIELDS(BATTLE)->counter = 7;
                task->step                         = 6;
            }
            break;
        case 6:
            if (BATTLE_END_FIELDS(BATTLE)->counter > 0) {
                BATTLE_END_FIELDS(BATTLE)->counter--;
            } else {
                return 1;
            }
            break;
    }
    return 0;
}

/* Builds the battle action's result display commands in unk4100: the status
 * values and damage or healing of every action, then its marks and enemy
 * numbers, from the action results at actor. */
void buildActionResultDisplay(void) {
    s32 i;
    u8 enemy;
    u8 target;
    s32 flag;
    u8 marks;
    s32 flag2;
    u8 otherSlot;
    s32 code;
    struct BattleActionResults *turn;
    struct BattleActionWork *actions;
    s8 *lists;
    s16 hp;
    s32 statusIndex;
    s32 actionIndex;
    s32 j;
    s32 k;
    s32 mark;
    s32 statusMark;
    struct BattleUnit *unit;
    struct UnitStatus *status;
    s16 *out;
    s16 *table;
    s32 slot;
    s16 sumX;
    s16 sumY;
    s16 x;
    s16 y;
    s16 x2;
    u16 pos;
    s32 damage;
    s16 value;
    s32 mode;
    s32 found;
    s32 shown;
    u8 mask;

    out                           = (s16 *) BATTLE->unk4100;
    turn                          = (struct BattleActionResults *) &BATTLE->actor;
    ((s8 *) BATTLE->unk675C)[0xC] = BATTLE->actor;
    enemy                         = turn->actor > LAST_ALLY_UNIT;
    ((s8 *) BATTLE->unk675C)[0xD] = -1;
    marks                         = 0;
    if (turn->actionId >= 0xE6 && turn->actionId <= 0xF5) {
        ((s8 *) BATTLE->unk675C)[0xD] = (s8) (turn->actionId - 0xE6);
    }
    *out++ = 0;
    if (enemy == 0) {
        *out++ = 0;
    } else {
        *out++ = 1;
    }
    if (turn->actionId < 0xFFFA) {
        if (((s8 *) BATTLE->unk675C)[0xD] == -1 && enemy == 1) {
            *out++ = 2;
            *out++ = 0x14;
            *out++ = turn->actionId;
            *out++ = 0x42;
            *out++ = 0xA;
        }
        actions = &turn->actions[0][0];
        lists   = (s8 *) turn;
        for (i = 0; i < 5; i++) {
            if (turn->masks[i] == 0) {
                break;
            }
            if (marks != 0) {
                *out++ = 0xD;
                if ((marks & 1) && (marks & 2)) {
                    *out++ = 5;
                } else if (marks & 1) {
                    *out++ = 0;
                } else {
                    *out++ = 4;
                }
                *out++ = 0x42;
                *out++ = 0xA;
                marks  = 0;
            }
            if (((s8 *) BATTLE->unk675C)[0xD] == -1) {
                if (turn->masks[i] & 0x40) {
                    target = 0;
                } else {
                    target = 1;
                }
                if (!(marks & 1)) {
                    if (enemy == 0 && target == 0) {
                        marks |= 1;
                    } else if (enemy == 1 && target == 1) {
                        *out++ = 0xC;
                        *out++ = 0;
                        marks |= 1;
                    }
                }
                shown = 0;
                if (enemy == 0 && target == 1) {
                    if (BATTLE->unk4F08[0x551] == 1) {
                        for (unit = &BATTLE->units[FIRST_ENEMY_UNIT], k = FIRST_ENEMY_UNIT; k <= LAST_ENEMY_UNIT;
                             unit++, k++) {
                            if (unit->unk00 != -1 && unit->unk04 == getSpeciesGroupFirstId(unit->unk04)) {
                                for (slot = 0; slot < 5; slot++) {
                                    if (unit->unk01 & (0x10 >> slot)) {
                                        otherSlot = slot;
                                        break;
                                    }
                                }
                            }
                        }
                    }
                    sumX = sumY = 0;
                    {
                        u8 count = 0;
                        for (slot = 0; slot < 5; slot++) {
                            if (turn->masks[i] & (0x10 >> slot)) {
                                getChrPlacePosWithUnk18Offset((u16) slot, &x, &y);
                                if (BATTLE->unk4F08[0x551] == 1) {
                                    getChrPlacePosWithUnk18Offset(otherSlot, &x2, &y);
                                }
                                sumX += x;
                                sumY += y;
                                count++;
                            }
                        }
                        sumX = _s32_div_f(sumX, count);
                        sumY = _s32_div_f(sumY, count);
                    }
                    shown = 1;
                } else if (enemy == 1) {
                    unit = &BATTLE->units[FIRST_ENEMY_UNIT];
                    if (BATTLE->unk4F08[0x551] == 1) {
                        for (k = FIRST_ENEMY_UNIT; k <= LAST_ENEMY_UNIT; unit++, k++) {
                            if (unit->unk00 != -1 && unit->unk04 == getSpeciesGroupFirstId(unit->unk04)) {
                                for (slot = 0; slot < 5; slot++) {
                                    if (unit->unk01 & (0x10 >> slot)) {
                                        getChrPlacePosWithUnk1COffset((u16) slot, &sumX, &sumY);
                                        break;
                                    }
                                }
                                break;
                            }
                        }
                    } else {
                        for (k = FIRST_ENEMY_UNIT; k <= LAST_ENEMY_UNIT; unit++, k++) {
                            if (unit->unk00 != -1 && unit->unk00 == turn->actor) {
                                for (slot = 0; slot < 5; slot++) {
                                    if (unit->unk01 & (0x10 >> slot)) {
                                        getChrPlacePosWithUnk1COffset((u16) slot, &sumX, &sumY);
                                        break;
                                    }
                                }
                                break;
                            }
                        }
                    }
                    shown = 1;
                }
                if (shown == 1) {
                    *out++ = 9;
                    *out++ = sumX;
                    *out++ = sumY;
                    *out++ = 0xA;
                    *out++ = 0x42;
                    *out++ = 0xA;
                }
                if (enemy == 1) {
                    *out++ = 8;
                    *out++ = turn->actor;
                    *out++ = 1;
                    *out++ = 1;
                    *out++ = 0x42;
                    *out++ = 0xC;
                }
                out[0] = 3;
                mask   = (u8) (turn->masks[i] & 0x1F);
                if (!(turn->actionId & 0x8000)) {
                    pos = (u16) (turn->actionId * 2);
                } else {
                    pos = (u16) (*(u16 *) ((u8 *) getConsumableItemData((u16) (turn->actionId & ~0x8000)) + 0xC) * 2);
                }
                if (((enemy == 0) && (target == 0)) || ((enemy == 1) && (target == 1))) {
                    pos = (u16) (pos + 1);
                }
                out[1] = turn->actor;
                out[2] = mask;
                out[3] = target;
                out[4] = pos;
                out += 5;
                if (!(turn->actionId & 0x8000) && i == 0) {
                    unit   = &BATTLE->units[turn->actor];
                    status = getUnitStatus(turn->actor);
                    *out++ = 0x10;
                    *out++ = turn->actor;
                    *out++ = 1;
                    *out++ = (s16) - ((s32) status->unk8 - unit->stats.mp);
                }
                *out++ = 0x44;
                if ((((enemy == 0) && (target == 1)) || ((enemy == 1) && (target == 0))) && !(marks & 2)) {
                    *out++ = 0xC;
                    *out++ = 4;
                    marks |= 2;
                }
                *out++ = 0x42;
                *out++ = 8;
            } else {
                for (k = 0; (u32) k < 0x66; k++) {
                    *out++ = data_ov002_02259b8c[k];
                }
                table = data_ov002_02258dac[((s8 *) BATTLE->unk675C)[0xD]];
                for (k = 0; k < data_ov002_02258bc4[((s8 *) BATTLE->unk675C)[0xD]]; k++) {
                    *out++ = table[k];
                }
                if (((s8 *) BATTLE->unk675C)[0xD] == 6) {
                    target = 0;
                    marks |= 1;
                } else {
                    target = 1;
                    marks |= 2;
                }
            }
            found = 0;
            if (target == 1) {
                {
                    struct BattleActionWork *act1;
                    act1 = actions;
                    for (k = 0; k < 8; act1++, k++) {
                        if (act1->unk0 == -1) {
                            break;
                        }
                        if (act1->unk1 == 0 || act1->unk1 == 1 || act1->unk1 == 5) {
                            if (act1->unk0 >= FIRST_ENEMY_UNIT) {
                                *out++ = 8;
                                *out++ = act1->unk0;
                                *out++ = 2;
                                *out++ = 1;
                            }
                            *out++ = 4;
                            *out++ = 0x12;
                            *out++ = 6;
                            *out++ = act1->unk0;
                            *out++ = 7;
                            *out++ = act1->unk0;
                            *out++ = 0x1F;
                            *out++ = 0x1F;
                            *out++ = 0x1F;
                            if (act1->unk1 == 1) {
                                *out++ = 5;
                                *out++ = act1->unk0;
                                *out++ = 0x2711;
                            }
                            found = 1;
                            if (BATTLE->unk4F08[0x551] == 1 && act1->unk0 >= FIRST_ENEMY_UNIT) {
                                break;
                            }
                        }
                    }
                }
                if (found == 1) {
                    *out++ = 0x42;
                    *out++ = 0x1E;
                }
            }
            mark  = 0;
            flag2 = 0;
            flag  = 0;
            {
                struct BattleActionWork *entry;
                for (entry = actions, actionIndex = 0; actionIndex < 8; entry++, actionIndex++) {
                    if (entry->unk0 == -1) {
                        continue;
                    }
                    value = 0;
                    switch (entry->unk1) {
                        case 0:
                        case 1:
                            hp     = entry->hp;
                            damage = hp;
                            if (damage < 0) {
                                damage = -damage;
                            }
                            value = (s16) damage;
                            if (flag == 0) {
                                unit = &BATTLE->units[entry->unk0];
                                if (entry->unk0 >= FIRST_ENEMY_UNIT && BATTLE->unk4F08[0x551] == 1) {
                                    for (unit = &BATTLE->units[FIRST_ENEMY_UNIT], k = FIRST_ENEMY_UNIT; k <= LAST_ENEMY_UNIT;
                                         unit++, k++) {
                                        if (unit->unk00 != -1 && unit->stats.id == getSpeciesGroupFirstId(unit->stats.id)) {
                                            break;
                                        }
                                    }
                                }
                                hp = entry->hp;
                                if (hp < 0 && unit->stats.hp == 0) {
                                    {
                                        s32 slot2;
                                        s32 found2;
                                        found2 = 0;
                                        for (k = i + 1; k < 5; k++) {
                                            for (slot2 = 0; slot2 < 8; slot2++) {
                                                struct BattleActionWork *check = &turn->actions[k][slot2];
                                                if (entry->unk0 >= FIRST_ENEMY_UNIT && BATTLE->unk4F08[0x551] == 1) {
                                                    if (check->hp < 0 && check->unk0 >= FIRST_ENEMY_UNIT) {
                                                        found2 = 1;
                                                        break;
                                                    }
                                                } else if (check->hp < 0 && check->unk0 == entry->unk0) {
                                                    found2 = 1;
                                                    break;
                                                }
                                            }
                                            if (found2 == 1) {
                                                break;
                                            }
                                        }
                                        if (found2 == 0) {
                                            flag = 1;
                                        }
                                    }
                                }
                            }
                            if (entry->unk0 >= FIRST_ENEMY_UNIT && hp < 0) {
                                raiseSaveUnk4444(value);
                            }
                            break;
                        case 3:
                            if (entry->mp != 0) {
                                value = -(entry->mp + 1);
                            } else if (entry->hp != 0) {
                                value  = -(entry->hp + 1);
                                status = getUnitStatus(entry->unk0);
                                if (entry->hp > 0 && status->unk2 == 0) {
                                    if (flag2 == 0) {
                                        flag2 = 1;
                                    }
                                    if (entry->unk0 >= FIRST_ENEMY_UNIT) {
                                        *out++ = 0xB;
                                        *out++ = entry->unk0;
                                    }
                                }
                            }
                            break;
                        case 5:
                            if (entry->status != 0xFF && entry->status != 5) {
                                value = entry->status + 0x272E;
                            } else if (entry->statKind != 0xFF) {
                                value = entry->statKind + 0x2715;
                                if (entry->statKind == 6 || entry->statKind == 7) {
                                    flag2 = 1;
                                }
                            }
                            break;
                        case 2:
                        case 4:
                        case 6:
                            value = 0x2710;
                            break;
                    }
                    if (value != 0) {
                        *out++ = 5;
                        *out++ = entry->unk0;
                        *out++ = value;
                    }
                    if (entry->mp != 0) {
                        if (entry->hp != 0) {
                            *out++ = 0xE;
                        } else {
                            *out++ = 0x10;
                        }
                        *out++ = entry->unk0;
                        if (entry->cure != 0xFF) {
                            *out++ = 0;
                        } else {
                            *out++ = 1;
                        }
                        if (entry->hp == 0) {
                            *out++ = entry->mp;
                        }
                    } else if (entry->hp != 0) {
                        *out++ = 0xF;
                        *out++ = entry->unk0;
                        if (entry->cure != 0xFF) {
                            *out++ = 0;
                        } else {
                            *out++ = 1;
                        }
                        *out++ = entry->hp;
                    } else if ((entry->status != 0xFF && entry->status != 5) || entry->cure != 0xFF) {
                        *out++ = 0xE;
                        *out++ = entry->unk0;
                        *out++ = 0;
                    }
                    if (value > 0x2712) {
                        mark = 1;
                    }
                }
            }
            if (flag2 == 1) {
                *out++ = 0x14;
                *out++ = 0x42;
                *out++ = 0x5C;
            }
            *out++ = 0x42;
            if (mark == 0) {
                *out++ = 0x1E;
            } else {
                *out++ = 0x3C;
            }
            if (turn->valuesA[i] > 0 || turn->valuesB[i] > 0) {
                if (turn->actor <= LAST_ALLY_UNIT && !(marks & 1)) {
                    *out++ = 0xC;
                    *out++ = 0;
                    *out++ = 0x42;
                    marks |= 1;
                    *out++ = 8;
                } else if (turn->actor >= FIRST_ENEMY_UNIT && !(marks & 2)) {
                    *out++ = 0xC;
                    *out++ = 4;
                    *out++ = 0x42;
                    marks |= 2;
                    *out++ = 8;
                }
                *out++ = 5;
                *out++ = turn->actor;
                *out++ = 0x2713;
                *out++ = 0x42;
                *out++ = 0x3C;
                *out++ = 5;
                *out++ = turn->actor;
                if (turn->valuesA[i] > 0) {
                    *out++ = (s16) (-(turn->valuesA[i] + 1));
                    *out++ = 0x11;
                    *out++ = turn->actor;
                    *out++ = turn->valuesA[i];
                } else {
                    *out++ = (s16) (-(turn->valuesB[i] + 1));
                    *out++ = 0x12;
                    *out++ = turn->actor;
                    *out++ = turn->valuesB[i];
                }
                *out++ = 0xE;
                *out++ = turn->actor;
                *out++ = 1;
                *out++ = 0x42;
                *out++ = 0x1E;
            }
            if (flag == 1) {
                {
                    struct BattleActionWork *act2;
                    for (j = 0, act2 = actions; j < 8; act2++, j++) {
                        if (act2->unk0 != -1 && act2->unk0 >= FIRST_ENEMY_UNIT) {
                            unit = &BATTLE->units[act2->unk0];
                            if (BATTLE->unk4F08[0x551] == 1) {
                                for (unit = &BATTLE->units[FIRST_ENEMY_UNIT], k = 0; k <= 11; unit++, k++) {
                                    if (unit->unk00 != -1 && unit->stats.id == getSpeciesGroupFirstId(unit->stats.id)) {
                                        break;
                                    }
                                }
                            }
                            if (unit->stats.hp == 0 && act2->hp < 0) {
                                *out++ = 0xA;
                                *out++ = act2->unk0;
                            }
                        }
                    }
                }
                *out++ = 0x13;
                *out++ = 0x42;
                *out++ = 0x5C;
            }
            found = 0;
            if (turn->valuesC[i] < 0) {
                for (j = 0; j < 6; j++) {
                    if (*(lists + 0x28 + j) == -1) {
                        break;
                    }
                    *out++ = 5;
                    *out++ = *(lists + 0x28 + j);
                    *out++ = 0x2714;
                }
                *out++ = 0x42;
                *out++ = 0x3C;
                if (turn->actor <= LAST_ALLY_UNIT && !(marks & 1)) {
                    *out++ = 0xC;
                    *out++ = 0;
                    *out++ = 0x42;
                    marks |= 1;
                    *out++ = 8;
                } else if (turn->actor >= FIRST_ENEMY_UNIT && !(marks & 2)) {
                    *out++ = 0xC;
                    *out++ = 4;
                    *out++ = 0x42;
                    marks |= 2;
                    *out++ = 8;
                }
                *out++ = 0x42;
                *out++ = 8;
                if (turn->actor >= FIRST_ENEMY_UNIT) {
                    *out++ = 8;
                    *out++ = turn->actor;
                    *out++ = 2;
                    *out++ = 1;
                }
                *out++ = 4;
                *out++ = 0x12;
                *out++ = 6;
                *out++ = turn->actor;
                *out++ = 7;
                *out++ = turn->actor;
                *out++ = 0x1F;
                *out++ = 0x1F;
                *out++ = 0x1F;
                *out++ = 0x42;
                *out++ = 0x1E;
                *out++ = 5;
                *out++ = turn->actor;
                damage = turn->valuesC[i];
                if (damage < 0) {
                    damage = -damage;
                }
                *out++ = damage;
                *out++ = 0x11;
                *out++ = turn->actor;
                *out++ = turn->valuesC[i];
                if (turn->actor >= FIRST_ENEMY_UNIT) {
                    if (BATTLE->unk4F08[0x551] == 1) {
                        for (unit = &BATTLE->units[FIRST_ENEMY_UNIT], k = 0; k <= 11; unit++, k++) {
                            if (unit->unk00 != -1 && unit->stats.id == getSpeciesGroupFirstId(unit->stats.id)) {
                                break;
                            }
                        }
                    } else {
                        unit = &BATTLE->units[turn->actor];
                    }
                } else {
                    unit = &BATTLE->units[turn->actor];
                }
                damage = turn->valuesC[i];
                if (damage < 0) {
                    damage = -damage;
                }
                if (unit->stats.hp <= damage) {
                    found = 1;
                }
                *out++ = 0xE;
                *out++ = turn->actor;
                *out++ = 1;
                *out++ = 0x42;
                *out++ = 0x1E;
            }
            if (found == 1) {
                if (turn->actor >= FIRST_ENEMY_UNIT) {
                    *out++ = 0xA;
                    *out++ = turn->actor;
                    *out++ = 0x13;
                    *out++ = 0x42;
                    *out++ = 0x5C;
                } else {
                    *out++ = 0x13;
                    *out++ = 0x42;
                    *out++ = 0x5C;
                }
            }
            if (target == 1) {
                {
                    struct BattleActionWork *act3;
                    for (j = 0, act3 = actions; j < 8; act3++, j++) {
                        if (act3->unk0 != -1 && act3->unk1 <= 1 && act3->cure == 4) {
                            *out++ = 0xE;
                            *out++ = act3->unk0;
                            *out++ = 0;
                            *out++ = 0x42;
                            *out++ = 0x2D;
                        }
                    }
                }
            }
            mode       = 0;
            statusMark = 0;
            {
                struct BattleActionWork *act4;
                act4 = actions;
                for (statusIndex = 0; statusIndex < 8; act4++, statusIndex++) {
                    if (act4->unk0 == -1) {
                        continue;
                    }
                    if (act4->unk1 != 0) {
                        continue;
                    }
                    if (act4->status == 0xFF && act4->statKind == 0xFF) {
                        continue;
                    }
                    unit = &BATTLE->units[act4->unk0];
                    if (BATTLE->unk4F08[0x551] == 1) {
                        for (unit = &BATTLE->units[FIRST_ENEMY_UNIT], k = 0; k <= 11; unit++, k++) {
                            if (unit->unk00 != -1 && unit->stats.id == getSpeciesGroupFirstId(unit->stats.id)) {
                                break;
                            }
                        }
                    }
                    if (unit->stats.hp == 0) {
                        break;
                    }
                    if (act4->unk0 >= FIRST_ENEMY_UNIT) {
                        *out++ = 8;
                        *out++ = act4->unk0;
                        *out++ = 2;
                        *out++ = 1;
                    }
                    *out++ = 4;
                    *out++ = 0x12;
                    *out++ = 6;
                    *out++ = act4->unk0;
                    *out++ = 7;
                    *out++ = act4->unk0;
                    *out++ = 0x1F;
                    *out++ = 0x1F;
                    *out++ = 0x1F;
                    if (act4->status != 0xFF) {
                        if (act4->status == 5) {
                            code              = 0x2712;
                            mode              = 2;
                            unit              = &BATTLE->units[act4->unk0];
                            unit->stats.unk58 = 0xFF;
                            unit->stats.unk5A = 0;
                            unit->stats.unk59 = 0;
                        } else {
                            code = (u16) (act4->status + 0x272E);
                            if (act4->status == 2) {
                                statusMark = 1;
                                unit       = &BATTLE->units[act4->unk0];
                                act4->hp   = (s16) -unit->stats.hp;
                                *out++     = 0x11;
                                *out++     = act4->unk0;
                                *out++     = act4->hp;
                            }
                        }
                    } else if (act4->statKind != 0xFF) {
                        code = (u16) (act4->statKind + 0x2715);
                        if (act4->statKind == 6 || act4->statKind == 7) {
                            mode = 2;
                        }
                    }
                    *out++ = 5;
                    if (mode == 0) {
                        mode = 1;
                    }
                    *out++ = act4->unk0;
                    *out++ = (s16) code;
                    *out++ = 0xE;
                    *out++ = act4->unk0;
                    *out++ = 0;
                }
            }
            if (mode == 2) {
                mode   = 1;
                *out++ = 0x14;
            }
            if (mode == 1) {
                *out++ = 0x42;
                *out++ = 0x3C;
            }
            if (statusMark == 1) {
                {
                    struct BattleActionWork *act5;
                    for (j = 0, act5 = actions; j < 8; act5++, j++) {
                        if (act5->unk0 != -1 && act5->unk0 >= FIRST_ENEMY_UNIT && act5->status == 2) {
                            *out++ = 0xA;
                            *out++ = act5->unk0;
                        }
                    }
                }
                *out++ = 0x13;
                *out++ = 0x42;
                *out++ = 0x5C;
            }
            actions += 8;
            lists += 6;
        }
        if (marks != 0) {
            *out++ = 0xD;
            if ((marks & 1) && (marks & 2)) {
                *out++ = 5;
            } else if (marks & 1) {
                *out++ = 0;
            } else {
                *out++ = 4;
            }
            *out++ = 0x42;
            *out++ = 0xA;
            marks  = 0;
        }
    } else if (turn->actionId >= 0xFFFA && turn->actionId <= 0xFFFE) {
        *out++ = 2;
        if (turn->actionId == 0xFFFA) {
            *out++ = 0xC;
        } else if (turn->actionId == 0xFFFB) {
            *out++ = 0xB;
        } else if (turn->actionId == 0xFFFC) {
            *out++ = 0xD;
        } else if (turn->actionId == 0xFFFD) {
            *out++ = 0xA;
        } else {
            *out++ = 9;
        }
        *out++ = 0;
        *out++ = 0x42;
        *out++ = 0x4B;
        if (BATTLE->unk6355 == 0 && enemy == 0) {
            marks |= 1;
        }
    } else {
        if (enemy == 0) {
            *out++ = 2;
            *out++ = 1;
            *out++ = 0;
            *out++ = 0x42;
            *out++ = 0x4B;
            *out++ = 2;
            *out++ = 2;
            *out++ = 0;
            *out++ = 0x42;
            *out++ = 0x1E;
            *out++ = 2;
            *out++ = 3;
            *out++ = 0;
            *out++ = 0x42;
            *out++ = 0x1E;
            *out++ = 2;
            *out++ = 4;
            *out++ = 0;
            *out++ = 0x42;
            *out++ = 0x1E;
            *out++ = 2;
            if (turn->actions[0][0].unk1 == 7) {
                *out++ = 6;
            } else {
                *out++ = 5;
            }
            *out++ = 0;
            if (turn->actions[0][0].unk1 == 7) {
                *out++ = 4;
                *out++ = 0x2F;
            }
            *out++ = 0x42;
            *out++ = 0x4B;
        } else {
            for (unit = &BATTLE->units[FIRST_ENEMY_UNIT], k = FIRST_ENEMY_UNIT; k <= LAST_ENEMY_UNIT; unit++, k++) {
                if (unit->unk00 != -1 && unit->unk00 == turn->actor) {
                    for (slot = 0; slot < 5; slot++) {
                        if (unit->unk01 & (0x10 >> slot)) {
                            getChrPlacePosWithUnk1COffset((u16) slot, &sumX, &sumY);
                            break;
                        }
                    }
                    break;
                }
            }
            *out++ = 9;
            *out++ = sumX;
            *out++ = sumY;
            *out++ = 10;
            *out++ = 0x42;
            *out++ = 10;
            *out++ = 2;
            *out++ = 8;
            *out++ = 0;
            *out++ = 0x42;
            *out++ = 10;
            *out++ = 10;
            *out++ = turn->actor;
            *out++ = 0x42;
            *out++ = 0x2D;
        }
    }
    if (checkBattleEnd(1) == 0) {
        unit = &BATTLE->units[turn->actor];
        if (unit->stats.hp > 0 && unit->stats.unk5A < 0) {
            if (turn->actor <= LAST_ALLY_UNIT && !(marks & 1)) {
                *out++ = 0xC;
                *out++ = 0;
                *out++ = 0x42;
                marks |= 1;
                *out++ = 8;
            } else if (turn->actor >= FIRST_ENEMY_UNIT && !(marks & 2)) {
                *out++ = 0xC;
                *out++ = 4;
                *out++ = 0x42;
                marks |= 2;
                *out++ = 8;
            }
            found  = 0;
            *out++ = 0x11;
            *out++ = turn->actor;
            *out++ = unit->stats.unk5A;
            damage = unit->stats.unk5A;
            if (damage < 0) {
                damage = -damage;
            }
            if (unit->stats.hp <= damage) {
                found = 1;
            }
            *out++ = 5;
            *out++ = turn->actor;
            *out++ = 0x272E;
            *out++ = 4;
            *out++ = 0x12;
            *out++ = 6;
            *out++ = turn->actor;
            *out++ = 0x42;
            *out++ = 0x1E;
            *out++ = 0xE;
            *out++ = turn->actor;
            *out++ = 1;
            *out++ = 0x42;
            *out++ = 0x3C;
            damage = unit->stats.unk5A;
            if (damage < 0) {
                damage = -damage;
            }
            *out++ = 5;
            *out++ = turn->actor;
            *out++ = damage;
            *out++ = 0x42;
            *out++ = 0x1E;
            if (found == 1) {
                if (turn->actor >= FIRST_ENEMY_UNIT) {
                    *out++ = 0xA;
                    *out++ = turn->actor;
                    *out++ = 0x42;
                    *out++ = 0x5C;
                } else {
                    *out++ = 0x13;
                    *out++ = 0x42;
                    *out++ = 0x5C;
                }
            }
        }
    }
    if (marks != 0) {
        *out++ = 0xD;
        if ((marks & 1) && (marks & 2)) {
            *out++ = 5;
        } else if (marks & 1) {
            *out++ = 0;
        } else {
            *out++ = 4;
        }
        *out++ = 0x42;
        *out++ = 0xA;
    }
    *out++ = 1;
    if (enemy == 0) {
        *out++ = 0;
    } else {
        *out++ = 1;
    }
}

/* The overlay 2 data object sections, in mwccarm's section order. */
s16 data_ov002_02258bac[6][2]      = {{8, 72}, {88, 72}, {168, 72}, {8, 136}, {88, 136}, {168, 136}};
s16 data_ov002_02258b94[6][2]      = {{24, 129}, {24, 145}, {24, 161}, {0, 0}, {0, 0}, {0, 0}};
struct Rect data_ov002_02258be4[4] = {
    {0, 0, 10, 4},
    {0, 4, 10, 4},
    {10, 0, 10, 4},
    {10, 4, 10, 4},
};
s16 data_ov002_02258bc4[16]             = {90, 90, 90, 90, 90, 90, 90, 90, 90, 90, 90, 90, 90, 90, 90, 90};
struct TouchRect data_ov002_02258c04[5] = {
    {8, 136, 55, 184}, {56, 136, 103, 184}, {104, 136, 151, 184}, {152, 136, 199, 184}, {200, 136, 247, 184},
};
s16 data_ov002_02258c2c[14][2] = {{8, 240}, {56, 240}, {104, 240}, {152, 240}, {200, 240}, {8, 0},    {56, 0},
                                  {104, 0}, {152, 0},  {200, 0},   {8, 136},   {55, 184},  {56, 136}, {103, 184}};
