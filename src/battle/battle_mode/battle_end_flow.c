#include "battle/battle_mode/battle_end_flow.h"
#include "battle/battle_mode/battle.h"
#include "battle/battle_mode/battle_rewards.h"
#include "battle/battle_mode/data.h"
#include "battle/battle_mode/panels.h"
#include "battle/battle_mode/turn_order.h"
#include "battle/battle_state.h"
#include "battle/characters/chr.h"
#include "battle/exp_level_up.h"
#include "battle/sprite_slots.h"
#include "battle/unit_panel_draw.h"
#include "battle/unit_panels.h"
#include "engine/bg/bg_affine.h"

/* match depends on the u8 index/bg parameters of these helpers, which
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
#include "battle/battle_mode/map_scroll.h"
#include "engine/data.h"
#include "engine/digimon/game_data.h"
#include "engine/digimon/species_flags.h"
#include "engine/gfx/gfx_files.h"
#include "engine/input/touch.h"
#include "engine/libs.h"
#include "engine/palette/palette_fade.h"
#include "engine/palette/palette_upload.h"
#include "engine/save/game_state.h"
#include "engine/save/save_data.h"
#include "engine/sprite/sprite_create.h"
#include "engine/sprite/sprite_draw.h"
#include "engine/system/display.h"
#include "engine/system/display_modes.h"
#include "engine/system/system.h"
#include "engine/text/font.h"
#include "engine/text/print_text.h"
#include "engine/text/text_banks.h"
#include "engine/text/text_object.h"
#include "engine/text/window_text.h"
#include "engine/ui/buttons.h"
#include "engine/ui/digimon_list.h"
#include "engine/window/message_box.h"
#include "engine/window/window.h"
#include "engine/window/window_draw.h"
#include "field/actors/actor_commands.h"
#include "field/actors/actor_create.h"
#include "field/actors/actor_create_sub.h"
#include "field/actors/actor_facing.h"
#include "field/actors/actor_files.h"
#include "field/actors/actor_tasks.h"
#include "items/inventory.h"
#include "items/inventory_queries.h"
#include "link/link_screen.h"
#include "link/link_session.h"
#include "menus/widgets/menu_displays.h"
#include "menus/widgets/status_window.h"
#include "nitro/g2d.h"
#include "title/title_menu.h"

/* match depends on disableTouchScroll's void prototype: none of the included
 * headers declares it, and an implicit int declaration schedules the
 * surrounding calls differently. */
void disableTouchScroll(void);
void freeBattleResources(void);
void applyBattleResultsToSave(void);
void popSubVramToMark(u8 index, u16 mark);
void popMainVramToMark(u8 index, u16 mark);
void clearSubBgRect(u8 bg, s16 x, s16 y, s16 width, s16 height, u16 data);
void clearMainBgRect(u8 bg, s16 x, s16 y, s16 width, s16 height, u16 data);

extern s16 data_ov002_02258a4c[3][2];
extern s16 data_ov002_02258bac[6][2];
extern u16 data_ov002_02258b18[];
extern struct WindowLayout data_ov002_0225a02c[];
extern struct WindowLayout data_ov002_0225a108;
extern struct WindowLayout data_ov002_0225a134;
extern struct WindowLayout data_ov002_0225a160;
extern struct WindowLayout data_ov002_0225a268[];

void cleanupBattleSubScreen(void);
void freeDisplayedUnitPanels(void);
void runBattleEndMessage(struct BattleTask *task);
void resetMapScroll(void);
/* A count of an item (or a kind) in the battle's reward tables at
 * Battle.unk3614 (what the battle picked up) and Battle.unk36DC (what the
 * player had before it). */
struct BattleCount {
    /* 0x0 */ u16 id;
    /* 0x2 */ u8 count;
    /* 0x3 */ u8 unk3;
};

struct BattleCounts {
    u8 pad0[0x3614];
    struct BattleCount counts[50];
    struct BattleCount copies[50];
};

/* match depends on the inline predicates returning BOOL: the original
 * materializes the flag tests. */
static inline BOOL isBattleFlag0x8Set(void) {
    if (getBattleFlags() & 0x8) {
        return TRUE;
    }
    return FALSE;
}

struct BattleLevelStats {
    s16 maxHp;
    s16 maxMp;
    s16 attack;
    s16 defense;
    s16 spirit;
    s16 speed;
};

struct BattleLevelStatsTable {
    u8 pad0[0x6C6C];
    struct BattleLevelStats stats[6];
};

struct BattleTextWindows {
    u8 pad0[0x4B98];
    struct TextWindow windows[56];
};
#define BATTLE_WINDOWS(battle) (((struct BattleTextWindows *) (battle))->windows)

struct BattleStatusState {
    u8 pad0[0x6C44];
    /* 0x6C44 */ s32 exp;
    /* 0x6C48 */ s32 nextExp[6];
    /* 0x6C60 */ u8 levelUps[6];
    /* 0x6C66 */ s8 levelUpFlags[6];
    /* 0x6C6C */ s16 stats[6][6];
    /* 0x6CB4 */ u8 shownActors;
    /* 0x6CB5 */ u8 statusShown;
    /* 0x6CB6 */ s8 statusUnit;
    /* 0x6CB7 */ u8 window;
    /* 0x6CB8 */ s32 actorIds[3];
    /* 0x6CC4 */ s8 actorTimers[3];
    /* 0x6CC7 */ u8 pad1;
    /* 0x6CC8 */ struct Digimon digimon[2];
};
#define BATTLE_STATUS ((struct BattleStatusState *) BATTLE)
#define BATTLE_STAT(field) (*(s16 *) ((u8 *) BATTLE + 0x6C6C + (field) * 2 + slot * 12))

extern struct WindowLayout data_ov002_02258ca4;

struct BattleExpValues {
    u8 pad0[0x6BEC];
    s32 values[8];
};
#define BATTLE_EXP ((struct BattleExpValues *) BATTLE)

struct BattleRewardItems {
    u8 pad0[0x6C0E];
    u16 items[5];
};
#define BATTLE_ITEMS ((struct BattleRewardItems *) BATTLE)

struct BattleFlagAt4573 {
    u8 pad0[0x4573];
    s8 flag;
};
#define BATTLE_FLAG ((struct BattleFlagAt4573 *) BATTLE)

struct BattleResultByte {
    u8 pad0[0x6B11];
    u8 result;
};
#define BATTLE_RESULT ((struct BattleResultByte *) BATTLE)

/* The battle's victory flow: awards the experience, shows the experience and level-up screens for
 * each ally, and finishes the battle. */
