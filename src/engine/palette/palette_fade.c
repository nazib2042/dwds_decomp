#include "engine/palette/palette_fade.h"
#include "engine/data.h"
#include "engine/palette/palette_buffers.h"
#include "engine/palette/palette_upload.h"

/* Moves count of the main screen's colors from start toward color by up to
 * delta in each component, stopping at color. */
void shiftMainPalette(s16 start, s16 count, s16 delta) {
    s16 i;
    s16 r;
    s16 g;
    s16 b;
    u16 *base;
    u16 *colors;
    u16 color;

    base   = getMainPaletteBase(start);
    colors = getMainPaletteColor(start);
    for (i = 0; i < count; i++) {
        color = base[i];
        r     = color & PALETTE_R_MASK;
        g     = (color & PALETTE_G_MASK) >> 5;
        b     = (color & PALETTE_B_MASK) >> 10;
        r += delta;
        g += delta;
        b += delta;
        if (r < 0) {
            r = 0;
        }
        if (r > 31) {
            r = 31;
        }
        if (g < 0) {
            g = 0;
        }
        if (g > 31) {
            g = 31;
        }
        if (b < 0) {
            b = 0;
        }
        if (b > 31) {
            b = 31;
        }
        colors[i] = (b << 10) | (g << 5) | r;
    }
}

/* The same for the sub screen. */
void shiftSubPalette(s16 start, s32 count, s32 delta) {
    s16 i;
    s16 r;
    s16 g;
    s16 b;
    u16 *base;
    u16 *colors;
    u16 color;

    base   = getSubPaletteBase(start);
    colors = getSubPaletteColor(start);
    for (i = 0; i < count; i++) {
        color = base[i];
        r     = color & PALETTE_R_MASK;
        g     = (color & PALETTE_G_MASK) >> 5;
        b     = (color & PALETTE_B_MASK) >> 10;
        r += delta;
        g += delta;
        b += delta;
        if (r < 0) {
            r = 0;
        }
        if (r > 31) {
            r = 31;
        }
        if (g < 0) {
            g = 0;
        }
        if (g > 31) {
            g = 31;
        }
        if (b < 0) {
            b = 0;
        }
        if (b > 31) {
            b = 31;
        }
        colors[i] = (b << 10) | (g << 5) | r;
    }
}

/* Moves count colors in colors toward color, by up to step in each component,
 * stopping at color. */
void blendColorsToward(s32 color, s32 count, s32 step, u16 *colors) {
    s16 i;
    s16 targetR;
    s16 targetG;
    s16 targetB;
    s16 r;
    s16 g;
    s16 b;
    u16 current;

    targetR = color & PALETTE_R_MASK;
    targetG = (color & PALETTE_G_MASK) >> 5;
    targetB = (color & PALETTE_B_MASK) >> 10;
    for (i = 0; i < count; i++) {
        current = colors[i];
        r       = current & PALETTE_R_MASK;
        g       = (current & PALETTE_G_MASK) >> 5;
        b       = (current & PALETTE_B_MASK) >> 10;
        if (r != targetR) {
            if (r > targetR) {
                r -= step;
                if (r < targetR) {
                    r = targetR;
                }
            } else if (r < targetR) {
                r += step;
                if (r > targetR) {
                    r = targetR;
                }
            }
        }
        if (g != targetG) {
            if (g > targetG) {
                g -= step;
                if (g < targetG) {
                    g = targetG;
                }
            } else if (g < targetG) {
                g += step;
                if (g > targetG) {
                    g = targetG;
                }
            }
        }
        if (b != targetB) {
            if (b > targetB) {
                b -= step;
                if (b < targetB) {
                    b = targetB;
                }
            } else if (b < targetB) {
                b += step;
                if (b > targetB) {
                    b = targetB;
                }
            }
        }
        colors[i] = (b << 10) | (g << 5) | r;
    }
}

/* Loads count colors from the address src into the main screen's palettes at
 * index, which may carry PALETTE_LOAD_KEEP_COLOR0 and PALETTE_LOAD_QUIET. */
void loadMainPalette(s32 index, s32 count, s32 src) {
    loadPalette(index, count, src, MAIN_PALETTES);
}

/* Loads count colors from the address src into the sub screen's palettes at
 * index, which may carry PALETTE_LOAD_KEEP_COLOR0 and PALETTE_LOAD_QUIET. */
