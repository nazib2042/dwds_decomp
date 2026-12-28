#include "menus/digiconvert/convert_scene.h"
#include "battle/characters/chr.h"
#include "battle/characters/chr_system.h"
#include "engine/bg/bg_affine.h"
#include "engine/bg/bg_layers.h"
#include "engine/bg/bg_screen.h"
#include "engine/data.h"
#include "engine/digimon/digimon_records.h"
#include "engine/digimon/game_data.h"
#include "engine/digimon/species_flags.h"
#include "engine/gfx/gfx_files.h"
#include "engine/libs.h"
#include "engine/movie/movie_player.h"
#include "engine/palette/palette_buffers.h"
#include "engine/palette/palette_fade.h"
#include "engine/save/game_state.h"
#include "engine/sprite/sprite.h"
#include "engine/sprite/sprite_create.h"
#include "engine/system/display.h"
#include "engine/system/display_modes.h"
#include "engine/system/system.h"
#include "engine/text/font.h"
#include "engine/ui/captions.h"
#include "engine/window/window.h"
#include "menus/digiconvert/convert_captions.h"
#include "menus/widgets/digimon_detail.h"
#include "menus/widgets/status_window.h"
#include "menus/widgets/window_anim.h"
#include "nitro/g2d.h"
#include "title/title_menu.h"

/* Starts the conversion scene for the species: makes its task, work block
 * and graphics. */
void startConvertTask(s32 species) {
    struct ConvertTask *task;

    if (CONVERT_TASK != NULL) {
        return;
    }
    initCaptions();
    setupDisplayModeScreens(7);
    task              = (struct ConvertTask *) createTask(tickConvert, 0x120);
    task->task.onEnd  = endConvertTask;
    CONVERT_TASK_ID   = getTaskId(task);
    CONVERT_TASK      = task;
    CONVERTED_DIGIMON = 0;
    task->work        = heapAlloc(sizeof(struct ConvertWork), 4);
    memset(task->work, 0, sizeof(struct ConvertWork));
    task->state      = 0;
    task->unk22      = 0;
    task->unk24      = 0;
    task->unk26      = 0;
    task->unk28      = 1;
    task->species    = species;
    task->unk2C      = getSpeciesFormNumber(species);
    task->windows[0] = 0xFF;
    task->windows[1] = 0xFF;
    task->windows[2] = 0xFF;
    switch (getSpeciesStage(species)) {
        case 0:
            task->unk2A = 4;
            break;
        case 1:
            task->unk2A = 0;
            break;
        case 2:
            task->unk2A = 1;
            break;
        case 3:
        case 5:
            task->unk2A = 2;
            break;
        case 4:
            task->unk2A = 3;
            break;
    }
    setSubWindowBackgrounds(0, 1);
    loadConvertBg(task);
    loadSubWindowFrame();
    initConvertText();
}

/* The end of the conversion scene's task. */
void endConvertTask(void) {
    CONVERT_TASK_ID = -1;
    CONVERT_TASK    = NULL;
}

/* Tears the conversion scene down: its sprites, ov001's characters, the
 * movie, its windows, text slots and background. */
void closeConvert(struct ConvertTask *task) {
    void *work;

    stopSubPaletteEffectsButFades(task->unk4C);
    removeAllMainBattleChrs();
    endBattleChrs();
    freeMainSprites();
    freeSubSprites();
    freeCaptionText();
    stopMovie();
    closeConvertStatus();
    if (task->windows[0] != 0xFF) {
        closeWindow(task->windows[0]);
        task->windows[0] = 0xFF;
    }
    if (task->windows[1] != 0xFF) {
        closeWindow(task->windows[1]);
        task->windows[1] = 0xFF;
    }
    if (task->windows[2] != 0xFF) {
        closeWindow(task->windows[2]);
        task->windows[2] = 0xFF;
    }
    freeSubWindowFrame();
    freeConvertText();
    freeConvertBg(task);
    work = task->work;
    heapFree(work);
}