void runBattleVictoryFlow(struct BattleTask *task) {
    u16 text[10];
    struct ScreenCopy copy;
    s32 iExp;
    struct WindowParams params;
    u8 win;
    s32 handle;
    struct WindowLayout *layout;
    s32 i;
    u8 slot;
    struct BattleStats *stats;
    struct Actor *actor;
    struct TextWindow *window;
    struct BattleBg *bg;
    s8 unitIndex;
    struct BattleUnit *unit;
    u8 count;
    s32 k;
    union Fixed16 dx;

    switch (task->step) {
        case 0: {
            BOOL flag;

            for (i = 0; i < 8; i++) {
                BATTLE_EXP->values[i] = 0;
            }
            for (i = 0; i <= LAST_ALLY_UNIT; i++) {
                BATTLE_STATUS->levelUps[i]     = 0;
                BATTLE_STATUS->levelUpFlags[i] = 0;
            }
            for (i = 0; i < 3; i++) {
                BATTLE_STATUS->actorTimers[i] = -1;
            }
            BATTLE->bits = 0;
            BATTLE->exp  = 0;
            for (i = 0; i < 5; i++) {
                BATTLE_ITEMS->items[i] = 0xFFFF;
            }
            if (BATTLE_RESULT->result == 1) {
                stopBgm();
                setMainBgPriorities(1, 0, 2, 3);
                setSlotSpritePriority(0x2A, 1);
                setMainBattleChrsPriority(3);
                showBattleMessage(0, 0);
                task->unk48 = 0xB4;
                task->step  = 8;
            } else if (BATTLE->actor <= 5 && BATTLE->unk3DFE == 0xFFFF && BATTLE->unk3E43 == 7) {
                stopBgm();
                task->unk48 = 0x1E;
                task->step  = 8;
            } else {
                if (getEncounterBattleMode() == 1) {
                    playBgm(0x1E);
                } else {
                    playBgm(0x22);
                }
                disableTouchScroll();
                releaseMainGfxSlot(2);
                releaseMainGfxSlot(3);
                releaseMainGfxSlot(4);
                bg = &BATTLE->unk088C;
                freeBattleBgGraphics(&bg->gfx);
                popMainVramToMark(1, bg->unk218);
                bg = &BATTLE->unk0AA8;
                freeBattleBgGraphics(&bg->gfx);
                popMainVramToMark(0, bg->unk218);
                bg = &BATTLE->unk0CC4;
                freeBattleBgGraphics(&bg->gfx);
                popMainVramToMark(1, bg->unk218);
                bg = &BATTLE->unk0EE0;
                freeBattleBgGraphics(&bg->gfx);
                popMainVramToMark(1, bg->unk218);
                bg = &BATTLE->unk1750;
                freeBattleBgGraphics(&bg->gfx);
                popMainVramToMark(1, bg->unk218);
                bg = (struct BattleBg *) ((s32) BATTLE + 0x196C);
                popSubVramToMark(2, bg->unk218);
                bg = &BATTLE->bg[3];
                popSubVramToMark(3, bg->unk218);
                clearSubBgRect(0, 0, 0, 0x20, 0x18, 0);
                clearSubBgRect(1, 0, 0, 0x20, 0x18, 0);
                clearSubBgRect(3, 0, 0, 0x20, 0x18, 0);
                clearBattlePanelSprites();
                BATTLE_FLAG->flag = 1;
                removeAllMainBattleChrs();
                removeAllSubBattleChrs();
                endBattleChrs();
                BATTLE_STATUS->shownActors = 0;
                freeBattlePanelWindows();
                closeFirstUnitPanel();
                for (i = 4; i >= 0; i--) {
                    closeUnitPanel((u8) i);
                }
                for (i = 0; i < 8; i++) {
                    hideUnitPanel(getUnitPanel((u8) i)->unit);
                }
                freeDisplayedUnitPanels();
                for (i = 0; i < 0x100; i++) {
                    if (findSpriteSlot(i) != NULL) {
                        releaseSlotSprite(i);
                    }
                }
                if (BATTLE->actor > 5 || BATTLE->unk3DFE != 0xFFFF || BATTLE->unk3E43 != 7) {
                    BATTLE_STATUS->exp = addBeatenEnemyExp(BATTLE);
                    slot               = 0;
                    for (i = 0; i <= LAST_ALLY_UNIT; i++) {
                        unitIndex = BATTLE->unitOrder[0][i];
                        if (unitIndex != -1) {
                            unit                         = &BATTLE->units[unitIndex];
                            BATTLE_STATUS->nextExp[slot] = getExpToNextById(unit->unk04);
                            if (unit->stats.hp > 0) {
                                BATTLE_STATUS->levelUps[slot] = countLevelUpsById(unit->unk04, BATTLE_STATUS->exp);
                                if (BATTLE_STATUS->levelUps[slot] != 0) {
                                    BATTLE_STATUS->levelUpFlags[slot] = 1;
                                }
                                addExpById(unit->unk04, BATTLE_EXP->values);
                            }
                            slot = (u8) (slot + 1);
                        }
                        for (k = 0; k < 6; k++) {
                            BATTLE_STATUS->stats[i][k] = 0;
                        }
                    }
                    if (!(getBattleFlags() & 2)) {
                        flag = TRUE;
                    } else {
                        flag = FALSE;
                    }
                    if (flag) {
                        addEnemyBits(BATTLE);
                        rollEnemyItemDrops(BATTLE);
                        addEnemyExp(BATTLE);
                    }
                }
                task->step = 1;
            }
            break;
        }
        case 1:
            loadOverlay(2);
            task->step = 2;
            break;
        case 2: {
            u32 size;

            bg = &BATTLE->unk1318;
            loadBattleBgGraphics(0x33, &bg->gfx);
            bg->unk218 = loadSubBgChars(0, -1, bg->gfx.chars);
            size       = getPaletteSize((s32) bg->gfx.paletteFile, bg->gfx.palette);
            loadSubPalette(0xF0, (u32) (size << 0xF) >> 0x10, (s32) bg->gfx.palette->pRawData);
            copy.bg        = 0;
            copy.unk2      = bg->unk218;
            copy.unk4      = 0xF;
            copy.x         = 0;
            copy.y         = 0;
            copy.srcX      = 0;
            copy.srcY      = 0;
            copy.width     = 0x20;
            copy.height    = 0x19;
            copy.src       = bg->gfx.screen->data;
            copy.srcWidth  = 0x40;
            copy.srcHeight = 0x20;
            copySubBgScreenAndFlush((u8 *) &copy);
            setSubBgOffset(0, 0, 0);
            bg = &BATTLE->unk1534;
            loadBattleBgGraphics(0x34, &bg->gfx);
            bg->unk218 = loadMainBgChars(1, -1, bg->gfx.chars);
            size       = getPaletteSize((s32) bg->gfx.paletteFile, bg->gfx.palette);
            loadMainPalette(0xF0, (u32) (size << 0xF) >> 0x10, (s32) bg->gfx.palette->pRawData);
            copy.bg        = 1;
            copy.unk2      = bg->unk218;
            copy.unk4      = 0xF;
            copy.x         = 0;
            copy.y         = 0;
            copy.srcX      = 0;
            copy.srcY      = 0;
            copy.width     = 0x20;
            copy.height    = 0x19;
            copy.src       = bg->gfx.screen->data;
            copy.srcWidth  = 0x40;
            copy.srcHeight = 0x20;
            copyMainBgScreenAndFlush((u8 *) &copy);
            if (task->unk44 == 1) {
                clearActors();
            }
            startSubActorTask();
            setMainBgPriorities(0, 1, 2, 3);
            setSubBgPriorities(1, 0, 2, 3);
            win  = 0;
            slot = 0;
            for (i = 0; i <= LAST_ALLY_UNIT; i++) {
                unitIndex = BATTLE->unitOrder[0][i];
                if (unitIndex == -1) {
                    break;
                }
                unit  = &BATTLE->units[unitIndex];
                stats = &unit->stats;
                if (slot <= 2) {
                    s32 palette = slot + 2;
                    BATTLE_STATUS->actorIds[slot] =
                        createSubActorInFreeSlot((u16) getSpeciesKey(stats->id), data_ov002_02258a4c[slot][0],
                                                 data_ov002_02258a4c[slot][1], (u16) palette);
                    actor        = getSubActor(BATTLE_STATUS->actorIds[slot]);
                    actor->unk80 = 1;
                    if (stats->hp <= 0) {
                        fixSubActorFacing(BATTLE_STATUS->actorIds[slot]);
                        setActorAnimation(actor, 0x15);
                        shiftSubPalette((s16) ((palette * 0x10) + 0x900), 0x10, -0xB);
                        markSubPalettesDirty();
                    }
                }
                window = &BATTLE_WINDOWS(BATTLE)[win * 3];
                layout = &data_ov002_0225a268[win * 3];
                copyWindowLayout(layout, window);
                initTextCanvas(window);
                printTextToCanvas(window, getDigimonName(unit->unk04), 0, 0x270F);
                drawWindowImage(layout->x, layout->y, window);
                window = &BATTLE_WINDOWS(BATTLE)[win * 3 + 1];
                layout = &data_ov002_0225a268[win * 3 + 1];
                copyWindowLayout(layout, window);
                initTextCanvas(window);
                if (BATTLE_STATUS->nextExp[slot] <= 0) {
                    text[0] = 0xFFEE;
                    formatNumber(stats->unk06[0], 2, &text[1], 0);
                    if (text[2] == 0xFFFF) {
                        text[2] = 0xFFEE;
                        text[3] = 0xFFFF;
                    } else {
                        text[3] = 0xFFEE;
                        text[4] = 0xFFFF;
                    }
                } else {
                    formatNumber(stats->unk06[0], 2, text, 0);
                }
                printTextToCanvas(window, text, 0, 0x270F);
                drawWindowImage(layout->x, layout->y, window);
                window = &BATTLE_WINDOWS(BATTLE)[win * 3 + 2];
                layout = &data_ov002_0225a268[win * 3 + 2];
                copyWindowLayout(layout, window);
                initTextCanvas(window);
                if (BATTLE_STATUS->nextExp[slot] <= 0) {
                    text[0] = 0xFFEE;
                    text[5] = 0x18;
                    text[6] = 0xFFEE;
                    text[7] = 0xFFFF;
                    text[4] = text[5];
                    text[3] = text[4];
                    text[2] = text[3];
                    text[1] = text[2];
                } else {
                    formatNumber(BATTLE_STATUS->nextExp[slot], 5, text, 0);
                }
                printTextToCanvas(window, text, 0, 0x270F);
                drawWindowImage(layout->x, layout->y, window);
                {
                    handle = slot + 0x80;
                    win++;
                    queueSlotSprite(0x162U, data_ov002_02258bac[slot][0], data_ov002_02258bac[slot][1], 5, 0, handle);
                    showSlotSprite(handle);
                    setSlotSpritePriority(handle, 1);
                }
                slot = (u8) (slot + 1);
            }
            queueSlotSprite(0x159U, 0x10, 0x10, 0xF, 0, 0);
            showSlotSprite(0);
            setSlotSpriteAnimation(0, 0U);
            count = 0;
            for (iExp = 0; iExp < 8; iExp++) {
                if (BATTLE_EXP->values[iExp] > 0) {
                    handle = count + 1;
                    queueSlotSprite(data_ov002_02258b18[iExp], 0x10, (s16) ((count * 0x10) + 0x20), 0xF, 0, handle);
                    showSlotSprite(handle);
                    window = &BATTLE_WINDOWS(BATTLE)[count + 0x12];
                    layout = &data_ov002_0225a02c[count];
                    copyWindowLayout(layout, window);
                    initTextCanvas(window);
                    text[0] = 0;
                    formatNumber(BATTLE_EXP->values[iExp], 5, &text[1], 0);
                    for (k = 1; k < 6; k++) {
                        if (text[k] != 0) {
                            (text + k)[-1] = 0x17;
                            break;
                        }
                    }
                    printTextToCanvas(window, text, 0, 0x270F);
                    drawWindowImage(layout->x, layout->y, window);
                    count++;
                    if (count >= 5) {
                        break;
                    }
                }
            }
            window = &BATTLE_WINDOWS(BATTLE)[23];
            layout = &data_ov002_0225a108;
            copyWindowLayout(layout, window);
            initTextCanvas(window);
            text[0] = 0;
            formatNumber(BATTLE_STATUS->exp, 6, &text[1], 0);
            for (k = 1; k < 7; k++) {
                if (text[k] != 0) {
                    (text + k)[-1] = 0x17;
                    break;
                }
            }
            printTextToCanvas(window, text, 0, 0x270F);
            drawWindowImage(layout->x, layout->y, window);
            queueSlotSprite(0x159U, 0xA0, 0x10, 0xF, 0, 6);
            showSlotSprite(6);
            setSlotSpriteAnimation(6, 1U);
            window = &BATTLE_WINDOWS(BATTLE)[24];
            layout = &data_ov002_0225a134;
            copyWindowLayout(layout, window);
            initTextCanvas(window);
            text[0] = 0;
            formatNumber(BATTLE->bits, 5, &text[1], 0);
            for (k = 1; k < 6; k++) {
                if (text[k] != 0) {
                    (text + k)[-1] = 0x17;
                    break;
                }
            }
            printTextToCanvas(window, text, 0, 0x270F);
            drawWindowImage(layout->x, layout->y, window);
            queueSlotSprite(0x159U, 0xA0, 0x30, 0xF, 0, 7);
            showSlotSprite(7);
            setSlotSpriteAnimation(7, 2U);
            window = &BATTLE_WINDOWS(BATTLE)[25];
            layout = &data_ov002_0225a160;
            copyWindowLayout(layout, window);
            initTextCanvas(window);
            text[0] = 0;
            formatNumber(BATTLE->exp, 5, &text[1], 0);
            for (k = 1; k < 6; k++) {
                if (text[k] != 0) {
                    (text + k)[-1] = 0x17;
                    break;
                }
            }
            printTextToCanvas(window, text, 0, 0x270F);
            drawWindowImage(layout->x, layout->y, window);
            queueSlotSprite(0x159U, 0x10, 0x78, 0xF, 0, 8);
            showSlotSprite(8);
            setSlotSpriteAnimation(8, 3U);
            for (i = 0; i < 5; i++) {
                u32 woff;
                u32 loff;
                u16 sprite;
                if (BATTLE_ITEMS->items[i] == 0xFFFF) {
                    break;
                }
                size = getItemCategory(BATTLE_ITEMS->items[i]);
                if (size == 0) {
                    sprite = 0x3D2;
                } else if (size == 4) {
                    sprite = 0x3D3;
                } else {
                    sprite = 0x3D1;
                }
                handle = i + 9;
                queueSlotSprite(sprite, 0x10, 0x88 + i * 0x10, 3, 0, handle);
                showSlotSprite(handle);
                if (size >= 1 && size <= 3) {
                    setSlotSpriteAnimation(handle, (u16) (size - 1));
                }
                woff   = i * 0x28;
                loff   = i * 0x2C;
                window = (struct TextWindow *) ((u8 *) BATTLE_WINDOWS(BATTLE) + (woff + 0x410));
                layout = (struct WindowLayout *) ((u8 *) &data_ov002_0225a02c[0] + (loff + 0x160));
                copyWindowLayout(layout, window);
                initTextCanvas(window);
                printTextToCanvas(window, getItemName((s16) BATTLE_ITEMS->items[i]), 0, 0x270F);
                drawWindowImage(layout->x, layout->y, window);
            }
            setMainSpritesBgPriority(0);
            setSubSpritesBgPriority(1);
            setBattleMainBlend(2, 0x38, 0x10, 2);
            setBattleSubBlend(1, 0x34, 0x10, 4);
            task->step  = 3;
            task->unk48 = 0x3C;
            break;
        }
        case 3: {

            task->unk48--;
            if (task->unk48 > 0) {
                if (task->unk48 == 0x38) {
                    count = 0;
                    for (i = 0; i <= LAST_ALLY_UNIT; i++) {
                        unitIndex = BATTLE->unitOrder[0][i];
                        if (unitIndex != -1) {
                            unit  = &BATTLE->units[unitIndex];
                            stats = &unit->stats;
                            if (count <= 2 && stats->hp <= 0) {
                                shiftSubPalette((s16) (((count + 2) * 0x10) + 0x900), 0x10, -0xB);
                                markSubPalettesDirty();
                            }
                            count = (u8) (count + 1);
                        }
                        if (count >= 2) {
                            break;
                        }
                    }
                }
                break;
            }
            task->step = 4;
            queueSlotSprite(0x158U, 0xB8, 0, 0xF, 0, 0xE);
            showSlotSprite(0xE);
            queueDelayedSound(0x32, 0);
            /* fall through */
        }
        case 4: {
            if ((getPadPressed() & 0x201) || isSpriteTapped(0xE) == 1) {
                if (BATTLE_STATUS->exp <= 0) {
                    s32 offset;
                    s32 i;
                    s8 unitIndex;
                    s32 j;

                    slot = 0;
                    for (i = 0; i <= LAST_ALLY_UNIT; i++) {
                        unitIndex = BATTLE->unitOrder[0][i];
                        if (unitIndex == -1) {
                            continue;
                        }
                        if (BATTLE_STATUS->levelUpFlags[slot] > 0) {
                            for (j = 0x12, offset = 0x2D0; j <= 0x1E; j++, offset += 0x28) {
                                freeWindowImage((struct TextWindow *) ((u8 *) BATTLE_WINDOWS(BATTLE) + offset));
                            }
                            clearMainBgRect(0, 0, 0, 0x20, 0x18, 0);
                            for (j = 0; j <= 0xD; j++) {
                                releaseSlotSprite(j);
                            }
                            bg = &BATTLE->unk1534;
                            freeBattleBgGraphics(&bg->gfx);
                            popSubVramToMark(1, bg->unk218);
                            clearMainBgRect(1, 0, 0, 0x20, 0x18, 0);
                            loadMainFontEntry(1, 2, 0xD);
                            loadMainFontEntry(4, 3, 0xE);
                            loadMainFontEntry(5, 4, 0xC);
                            startMenuDisplaysTask();
                            setMainWindowBackgrounds(0, 1);
                            loadMainGfxFileOnCurrentBg(getBgGraphicsFiles(0x35), 0xF, -1, 0xF);
                            params.flags          = 0;
                            params.x              = 0;
                            params.y              = 0;
                            params.unk8           = 0;
                            params.unkA           = 0;
                            params.unk10          = 0;
                            params.unk12          = 0;
                            params.unk14          = 0;
                            params.unk16          = 0;
                            params.unk18          = 0;
                            params.callback       = NULL;
                            params.gfxSlot        = 0xF;
                            params.width          = 0x20;
                            params.height         = 0x18;
                            BATTLE_STATUS->window = createWindow(&params);
                            queueDelayedSound(9, 0);
                            BATTLE_STATUS->statusShown = 0;
                            BATTLE_STATUS->statusUnit  = unitIndex;
                            task->step                 = 5;
                            break;
                        }
                        slot = (u8) (slot + 1);
                    }
                    if (i > LAST_ALLY_UNIT) {
                        fadeOutMainPalette(0, 0x100, 0, 0, 4);
                        fadeOutMainPalette(0x900, 0x100, 0, 0, 4);
                        fadeOutMainPalette(0xA00, 0x800, 0, 0, 4);
                        fadeOutSubPalette(0, 0x100, 0, 0, 4);
                        fadeOutSubPalette(0x900, 0x100, 0, 0, 4);
                        fadeOutSubPalette(0xA00, 0x800, 0, 0, 4);
                        task->unk48 = 0x3C;
                        task->step  = 7;
                    }
                } else {
                    union Fixed16 dy;
                    s32 bit;
                    s16 x;
                    s16 y;
                    s32 exp;

                    stopSound();
                    slot = 0;
                    for (i = 0; i <= LAST_ALLY_UNIT; i++) {
                        unitIndex = BATTLE->unitOrder[0][i];
                        if (unitIndex == -1) {
                            continue;
                        }
                        unit  = &BATTLE->units[unitIndex];
                        stats = &unit->stats;
                        if (stats->hp > 0) {
                            exp = BATTLE_STATUS->exp;
                            for (iExp = 0; iExp < (s32) BATTLE_STATUS->levelUps[slot]; iExp++) {
                                stats->unk06[0]++;
                                addLevelUpStatGains(unit->unk04, (s16 *) &BATTLE_STATUS->stats[slot]);
                                exp -= BATTLE_STATUS->nextExp[slot];
                                BATTLE_STATUS->nextExp[slot] = getLevelUpExpById(unit->unk04, stats->unk06[0]);
                            }
                            if (BATTLE_STATUS->nextExp[slot] > 0) {
                                BATTLE_STATUS->nextExp[slot] -= exp;
                                if (BATTLE_STATUS->nextExp[slot] < 0) {
                                    BATTLE_STATUS->nextExp[slot] = 0;
                                }
                            }
                            if (BATTLE_STATUS->levelUps[slot] != 0) {
                                window        = &BATTLE_WINDOWS(BATTLE)[slot * 3 + 1];
                                layout        = &data_ov002_0225a268[slot * 3 + 1];
                                window->unk1C = allocVramTransferData((window->width * window->height) << 5);
                                window->unk20 = allocVramTransferData(window->width * window->height * 2);
                                clearTextCanvas(window);
                                if (BATTLE_STATUS->nextExp[slot] <= 0) {
                                    text[0] = 0xFFEE;
                                    formatNumber(stats->unk06[0], 2, &text[1], 0);
                                    if (text[2] == 0xFFFF) {
                                        text[2] = 0xFFEE;
                                        text[3] = 0xFFFF;
                                    } else {
                                        text[3] = 0xFFEE;
                                        text[4] = 0xFFFF;
                                    }
                                } else {
                                    formatNumber(stats->unk06[0], 2, text, 0);
                                }
                                printTextToCanvas(window, text, 0, 0x270F);
                                drawWindowImage(layout->x, layout->y, window);
                                if (slot <= 2) {
                                    x = data_ov002_02258a4c[slot][0];
                                    y = data_ov002_02258a4c[slot][1] - 0x10;
                                } else {
                                    x = data_ov002_02258bac[slot][0] + 0x28;
                                    y = data_ov002_02258bac[slot][1] + 0x10;
                                }
                                bit = 1 << slot;
                                if (!(BATTLE_STATUS->shownActors & bit)) {
                                    handle = slot + 0x86;
                                    queueSlotSprite(0x13F, x, y, 6, 0, handle);
                                    BATTLE_STATUS->shownActors |= bit;
                                    showSlotSprite(handle);
                                } else {
                                    handle = slot + 0x86;
                                    setSlotSpritePosition(handle, x, y);
                                }
                                dx.value = 0;
                                dy.value = -0x4000;
                                moveSlotSprite(0, handle, dx, dy, 0x1E, 0);
                                queueDelayedSound(0x33, 0);
                                if (slot <= 2) {
                                    actor = getSubActor(BATTLE_STATUS->actorIds[slot]);
                                    if (actor->animation != 0x11) {
                                        fixSubActorFacing(BATTLE_STATUS->actorIds[slot]);
                                        setActorAnimation(actor, 0x11);
                                    }
                                    BATTLE_STATUS->actorTimers[slot] = 0x1E;
                                }
                            }
                            window        = &BATTLE_WINDOWS(BATTLE)[slot * 3 + 2];
                            layout        = &data_ov002_0225a268[slot * 3 + 2];
                            window->unk1C = allocVramTransferData((window->width * window->height) << 5);
                            window->unk20 = allocVramTransferData(window->width * window->height * 2);
                            clearTextCanvas(window);
                            if (BATTLE_STATUS->nextExp[slot] <= 0) {
                                text[0] = 0xFFEE;
                                text[5] = 0x18;
                                text[6] = 0xFFEE;
                                text[7] = 0xFFFF;
                                text[4] = text[5];
                                text[3] = text[4];
                                text[2] = text[3];
                                text[1] = text[2];
                            } else {
                                formatNumber(BATTLE_STATUS->nextExp[slot], 5, text, 0);
                            }
                            printTextToCanvas(window, text, 0, 0x270F);
                            drawWindowImage(layout->x, layout->y, window);
                        }
                        slot = (u8) (slot + 1);
                    }
                    BATTLE_STATUS->exp = 0;
                }
            } else if (BATTLE_STATUS->exp > 0) {
                union Fixed16 dy;
                s32 bit;
                s16 x;
                s16 y;

                slot = 0;
                for (i = 0; i <= LAST_ALLY_UNIT; i++) {
                    unitIndex = BATTLE->unitOrder[0][i];
                    if (unitIndex == -1) {
                        break;
                    }
                    unit  = &BATTLE->units[unitIndex];
                    stats = &unit->stats;
                    if (stats->hp > 0 && BATTLE_STATUS->nextExp[slot] > 0) {
                        BATTLE_STATUS->nextExp[slot]--;
                        if (BATTLE_STATUS->nextExp[slot] <= 0) {
                            if (BATTLE_STATUS->levelUps[slot] != 0) {
                                stats->unk06[0]++;
                                addLevelUpStatGains(unit->unk04, (s16 *) &BATTLE_STATUS->stats[slot]);
                                BATTLE_STATUS->nextExp[slot] = getLevelUpExpById(unit->unk04, stats->unk06[0]);
                                BATTLE_STATUS->levelUps[slot]--;
                                window        = &BATTLE_WINDOWS(BATTLE)[slot * 3 + 1];
                                layout        = &data_ov002_0225a268[slot * 3 + 1];
                                window->unk1C = allocVramTransferData((window->width * window->height) << 5);
                                window->unk20 = allocVramTransferData(window->width * window->height * 2);
                                clearTextCanvas(window);
                                if (BATTLE_STATUS->nextExp[slot] <= 0) {
                                    text[0] = 0xFFEE;
                                    formatNumber(stats->unk06[0], 2, &text[1], 0);
                                    if (text[2] == 0xFFFF) {
                                        text[2] = 0xFFEE;
                                        text[3] = 0xFFFF;
                                    } else {
                                        text[3] = 0xFFEE;
                                        text[4] = 0xFFFF;
                                    }
                                } else {
                                    formatNumber(stats->unk06[0], 2, text, 0);
                                }
                                printTextToCanvas(window, text, 0, 0x270F);
                                drawWindowImage(layout->x, layout->y, window);
                                if (slot <= 2) {
                                    x = data_ov002_02258a4c[slot][0];
                                    y = data_ov002_02258a4c[slot][1] - 0x10;
                                } else {
                                    x = data_ov002_02258bac[slot][0] + 0x28;
                                    y = data_ov002_02258bac[slot][1] + 0x10;
                                }
                                bit = 1 << slot;
                                if (!(BATTLE_STATUS->shownActors & bit)) {
                                    handle = slot + 0x86;
                                    queueSlotSprite(0x13F, x, y, 6, 0, handle);
                                    BATTLE_STATUS->shownActors |= bit;
                                    showSlotSprite(handle);
                                } else {
                                    handle = slot + 0x86;
                                    setSlotSpritePosition(handle, x, y);
                                }
                                dx.value = 0;
                                dy.value = -0x4000;
                                moveSlotSprite(0, handle, dx, dy, 0x1E, 0);
                                queueDelayedSound(0x33, 0);
                                if (slot <= 2) {
                                    actor = getSubActor(BATTLE_STATUS->actorIds[slot]);
                                    if (actor->animation != 0x11) {
                                        fixSubActorFacing(BATTLE_STATUS->actorIds[slot]);
                                        setActorAnimation(actor, 0x11);
                                    }
                                    BATTLE_STATUS->actorTimers[slot] = 0x1E;
                                }
                            } else {
                                BATTLE_STATUS->nextExp[slot] = 0;
                            }
                        }
                        window        = &BATTLE_WINDOWS(BATTLE)[slot * 3 + 2];
                        layout        = &data_ov002_0225a268[slot * 3 + 2];
                        window->unk1C = allocVramTransferData((window->width * window->height) << 5);
                        window->unk20 = allocVramTransferData(window->width * window->height * 2);
                        clearTextCanvas(window);
                        if (BATTLE_STATUS->nextExp[slot] <= 0) {
                            text[5] = 0x18;
                            text[0] = 0xFFEE;
                            text[7] = 0xFFFF;
                            text[6] = 0xFFEE;
                            text[4] = text[5];
                            text[3] = text[4];
                            text[2] = text[3];
                            text[1] = text[2];
                        } else {
                            formatNumber(BATTLE_STATUS->nextExp[slot], 5, text, 0);
                        }
                        printTextToCanvas(window, text, 0, 0x270F);
                        drawWindowImage(layout->x, layout->y, window);
                    }
                    slot = (u8) (slot + 1);
                }
                BATTLE_STATUS->exp--;
                if (BATTLE_STATUS->exp == 0) {
                    stopSound();
                }
            }
            break;
        }
        case 5:
            showBattleResultStatus(BATTLE_STATUS->statusUnit);
            task->step = 6;
            /* fall through */
        case 6: {
            if ((getPadPressed() & 0x201) || isSpriteTapped(0xE) == 1) {

                slot = 0;
                for (i = 0; i <= LAST_ALLY_UNIT; i++) {
                    unitIndex = BATTLE->unitOrder[0][i];
                    if (unitIndex == -1) {
                        continue;
                    }
                    if (BATTLE_STATUS->levelUpFlags[slot] > 0) {
                        queueDelayedSound(9, 0);
                        showBattleResultStatus(unitIndex);
                        break;
                    }
                    slot = (u8) (slot + 1);
                }
                if (i > LAST_ALLY_UNIT) {
                    fadeOutMainPalette(0, 0x100, 0, 0, 4);
                    fadeOutMainPalette(0x900, 0x100, 0, 0, 4);
                    fadeOutMainPalette(0xA00, 0x800, 0, 0, 4);
                    fadeOutSubPalette(0, 0x100, 0, 0, 4);
                    fadeOutSubPalette(0x900, 0x100, 0, 0, 4);
                    fadeOutSubPalette(0xA00, 0x800, 0, 0, 4);
                    task->unk48 = 0x3C;
                    task->step  = 7;
                }
            }
            break;
        }
        case 7: {
            s32 i;

            task->unk48--;
            if (task->unk48 > 0) {
                break;
            }
            endTaskById(BATTLE_MAP_SCROLL.taskId);
            slot = 0;
            for (i = 0; i <= LAST_ALLY_UNIT; i++) {
                if (BATTLE->unitOrder[0][i] == -1) {
                    break;
                }
                if (findSpriteSlot(slot + 0x80) != NULL) {
                    releaseSlotSprite(slot + 0x80);
                }
                slot = (u8) (slot + 1);
            }
            for (i = 0; i <= 0xD; i++) {
                releaseSlotSprite(i);
            }
            freeMainSprites();
            freeSubSprites();
            deleteSubActors();
            endSubActorTask();
            if (BATTLE_STATUS->statusShown == 1) {
                freeStatusWindowSprites(0);
                freeStatusWindowSprites(1);
                closeStatusWindow(0);
                closeStatusWindow(1);
                releaseMenuDisplays();
                closeWindow(BATTLE_STATUS->window);
                releaseMainGfxSlotsWithFile(1);
                releaseMainGfxSlotsWithFile(4);
                releaseMainGfxSlotsWithFile(5);
            } else {
                bg = &BATTLE->unk1534;
                freeBattleBgGraphics(&bg->gfx);
                popSubVramToMark(1, bg->unk218);
                clearMainBgRect(1, 0, 0, 0x20, 0x18, 0);
            }
            bg = &BATTLE->unk1318;
            freeBattleBgGraphics(&bg->gfx);
            popSubVramToMark(0, bg->unk218);
            for (i = 0; i < 0x38; i++) {
                freeWindowImage(&BATTLE_WINDOWS(BATTLE)[i]);
            }
            releaseMainGfxSlotsWithFile(0);
            releaseMainGfxSlotsWithFile(2);
            releaseMainGfxSlotsWithFile(1);
            releaseSubGfxSlotsWithFile(0);
            releaseSubGfxSlotsWithFile(2);
            releaseSubGfxSlotsWithFile(1);
            releaseSubGfxSlotsWithFile(4);
            releaseSubGfxSlotsWithFile(5);
            freeTextBank();
            applyBattleResultsToSave();
            freeAllGfxSlotBuffers();
            task->phase = 0x12;
            break;
        }
        case 8:
            if (task->unk48 > 0) {
                task->unk48--;
            } else {
                fadeOutMainPalette(0, 0x100, 0, 0, 4);
                fadeOutMainPalette(0x900, 0x100, 0, 0, 4);
                fadeOutMainPalette(0xA00, 0x800, 0, 0, 4);
                fadeOutSubPalette(0, 0x100, 0, 0, 4);
                fadeOutSubPalette(0x900, 0x100, 0, 0, 4);
                fadeOutSubPalette(0xA00, 0x800, 0, 0, 4);
                task->unk48 = 0x3C;
                task->step  = 9;
            }
            break;
        case 9:
            if (task->unk48 > 0) {
                task->unk48--;
            } else {
                freeBattleResources();
                applyBattleResultsToSave();
                task->phase = 0x12;
            }
            break;
    }
    {
        for (i = 0; i < 3; i++) {
            if (BATTLE_STATUS->actorTimers[i] >= 0) {
                BATTLE_STATUS->actorTimers[i]--;
                if (BATTLE_STATUS->actorTimers[i] < 0) {
                    actor = getSubActor(BATTLE_STATUS->actorIds[i]);
                    fixSubActorFacing(BATTLE_STATUS->actorIds[i]);
                    setActorAnimation(actor, 7);
                }
            }
        }
    }
}

