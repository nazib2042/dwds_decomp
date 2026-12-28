#include "menus/digiconvert/digiconvert_view.h"
#include "engine/data.h"
#include "engine/digimon/digimon_records.h"
#include "engine/libs.h"
#include "engine/sprite/sprite_create.h"
#include "engine/system/system.h"
#include "engine/text/font.h"
#include "engine/ui/dial.h"
#include "engine/window/window.h"
#include "engine/window/window_draw.h"
#include "menus/digiconvert/digiconvert_data.h"
#include "menus/widgets/scroll_bar.h"
#include "menus/widgets/status_window.h"
#include "menus/widgets/text_list.h"

/* Loads the Digiconvert screen's fonts. */
void loadDigiconvertFonts(void) {
    loadSubFontEntry(1, 2, 0xF);
    loadSubFontEntry(2, 4, 0xF);
    loadSubFontEntry(4, 7, 0xF);
    loadSubFontEntry(5, 8, 0xF);
    loadMainFontEntry(1, 3, 0xF);
    loadMainFontEntry(2, 5, 0xF);
    loadMainFontEntry(3, 6, 0xF);
}

/* Frees the Digiconvert screen's fonts. */
void freeDigiconvertFonts(void) {
    releaseSubGfxSlotsWithFile(1);
    releaseSubGfxSlotsWithFile(2);
    releaseSubGfxSlotsWithFile(4);
    releaseSubGfxSlotsWithFile(5);
    releaseMainGfxSlotsWithFile(1);
    releaseMainGfxSlotsWithFile(2);
    releaseMainGfxSlotsWithFile(3);
}

/* Opens an 18 by 18 window at x, y. */
void openConvertListWindow(s16 x, s16 y) {
    struct WindowParams params;

    params.x        = x;
    params.flags    = 0;
    params.y        = y;
    params.gfxSlot  = 0;
    params.unk8     = 0;
    params.unkA     = 0;
    params.width    = 18;
    params.height   = 18;
    params.unk10    = 0;
    params.unk12    = 0;
    params.unk14    = 0xFFFF;
    params.unk16    = 0xFFFF;
    params.unk18    = 0xFFFF;
    params.callback = NULL;
    createWindow(&params);
}

/* Opens a 26 by 8 window at x, y. */
void openConvertMessageWindow(s16 x, s16 y) {
    struct WindowParams params;

    params.x        = x;
    params.flags    = 0;
    params.y        = y;
    params.gfxSlot  = 0;
    params.unk8     = 17;
    params.unkA     = 20;
    params.width    = 26;
    params.height   = 8;
    params.unk10    = 0;
    params.unk12    = 0;
    params.unk14    = 0xFFFF;
    params.unk16    = 0xFFFF;
    params.unk18    = 0xFFFF;
    params.callback = NULL;
    createWindow(&params);
}

/* Opens a 26 by 4 window at x, y. */
void openConvertPromptWindow(s16 x, s16 y) {
    struct WindowParams params;

    params.x        = x;
    params.flags    = 0;
    params.y        = y;
    params.gfxSlot  = 0;
    params.unk8     = 17;
    params.unkA     = 28;
    params.width    = 26;
    params.height   = 4;
    params.unk10    = 0;
    params.unk12    = 0;
    params.unk14    = 0xFFFF;
    params.unk16    = 0xFFFF;
    params.unk18    = 0xFFFF;
    params.callback = NULL;
    createWindow(&params);
}

/* Draws the preview's rectangle in window 3, at y 0x20 or 0x1c, and redraws
 * the window. */
void drawConvertPreviewRect(struct Digiconvert *digiconvert, s32 mode) {
    struct Rect rect;

    if (mode == 0) {
        rect.x      = 0x11;
        rect.y      = 0x20;
        rect.width  = 0x1a;
        rect.height = 4;
        drawWindowFrame20(digiconvert->windows[3], 0, rect, 0, 0);
    } else {
        rect.x      = 0x11;
        rect.y      = 0x1c;
        rect.width  = 0x1a;
        rect.height = 4;
        drawWindowFrame20(digiconvert->windows[3], 0, rect, 0, 0);
    }
    redrawWindow(digiconvert->windows[3]);
}

/* Makes the Digiconvert screen's openDial object on its order. */
void createConvertDial(struct Digiconvert *digiconvert) {
    s16 params[8];

    params[0]          = 4;
    params[1]          = 0x92;
    params[2]          = 0x64;
    params[3]          = 0x21;
    params[5]          = 4;
    params[4]          = 0x30;
    params[6]          = digiconvert->order->order;
    digiconvert->unk40 = openDial((struct DialParams *) params);
}

/* Frees the Digiconvert screen's openDial object. */
void freeConvertDial(struct Digiconvert *digiconvert) {
    closeDial(digiconvert->unk40);
    digiconvert->unk40 = -1;
}

/* Makes the list's scroll bar and its sprite. */
void createDigiconvertScrollBar(struct Digiconvert *digiconvert) {
    struct {
        s16 top;
        s16 rows;
        s16 end;
        s16 x;
        s16 y;
        s16 unkA;
        s16 height;
        s16 unkE;
        u32 sprite;
        s16 unk14;
        s16 unk16;
    } params;

    digiconvert->scrollBarSprite = createMainSprite(0x3A1, 0, 0, 5, 0);
    params.top                   = digiconvert->scroll->top;
    params.rows                  = digiconvert->scroll->rows;
    params.end                   = digiconvert->scroll->maxTop + digiconvert->scroll->rows;
    params.x                     = 0xE8;
    params.y                     = 0x10;
    params.unkA                  = 0x10;
    params.height                = 0x80;
    params.sprite                = digiconvert->scrollBarSprite;
    params.unk14                 = 0;
    params.unk16                 = -8;
    digiconvert->scrollBar       = createScrollBar(0, &params);
}