void loadSubPalette(s32 index, s32 count, s32 src) {
    loadPalette(index, count, src, SUB_PALETTES);
}

/* Loads count colors from src into palettes from index, keeping color 0 of the
 * palette if asked, and marks the palettes changed unless asked not to. */
void loadPalette(s32 index, s32 count, s32 src, struct PaletteSet *palettes) {
    u16 offset;

    offset = index & PALETTE_LOAD_INDEX;
    MIi_CpuCopy16(src, &palettes->colors[offset], count * 2);
    MIi_CpuCopy16(src, &palettes->base[offset], count * 2);
    if (!(index & PALETTE_LOAD_KEEP_COLOR0)) {
        palettes->colors[offset & 0xFFF0] = 0;
        palettes->base[offset & 0xFFF0]   = 0;
    }
    if (!(index & PALETTE_LOAD_QUIET)) {
        markPaletteDirty((s16) index, palettes);
    }
}

/* Marks the part of the palettes that color index is in as changed. */
void markPaletteDirty(s32 index, struct PaletteSet *palettes) {
    if (((index >= PALETTE_BG_EXT) && (index < PALETTE_OBJ)) ||
        ((index >= PALETTE_OBJ_EXT) && (index < PALETTE_COLOR_COUNT))) {
        palettes->dirty = (u16) (palettes->dirty | PALETTE_DIRTY_EXTENDED);
        return;
    }
    palettes->dirty = (u16) (palettes->dirty | PALETTE_DIRTY_STANDARD);
}

/* Fades count of the main screen's colors from start toward color, step a
 * frame every interval frames, and returns the effect's index. */
s32 fadeInMainPalette(s16 start, s16 count, u16 color, s16 interval, s16 step) {
    MIi_CpuClear16(color, getMainPaletteColor(start), count * 2);
    startMainPaletteFade(start, count, getMainPaletteBase(start), interval, (s16) (step | (step << 5) | (step << 10)));
}

/* The same for the sub screen. */
s32 fadeInSubPalette(s16 start, s16 count, u16 color, s16 interval, s16 step) {
    MIi_CpuClear16(color, getSubPaletteColor(start), count * 2);
    startSubPaletteFade(start, count, getSubPaletteBase(start), interval, (s16) (step | (step << 5) | (step << 10)));
}

/* Fades count of the main screen's colors from start toward color, step a
 * frame every interval frames, and returns the effect's index. */
s32 fadeOutMainPalette(s16 start, s16 count, u16 color, s16 interval, s16 step) {
    u16 *target;

    target = getMainPaletteTarget(start);
    MIi_CpuClear16(color, target, count * 2);
    startMainPaletteFade(start, count, target, interval, (s16) (step | (step << 5) | (step << 10)));
}

/* The same for the sub screen. */
s32 fadeOutSubPalette(s16 start, s16 count, u16 color, s16 interval, s16 step) {
    u16 *target;

    target = getSubPaletteTarget(start);
    MIi_CpuClear16(color, target, count * 2);
    startSubPaletteFade(start, count, target, interval, (s16) (step | (step << 5) | (step << 10)));
}

/* Fades count of the main screen's colors from start to colors, step a frame
 * every interval frames, and lets the palettes upload again. */
void startMainPaletteFade(s32 start, s32 count, u16 *colors, s32 interval, s16 step) {
    unlockMainPalettes();
    startPaletteFade(start, count, colors, interval, (s32) step, MAIN_PALETTE_EFFECTS);
}

/* Fades count of the sub screen's colors from start to colors, step a frame
 * every interval frames, and lets the palettes upload again. */
void startSubPaletteFade(s32 start, s32 count, u16 *colors, s32 interval, s16 step) {
    unlockSubPalettes();
    startPaletteFade(start, count, colors, interval, (s32) step, SUB_PALETTE_EFFECTS);
}

/* Starts a fade of count colors from start to colors, step a frame every
 * interval frames, in the first free effect of effects, and returns its index. */
s32 startPaletteFade(s32 start, s32 count, u16 *colors, s32 interval, s16 step, struct PaletteEffect *effects) {
    s32 index;

    index                   = findFreePaletteEffect(effects);
    effects[index].kind     = PALETTE_FADE;
    effects[index].interval = interval;
    effects[index].wait     = 0;
    effects[index].times    = 0;
    effects[index].start    = start;
    effects[index].count    = count;
    effects[index].colors   = colors;
    effects[index].stepR    = step & PALETTE_R_MASK;
    effects[index].stepG    = step & PALETTE_G_MASK;
    effects[index].stepB    = step & PALETTE_B_MASK;
    return index;
}