/* Shows an ally's post-battle status in the status window, updating its stats and level and showing
 * any skill it learned. */
void showBattleResultStatus(s8 unitIndex) {
    struct TextWindow window;
    struct StatusParams params;
    struct StatusParams params2;
    u16 text[28];
    struct BattleUnit *unit;
    u8 le;
    u8 slot;
    u8 learned;
    struct Digimon *digimon;
    u16 *textPtr;
    u16 *namePtr;
    struct BattleStats *stats;
    s32 turned;
    s32 i;
    s32 j;
    struct SpeciesData *species;

    slot = 0;
    for (i = 0; i <= LAST_ALLY_UNIT; slot++, i++) {
        if (unitIndex == BATTLE->unitOrder[0][i]) {
            break;
        }
    }
    unit    = &BATTLE->units[unitIndex];
    stats   = &unit->stats;
    species = (struct SpeciesData *) loadSpeciesData(stats->id);
    digimon = (struct Digimon *) getDigimon(unit->unk04);
    memcpy(&BATTLE_STATUS->digimon[0], digimon, sizeof(struct Digimon));
    memcpy(&BATTLE_STATUS->digimon[1], digimon, sizeof(struct Digimon));
    for (turned = 0x10; turned <= 0x15; turned++) {
        releaseSlotSprite(turned);
    }
    fillWindowMap24(BATTLE_STATUS->window, data_ov002_02258ca4.x, data_ov002_02258ca4.y, data_ov002_02258ca4.window.width,
                    data_ov002_02258ca4.window.height, 0);
    learned                         = 0xFF;
    BATTLE_STATUS->digimon[0].hp    = stats->hp;
    BATTLE_STATUS->digimon[0].mp    = (s16) stats->mp;
    BATTLE_STATUS->digimon[1].level = stats->unk06[0];
    for (i = 0; i < 4; i++) {
        if (BATTLE_STATUS->digimon[0].level < ((u8 *) &species->unk34)[i] &&
            ((u8 *) &species->unk34)[i] <= BATTLE_STATUS->digimon[1].level) {
            learned = (u8) i;
        }
    }
    BATTLE_STAT(0) += BATTLE_STATUS->digimon[0].maxHp;
    if (BATTLE_STAT(0) > 0x270F) {
        BATTLE_STAT(0) = 0x270F;
    }
    if (BATTLE_STATUS->digimon[1].maxHp < BATTLE_STAT(0)) {
        queueSlotSprite(0x3D0, 0xB4, 0x40, 2, 0, 0x10);
        showSlotSprite(0x10);
    }
    BATTLE_STATUS->digimon[1].maxHp = BATTLE_STAT(0);
    BATTLE_STATUS->digimon[1].hp    = BATTLE_STATUS->digimon[1].maxHp;
    BATTLE_STAT(1) += BATTLE_STATUS->digimon[0].maxMp;
    if (BATTLE_STAT(1) > 0x270F) {
        BATTLE_STAT(1) = 0x270F;
    }
    if (BATTLE_STATUS->digimon[1].maxMp < BATTLE_STAT(1)) {
        queueSlotSprite(0x3D0, 0xEC, 0x40, 2, 0, 0x11);
        showSlotSprite(0x11);
    }
    BATTLE_STATUS->digimon[1].maxMp = BATTLE_STAT(1);
    BATTLE_STATUS->digimon[1].mp    = BATTLE_STATUS->digimon[1].maxMp;
    BATTLE_STAT(2) += BATTLE_STATUS->digimon[0].attack;
    if (BATTLE_STAT(2) > 0x3E7) {
        BATTLE_STAT(2) = 0x3E7;
    }
    if (BATTLE_STATUS->digimon[1].attack < BATTLE_STAT(2)) {
        queueSlotSprite(0x3D0, 0xD0, 0x50, 2, 0, 0x12);
        showSlotSprite(0x12);
    }
    BATTLE_STATUS->digimon[1].attack = BATTLE_STAT(2);
    BATTLE_STAT(3) += BATTLE_STATUS->digimon[0].defense;
    if (BATTLE_STAT(3) > 0x3E7) {
        BATTLE_STAT(3) = 0x3E7;
    }
    if (BATTLE_STATUS->digimon[1].defense < BATTLE_STAT(3)) {
        queueSlotSprite(0x3D0, 0xD0, 0x60, 2, 0, 0x13);
        showSlotSprite(0x13);
    }
    BATTLE_STATUS->digimon[1].defense = BATTLE_STAT(3);
    BATTLE_STAT(4) += BATTLE_STATUS->digimon[0].spirit;
    if (BATTLE_STAT(4) > 0x3E7) {
        BATTLE_STAT(4) = 0x3E7;
    }
    if (BATTLE_STATUS->digimon[1].spirit < BATTLE_STAT(4)) {
        queueSlotSprite(0x3D0, 0xD0, 0x70, 2, 0, 0x14);
        showSlotSprite(0x14);
    }
    BATTLE_STATUS->digimon[1].spirit = BATTLE_STAT(4);
    BATTLE_STAT(5) += BATTLE_STATUS->digimon[0].speed;
    if (BATTLE_STAT(5) > 0x3E7) {
        BATTLE_STAT(5) = 0x3E7;
    }
    if (BATTLE_STATUS->digimon[1].speed < BATTLE_STAT(5)) {
        queueSlotSprite(0x3D0, 0xD0, 0x80, 2, 0, 0x15);
        showSlotSprite(0x15);
    }
    BATTLE_STATUS->digimon[1].speed = BATTLE_STAT(5);
    queueSlotSprite(0x20E, 0x78, 0x60, 2, 0, 0xF);
    showSlotSprite(0xF);
    if (BATTLE_STATUS->statusShown == 0) {
        params.window  = BATTLE_STATUS->window;
        params.x       = 2;
        params.y       = 0xA;
        params.unk6    = 2;
        params.unk8    = 6;
        params.digimon = &BATTLE_STATUS->digimon[0];
        params.unk10   = 2;
        params.unk12   = 3;
        params.unk14   = 4;
        params.unk16   = 0xB;
        params.unk22   = 0;
        params.unk24   = 0;
        params.unk26   = BATTLE->unk1534.unk218;
        params.unk28   = 2;
        params.unk2A   = 0;
        params.unk2C   = 0;
        drawStatusWindow(0, &params);
        params2.window  = BATTLE_STATUS->window;
        params2.x       = 0x11;
        params2.y       = 0xA;
        params2.unk6    = 0x11;
        params2.unk8    = 6;
        params2.digimon = &BATTLE_STATUS->digimon[1];
        params2.unk10   = 2;
        params2.unk12   = 3;
        params2.unk14   = 4;
        params2.unk16   = 0xB;
        params2.unk22   = 0;
        params2.unk24   = 0;
        params2.unk26   = BATTLE->unk1534.unk218 + ((s32(*)(s32)) getStatusWindowTileCount)(1);
        params2.unk28   = 2;
        params2.unk2A   = 0;
        params2.unk2C   = 0;
        drawStatusWindow(1, &params2);
        BATTLE_STATUS->statusShown = 1;
    } else {
        updateStatusWindow(0, &BATTLE_STATUS->digimon[0]);
        updateStatusWindow(1, &BATTLE_STATUS->digimon[1]);
    }
    if (learned != 0xFF) {
        loadTextBank(7);
        textPtr = (u16 *) getTextBankText(0x39);
        le      = 0;
        while (*textPtr != 0xFFF0) {
            text[le++] = *textPtr++;
        }
        namePtr = (u16 *) getSkillName((s16) species->skills[learned]);
        while (*namePtr != 0xFFFF) {
            text[le++] = *namePtr++;
        }
        textPtr++;
        while (*textPtr != 0xFFFF) {
            text[le++] = *textPtr++;
        }
        text[le] = *textPtr;
        copyWindowLayout(&data_ov002_02258ca4, &window);
        window.unkA = 0xFA;
        initTextCanvas(&window);
        printRawText(&window, text);
        drawWindowPictureBg2(&window, data_ov002_02258ca4.x, data_ov002_02258ca4.y, BATTLE_STATUS->window);
    }
    BATTLE_STATUS->levelUps[slot]     = 0;
    BATTLE_STATUS->levelUpFlags[slot] = 0;
}

