#include "menus/digimon/menu_digivolve.h"
#include "battle/characters/chr.h"
#include "engine/bg/bg_layers.h"
#include "engine/bg/bg_screen.h"
#include "engine/data.h"
#include "engine/libs.h"
#include "engine/movie/movie_player.h"
#include "engine/palette/palette_fade.h"
#include "engine/sprite/sprite_create.h"
#include "engine/system/system.h"
#include "engine/ui/captions.h"
#include "menus/digiconvert/convert_captions.h"
#include "menus/digiconvert/convert_scene.h"

/* Runs the digivolution scene of the Digimon menu: plays the movie of the
 * target's stage between the species and the target, fades its palettes in and
 * out, shows the captions of the change and ends. */
void tickMenuDigivolve(void) {
    struct MenuDigivolveTask *task;
    struct SpriteOffset *offset;
    u16 starts[5] = {0};
    u16 lasts[5];
    u16 nextStarts[5];
    u16 nextEnds[5];
    s16 fade;

    lasts[0]      = data_0210ad80[0];
    lasts[1]      = data_0210ad80[1];
    lasts[2]      = data_0210ad80[2];
    lasts[3]      = data_0210ad80[3];
    lasts[4]      = data_0210ad80[4];
    nextStarts[0] = data_0210ad8c[0];
    nextStarts[1] = data_0210ad8c[1];
    nextStarts[2] = data_0210ad8c[2];
    nextStarts[3] = data_0210ad8c[3];
    nextStarts[4] = data_0210ad8c[4];
    nextEnds[0]   = data_0210ad98[0];
    nextEnds[1]   = data_0210ad98[1];
    nextEnds[2]   = data_0210ad98[2];
    nextEnds[3]   = data_0210ad98[3];
    nextEnds[4]   = data_0210ad98[4];
    task          = (struct MenuDigivolveTask *) getCurrentTask();
    switch (task->unk1C) {
        case 0x0:
            if (task->unk50 != 0) {
                playBgm(0x20);
            } else {
                playBgm(0x1B);
            }
            playMovie((s16) task->unk26, starts[task->unk26], lasts[task->unk26], -1);
            initMainBattleChrs(0x200);
            offset = getSpriteOffset(task->unk28);
            placeMainBattleChr(task->unk28, (s16) (offset->x + 0x80), (s16) (offset->y + 0x88), task->unk22, 0, 0, 0, 0);
            task->chr0 = getMainBattleChr(0);
            offset     = getSpriteOffset(task->unk2C);
            placeMainBattleChr(task->unk2C, (s16) (offset->x + 0x80), (s16) (offset->y + 0x88), task->unk24, 1, 1, 0, 0);
            task->chr1 = getMainBattleChr(1);
            initCaptionText(0xF, 0);
            fadeInMainPalette(0, 0x100, 0, 0, 4);
            fadeInMainPalette(0x900, 0x100, 0, 0, 4);
            fadeInMainPalette(0x100, 0x7FD, 0, 0, 4);
            fadeInMainPalette(0xA00, 0x7FD, 0, 0, 4);
            task->unk1C++;
            break;
        case 0x1:
            if (isMainPaletteEffectRunning(-1) == 1) {
                return;
            }
            task->unk20++;
            if (task->unk20 >= 0x3C) {
                task->unk20 = 0;
                task->unk1C = 0xA;
            }
            break;
        case 0xA:
            clearMainBattleChrFlags(0, 0x10);
            shiftMainPalette((s16) ((task->unk22 << 8) + 0xA00), 0x100, 0x1F);
            markMainPalettesDirty();
            task->unk1C++;
            break;
        case 0xB:
            task->unk1E = 0;
            task->unk1C = 0x14;
            break;
        case 0x14:
            task->unk1E++;
            fade = (s16) (0x1F - task->unk1E / 2);
            shiftMainPalette((s16) ((task->unk22 << 8) + 0xA00), 0x100, fade);
            markMainPalettesDirty();
            if (fade > 0) {
                return;
            }
            task->unk1E = 0;
            task->unk1C++;
            break;
        case 0x15:
            task->unk1C = 0x1E;
            break;
        case 0x1E:
            playSound(9);
            if (task->unk50 != 0) {
                task->caption1 = startCaption(buildConvertCaption(0xA, task->species), 0, 0xAC, 0xF8, 0x200, 0);
            } else {
                task->caption1 = startCaption(buildConvertCaption(0x0, task->species), 0, 0xAC, 0xF8, 0x200, 0);
            }
            task->unk1C++;
            break;
        case 0x1F:
            if (isCaptionClosed(task->caption1) != 0) {
                task->unk1C++;
            }
            break;
        case 0x20:
            task->unk1C = 0x28;
            break;
        case 0x28:
            task->unk1E = 0;
            task->unk1C++;
            break;
        case 0x29:
            task->unk1E++;
            fade = (s16) (task->unk1E / 3);
            shiftMainPalette((s16) ((task->unk22 << 8) + 0xA00), 0x100, fade);
            shiftMainPalette(0x100, 0x100, fade);
            markMainPalettesDirty();
            if (fade < 0x1F) {
                return;
            }
            task->unk1E = 0;
            task->unk1C++;
            break;
        case 0x2A:
            queueNextMovieRange(nextStarts[task->unk26], nextEnds[task->unk26], -1);
            task->unk20 = 0;
            task->unk1C++;
        case 0x2B:
            task->unk20++;
            if (task->unk20 >= 4) {
                task->unk20 = 0;
                task->unk1C = 0x32;
            }
            break;
        case 0x32:
            setMainBattleChrFlags(0, 0x10);
            task->unk1C++;
            break;
        case 0x33:
            clearMainBattleChrFlags(1, 0x10);
            shiftMainPalette((s16) ((task->unk24 << 8) + 0xA00), 0x100, 0x1F);
            markMainPalettesDirty();
            task->unk1C++;
            break;
        case 0x34:
            task->unk1E = 0;
            task->unk1C = 0x3C;
            break;
        case 0x3C:
            task->unk1E++;
            fade = (s16) (0x1F - task->unk1E);
            shiftMainPalette(0x100, 0x100, fade);
            markMainPalettesDirty();
            if (fade > 0) {
                return;
            }
            task->unk1E = 0;
            task->unk1C++;
            break;
        case 0x3D:
            task->unk1C++;
            break;
        case 0x3E:
            queueAfterLoopMovieRange(starts[task->unk26], lasts[task->unk26], -1);
            task->unk1C++;
        case 0x3F:
            if (isMovieFrameShown() != 0) {
                task->unk1C = 0x41;
            }
            break;
        case 0x41:
            task->unk1E++;
            fade = (s16) (0x1F - task->unk1E);
            shiftMainPalette((s16) ((task->unk24 << 8) + 0xA00), 0x100, fade);
            markMainPalettesDirty();
            if (fade > 0) {
                return;
            }
            task->unk1E = 0;
            task->unk1C++;
            break;
        case 0x42:
            task->unk1C = 0x46;
            break;
        case 0x46:
            playSound(9);
            if (task->unk50 != 0) {
                task->caption0 = startCaption(buildConvertCaption(0xB, task->target), 0x100, 0, 8, -0x100, 1);
                task->caption1 = startCaption(buildConvertCaption(0xC, task->target), 0, 0xAC, 0xF8, 0x200, 1);
            } else {
                task->caption0 = startCaption(buildConvertCaption(0x1, task->target), 0x100, 0, 8, -0x100, 1);
                task->caption1 = startCaption(buildConvertCaption(0x2, task->target), 0, 0xAC, 0xF8, 0x200, 1);
            }
            task->unk1C++;
            break;
        case 0x47:
            if (isCaptionClosed(task->caption0) != 0) {
                if (isCaptionClosed(task->caption1) != 0) {
                    task->unk1C = 0x50;
                }
            }
            break;
        case 0x50:
            playSound(9);
            if (task->unk50 != 0) {
                task->caption0 = startCaption(buildConvertCaption(0xD, -1), 0x100, 0, 8, -0x100, 1);
            } else {
                task->caption0 = startCaption(buildConvertCaption(0x3, -1), 0x100, 0, 8, -0x100, 1);
            }
            task->unk1C++;
            break;
        case 0x51:
            if (isCaptionClosed(task->caption0) != 0) {
                task->unk1C = 0x5A;
            }
            break;
        case 0x5A:
            fadeOutMainPalette(0, 0x100, 0, 0, 4);
            fadeOutMainPalette(0x900, 0x100, 0, 0, 4);
            fadeOutMainPalette(0x100, 0x7FD, 0, 0, 4);
            fadeOutMainPalette(0xA00, 0x7FD, 0, 0, 4);
            task->unk1C++;
            break;
        case 0x5B:
            if (isMainPaletteEffectRunning(-1) == 1) {
                return;
            }
            removeMainBattleChr(0);
            removeMainBattleChr(1);
            freeMainSprite(0);
            freeMainSprite(1);
            freeMainSprite(2);
            freeCaptionText();
            stopMovie();
            task->unk1C = 0x64;
            task->unk1E = 0;
            break;
        case 0x64:
            task->unk1E++;
            if (task->unk1E <= 4) {
                return;
            }
            playBgm(0x19);
            endTask(task);
            endBattleChrs();
            break;
    }
    return;
}

/* Whether the scene started from the Digimon menu has ended. */
u8 isMenuDigivolveDone(void) {
    u8 ended;

    if (MENU_DIGIVOLVE_TASK == NULL) {
        ended = TRUE;
    } else {
        ended = FALSE;
    }
    return ended;
}

/* Starts the scene that converts a scanned species into a Digimon (the
 * converter screen's). */
void startConvert(s32 species) {
    startConvertTask(species);
}