/* Loads the scene's background, the table's 0xF ("m_bg02"). */
void loadConvertBg(struct ConvertTask *task) {
    const char **paths;

    paths                      = getBgGraphicsFiles(0xF);
    task->work->bg.paletteFile = loadPaletteFile(&task->work->bg.palette, paths[0]);
    task->work->bg.charFile    = loadCharFile(&task->work->bg.chars, paths[1]);
    task->work->bg.screenFile  = loadScreenFile(&task->work->bg.screen, paths[2]);
}

/* Frees the scene's background, as freeBgGraphics does. */
void freeConvertBg(struct ConvertTask *task) {
    void *file;

    file = task->work->bg.paletteFile;
    if (file != NULL) {
        heapFree(file);
        task->work->bg.paletteFile = NULL;
    }
    file = task->work->bg.charFile;
    if (file != NULL) {
        heapFree(file);
        task->work->bg.charFile = NULL;
    }
    file = task->work->bg.screenFile;
    if (file == NULL) {
        return;
    }
    heapFree(file);
    task->work->bg.screenFile = NULL;
}

/* Copies the scene's background characters to the sub screen's VRAM, loads
 * its palette, starts its palette effect and copies its screen. */
void showConvertSceneBackground(struct ConvertTask *task) {
    struct VramCopy copy     = {0};
    struct ScreenCopy screen = {0};
    struct CharacterData *chars;
    struct NNSG2dPaletteData *palette;
    struct ScreenData *screenData;
    s32 size;

    chars     = task->work->bg.chars;
    copy.src  = chars->data;
    copy.dest = (void *) G2S_GetBG3CharPtr();
    copy.size = chars->size;
    queueVramTransfer(&copy);
    palette = task->work->bg.palette;
    size    = getPaletteSize((s32) task->work->bg.paletteFile, palette);
    loadSubPalette(0, (u16) (size >> 1), (s32) palette->pRawData);
    task->unk4C      = startSubPaletteFlash(2, 0xE, 6, 1, 10000);
    screenData       = task->work->bg.screen;
    screen.bg        = 3;
    screen.unk2      = 0;
    screen.unk4      = 0;
    screen.x         = 0;
    screen.y         = 0;
    screen.srcX      = 0;
    screen.srcY      = 0;
    screen.width     = 0x20;
    screen.height    = 0x20;
    screen.src       = screenData->data;
    screen.srcWidth  = 0x20;
    screen.srcHeight = 0x20;
    copySubBgScreenAndFlush((u8 *) &screen);
    setMainBgOffset(0, 0, 0);
    setMainBgOffset(1, 0, 0);
    setMainBgOffset(2, 0, 0);
    setMainBgOffset(3, 0, 0);
    setSubBgOffset(0, 0, 0);
    setSubBgOffset(1, 0, 0);
    setSubBgOffset(2, 0, 0);
    setSubBgOffset(3, 0, 0);
}

/* Loads the sub screen's window frame, the "m_win" background. */
void loadSubWindowFrame(void) {
    loadSubWindowFrameInSlot(0, 2);
}

/* Unloads it. */
void freeSubWindowFrame(void) {
    unloadSubWindowFrame();
}

/* Sets up the main screen's text slots 1, 2, 4 and 5. */
void initConvertText(void) {
    loadSubFontEntry(2, 1, 0xE);
    loadSubFontEntry(1, 2, 0xE);
    loadSubFontEntry(4, 3, 0xE);
    loadSubFontEntry(5, 4, 0xE);
}

/* Frees them. */
void freeConvertText(void) {
    releaseSubGfxSlotsWithFile(1);
    releaseSubGfxSlotsWithFile(2);
    releaseSubGfxSlotsWithFile(4);
    releaseSubGfxSlotsWithFile(5);
}