/* Applies the battle's results to the save: the Digimon's HP, MP, level, experience and stress, the
 * party, item counts, dropped items and food. */
void applyBattleResultsToSave(void) {
    s32 i;
    s32 j;
    BOOL third;
    s32 party[10];
    s32 *partyIds;
    struct BattleUnit *unit;
    struct BattleStats *stats;
    struct Digimon *digimon;
    struct SpeciesData *species;
    struct BattleCount *counts;
    struct BattleCount *copies;

    third = FALSE;
    if (isEveryThirdCall() == 1) {
        third = TRUE;
    }
    addMoney(BATTLE->bits);
    for (i = 0; i <= LAST_ALLY_UNIT; unit++, i++) {
        s8 unitIndex = BATTLE->unitOrder[0][i];
        if (unitIndex != -1) {
            unit    = &BATTLE->units[unitIndex];
            stats   = &unit->stats;
            digimon = (struct Digimon *) getDigimon(unit->unk04);
            if (stats->hp <= 0) {
                digimon->hp = 1;
            } else {
                digimon->hp = stats->hp;
            }
            digimon->mp = (s16) stats->mp;
            if (digimon->level < stats->unk06[0]) {
                digimon->maxHp   = ((struct BattleLevelStatsTable *) BATTLE)->stats[i].maxHp;
                digimon->hp      = digimon->maxHp;
                digimon->maxMp   = ((struct BattleLevelStatsTable *) BATTLE)->stats[i].maxMp;
                digimon->mp      = digimon->maxMp;
                digimon->attack  = ((struct BattleLevelStatsTable *) BATTLE)->stats[i].attack;
                digimon->defense = ((struct BattleLevelStatsTable *) BATTLE)->stats[i].defense;
                digimon->spirit  = ((struct BattleLevelStatsTable *) BATTLE)->stats[i].spirit;
                digimon->speed   = ((struct BattleLevelStatsTable *) BATTLE)->stats[i].speed;
                species          = (struct SpeciesData *) loadSpeciesData(stats->id);
                for (j = 0; j < 4; j++) {
                    u8 level = ((u8 *) &species->unk34)[j];
                    if (digimon->level < level && level <= stats->unk06[0]) {
                        digimon->skills[j] = species->skills[j];
                    }
                }
                addLevelUpScore(digimon->level, stats->unk06[0]);
                digimon->level = stats->unk06[0];
            }
            addDigimonUnk72(digimon->id, (s16) (stats->unkBC - digimon->unk72));
            if (third == 1) {
                stats->unkBA++;
            }
            if (stats->unkBA > 100) {
                stats->unkBA = 100;
            }
            addDigimonUnk70(digimon->id, (s16) (stats->unkBA - digimon->unk70));
        }
    }
    for (i = 0; i < 10; i++) {
        party[i] = 0;
    }
    for (i = 0; i < 6; i++) {
        s8 unitIndex = BATTLE->unitOrder[0][i];
        if (unitIndex != -1) {
            unit = &BATTLE->units[unitIndex];
            for (j = 0; j < 5; j++) {
                if (unit->unk01 & (0x10 >> j)) {
                    if (i < 3) {
                        party[j] = unit->unk04;
                    } else {
                        (party + 3)[j] = unit->unk04;
                    }
                    break;
                }
            }
        }
    }
    if (isBattleFlag0x8Set()) {
        partyIds = getPartySlots();
        for (i = 5; i <= 7; i++) {
            party[i] = partyIds[i];
        }
    }
    copyPartyToSave(party);
    counts = ((struct BattleCounts *) BATTLE)->counts;
    copies = ((struct BattleCounts *) BATTLE)->copies;
    for (i = 0; i < 50; i++) {
        if (copies->id == 0xFFFF) {
            break;
        }
        if (counts->id == copies->id) {
            adjustItemStock(counts->id, (s16) (counts->count - copies->count));
            counts++;
            copies++;
        } else {
            adjustItemStock(copies->id, (s16) (-copies->count));
            copies++;
        }
    }
    for (i = 0; i < 5; i++) {
        if (((struct BattleRewardItems *) BATTLE)->items[i] != 0xFFFF) {
            addItem(((struct BattleRewardItems *) BATTLE)->items[i], 1);
        }
    }
    addFood(BATTLE->exp);
}

