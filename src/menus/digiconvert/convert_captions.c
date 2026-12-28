#include "menus/digiconvert/convert_captions.h"
#include "battle/characters/chr.h"
#include "battle/characters/chr_system.h"
#include "engine/bg/bg_layers.h"
#include "engine/bg/bg_screen.h"
#include "engine/data.h"
#include "engine/movie/movie_player.h"
#include "engine/palette/palette_fade.h"
#include "engine/palette/palette_upload.h"
#include "engine/sprite/sprite.h"
#include "engine/sprite/sprite_create.h"
#include "engine/system/display_modes.h"
#include "engine/system/system.h"
#include "engine/text/expand_text.h"
#include "engine/text/font.h"
#include "engine/text/text_args.h"
#include "engine/text/text_banks.h"
#include "engine/ui/captions.h"
#include "menus/digiconvert/convert_scene.h"
#include "menus/widgets/window_anim.h"

/* Runs the conversion scene: plays the movie of the scanned species' stage,
 * fades its palettes in and out, shows the captions of the change, makes the
 * converted Digimon and ends. */
void tickConvert(void) {
    struct ConvertTask *task;
    struct SpriteOffset *offset;
    u16 starts[5] = {0};
    u16 lasts[5];
    u16 nextStarts[5];
    u16 nextEnds[5];
    s16 fade;

    lasts[0]      = data_0210ada4[0];
    lasts[1]      = data_0210ada4[1];
    lasts[2]      = data_0210ada4[2];
    lasts[3]      = data_0210ada4[3];
    lasts[4]      = data_0210ada4[4];
    nextStarts[0] = data_0210adb0[0];
    nextStarts[1] = data_0210adb0[1];
    nextStarts[2] = data_0210adb0[2];
    nextStarts[3] = data_0210adb0[3];
    nextStarts[4] = data_0210adb0[4];
    nextEnds[0]   = data_0210adbc[0];
    nextEnds[1]   = data_0210adbc[1];
    nextEnds[2]   = data_0210adbc[2];
    nextEnds[3]   = data_0210adbc[3];
    nextEnds[4]   = data_0210adbc[4];
    task          = (struct ConvertTask *) getCurrentTask();
    switch (task->state) {
        case 0x0:
            playBgm(0x1B);
            showConvertSceneBackground(task);
            task->windows[0] = createMenuWindow(2, 1, 0x10, 7);
            task->windows[1] = createMenuWindow(0, 1, 1, 7);
            task->windows[2] = createMenuWindow(0xF, 1, 6, 0);
            setScanDigits(task->species, 0x50, 0x10);
            showConvertedDigimon(task);
            playMovie((s16) task->unk2A, starts[task->unk2A], lasts[task->unk2A], -1);
            initMainBattleChrs(0x200);
            task->unk34 = createMainSprite(0x255, 0x80, 0x56, 0, 0);
            task->unk38 = getMainSprite(0);
            addMainSpriteFlags(task->unk34, 0x10);
            offset = getSpriteOffset(task->unk2C);
            placeMainBattleChr(task->unk2C, (s16) (offset->x + 0x80), (s16) (offset->y + 0x88), task->unk28, 1, 1, 0, 0);
            task->unk3C = getMainBattleChr(1);
            initCaptionText(5, 0xF);
            fadeInMainPalette(0, 0x100, 0, 0, 4);
            fadeInMainPalette(0x900, 0x100, 0, 0, 4);
            fadeInMainPalette(0x100, 0x7FD, 0, 0, 4);
            fadeInMainPalette(0xA00, 0x7FD, 0, 0, 4);
            fadeInSubPalette(0, 0x100, 0, 0, 4);
            fadeInSubPalette(0x900, 0x100, 0, 0, 4);
            fadeInSubPalette(0x100, 0x7FD, 0, 0, 4);
            fadeInSubPalette(0xA00, 0x7FD, 0, 0, 4);
            task->state++;
            break;
        case 0x1:
            if (isMainPaletteEffectRunning(-1) == 1) {
                return;
            }
            task->unk24++;
            if (task->unk24 >= 0x3C) {
                task->unk24 = 0;
                task->state = 0xA;
            }
            break;
        case 0xA:
            clearMainSpriteFlags(task->unk34, 0x10);
            shiftMainPalette((s16) ((task->unk26 << 4) + 0x900), 0x10, 0x1F);
            markMainPalettesDirty();
            task->state++;
            break;
        case 0xB:
            task->unk22 = 0;
            task->state = 0x14;
            break;
        case 0x14:
            task->unk22++;
            fade = (s16) (0x1F - task->unk22 / 2);
            shiftMainPalette((s16) ((task->unk26 << 4) + 0x900), 0x10, fade);
            markMainPalettesDirty();
            if (fade > 0) {
                return;
            }
            task->unk22 = 0;
            task->state++;
            break;
        case 0x15:
            task->state = 0x1E;
            break;
        case 0x1E:
            playSound(9);
            task->unk40 = startCaption(buildConvertCaption(0x14, -1), 0x100, 0, 8, -0x100, 0);
            task->state++;
            break;
        case 0x1F:
            if (isCaptionClosed(task->unk40) != 0) {
                task->state++;
            }
            break;
        case 0x20:
            task->state = 0x28;
            break;
        case 0x28:
            task->unk22 = 0;
            task->state++;
            break;
        case 0x29:
            task->unk22++;
            fade = (s16) (task->unk22 / 3);
            shiftMainPalette((s16) ((task->unk26 << 4) + 0x900), 0x10, fade);
            shiftMainPalette(0x100, 0x100, fade);
            markMainPalettesDirty();
            if (fade < 0x1F) {
                return;
            }
            task->unk22 = 0;
            task->state++;
            break;
        case 0x2A:
            queueNextMovieRange(nextStarts[task->unk2A], nextEnds[task->unk2A], -1);
            task->unk24 = 0;
            task->state++;
        case 0x2B:
            task->unk24++;
            if (task->unk24 >= 4) {
                task->unk24 = 0;
                task->state = 0x32;
            }
            break;
        case 0x32:
            addMainSpriteFlags(task->unk34, 0x10);
            task->state++;
            break;
        case 0x33:
            clearMainBattleChrFlags(1, 0x10);
            shiftMainPalette((s16) ((task->unk28 << 8) + 0xA00), 0x100, 0x1F);
            markMainPalettesDirty();
            task->state++;
            break;
        case 0x34:
            task->unk22 = 0;
            task->state = 0x3C;
            break;
        case 0x3C:
            task->unk22++;
            fade = (s16) (0x1F - task->unk22);
            shiftMainPalette(0x100, 0x100, fade);
            markMainPalettesDirty();
            if (fade > 0) {
                return;
            }
            task->unk22 = 0;
            task->state++;
            break;
        case 0x3D:
            task->state++;
            break;
        case 0x3E:
            queueAfterLoopMovieRange(starts[task->unk2A], lasts[task->unk2A], -1);
            task->state++;
        case 0x3F:
            if (isMovieFrameShown() != 0) {
                task->state = 0x41;
            }
            break;
        case 0x41:
            task->unk22++;
            fade = (s16) (0x1F - task->unk22);
            shiftMainPalette((s16) ((task->unk28 << 8) + 0xA00), 0x100, fade);
            markMainPalettesDirty();
            if (fade > 0) {
                return;
            }
            task->unk22 = 0;
            task->state++;
            break;
        case 0x42:
            task->state = 0x46;
            break;
        case 0x46:
            playSound(9);
            task->unk40 = startCaption(buildConvertCaption(0x15, task->species), 0x100, 0, 8, -0x100, 1);
            task->unk44 = startCaption(buildConvertCaption(0x16, task->species), 0, 0xAC, 0xF8, 0x200, 1);
            task->state++;
            break;
        case 0x47:
            if (isCaptionClosed(task->unk40) != 0) {
                if (isCaptionClosed(task->unk44) != 0) {
                    task->state = 0x50;
                }
            }
            break;
        case 0x50:
            decrementScanPercentage(task->species);
            fadeOutSubPalette(0, 0x100, 0xFFFF, 0, 0x10);
            fadeOutSubPalette(0x900, 0x100, 0xFFFF, 0, 0x10);
            fadeOutSubPalette(0x100, 0x7FD, 0xFFFF, 0, 0x10);
            fadeOutSubPalette(0xA00, 0x7FD, 0xFFFF, 0, 0x10);
            task->state++;
            break;
        case 0x51:
            decrementScanPercentage(task->species);
            if (isSubPaletteEffectRunning(-1) == 1) {
                return;
            }
            fadeInSubPalette(0, 0x100, 0xFFFF, 0, 0x10);
            fadeInSubPalette(0x900, 0x100, 0xFFFF, 0, 0x10);
            fadeInSubPalette(0x100, 0x7FD, 0xFFFF, 0, 0x10);
            fadeInSubPalette(0xA00, 0x7FD, 0xFFFF, 0, 0x10);
            task->state++;
            break;
        case 0x52:
            decrementScanPercentage(task->species);
            if (isSubPaletteEffectRunning(-1) == 1) {
                return;
            }
            fadeOutSubPalette(0, 0x100, 0xFFFF, 0, 0x10);
            fadeOutSubPalette(0x900, 0x100, 0xFFFF, 0, 0x10);
            fadeOutSubPalette(0x100, 0x7FD, 0xFFFF, 0, 0x10);
            fadeOutSubPalette(0xA00, 0x7FD, 0xFFFF, 0, 0x10);
            task->state++;
            break;
        case 0x53:
            decrementScanPercentage(task->species);
            if (isSubPaletteEffectRunning(-1) == 1) {
                return;
            }
            fadeInSubPalette(0, 0x100, 0xFFFF, 0, 0x10);
            fadeInSubPalette(0x900, 0x100, 0xFFFF, 0, 0x10);
            fadeInSubPalette(0x100, 0x7FD, 0xFFFF, 0, 0x10);
            fadeInSubPalette(0xA00, 0x7FD, 0xFFFF, 0, 0x10);
            task->state++;
            break;
        case 0x54:
            decrementScanPercentage(task->species);
            if (isSubPaletteEffectRunning(-1) == 1) {
                return;
            }
            fadeOutSubPalette(0, 0x100, 0xFFFF, 0, 1);
            fadeOutSubPalette(0x900, 0x100, 0xFFFF, 0, 1);
            fadeOutSubPalette(0x100, 0x7FD, 0xFFFF, 0, 1);
            fadeOutSubPalette(0xA00, 0x7FD, 0xFFFF, 0, 1);
            task->state++;
            break;
        case 0x55:
            decrementScanPercentage(task->species);
            if (isSubPaletteEffectRunning(-1) == 1) {
                return;
            }
            /* match depends on testing the old value while incrementing. */
            if (task->unk22++ < 0) {
                return;
            }
            createConvertedDigimon(task);
            clearScanPercent(task->species);
            decrementScanPercentage(task->species);
            task->unk22 = 0;
            task->state++;
            break;
        case 0x56:
            fadeInSubPalette(0, 0x100, 0xFFFF, 0, 2);
            fadeInSubPalette(0x900, 0x100, 0xFFFF, 0, 2);
            fadeInSubPalette(0x100, 0x7FD, 0xFFFF, 0, 2);
            fadeInSubPalette(0xA00, 0x7FD, 0xFFFF, 0, 2);
            task->state++;
            break;
        case 0x57:
            if (isSubPaletteEffectRunning(-1) != 1) {
                task->state++;
            }
            break;
        case 0x58:
            if (getPadPressed() & 1) {
                task->state = 0x5A;
            }
            break;
        case 0x5A:
            fadeOutMainPalette(0, 0x100, 0, 0, 4);
            fadeOutMainPalette(0x900, 0x100, 0, 0, 4);
            fadeOutMainPalette(0x100, 0x7FD, 0, 0, 4);
            fadeOutMainPalette(0xA00, 0x7FD, 0, 0, 4);
            fadeOutSubPalette(0, 0x100, 0, 0, 4);
            fadeOutSubPalette(0x900, 0x100, 0, 0, 4);
            fadeOutSubPalette(0x100, 0x7FD, 0, 0, 4);
            fadeOutSubPalette(0xA00, 0x7FD, 0, 0, 4);
            task->state++;
            break;
        case 0x5B:
            if (isMainPaletteEffectRunning(-1) == 1) {
                return;
            }
            closeConvert(task);
            task->state = 0x64;
            task->unk22 = 0;
            break;
        case 0x64:
            task->unk22++;
            if (task->unk22 <= 4) {
                return;
            }
            playBgm(0x19);
            endTask(task);
            break;
    }
    return;
}

