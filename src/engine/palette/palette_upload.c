#include "engine/palette/palette_upload.h"
#include "engine/data.h"
#include "engine/libs.h"
#include "engine/palette/palette_buffers.h"
#include "engine/palette/palette_fade.h"
#include "engine/system/system.h"

/* Sets the palettes up: starts the effect task and clears the buffers and the
 * effects. */
s32 initPalettes(void) {
    struct PaletteTask *task;
    s32 i;
    struct PaletteEffect *mainEffect;
    struct PaletteEffect *subEffect;

    task = createTask(runPaletteEffects, 0xF002);
    clearMainPalettes();
    clearSubPalettes();
    task->running = TRUE;
    task->unk20   = 0;
    mainEffect    = MAIN_PALETTE_EFFECTS;
    subEffect     = SUB_PALETTE_EFFECTS;
    for (i = 0; i < PALETTE_EFFECT_COUNT; i++) {
        mainEffect->kind = PALETTE_EFFECT_NONE;
        subEffect->kind  = PALETTE_EFFECT_NONE;
        mainEffect++;
        subEffect++;
    }
    return 0;
}

/* Clears the main screen's palette buffers. */
void clearMainPalettes(void) {
    MIi_CpuClear16(0, MAIN_PALETTE_COLORS, sizeof(MAIN_PALETTE_COLORS));
    MIi_CpuClear16(0, MAIN_PALETTE_TARGET, sizeof(MAIN_PALETTE_TARGET));
    MIi_CpuClear16(0, MAIN_PALETTE_BASE, sizeof(MAIN_PALETTE_BASE));
}

/* Clears the sub screen's palette buffers. */
void clearSubPalettes(void) {
    MIi_CpuClear16(0, SUB_PALETTE_COLORS, sizeof(SUB_PALETTE_COLORS));
    MIi_CpuClear16(0, SUB_PALETTE_TARGET, sizeof(SUB_PALETTE_TARGET));
    MIi_CpuClear16(0, SUB_PALETTE_BASE, sizeof(SUB_PALETTE_BASE));
}

/* Stops the main screen's palettes uploading. */
void lockMainPalettes(void) {
    MAIN_PALETTE_DIRTY |= PALETTE_LOCKED;
}

/* Stops the sub screen's palettes uploading. */
void lockSubPalettes(void) {
    SUB_PALETTE_DIRTY |= PALETTE_LOCKED;
}

/* Lets the main screen's palettes upload again. */
void unlockMainPalettes(void) {
    MAIN_PALETTE_DIRTY &= ~PALETTE_LOCKED;
}

/* Lets the sub screen's palettes upload again. */
void unlockSubPalettes(void) {
    SUB_PALETTE_DIRTY &= ~PALETTE_LOCKED;
}

/* Marks all of the main screen's palettes as changed. */
void markMainPalettesDirty(void) {
    MAIN_PALETTE_DIRTY |= PALETTE_DIRTY_STANDARD | PALETTE_DIRTY_EXTENDED;
}

/* Marks all of the sub screen's palettes as changed. */
void markSubPalettesDirty(void) {
    SUB_PALETTE_DIRTY |= PALETTE_DIRTY_STANDARD | PALETTE_DIRTY_EXTENDED;
}

/* Marks the main screen's palettes as unchanged. */
void clearMainPalettesDirty(void) {
    MAIN_PALETTE_DIRTY &= ~(PALETTE_DIRTY_STANDARD | PALETTE_DIRTY_EXTENDED);
}

/* Marks the sub screen's palettes as unchanged. */
void clearSubPalettesDirty(void) {
    SUB_PALETTE_DIRTY &= ~(PALETTE_DIRTY_STANDARD | PALETTE_DIRTY_EXTENDED);
}

/* Marks the sub screen's BG and OBJ palettes as changed. */
void markSubStandardPalettesDirty(void) {
    SUB_PALETTE_DIRTY |= PALETTE_DIRTY_STANDARD;
}

/* The palette effects' task: steps both screens' effects while it runs. */
void runPaletteEffects(void) {
    s32 running;

    running = ((struct PaletteTask *) getCurrentTask())->running;
    switch (running) { /* irregular */
        case FALSE:
            return;
        case TRUE:
            stepPaletteEffects(MAIN_PALETTES, MAIN_PALETTE_EFFECTS);
            stepPaletteEffects(SUB_PALETTES, SUB_PALETTE_EFFECTS);
            return;
    }
}