/* Frees the battle's backgrounds, characters, sprites, panels, windows and text bank, and ends its
 * map scroll task. */
void freeBattleResources(void) {
    struct BattleBg *bg;
    s32 i;

    bg = &BATTLE->unk088C;
    freeBattleBgGraphics(&bg->gfx);
    popMainVramToMark(1, bg->unk218);
    bg = &BATTLE->unk0AA8;
    freeBattleBgGraphics(&bg->gfx);
    popMainVramToMark(0, bg->unk218);
    bg = &BATTLE->unk0CC4;
    freeBattleBgGraphics(&bg->gfx);
    popMainVramToMark(1, bg->unk218);
    bg = &BATTLE->unk0EE0;
    freeBattleBgGraphics(&bg->gfx);
    popMainVramToMark(1, bg->unk218);
    bg = &BATTLE->unk1750;
    freeBattleBgGraphics(&bg->gfx);
    popMainVramToMark(1, bg->unk218);
    popSubVramToMark(2, BATTLE->unk196C.unk218);
    cleanupBattleSubScreen();
    removeAllMainBattleChrs();
    removeAllSubBattleChrs();
    endBattleChrs();
    endTaskById(BATTLE_MAP_SCROLL.taskId);
    for (i = 0; i < 0x100; i++) {
        if (findSpriteSlot(i) != NULL) {
            releaseSlotSprite(i);
        }
    }
    closeFirstUnitPanel();
    for (i = 4; i >= 0; i--) {
        closeUnitPanel((u8) i);
    }
    for (i = 0; i < 8; i++) {
        hideUnitPanel(getUnitPanel((u8) i)->unit);
    }
    freeDisplayedUnitPanels();
    releaseMainGfxSlot(1);
    releaseMainGfxSlot(2);
    releaseMainGfxSlot(3);
    releaseMainGfxSlot(4);
    freeMainSprites();
    freeSubSprites();
    for (i = 0; i < 0x38; i++) {
        freeWindowImage(&BATTLE_WINDOWS(BATTLE)[i]);
    }
    freeTextBank();
    freeAllGfxSlotBuffers();
}

