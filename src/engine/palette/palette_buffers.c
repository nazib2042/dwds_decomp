#include "engine/palette/palette_buffers.h"
#include "battle/sprite_slots.h"
#include "engine/data.h"
#include "engine/palette/palette_fade.h"
#include "engine/script/interpreter.h"
#include "engine/system/system.h"
#include "menus/name_entry/name_entry.h"

/* Starts a main screen palette flash (startPaletteFlash) and returns its effect
 * index. */
s32 startMainPaletteFlash(s32 start, s32 count, s32 interval, s32 step, s16 times) {
    return startPaletteFlash(start, count, (s8) interval, step, times, MAIN_PALETTE_EFFECTS);
}

/* The same for the sub screen. */
s32 startSubPaletteFlash(s32 start, s32 count, s32 interval, s32 step, s16 times) {
    return startPaletteFlash(start, count, (s8) interval, step, times, SUB_PALETTE_EFFECTS);
}

/* Starts effect kind 2, 3, 4 or 5 of fit times on the palettes' first free
 * effect and returns its index. */
s32 startPaletteFlash(s32 start, s32 count, s32 interval, s32 step, s32 times, struct PaletteEffect *effects) {
    s32 index;

    index = countPaletteEffects(effects);
    if (times > 0) {
        effects[index].kind = PALETTE_EFFECT_2;
    } else {
        effects[index].kind = PALETTE_EFFECT_4;
    }
    if (times == PALETTE_FOREVER) {
        effects[index].kind = PALETTE_EFFECT_3;
    } else if (times == -PALETTE_FOREVER) {
        effects[index].kind = PALETTE_EFFECT_5;
    }
    effects[index].interval = interval;
    effects[index].wait     = 0;
    effects[index].stepR    = step;
    effects[index].stepG    = 0;
    effects[index].stepB    = 0;
    effects[index].start    = start;
    effects[index].count    = count;
    if (times < 0) {
        times = -times;
    }
    if (step == 0) {
        step = 1;
    }
    effects[index].times = _s32_div_f(times * count, step);
    return index;
}

/* Rotates the effect's colors within its range by the effect's stepR, toward
 * higher indexes. */
void rotatePaletteEffectUp(struct PaletteSet *palettes, struct PaletteEffect *effect) {
    u16 colors[PALETTE_EFFECT_COUNT];
    u16 target[PALETTE_EFFECT_COUNT];
    u16 base[PALETTE_EFFECT_COUNT];
    u16 *srcColors = &palettes->colors[effect->start];
    u16 *srcTarget = &palettes->target[effect->start];
    u16 *srcBase   = &palettes->base[effect->start];
    s32 i;

    for (i = 0; i < effect->count; i++) {
        s32 dest = i + effect->stepR;
        if (dest >= effect->count) {
            dest -= effect->count;
        }
        colors[dest] = srcColors[i];
        target[dest] = srcTarget[i];
        base[dest]   = srcBase[i];
    }
    MIi_CpuCopy16(colors, srcColors, effect->count * 2);
    MIi_CpuCopy16(target, srcTarget, effect->count * 2);
    MIi_CpuCopy16(base, srcBase, effect->count * 2);
    markPaletteDirty(effect->start, palettes);
}

/* The same toward lower indexes. */
void rotatePaletteEffectDown(struct PaletteSet *palettes, struct PaletteEffect *effect) {
    u16 colors[PALETTE_EFFECT_COUNT];
    u16 target[PALETTE_EFFECT_COUNT];
    u16 base[PALETTE_EFFECT_COUNT];
    u16 *srcColors = &palettes->colors[effect->start];
    u16 *srcTarget = &palettes->target[effect->start];
    u16 *srcBase   = &palettes->base[effect->start];
    s32 i;

    for (i = effect->count - 1; i >= 0; i--) {
        s32 dest = i - effect->stepR;
        if (dest < 0) {
            dest += effect->count;
        }
        colors[dest] = srcColors[i];
        target[dest] = srcTarget[i];
        base[dest]   = srcBase[i];
    }
    MIi_CpuCopy16(colors, srcColors, effect->count * 2);
    MIi_CpuCopy16(target, srcTarget, effect->count * 2);
    MIi_CpuCopy16(base, srcBase, effect->count * 2);
    markPaletteDirty(effect->start, palettes);
}

