#include "menus/digimon/tamer_play_time.h"
#include "engine/bg/bg_layers.h"
#include "engine/bg/bg_load.h"
#include "engine/bg/bg_screen_task.h"
#include "engine/data.h"
#include "engine/libs.h"
#include "engine/save/progress.h"
#include "engine/system/display.h"
#include "engine/text/expand_text.h"
#include "engine/text/print_text.h"
#include "engine/text/text_args.h"
#include "engine/text/text_banks.h"
#include "engine/text/text_object.h"
#include "engine/text/window_text.h"
#include "link/wifi.h"
#include "menus/digimon/data.h"
#include "menus/digimon/tamer_screen.h"

/* Draws the Tamer screen's statistics: its numbers, level, friend count and
 * the labels beside them. */
void drawTamerStatistics(struct TamerScreen *screen) {
    struct TextWindow text;
    u16 *buffer;

    freeBgGraphics(&data_ov006_0229f458);
    freeBgGraphics(&data_ov006_0229f488);
    loadMainBgGraphicsDefault(&data_ov006_0229f458, 0x40, 1, 5);
    popMainVramToMark(2, screen->unk4A);
    screen->unk4A = allocMainVram(2, 1);
    setTextFlag80();

    buffer = (u16 *) allocVramTransferData(0xE);
    formatNumber(screen->unk38 / 10, 3, buffer, 1);
    buffer[3] = 0x12;
    formatNumber(screen->unk38 % 10, 1, buffer + 4, 3);
    text.unk4   = 2;
    text.unkA   = allocMainVram(2, 0xC);
    text.font   = 2;
    text.height = 2;
    text.width  = 6;
    text.unk1C  = allocVramTransferData(0x180);
    text.unk20  = allocVramTransferData(0x18);
    text.flags  = 8;
    initTextCanvas(&text);
    printTextToCanvas(&text, buffer, 0, 9999);
    drawWindowImage(0x18, 2, &text);
    if (text.width != 0 && text.height != 0) {
        freeWindowImage(&text);
        CLEAR(&text, sizeof(text));
    }

    buffer = (u16 *) allocVramTransferData(0xE);
    formatNumber(screen->unk3C / 10, 3, buffer, 1);
    buffer[3] = 0x12;
    formatNumber(screen->unk3C % 10, 1, buffer + 4, 3);
    text.unk4   = 2;
    text.unkA   = allocMainVram(2, 0xC);
    text.font   = 2;
    text.height = 2;
    text.width  = 6;
    text.unk1C  = allocVramTransferData(0x180);
    text.unk20  = allocVramTransferData(0x18);
    text.flags  = 8;
    initTextCanvas(&text);
    printTextToCanvas(&text, buffer, 0, 9999);
    drawWindowImage(0x18, 5, &text);
    if (text.width != 0 && text.height != 0) {
        freeWindowImage(&text);
        CLEAR(&text, sizeof(text));
    }

    buffer = (u16 *) allocVramTransferData(0xE);
    formatNumber(screen->unk40, 5, buffer, 0);
    buffer[5]   = 0xFFFF;
    text.unk4   = 2;
    text.unkA   = allocMainVram(2, 0xC);
    text.font   = 2;
    text.height = 2;
    text.width  = 6;
    text.unk1C  = allocVramTransferData(0x180);
    text.unk20  = allocVramTransferData(0x18);
    text.flags  = 8;
    initTextCanvas(&text);
    printTextToCanvas(&text, buffer, 0, 9999);
    drawWindowImage(0x18, 8, &text);
    if (text.width != 0 && text.height != 0) {
        freeWindowImage(&text);
        CLEAR(&text, sizeof(text));
    }

    buffer = (u16 *) allocVramTransferData(0xA);
    formatNumber(screen->unk46, 4, buffer, 0);
    text.unk4   = 2;
    text.unkA   = allocMainVram(2, 8);
    text.font   = 2;
    text.height = 2;
    text.width  = 4;
    text.unk1C  = allocVramTransferData(0x100);
    text.unk20  = allocVramTransferData(0x10);
    text.flags  = 8;
    initTextCanvas(&text);
    printTextToCanvas(&text, buffer, 0, 9999);
    drawWindowImage(0x1A, 0xB, &text);
    if (text.width != 0 && text.height != 0) {
        freeWindowImage(&text);
        CLEAR(&text, sizeof(text));
    }

    buffer    = (u16 *) allocVramTransferData(0xA);
    buffer[0] = 0x5B;
    buffer[1] = 0x65;
    formatNumber(screen->unk44, 2, buffer + 2, 0);
    text.unk4   = 2;
    text.unkA   = allocMainVram(2, 8);
    text.font   = 2;
    text.height = 2;
    text.width  = 4;
    text.unk1C  = allocVramTransferData(0x100);
    text.unk20  = allocVramTransferData(0x10);
    text.flags  = 8;
    initTextCanvas(&text);
    printTextToCanvas(&text, buffer, 0, 9999);
    drawWindowImage(0x1A, 0xE, &text);
    if (text.width != 0 && text.height != 0) {
        freeWindowImage(&text);
        CLEAR(&text, sizeof(text));
    }

    buffer = (u16 *) allocVramTransferData(0x8);
    formatNumber(screen->friendCount, 2, buffer, 0);
    buffer[2]   = 0xFFFF;
    text.unk4   = 2;
    text.unkA   = allocMainVram(2, 6);
    text.width  = 3;
    text.font   = 2;
    text.height = 2;
    text.unk1C  = allocVramTransferData(0xC0);
    text.unk20  = allocVramTransferData(0xC);
    text.flags  = 8;
    initTextCanvas(&text);
    printTextToCanvas(&text, buffer, 0, 9999);
    drawWindowImage(0x1B, 0x11, &text);
    if (text.width != 0 && text.height != 0) {
        freeWindowImage(&text);
        CLEAR(&text, sizeof(text));
    }
    clearTextFlag80();
}