/* The link battle's result screen state at the end of Battle, and its wins
 * and losses shown on it. */
struct BattleLinkState {
    u8 pad0[0x6FC8];
    u8 unk6FC8;
    s8 unk6FC9;
    u8 unk6FCA;
    u8 unk6FCB;
    u8 unk6FCC;
    u8 unk6FCD;
    u8 unk6FCE;
    u8 unk6FCF;
};

struct BattleLinkRecords {
    u8 pad0[0x6FD0];
    u8 linkBattleLost;
    u8 unk6FD1;
    u16 wins;
    u16 losses;
};

#define BATTLE_LINK ((struct BattleLinkState *) BATTLE)
#define BATTLE_LINK_RECORDS ((struct BattleLinkRecords *) BATTLE)

extern struct WindowLayout data_ov002_02259e48;
extern struct WindowLayout data_ov002_02259e74;
extern struct WindowLayout data_ov002_02259ea0;
extern struct WindowLayout data_ov002_02259ecc;
extern struct WindowLayout data_ov002_02259ef8;
extern struct WindowLayout data_ov002_02259f24;
extern struct WindowLayout data_ov002_02259f50;
extern struct WindowLayout data_ov002_02259f7c;
extern struct WindowLayout data_ov002_02259fa8;
extern struct WindowLayout data_ov002_02259fd4;
extern struct WindowLayout data_ov002_0225a000;

/* The link battle's result screen: fades the battle out, builds the result
 * windows, lets the player choose how to report it, then fades it out and
 * frees it. */