/* Whether the main screen's effect index is still going, or with -1 whether
 * any of its fades is. */
s32 isMainPaletteEffectRunning(s32 index) {
    return isPaletteEffectRunning(index, MAIN_PALETTE_EFFECTS);
}

/* Whether the sub screen's effect index is still going, or with -1 whether
 * any of its fades is. */
s32 isSubPaletteEffectRunning(s32 index) {
    return isPaletteEffectRunning(index, SUB_PALETTE_EFFECTS);
}

/* Whether effect index of effects is still going, or with -1 whether any of
 * its fades is. */
s32 isPaletteEffectRunning(s32 index, struct PaletteEffect *effects) {
    s32 i;

    if (index == -1) {
        for (i = 0; i < PALETTE_EFFECT_COUNT; i++, effects++) {
            if (effects->kind == PALETTE_FADE) {
                return 1;
            }
        }
        return 0;
    }
    switch (effects[index].kind) {
        case PALETTE_EFFECT_NONE:
        case PALETTE_EFFECT_3:
        case PALETTE_EFFECT_5:
        case PALETTE_EFFECT_9:
        case PALETTE_EFFECT_11:
            return 0;
        default:
            return 1;
    }
}

/* Stops one of the main screen's effects, or with -1 all of them. */
void stopMainPaletteEffects(s32 index) {
    stopPaletteEffects(index, MAIN_PALETTE_EFFECTS);
}

/* Stops one of the sub screen's effects, or with -1 all of them. */
void stopSubPaletteEffects(s32 index) {
    stopPaletteEffects(index, SUB_PALETTE_EFFECTS);
}

/* Stops one of the effects, or with -1 all of them. */
void stopPaletteEffects(s32 index, struct PaletteEffect *effects) {
    s32 i;

    if (index == -1) {
        i = 0;
        do {
            i++;
            effects->kind = PALETTE_EFFECT_NONE;
            effects++;
        } while (i < PALETTE_EFFECT_COUNT);
        return;
    }
    effects[index].kind = PALETTE_EFFECT_NONE;
}

/* Pauses one of the main screen's effects, or with 0xFF all of them. */
void pauseMainPaletteEffects(s32 index) {
    pausePaletteEffects(index, MAIN_PALETTE_EFFECTS);
}

/* Pauses one of the sub screen's effects, or with 0xFF all of them. */
void pauseSubPaletteEffects(s32 index) {
    pausePaletteEffects(index, SUB_PALETTE_EFFECTS);
}

/* Pauses one of the effects, or with 0xFF all of them. */
void pausePaletteEffects(s32 index, struct PaletteEffect *effects) {
    s32 i;
    u8 kind;

    if (index == 0xFF) {
        for (i = 0; i < PALETTE_EFFECT_COUNT; i++, effects++) {
            kind = effects->kind;
            if (kind != PALETTE_EFFECT_NONE) {
                effects->kind = kind | PALETTE_EFFECT_PAUSED;
            }
        }
        return;
    }
    kind = effects[index].kind;
    if (kind != PALETTE_EFFECT_NONE) {
        effects[index].kind = kind | PALETTE_EFFECT_PAUSED;
    }
}

/* Resumes one of the main screen's effects, or with -1 all of them. */
void resumeMainPaletteEffects(s32 index) {
    resumePaletteEffects(index, MAIN_PALETTE_EFFECTS);
}

/* Resumes one of the sub screen's effects, or with -1 all of them. */
void resumeSubPaletteEffects(s32 index) {
    resumePaletteEffects(index, SUB_PALETTE_EFFECTS);
}

/* Resumes one of the effects, or with -1 all of them. */
void resumePaletteEffects(s32 index, struct PaletteEffect *effects) {
    s32 i;
    u8 kind;

    if (index == -1) {
        for (i = 0; i < PALETTE_EFFECT_COUNT; i++, effects++) {
            kind = effects->kind;
            if (kind != PALETTE_EFFECT_NONE) {
                effects->kind = kind & ~PALETTE_EFFECT_PAUSED;
            }
        }
        return;
    }
    kind = effects[index].kind;
    if (kind != PALETTE_EFFECT_NONE) {
        effects[index].kind = kind & ~PALETTE_EFFECT_PAUSED;
    }
}