/* The id of the Digimon the conversion scene made, once it has ended. */
s32 getConvertedDigimon(void) {
    if (CONVERT_TASK != NULL) {
        return 0;
    }
    return CONVERTED_DIGIMON;
}

/* Makes the caption of index from the species' name and stage.
 * match depends on: copying the table as a struct gives the original's
 * halfword pair copy loop. */
void *buildConvertCaption(s32 index, s32 species) {
    struct Array30 {
        u16 ids[30];
    };
    struct Array30 local = *(struct Array30 *) data_0210adc8;
    void *text;

    text = getMenuHelpText(local.ids[index]);
    if (species != -1) {
        setTextArg(0, getSpeciesShortName(species));
        setTextArg(1, getStageName((u16) getSpeciesStage(species)));
    }
    return expandText(text);
}

/* Empties the captions' slots. */
void initCaptions(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        CAPTION_TASK_IDS[i] = -1;
    }
}

/* Sets up the sub screen's text slot 6 for the captions (loadMainFontEntry). */
void initCaptionText(s32 unk0, s16 unk1) {
    loadMainFontEntry(6, (s8) unk0, (s8) (unk1 + 0x10));
    data_021b4978 = unk1;
}

/* Frees the captions' text slot. */
void freeCaptionText(void) {
    releaseMainGfxSlotsWithFile(6);
}