/* Stops one of the main screen's effects, or with -1 all but its fades. */
void stopMainPaletteEffectsButFades(s32 index) {
    stopPaletteEffectsButFades(index, MAIN_PALETTE_EFFECTS);
}

/* Stops one of the sub screen's effects, or with -1 all but its fades. */
void stopSubPaletteEffectsButFades(s32 index) {
    stopPaletteEffectsButFades(index, SUB_PALETTE_EFFECTS);
}

/* Stops one of a screen's palette effects, or with -1 all but its fades. */
void stopPaletteEffectsButFades(s32 index, struct PaletteEffect *effects) {
    s32 i;

    if (index == -1) {
        for (i = 0; i < PALETTE_EFFECT_COUNT; i++, effects++) {
            if (effects->kind > PALETTE_FADE) {
                effects->kind = PALETTE_EFFECT_NONE;
            }
        }
        return;
    }
    effects[index].kind = PALETTE_EFFECT_NONE;
}

/* Starts a main screen palette flash-like effect (startPaletteFlashLike) and returns
 * its effect index. */
s32 startMainPaletteFlashLike(s32 start, s32 count, s32 interval, s32 step, s16 times) {
    return startPaletteFlashLike(start, count, (s8) interval, step, times, MAIN_PALETTE_EFFECTS);
}

/* The same for the sub screen. */
s32 startSubPaletteFlashLike(s32 start, s32 count, s32 interval, s32 step, s16 times) {
    return startPaletteFlashLike(start, count, (s8) interval, step, times, SUB_PALETTE_EFFECTS);
}

/* Starts effect kind 8, 9, 10 or 11 of fit times on the palettes' first free
 * effect and returns its index. */
s32 startPaletteFlashLike(s32 start, s32 count, s32 interval, s32 step, s32 times, struct PaletteEffect *effects) {
    s32 index;
    s32 duration;

    index = countPaletteEffects(effects);
    if (step < 1) {
        step = 1;
    }
    duration = times < 0 ? -times : times;
    if (times > 0) {
        effects[index].kind = PALETTE_EFFECT_8;
    } else {
        effects[index].kind = PALETTE_EFFECT_10;
    }
    if (times == PALETTE_FOREVER) {
        effects[index].kind = PALETTE_EFFECT_9;
    } else if (times == -PALETTE_FOREVER) {
        effects[index].kind = PALETTE_EFFECT_11;
    }
    effects[index].interval = interval;
    effects[index].wait     = 0;
    effects[index].stepR    = step;
    effects[index].stepG    = 0;
    effects[index].stepB    = _s32_div_f(count, step) - 1;
    effects[index].start    = start;
    effects[index].count    = count;
    effects[index].times    = duration << 1;
    return index;
}

/* Makes count of the main screen's colors from start blink amount percent of
 * the way to color, times times (PALETTE_FOREVER for no end). */
void startMainPaletteBlink(s32 start, s32 count, s32 color, s32 amount, s16 interval, s16 step, s16 times) {
    startPaletteBlink(start, count, color, amount, interval, step, times, MAIN_PALETTES, MAIN_PALETTE_EFFECTS);
}

/* Starts a sub screen palette blink and returns its effect index. */
s32 startSubPaletteBlink(s32 start, s32 count, s32 color, s32 amount, s16 interval, s16 step, s16 times) {
    return startPaletteBlink(start, count, color, amount, interval, step, times, SUB_PALETTES, SUB_PALETTE_EFFECTS);
}

/* Copies the target colors to the base, colors them toward color by amount
 * percent and starts a blinking effect on them. match depends on copying step
 * to a local before the clamp: clamping step in place swaps the registers of
 * step and effects. */