/* Steps every running effect of a screen whose wait is over. */
void stepPaletteEffects(struct PaletteSet *palettes, struct PaletteEffect *effects) {
    s32 i;
    struct PaletteEffect *effect;

    for (effect = effects, i = 0; i < PALETTE_EFFECT_COUNT; effect++, i++) {
        if (effect->kind != PALETTE_EFFECT_NONE) {
            if (--effect->wait < 0) {
                effect->wait = effect->interval;
                switch (effect->kind) {
                    case PALETTE_FADE:
                        if (stepPaletteFade(palettes, effect) == 0) {
                            effect->kind = PALETTE_EFFECT_NONE;
                        } else {
                            markPaletteDirty(effect->start, palettes);
                        }
                        break;
                    case PALETTE_BLINK:
                        if (stepPaletteFade(palettes, effect) != 0) {
                            markPaletteDirty(effect->start, palettes);
                        } else {
                            reversePaletteBlink(palettes, effect);
                            if (--effect->times < 1) {
                                effect->kind = PALETTE_EFFECT_NONE;
                            }
                        }
                        break;
                    case PALETTE_BLINK_FOREVER:
                        if (stepPaletteFade(palettes, effect) != 0) {
                            markPaletteDirty(effect->start, palettes);
                        } else {
                            reversePaletteBlink(palettes, effect);
                        }
                        break;
                    case PALETTE_EFFECT_2:
                        rotatePaletteEffectUp(palettes, effect);
                        if (--effect->times < 1) {
                            effect->kind = PALETTE_EFFECT_NONE;
                        }
                        break;
                    case PALETTE_EFFECT_4:
                        rotatePaletteEffectDown(palettes, effect);
                        if (--effect->times < 1) {
                            effect->kind = PALETTE_EFFECT_NONE;
                        }
                        break;
                    case PALETTE_EFFECT_3:
                        rotatePaletteEffectUp(palettes, effect);
                        break;
                    case PALETTE_EFFECT_5:
                        rotatePaletteEffectDown(palettes, effect);
                        break;
                    case PALETTE_EFFECT_8:
                        rotatePaletteEffectUp(palettes, effect);
                        if (++effect->stepG >= effect->stepB) {
                            effect->kind  = PALETTE_EFFECT_10;
                            effect->stepG = 0;
                            if (--effect->times < 1) {
                                effect->kind = PALETTE_EFFECT_NONE;
                            }
                        }
                        break;
                    case PALETTE_EFFECT_10:
                        rotatePaletteEffectDown(palettes, effect);
                        if (++effect->stepG >= effect->stepB) {
                            effect->kind  = PALETTE_EFFECT_8;
                            effect->stepG = 0;
                            if (--effect->times < 1) {
                                effect->kind = PALETTE_EFFECT_NONE;
                            }
                        }
                        break;
                    case PALETTE_EFFECT_9:
                        rotatePaletteEffectUp(palettes, effect);
                        if (++effect->stepG >= effect->stepB) {
                            effect->kind  = PALETTE_EFFECT_11;
                            effect->stepG = 0;
                        }
                        break;
                    case PALETTE_EFFECT_11:
                        rotatePaletteEffectDown(palettes, effect);
                        if (++effect->stepG >= effect->stepB) {
                            effect->kind  = PALETTE_EFFECT_9;
                            effect->stepG = 0;
                        }
                        break;
                }
            }
        }
    }
}

/* Steps a fade's colors toward their targets, each component (R, G and B) no
 * further than its step and no past the target. Returns how many colors
 * changed. */
s32 stepPaletteFade(struct PaletteSet *palettes, struct PaletteEffect *effect) {
    s32 i;
    s32 index;
    s32 changed;
    u16 target;
    u16 color;
    s32 r, g, b;
    s32 tr, tg, tb;

    changed = 0;
    i       = 0;
    index   = effect->start;
    for (; i < effect->count; i++, index++) {
        target = effect->colors[i];
        color  = palettes->colors[index];
        if ((color & PALETTE_COLOR_MASK) == (target & PALETTE_COLOR_MASK)) {
            continue;
        }
        r  = color & PALETTE_R_MASK;
        tr = target & PALETTE_R_MASK;
        g  = color & PALETTE_G_MASK;
        b  = color & PALETTE_B_MASK;
        tg = target & PALETTE_G_MASK;
        tb = target & PALETTE_B_MASK;
        if (r < tr) {
            r += effect->stepR;
            if (r > tr) {
                r = tr;
            }
        } else if (r > tr) {
            r -= effect->stepR;
            if (r < tr) {
                r = tr;
            }
        }
        if (g < tg) {
            g += effect->stepG;
            if (g > tg) {
                g = tg;
            }
        } else if (g > tg) {
            g -= effect->stepG;
            if (g < tg) {
                g = tg;
            }
        }
        if (b < tb) {
            b += effect->stepB;
            if (b > tb) {
                b = tb;
            }
        } else if (b > tb) {
            b -= effect->stepB;
            if (b < tb) {
                b = tb;
            }
        }
        palettes->colors[index] = (u16) ((b | g) | r);
        changed++;
    }
    return changed;
}