void runLinkBattleResultFlow(struct BattleTask *task) {
    u16 text[10];
    struct ScreenCopy copy;
    struct BattleBg *bg;
    struct TextWindow *window;
    u32 addr;
    s32 money;
    u32 size;
    s32 i;
    s32 j;

    switch (task->step) {
        case 0:
            fadeOutMainPalette(0, 0x100, 0x7FFF, 0, 1);
            fadeOutMainPalette(0x900, 0x100, 0x7FFF, 0, 1);
            fadeOutMainPalette(0xA00, 0x800, 0x7FFF, 0, 1);
            fadeOutSubPalette(0, 0x100, 0x7FFF, 0, 1);
            fadeOutSubPalette(0x900, 0x100, 0x7FFF, 0, 1);
            fadeOutSubPalette(0xA00, 0x800, 0x7FFF, 0, 1);
            BATTLE_LINK->unk6FCF = 0;
            BATTLE_LINK->unk6FCE = 0;
            task->unk48          = 0x3C;
            task->step++;
            break;
        case 1:
            if (task->unk48 > 0) {
                task->unk48--;
                break;
            }
            playBgm(0x1E);
            bg = &BATTLE->unk088C;
            freeBattleBgGraphics(&bg->gfx);
            popMainVramToMark(1, bg->unk218);
            bg = &BATTLE->unk0AA8;
            freeBattleBgGraphics(&bg->gfx);
            popMainVramToMark(0, bg->unk218);
            bg = &BATTLE->unk0CC4;
            freeBattleBgGraphics(&bg->gfx);
            popMainVramToMark(1, bg->unk218);
            bg = &BATTLE->unk0EE0;
            freeBattleBgGraphics(&bg->gfx);
            popMainVramToMark(1, bg->unk218);
            bg = &BATTLE->unk1750;
            freeBattleBgGraphics(&bg->gfx);
            popMainVramToMark(1, bg->unk218);
            popSubVramToMark(2, BATTLE->unk196C.unk218);
            cleanupBattleSubScreen();
            removeAllMainBattleChrs();
            removeAllSubBattleChrs();
            endBattleChrs();
            endTaskById(BATTLE_MAP_SCROLL.taskId);
            for (i = 0; i < 0x100; i++) {
                if (findSpriteSlot(i) != NULL) {
                    releaseSlotSprite(i);
                }
            }
            closeFirstUnitPanel();
            for (i = 4; i >= 0; i--) {
                closeUnitPanel((u8) i);
            }
            for (i = 0; i < 8; i++) {
                hideUnitPanel(getUnitPanel((u8) i)->unit);
            }
            freeDisplayedUnitPanels();
            releaseMainGfxSlot(2);
            releaseMainGfxSlot(3);
            releaseMainGfxSlot(4);
            task->step++;
            break;
        case 2:
            setMainBgPriorities(0, 1, 2, 3);
            setSubBgPriorities(0, 1, 2, 3);
            setMainWindowBackgrounds(0, 1);
            bg = &BATTLE->unk1318;
            loadBattleBgGraphics(0x9F, &bg->gfx);
            bg->unk218 = loadSubBgChars(3, -1, bg->gfx.chars);
            size       = getPaletteSize((s32) bg->gfx.paletteFile, bg->gfx.palette);
            size       = (u32) (size << 0xF) >> 0x10;
            loadSubPalette(0xE0, size, (s32) bg->gfx.palette->pRawData);
            copy.bg        = 3;
            copy.unk2      = bg->unk218;
            copy.unk4      = 0xE;
            copy.x         = 0;
            copy.y         = 0;
            copy.srcX      = 0;
            copy.srcY      = 0;
            copy.width     = 0x20;
            copy.height    = 0x18;
            copy.src       = bg->gfx.screen->data;
            copy.srcWidth  = 0x40;
            copy.srcHeight = 0x20;
            copySubBgScreenAndFlush((u8 *) &copy);
            setSubBgOffset(0, 0, 0);
            setSubBgOffset(1, 0, 0);
            setSubBgOffset(2, 0, 0);
            setSubBgOffset(3, 0, 0);
            bg = &BATTLE->unk1534;
            loadBattleBgGraphics(0x9F, &bg->gfx);
            bg->unk218 = loadMainBgChars(3, -1, bg->gfx.chars);
            size       = getPaletteSize((s32) bg->gfx.paletteFile, bg->gfx.palette);
            size       = (u32) (size << 0xF) >> 0x10;
            loadMainPalette(0xE0, size, (s32) bg->gfx.palette->pRawData);
            copy.bg        = 3;
            copy.unk2      = bg->unk218;
            copy.unk4      = 0xE;
            copy.x         = 0;
            copy.y         = 0;
            copy.srcX      = 0;
            copy.srcY      = 0;
            copy.width     = 0x20;
            copy.height    = 0x18;
            copy.src       = bg->gfx.screen->data;
            copy.srcWidth  = 0x40;
            copy.srcHeight = 0x20;
            copyMainBgScreenAndFlush((u8 *) &copy);
            bg = &BATTLE->unk088C;
            loadBattleBgGraphics(0x9C, &bg->gfx);
            bg->unk218 = loadMainBgChars(2, -1, bg->gfx.chars);
            size       = getPaletteSize((s32) bg->gfx.paletteFile, bg->gfx.palette);
            size       = (u32) (size << 0xF) >> 0x10;
            loadMainPalette(0xB0, size, (s32) bg->gfx.palette->pRawData);
            copy.bg        = 2;
            copy.unk2      = bg->unk218;
            copy.unk4      = 0xB;
            copy.x         = 0;
            copy.y         = 0;
            copy.srcX      = 0;
            copy.srcY      = 0;
            copy.width     = 0x20;
            copy.height    = 0x18;
            copy.src       = bg->gfx.screen->data;
            copy.srcWidth  = 0x40;
            copy.srcHeight = 0x20;
            copyMainBgScreenAndFlush((u8 *) &copy);
            queueSlotSprite(0x419, 0x28, 0xA8, 0xE, 0, 0);
            showSlotSprite(0);
            setSlotSpritePriority(0, 1);
            setMainBgOffset(0, 0, 0);
            setMainBgOffset(1, 0, 0);
            setMainBgOffset(2, 0, 0);
            setMainBgOffset(3, 0, 0);
            loadMainFontEntry(0, 2, 0xC);
            loadMainFontEntry(6, 3, 0xD);
            loadSubFontEntry(0, 4, 0xC);
            loadSubFontEntry(6, 5, 0xD);
            loadTextBank(7);
            if (BATTLE_LINK_RECORDS->linkBattleLost == 1) {
                money = 0xF;
            } else {
                money = getLinkBattleOption(0) * 0x14 + 0x32 - getLinkBattleOption(1) * 0xA;
            }
            addSaveUnk3E38(money);
            window = &BATTLE_WINDOWS(BATTLE)[0];
            copyWindowLayout(&data_ov002_02259e48, window);
            initTextCanvas(window);
            printTextToCanvas(window, getTextBankText(0x3C), 0, 0x270F);
            drawWindowImage(data_ov002_02259e48.x, data_ov002_02259e48.y, window);
            window = &BATTLE_WINDOWS(BATTLE)[1];
            addr   = (u32) &data_ov002_02259e74;
            copyWindowLayout((struct WindowLayout *) addr, window);
            initTextCanvas(window);
            if (BATTLE_LINK_RECORDS->linkBattleLost == 0) {
                printTextToCanvas(window, &PLAYER_NAME, 0, 0x270F);
            } else {
                printTextToCanvas(window, getPartnerRow(), 0, 0x270F);
            }
            drawWindowImage(((struct WindowLayout *) addr)->x, ((struct WindowLayout *) addr)->y, window);
            window = &BATTLE_WINDOWS(BATTLE)[2];
            addr   = (u32) &data_ov002_02259ea0;
            copyWindowLayout((struct WindowLayout *) addr, window);
            initTextCanvas(window);
            printTextToCanvas(window, getTextBankText(0x3D), 0, 0x270F);
            drawWindowImage(((struct WindowLayout *) addr)->x, ((struct WindowLayout *) addr)->y, window);
            window = &BATTLE_WINDOWS(BATTLE)[3];
            addr   = (u32) &data_ov002_02259ecc;
            copyWindowLayout((struct WindowLayout *) addr, window);
            initTextCanvas(window);
            if (BATTLE_LINK_RECORDS->linkBattleLost == 1) {
                printTextToCanvas(window, &PLAYER_NAME, 0, 0x270F);
            } else {
                printTextToCanvas(window, getPartnerRow(), 0, 0x270F);
            }
            drawWindowImage(((struct WindowLayout *) addr)->x, ((struct WindowLayout *) addr)->y, window);
            window = &BATTLE_WINDOWS(BATTLE)[4];
            addr   = (u32) &data_ov002_02259ef8;
            copyWindowLayout((struct WindowLayout *) addr, window);
            initTextCanvas(window);
            printTextToCanvas(window, getTextBankText(0x3A), 0, 0x270F);
            drawWindowImage(((struct WindowLayout *) addr)->x, ((struct WindowLayout *) addr)->y, window);
            window = &BATTLE_WINDOWS(BATTLE)[5];
            addr   = (u32) &data_ov002_02259f24;
            copyWindowLayout((struct WindowLayout *) addr, window);
            initTextCanvas(window);
            text[0] = 0x17;
            formatNumber(money, 4, &text[1], 0);
            for (i = 0; i < 4; i++) {
                if (*(text + i + 1) != 0) {
                    for (j = 0;; i++, j++) {
                        *(text + j + 1) = *(text + i + 1);
                        if (*(text + i + 1) == 0xFFFF) {
                            break;
                        }
                    }
                    break;
                }
            }
            printTextToCanvas(window, text, 0, 0x270F);
            drawWindowImage(((struct WindowLayout *) addr)->x, ((struct WindowLayout *) addr)->y, window);
            window = &BATTLE_WINDOWS(BATTLE)[6];
            addr   = (u32) &data_ov002_02259f50;
            copyWindowLayout((struct WindowLayout *) addr, window);
            initTextCanvas(window);
            printTextToCanvas(window, getTextBankText(0x3B), 0, 0x270F);
            drawWindowImage(((struct WindowLayout *) addr)->x, ((struct WindowLayout *) addr)->y, window);
            window = &BATTLE_WINDOWS(BATTLE)[7];
            addr   = (u32) &data_ov002_02259f7c;
            copyWindowLayout((struct WindowLayout *) addr, window);
            initTextCanvas(window);
            printTextToCanvas(window, getTextBankText(0x3C), 0, 0x270F);
            drawWindowImage(((struct WindowLayout *) addr)->x, ((struct WindowLayout *) addr)->y, window);
            window = &BATTLE_WINDOWS(BATTLE)[8];
            addr   = (u32) &data_ov002_02259fa8;
            copyWindowLayout((struct WindowLayout *) addr, window);
            initTextCanvas(window);
            formatNumber(BATTLE_LINK_RECORDS->wins, 3, text, 0);
            printTextToCanvas(window, text, 0, 0x270F);
            drawWindowImage(((struct WindowLayout *) addr)->x, ((struct WindowLayout *) addr)->y, window);
            window = &BATTLE_WINDOWS(BATTLE)[9];
            addr   = (u32) &data_ov002_02259fd4;
            copyWindowLayout((struct WindowLayout *) addr, window);
            initTextCanvas(window);
            printTextToCanvas(window, getTextBankText(0x3D), 0, 0x270F);
            drawWindowImage(((struct WindowLayout *) addr)->x, ((struct WindowLayout *) addr)->y, window);
            window = &BATTLE_WINDOWS(BATTLE)[10];
            addr   = (u32) &data_ov002_0225a000;
            copyWindowLayout((struct WindowLayout *) addr, window);
            initTextCanvas(window);
            formatNumber(BATTLE_LINK_RECORDS->losses, 3, text, 0);
            printTextToCanvas(window, text, 0, 0x270F);
            drawWindowImage(((struct WindowLayout *) addr)->x, ((struct WindowLayout *) addr)->y, window);
            fadeInMainPalette(0, 0x100, 0x7FFF, 0, 1);
            fadeInMainPalette(0x900, 0x100, 0x7FFF, 0, 1);
            fadeInMainPalette(0xA00, 0x800, 0x7FFF, 0, 1);
            fadeInSubPalette(0, 0x100, 0x7FFF, 0, 1);
            fadeInSubPalette(0x900, 0x100, 0x7FFF, 0, 1);
            fadeInSubPalette(0xA00, 0x800, 0x7FFF, 0, 1);
            task->unk48 = 0x3C;
            task->step++;
            break;
        case 3:
            if (task->unk48 > 0) {
                task->unk48--;
                break;
            }
            task->step++;
            /* fall through */
        case 4:
            if (!(getPadPressed() & 0x201)) {
                if (isSpriteTapped(0) != 1) {
                    break;
                }
            }
            openFarmMessage(0xE9, 1, -1, 8, 0xF, 4);
            task->step++;
            break;
        case 5:
            switch (getMessageWindowResult()) {
                case 0:
                    showFarmMessageWindowText(0xEA, -1, 2);
                    BATTLE_LINK->unk6FCE = 1;
                    task->unk2A          = 3;
                    task->step++;
                    break;
                case 1:
                case 0x270F:
                    showFarmMessageWindowText(0xEA, -1, 2);
                    BATTLE_LINK->unk6FCE = 2;
                    task->unk2A          = 3;
                    task->step++;
                    break;
            }
            break;
        case 6:
            if (BATTLE_LINK->unk6FCF == 0) {
                break;
            }
            if (BATTLE_LINK->unk6FCF == 1 && BATTLE_LINK->unk6FCE == 1) {
                BATTLE_LINK->unk6FC9 = 1;
                showFarmMessageWindowText(0xEB, -1, 2);
            } else {
                BATTLE_LINK->unk6FC9 = 0;
                showFarmMessageWindowText(0xEC, -1, 2);
            }
            task->unk48 = 0xB4;
            task->step++;
            break;
        case 7:
            if (task->unk48 > 0) {
                task->unk48--;
                break;
            }
            closeMessageWindow();
            task->unk48 = 0x1E;
            task->step++;
            break;
        case 8:
            if (task->unk48 > 0) {
                task->unk48--;
                break;
            }
            fadeOutMainPalette(0, 0x100, 0, 0, 1);
            fadeOutMainPalette(0x900, 0x100, 0, 0, 1);
            fadeOutMainPalette(0xA00, 0x800, 0, 0, 1);
            fadeOutSubPalette(0, 0x100, 0, 0, 1);
            fadeOutSubPalette(0x900, 0x100, 0, 0, 1);
            fadeOutSubPalette(0xA00, 0x800, 0, 0, 1);
            task->unk48 = 0x3C;
            task->step++;
            break;
        case 9:
            if (task->unk48 > 0) {
                task->unk48--;
                break;
            }
            freeMainLinkIcon();
            for (i = 0; i < 0x100; i++) {
                if (findSpriteSlot(i) != NULL) {
                    releaseSlotSprite(i);
                }
            }
            freeMainSprites();
            freeSubSprites();
            bg = &BATTLE->unk1318;
            freeBattleBgGraphics(&bg->gfx);
            popSubVramToMark(3, bg->unk218);
            bg = &BATTLE->unk088C;
            freeBattleBgGraphics(&bg->gfx);
            popMainVramToMark(2, bg->unk218);
            bg = &BATTLE->unk1534;
            freeBattleBgGraphics(&bg->gfx);
            popMainVramToMark(3, bg->unk218);
            for (i = 0; i < 0x38; i++) {
                freeWindowImage(&BATTLE_WINDOWS(BATTLE)[i]);
            }
            releaseMainGfxSlot(1);
            releaseMainGfxSlot(2);
            releaseMainGfxSlot(3);
            releaseSubGfxSlot(4);
            releaseSubGfxSlot(5);
            freeTextBank();
            stopMainPaletteEffects(-1);
            freeAllGfxSlotBuffers();
            task->phase = 0x12;
            break;
        case 10:
            if (task->unk2E == 0) {
                openFarmMessage(0xE7, 0, -1, 8, 0xF, 6);
            } else {
                showFarmMessageWindowText(0xE7, -1, 2);
            }
            task->step = 0xB;
            break;
        case 11:
            if (!(getPadPressed() & 0x201)) {
                break;
            }
            closeMessageWindow();
            fadeOutMainPalette(0, 0x100, 0, 0, 1);
            fadeOutMainPalette(0x900, 0x100, 0, 0, 1);
            fadeOutMainPalette(0xA00, 0x800, 0, 0, 1);
            fadeOutSubPalette(0, 0x100, 0, 0, 1);
            fadeOutSubPalette(0x900, 0x100, 0, 0, 1);
            fadeOutSubPalette(0xA00, 0x800, 0, 0, 1);
            task->unk48 = 0x3C;
            task->step  = 9;
            break;
    }
}