s32 startPaletteBlink(s32 start, s32 count, s32 color, s32 amount, s16 interval, s16 step, s16 times,
                      struct PaletteSet *palettes, struct PaletteEffect *effects) {
    s16 clampedStep;
    s32 index;
    u16 *target;
    u16 *base;

    index       = countPaletteEffects(effects);
    target      = &palettes->target[start];
    base        = &palettes->base[start];
    clampedStep = step;
    if (clampedStep < 1) {
        clampedStep = 1;
    }
    MIi_CpuCopy16(base, target, count * 2);
    blendColorsToward(color, count, (s16) ((s16) amount * 31 / 100), target);
    if (times == PALETTE_FOREVER) {
        effects[index].kind = PALETTE_BLINK_FOREVER;
    } else {
        effects[index].kind = PALETTE_BLINK;
    }
    effects[index].interval = interval;
    effects[index].wait     = 0;
    effects[index].start    = start;
    effects[index].count    = count;
    effects[index].colors   = target;
    effects[index].stepR    = clampedStep;
    effects[index].stepG    = clampedStep << 5;
    effects[index].stepB    = clampedStep << 10;
    effects[index].times    = times << 1;
    return index;
}

/* Switches a blink's colors between the palettes' target and loaded colors. */
void reversePaletteBlink(struct PaletteSet *palettes, struct PaletteEffect *effect) {
    u16 *target = &palettes->target[effect->start];
    u16 *base   = &palettes->base[effect->start];

    if (effect->colors == target) {
        effect->colors = base;
    } else {
        effect->colors = target;
    }
}

/* Returns how many of the effects come before the first free one. */
s32 countPaletteEffects(struct PaletteEffect *effects) {
    s32 i;

    for (i = 0; i < PALETTE_EFFECT_COUNT; i++, effects++) {
        if (effects->kind == PALETTE_EFFECT_NONE) {
            break;
        }
    }
    return i;
}

/* The first free effect's index, counting down from the last, or -1. */
s32 findFreePaletteEffect(struct PaletteEffect *effects) {
    s32 i;

    for (i = PALETTE_EFFECT_COUNT - 1; i >= 0; i--) {
        if (effects[i].kind == PALETTE_EFFECT_NONE) {
            return i;
        }
    }
    return i;
}

/* Puts count of the main screen's colors from index back to their loaded colors. */
void restoreMainPalette(s32 index, s32 count) {
    loadMainPalette((u16) index, (u16) count, (s32) getMainPaletteBase(index));
}

/* Puts count of the sub screen's colors from index back to their loaded colors. */
void restoreSubPalette(s32 index, s32 count) {
    loadSubPalette((u16) index, (u16) count, (s32) getSubPaletteBase(index));
}

/* The main screen's color index, as it shows. */
u16 *getMainPaletteColor(s32 index) {
    return &MAIN_PALETTE_COLORS[index];
}

/* The sub screen's color index, as it shows. */
u16 *getSubPaletteColor(s32 index) {
    return &SUB_PALETTE_COLORS[index];
}

/* The main screen's color index, as a fade goes to it. */
u16 *getMainPaletteTarget(s32 index) {
    return &MAIN_PALETTE_TARGET[index];
}

/* The sub screen's color index, as a fade goes to it. */
u16 *getSubPaletteTarget(s32 index) {
    return &SUB_PALETTE_TARGET[index];
}

/* The main screen's color index, as it was loaded. */
u16 *getMainPaletteBase(s32 index) {
    return &MAIN_PALETTE_BASE[index];
}

/* The sub screen's color index, as it was loaded. */
u16 *getSubPaletteBase(s32 index) {
    return &SUB_PALETTE_BASE[index];
}

/* Starts the task that runs the name entry for a script, as script command
 * cmdStartNameEntryFlow does. */
void startNameEntryScriptTask(void) {
    struct StateTask *task = createTask(runNameEntryScriptTask, 0x117);

    task->state = 0;
    task->wait  = 0;
}

/* Whether the name entry was set up with 2 as its second value. */
s32 isNameEntryArg2Two(void) {
    if ((u8) data_021bc6a0 == 2) {
        return 1;
    }
    return 0;
}

/* The name entry script task: waits out each step's delay, then advances
 * through the name entry task's setup, wait for input, result and close. */