/* Sends the palettes that changed to VRAM, at VBlank. The extended BG
 * palettes go to all four slots. */
void uploadPalettes(void) {
    if (!(MAIN_PALETTE_DIRTY & PALETTE_LOCKED)) {
        if (MAIN_PALETTE_DIRTY & PALETTE_DIRTY_STANDARD) {
            DC_FlushRange(&MAIN_PALETTE_COLORS[PALETTE_BG], 0x200);
            GX_LoadBGPltt(&MAIN_PALETTE_COLORS[PALETTE_BG], 0, 0x200);
            DC_FlushRange(&MAIN_PALETTE_COLORS[PALETTE_OBJ], 0x200);
            GX_LoadOBJPltt(&MAIN_PALETTE_COLORS[PALETTE_OBJ], 0, 0x200);
        }
        if (MAIN_PALETTE_DIRTY & PALETTE_DIRTY_EXTENDED) {
            if (GX_GetBankForBGExtPltt() != 0) {
                GX_BeginLoadBGExtPltt();
                GX_LoadBGExtPltt(&MAIN_PALETTE_COLORS[PALETTE_BG_EXT], 0, 0x1000);
                GX_LoadBGExtPltt(&MAIN_PALETTE_COLORS[PALETTE_BG_EXT], 0x2000, 0x1000);
                GX_LoadBGExtPltt(&MAIN_PALETTE_COLORS[PALETTE_BG_EXT], 0x4000, 0x1000);
                GX_LoadBGExtPltt(&MAIN_PALETTE_COLORS[PALETTE_BG_EXT], 0x6000, 0x1000);
                GX_EndLoadBGExtPltt();
            }
            if (GX_GetBankForOBJExtPltt() != 0) {
                GX_BeginLoadOBJExtPltt();
                GX_LoadOBJExtPltt(&MAIN_PALETTE_COLORS[PALETTE_OBJ_EXT], 0, 0x1000);
                GX_EndLoadOBJExtPltt();
            }
        }
        MAIN_PALETTE_DIRTY &= ~(PALETTE_DIRTY_STANDARD | PALETTE_DIRTY_EXTENDED);
    }
    if (SUB_PALETTE_DIRTY & PALETTE_LOCKED) {
        return;
    }
    if (SUB_PALETTE_DIRTY & PALETTE_DIRTY_STANDARD) {
        DC_FlushRange(&SUB_PALETTE_COLORS[PALETTE_BG], 0x200);
        GXS_LoadBGPltt(&SUB_PALETTE_COLORS[PALETTE_BG], 0, 0x200);
        DC_FlushRange(&SUB_PALETTE_COLORS[PALETTE_OBJ], 0x200);
        GXS_LoadOBJPltt(&SUB_PALETTE_COLORS[PALETTE_OBJ], 0, 0x200);
    }
    if (SUB_PALETTE_DIRTY & PALETTE_DIRTY_EXTENDED) {
        if (GX_GetBankForSubBGExtPltt() != 0) {
            GXS_BeginLoadBGExtPltt();
            GXS_LoadBGExtPltt(&SUB_PALETTE_COLORS[PALETTE_BG_EXT], 0, 0x1000);
            GXS_LoadBGExtPltt(&SUB_PALETTE_COLORS[PALETTE_BG_EXT], 0x2000, 0x1000);
            GXS_LoadBGExtPltt(&SUB_PALETTE_COLORS[PALETTE_BG_EXT], 0x4000, 0x1000);
            GXS_LoadBGExtPltt(&SUB_PALETTE_COLORS[PALETTE_BG_EXT], 0x6000, 0x1000);
            GXS_EndLoadBGExtPltt();
        }
        if (GX_GetBankForSubOBJExtPltt() != 0) {
            GXS_BeginLoadOBJExtPltt();
            GXS_LoadOBJExtPltt(&SUB_PALETTE_COLORS[PALETTE_OBJ_EXT], 0, 0x1000);
            GXS_EndLoadOBJExtPltt();
        }
    }
    SUB_PALETTE_DIRTY &= ~(PALETTE_DIRTY_STANDARD | PALETTE_DIRTY_EXTENDED);
}