/* Frees the scroll bar and its sprite. */
void freeDigiconvertScrollBar(struct Digiconvert *digiconvert) {
    freeMainSprite(digiconvert->scrollBarSprite);
    closeScrollBar(digiconvert->scrollBar);
    digiconvert->scrollBar = -1;
}

/* Makes the list of names in the order picked and the list of their scan
 * data beside it. */
void createDigiconvertLists(struct Digiconvert *digiconvert) {
    struct TextListParams params;
    struct DigiconvertWork *work;
    struct DigiconvertScroll *scroll;
    s32 i;

    if (digiconvert->work->names == NULL) {
        digiconvert->work->names = collectSpeciesShortNames();
    }
    switch (digiconvert->order->order + 1) {
        case 1:
            work       = digiconvert->work;
            work->list = work->lists[0];
            break;
        case 4:
            work       = digiconvert->work;
            work->list = work->lists[1];
            break;
        case 3:
            work       = digiconvert->work;
            work->list = work->lists[2];
            break;
        case 2:
            work       = digiconvert->work;
            work->list = work->lists[3];
            break;
        case 0:
            work       = digiconvert->work;
            work->list = work->lists[4];
            break;
    }
    digiconvert->scroll->rows = 8;
    scroll                    = digiconvert->scroll;
    scroll->maxTop            = countListedSpecies() - scroll->rows;
    params.unk8               = 2;
    params.unk9               = 9;
    params.unkA               = 1;
    params.unkC               = 1;
    params.unk0               = digiconvert->work->names;
    params.unk4               = digiconvert->work->list;
    params.unkE               = -1;
    params.unk10              = digiconvert->scroll->rows;
    params.unk12              = digiconvert->scroll->maxTop + digiconvert->scroll->rows;
    params.unk14              = data_021168a0;
    params.unk1C              = digiconvert->scroll->top;
    params.unk24              = digiconvert->windows[1];
    params.unk18              = 0;
    params.unk1A              = 0;
    params.unk20              = digiconvert->work->nameRows;
    for (i = 0; i < 8; i++) {
        params.unk25[i] = 0;
    }
    digiconvert->nameList = createTextList(&params);
    makeScanTexts(digiconvert->work->scanTexts, digiconvert->work->list, digiconvert->scroll->top);
    for (i = 0; i < 8; i++) {
        digiconvert->work->scanRows[i] = i;
    }
    params.unk8  = 2;
    params.unk9  = 5;
    params.unkA  = 0x91;
    params.unkC  = 3;
    params.unk0  = digiconvert->work->scanTexts;
    params.unk4  = digiconvert->work->scanRows;
    params.unkE  = -1;
    params.unk1C = 0;
    params.unk10 = 8;
    params.unk14 = data_021168c0;
    params.unk12 = 8;
    params.unk24 = digiconvert->windows[1];
    params.unk18 = 0;
    params.unk1A = 1;
    params.unk20 = digiconvert->work->scanRowsList;
    for (i = 0; i < 8; i++) {
        params.unk25[i] = 0;
    }
    digiconvert->scanList = createTextList(&params);
}

/* Frees the names and both lists. */
void freeDigiconvertLists(struct Digiconvert *digiconvert) {
    void *names;

    names = digiconvert->work->names;
    heapFree(names);
    digiconvert->work->names = NULL;
    closeTextList(digiconvert->nameList);
    digiconvert->nameList = -1;
    closeTextList(digiconvert->scanList);
    digiconvert->scanList = -1;
}

/* Shows the selected species' preview in the status window on window 0. */
void drawConvertStatusPreview(struct Digiconvert *digiconvert) {
    struct StatusParams status;

    MI_CpuFill8(&status, 0, sizeof(status));
    if (digiconvert->species >= 0) {
        buildDigimonRecord(digiconvert->species, (struct Digimon *) &digiconvert->work->unk13FC);
        digiconvert->work->unk13FC[0x1B] = 0xFF;
        digiconvert->work->unk13FC[0x1D] = 0xFF;
    }
    status.digimon = digiconvert->species >= 0 ? (struct Digimon *) &digiconvert->work->unk13FC : NULL;
    status.window  = digiconvert->windows[0];
    status.x       = 1;
    status.y       = 5;
    status.unk6    = 1;
    status.unk8    = 1;
    status.unk10   = 0;
    status.unk12   = 1;
    status.unk14   = 2;
    status.unk16   = 0xE;
    status.unk24   = 2;
    status.unk26   = 1;
    status.unk28   = 2;
    status.unk2A   = 1;
    status.unk22   = 2;
    status.unk2C   = 0;
    drawStatusWindow(0, &status);
}

/* Builds the preview Digimon from the selected species (when there is one),
 * clears its exp curve and unk1D byte, and updates the status display. */
void updateConvertPreviewStatus(struct Digiconvert *digiconvert) {
    if (digiconvert->species >= 0) {
        buildDigimonRecord(digiconvert->species, (struct Digimon *) &digiconvert->work->unk13FC);
        digiconvert->work->unk13FC[0x1B] = 0xFF;
        digiconvert->work->unk13FC[0x1D] = 0xFF;
    }
    updateStatusWindow(0, digiconvert->species >= 0 ? (struct Digimon *) &digiconvert->work->unk13FC : NULL);
}