/* Loads the backgrounds of /dat/bg/mtm_top again: entries 0x3E and 0x3F of
 * data_0213537c, for the main and the sub screen. */
void reloadTamerMainBackgrounds(void) {
    freeBgGraphics(&data_ov006_0229f458);
    freeBgGraphics(&data_ov006_0229f488);
    loadMainBgGraphicsDefault(&data_ov006_0229f458, 0x3E, 1, 2);
    loadMainBgGraphicsDefault(&data_ov006_0229f488, 0x3F, 2, 2);
}

/* Draws the play time, hours:minutes:seconds (text 0x4B), when it has changed
 * since it was last drawn. */
void drawPlayTime(struct TamerScreen *screen) {
    s32 time[3];
    struct TextWindow text;
    u16 *buffer;
    void *format;

    if (screen->playTimeChar == -1) {
        return;
    }
    getPlayTimeParts(&time[0], &time[1], &time[2]);
    if (screen->hours == time[0] && screen->minutes == time[1] && screen->seconds == time[2]) {
        return;
    }
    screen->hours   = time[0];
    screen->minutes = time[1];
    screen->seconds = time[2];
    setTextFlag80();
    buffer = (u16 *) allocVramTransferData(6);
    formatNumber(time[0], 2, buffer, 1);
    setTextArg(0, buffer);
    buffer = (u16 *) allocVramTransferData(6);
    formatNumber(time[1], 2, buffer, 1);
    setTextArg(1, buffer);
    buffer = (u16 *) allocVramTransferData(6);
    formatNumber(time[2], 2, buffer, 1);
    setTextArg(2, buffer);
    format      = getMenuHelpText(0x4B);
    format      = expandText(format);
    text.unk4   = 2;
    text.unkA   = screen->playTimeChar;
    text.width  = 8;
    text.font   = 2;
    text.height = 2;
    text.unk1C  = allocVramTransferData(0x200);
    text.unk20  = allocVramTransferData(0x20);
    text.flags  = 3;
    initTextCanvas(&text);
    printTextToCanvas(&text, format, 0, 9999);
    drawWindowImage(0x15, 0xE, &text);
    if (text.width != 0 && text.height != 0) {
        freeWindowImage(&text);
        CLEAR(&text, sizeof(text));
    }
    clearTextFlag80();
}

/* Counts the friends of the Wi-Fi roster: the entries before the first that
 * DWC_GetFriendDataType finds empty. */
s16 countRosterFriends(void) {
    struct WifiData *wifi = (struct WifiData *) data_021db618;
    s32 i;

    for (i = 0; i < 16; i++) {
        if (DWC_GetFriendDataType(wifi->friends[i]) == 0) {
            return i;
        }
    }
    return i;
}