void runNameEntryScriptTask(void) {
    struct StateTask *task = (struct StateTask *) getCurrentTask();

    if (task->wait > 0) {
        task->wait--;
        return;
    }
    switch (task->state) {
        case 0:
            setNameEntryScriptValue(0);
            task->wait = 0x20;
            task->state++;
            return;
        case 1:
            task->state++;
            return;
        case 2:
            startNameEntryTask();
            task->state++;
            return;
        case 3:
            if ((u8) data_021bc69c != 0) {
                task->state++;
            }
            return;
        case 4:
            if ((u8) data_021bc6a0 == 0) {
                setScriptGlobal(SCRIPT_GLOBAL(9), 1);
            }
            data_021bc6a0 = 2;
            endTask(task);
            return;
    }
}

/* Keeps a value from the name entry's script task (runNameEntryScriptTask). */
void setNameEntryScriptValue(s8 value) {
    data_021bc69c = value;
}

/* The flag setNameEntryFlag sets. */
u8 getNameEntryFlag(void) {
    return data_021bc6a4;
}

/* Sets a flag the scripts set before every name entry. */
void setNameEntryFlag(void) {
    data_021bc6a4 = 1;
}

/* The name entry's mode: 0 the player's name, 1 an own Digimon's, 2 a
 * Digimon's from a script variable, 4 none. */
u8 getNameEntryMode(void) {
    return NAME_ENTRY_MODE;
}

/* The longest name the name entry takes. */
u8 getNameEntryMaxLength(void) {
    return NAME_ENTRY_MAX_LENGTH;
}

/* Where the name entry writes the name, or NULL. */
void *getNameEntryName(void) {
    return NAME_ENTRY_NAME;
}

/* Sets up the name entry: its mode, a value the scripts leave 0, the longest
 * name it takes and where it writes the name. */
void setNameEntry(s8 mode, s8 value, s8 maxLength, void *name) {
    NAME_ENTRY_MODE       = mode;
    data_021bc6a0         = value;
    NAME_ENTRY_MAX_LENGTH = maxLength;
    NAME_ENTRY_NAME       = name;
}

/* The first of the two values setNameEntryValues keeps. */
u8 getNameEntryFirstValue(void) {
    return data_021bc6a8;
}

/* The second of the two values setNameEntryValues keeps. */
u8 getNameEntrySecondValue(void) {
    return data_021bc6ac;
}

/* Keeps the first and second values for the name entry; the scripts pass 8
 * and 0. */
void setNameEntryValues(s8 firstValue, s8 secondValue) {
    data_021bc6a8 = firstValue;
    data_021bc6ac = secondValue;
}

/* The own Digimon whose name the name entry changes in mode 1. */
s32 getNameEntryDigimon(void) {
    return NAME_ENTRY_DIGIMON;
}

/* Sets the own Digimon whose name the name entry changes in mode 1. */
void setNameEntryDigimon(s32 id) {
    NAME_ENTRY_DIGIMON = id;
}

/* Starts the name entry's task, copying the name it edits or setting up its
 * own buffer, and clears its state. */
void startNameEntryTask(void) {
    struct NameEntry *entry = createTask(tickNameEntry, 0x117);
    s32 i;

    entry->unk2A = 0;
    entry->unk21 = getNameEntryMode();
    if (getNameEntryFlag() == 0) {
        entry->unk1C = 0;
    } else {
        entry->unk1C = 1;
    }
    entry->unk22     = getNameEntryFirstValue();
    entry->unk23[0]  = getNameEntrySecondValue();
    entry->maxLength = getNameEntryMaxLength();
    entry->name      = getNameEntryName();
    if (entry->name == NULL) {
        entry->name       = entry->nameBuf;
        entry->nameBuf[0] = 0xFFFF;
    } else if (entry->unk21 == 1) {
        for (i = 0; i < entry->maxLength; i++) {
            entry->nameBuf[i] = entry->name[i];
            if (entry->name[i] == 0xFFFF) {
                break;
            }
        }
        entry->unk2A = i;
    }
    i = 0;
    while (entry->name[i] != 0xFFFF) {
        i++;
    }
    while (i < entry->maxLength) {
        entry->name[i++] = 0xFFFF;
    }
    entry->state = 0;
    entry->unk29 = 2;
    entry->unk2B = 0;
    entry->unk2E = 0;
    entry->unk2D = entry->unk2E;
    for (i = 0; i < 20; i++) {
        entry->unk30[i] = 0xFF;
    }
    initSpriteSlots();
}