/* Shows the converted Digimon in the detail and status windows. */
void showConvertedDigimon(struct ConvertTask *task) {
    struct Params02059d8c detail;
    struct StatusParams status;

    buildDigimonRecord(task->species, &task->work->digimon);
    task->work->digimon.expCurve = 0xFF;
    task->work->digimon.unk1D    = 0xFF;
    detail.digimon               = &task->work->digimon;
    detail.window                = task->windows[0];
    detail.x                     = 1;
    detail.y                     = 1;
    detail.unkC                  = 0;
    detail.unkE                  = 1;
    detail.unk10                 = 2;
    detail.unk12                 = 5;
    detail.unk14[0]              = 0;
    detail.unk14[1]              = 0;
    detail.unk14[2]              = 0;
    detail.unk14[3]              = 0;
    detail.unk14[4]              = 0;
    detail.unk1E                 = 0;
    detail.unk20                 = 0;
    detail.unk22                 = 1;
    detail.unk24                 = 2;
    detail.unk26                 = 9;
    drawDigimonDetail(0, &detail);
    MI_CpuFill8(&status, 0, sizeof(status));
    status.digimon = &task->work->digimon;
    status.window  = task->windows[1];
    status.x       = 1;
    status.y       = 5;
    status.unk6    = 1;
    status.unk8    = 1;
    status.unk10   = 3;
    status.unk12   = 4;
    status.unk14   = 5;
    status.unk16   = 6;
    status.unk24   = 0;
    status.unk26   = 0x7A;
    status.unk28   = 2;
    status.unk2A   = 1;
    status.unk22   = 1;
    status.unk2C   = 0;
    drawStatusWindow(0, &status);
}

/* Makes the scanned species into a Digimon, remembers its id and shows it in
 * the detail and status windows. */
void createConvertedDigimon(struct ConvertTask *task) {
    struct Digimon *digimon;

    rebuildDigimonStats(&task->work->digimon, task->species);
    digimon           = getDigimonAt(addDigimon(task->species));
    CONVERTED_DIGIMON = digimon->id;
    MI_CpuCopy8(&task->work->digimon, digimon, sizeof(struct Digimon));
    digimon->id = CONVERTED_DIGIMON;
    setSpeciesFlags640And7D0(task->species);
    setDigimonDetailDigimon(0, &task->work->digimon);
    setDigimonDetailTextKinds(0, 0, 0, 1, 0, 1);
    updateStatusWindow(0, &task->work->digimon);
}

/* Closes the status displays the scene opened. */
void closeConvertStatus(void) {
    freeDigimonDetailSprites(0);
    closeDigimonDetailDisplay(0);
    freeStatusWindowSprites(0);
    closeStatusWindow(0);
}

/* Sets the four scan digits' sprites at x, y to the species' scan
 * percentage. */
void setScanDigits(s32 species, s32 x, s32 y) {
    struct SpeciesRecord *record;
    s32 count;

    record = getSpeciesRecord(species);
    count  = record->count2;
    createSubSpriteAt(0x3B7, (s16) x, y, 6, 0, 0);
    createSubSpriteAt(0x3B7, (s16) (x + 0x16), y, 6, 0, 1);
    createSubSpriteAt(0x3B7, (s16) (x + 0x2C), y, 6, 0, 2);
    createSubSpriteAt(0x3B6, (s16) (x + 0x42), y, 6, 0, 3);
    setSubSpriteAnim(2, (s8) (count % 10), -1);
    setSubSpriteAnim(1, (s8) ((count % 100) / 10), -1);
    setSubSpriteAnim(0, (s8) ((count % 1000) / 100), -1);
}

/* Shows the species' scan percentage less one on the sub screen's digits. */
void decrementScanPercentage(s32 species) {
    struct SpeciesRecord *record;
    s32 count;

    record = getSpeciesRecord(species);
    count  = record->count2;
    count--;
    if (count < 0) {
        count = 0;
    }
    record->count2 = count;
    setSubSpriteAnim(2, (s8) (count % 10), -1);
    setSubSpriteAnim(1, (s8) ((count % 100) / 10), -1);
    setSubSpriteAnim(0, (s8) ((count % 1000) / 100), -1);
}

/* Clears a species' scan percentage, bits 20-29 of its state. */
void clearScanPercent(s32 species) {
    s32 *state;

    state = getSpeciesRecord(species);
    *state &= 0xC00FFFFF;
}