/* Shows the battle's end message, waits for a button and fades the palettes out before the battle
 * is cleaned up. */
void runBattleEndMessage(struct BattleTask *task) {
    switch (task->step) {
        case 0:
            setMainBgPriorities(0, 1, 2, 3);
            setMainBgOffset(0, 0, 0);
            setMainWindowBackgrounds(0, 1);
            openFarmMessage(0xE7, 0, -1, 8, 3, 6);
            task->step++;
            break;
        case 1:
            if (getPadPressed() & 0x201) {
                closeMessageWindow();
                fadeOutMainPalette(0, 0x100, 0, 0, 1);
                fadeOutMainPalette(0x900, 0x100, 0, 0, 1);
                fadeOutMainPalette(0xA00, 0x800, 0, 0, 1);
                fadeOutSubPalette(0, 0x100, 0, 0, 1);
                fadeOutSubPalette(0x900, 0x100, 0, 0, 1);
                fadeOutSubPalette(0xA00, 0x800, 0, 0, 1);
                task->unk48 = 0x3C;
                task->step++;
            }
            break;
        case 2:
            if (task->unk48 > 0) {
                task->unk48--;
            } else {
                freeMainLinkIcon();
                freeBattleResources();
                task->phase = 0x12;
            }
            break;
    }
}

/* Resets the battle map's scroll and enables touch scrolling. */
void resetMapScroll(void) {
    BATTLE_MAP_SCROLL.x[0].value = 0;
    BATTLE_MAP_SCROLL.y[0].value = 0;
    BATTLE_MAP_SCROLL.x[1].value = 0;
    BATTLE_MAP_SCROLL.y[1].value = 0;
    BATTLE_MAP_SCROLL.width[0]   = 0;
    BATTLE_MAP_SCROLL.height[0]  = 0;
    BATTLE_MAP_SCROLL.width[1]   = 0;
    BATTLE_MAP_SCROLL.height[1]  = 0;
    TOUCH_SCROLL_ENABLED         = 1;
}

/* The overlay 2 data object sections, in mwccarm's section order. */
struct Battle *BATTLE         = &data_ov002_0225b488;
u8 data_ov002_022589dc[5]     = {4, 10, 16, 22, 28};
u16 data_ov002_022589e4[3]    = {32448, 32764, 10336};
u16 data_ov002_022589ec[4]    = {0, 1, 2, 3};
u16 data_ov002_022589fc[4]    = {1004, 1005, 1006, 1007};
u16 data_ov002_022589f4[4]    = {0, 1, 2, 0};
s16 data_ov002_02258a04[5]    = {0, 16, 108, 200, 216};
s16 data_ov002_02258a10[5]    = {0, 16, 108, 200, 216};
s16 data_ov002_02258a4c[3][2] = {{48, 72}, {128, 72}, {208, 72}};
s16 data_ov002_02258a58[6]    = {224, 176, 128, 96, 64, 32};
u16 data_ov002_02258a1c[6]    = {224, 176, 128, 96, 64, 32};
s16 data_ov002_02258a28[6]    = {6, 141, 6, 157, 6, 173};
s16 data_ov002_02258a40[6]    = {14, 16, 14, 18, 14, 20};
s16 data_ov002_02258a64[6]    = {102, 141, 102, 157, 102, 173};
s16 data_ov002_02258a34[6]    = {224, 176, 128, 96, 64, 32};
s16 data_ov002_02258a70[6]    = {224, 176, 128, 96, 64, 32};
s16 data_ov002_02258a7c[6]    = {5, 16, 5, 18, 5, 20};
