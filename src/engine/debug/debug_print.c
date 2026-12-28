#include "engine/debug/debug_print.h"
#include "engine/data.h"
#include "engine/input/touch.h"
#include "engine/libs.h"
#include "engine/movie/movie_player.h"
#include "engine/palette/palette_fade.h"
#include "engine/system/display.h"
#include "engine/system/system.h"
#include "nitro/g2.h"
#include "nitro/gx.h"
#include "nitro/mi.h"
#include "nitro/mmap.h"

/* Sets up the debug console on its screen's BG and starts the graphics. */
void initDebugPrintBg(void) {
    struct VramCopy copy = {0};

    clearDebugPrintScreen();
    if (VRAM_TRANSFER_END != NULL) {
        DC_FlushRange(DEBUG_PRINT_SCREEN, sizeof(DEBUG_PRINT_SCREEN));
    }
    if (DEBUG_PRINT_BG == 0) {
        GX_SetGraphicsMode(1, 0, 0);
        GX_SetBankForBG(0x40);
        REG_BG0CNT = (REG_BG0CNT & 0x43) | 0x400;
        REG_BG0CNT &= ~0x3;
        REG_BG0OFS = 0;
        if (VRAM_TRANSFER_END != NULL) {
            copy.src  = data_0212b29c;
            copy.dest = (void *) G2_GetBG0CharPtr();
            copy.size = 0x2000;
            queueVramTransfer(&copy);
            copy.src  = DEBUG_PRINT_SCREEN;
            copy.dest = (void *) G2_GetBG0ScrPtr();
            copy.size = 0x600;
            queueVramTransfer(&copy);
            loadMainPalette(0, 0x1f8, (s32) data_0212b0a4);
        } else {
            GX_LoadBG0Scr(DEBUG_PRINT_SCREEN, 0, sizeof(DEBUG_PRINT_SCREEN));
            GX_LoadBG0Char(data_0212b29c, 0, 0x2000);
            GX_LoadBGPltt(data_0212b0a4, 0, 0x1f8);
        }
        REG_DISPCNT = (REG_DISPCNT & ~0x1f00) | 0x100;
    }
    if (DEBUG_PRINT_BG == 1) {
        GX_SetGraphicsMode(1, 0, 0);
        GX_SetBankForBG(0x40);
        REG_BG1CNT = (REG_BG1CNT & 0x43) | 0x400;
        REG_BG1CNT &= ~0x3;
        REG_BG1OFS = 0;
        if (VRAM_TRANSFER_END != NULL) {
            copy.src  = data_0212b29c;
            copy.dest = (void *) G2_GetBG1CharPtr();
            copy.size = 0x2000;
            queueVramTransfer(&copy);
            copy.src  = DEBUG_PRINT_SCREEN;
            copy.dest = (void *) G2_GetBG1ScrPtr();
            copy.size = 0x600;
            queueVramTransfer(&copy);
            loadMainPalette(0, 0x1f8, (s32) data_0212b0a4);
        } else {
            GX_LoadBG1Scr(DEBUG_PRINT_SCREEN, 0, sizeof(DEBUG_PRINT_SCREEN));
            GX_LoadBG1Char(data_0212b29c, 0, 0x2000);
            GX_LoadBGPltt(data_0212b0a4, 0, 0x1f8);
        }
        REG_DISPCNT = (REG_DISPCNT & ~0x1f00) | 0x200;
    }
    if (DEBUG_PRINT_BG == 2) {
        GX_SetGraphicsMode(1, 0, 0);
        GX_SetBankForBG(0x40);
        REG_BG2CNT = (REG_BG2CNT & 0x43) | 0x400;
        REG_BG2CNT &= ~0x3;
        REG_BG2OFS = 0;
        if (VRAM_TRANSFER_END != NULL) {
            copy.src  = data_0212b29c;
            copy.dest = (void *) G2_GetBG2CharPtr();
            copy.size = 0x2000;
            queueVramTransfer(&copy);
            copy.src  = DEBUG_PRINT_SCREEN;
            copy.dest = (void *) G2_GetBG2ScrPtr();
            copy.size = 0x600;
            queueVramTransfer(&copy);
            loadMainPalette(0, 0x1f8, (s32) data_0212b0a4);
        } else {
            GX_LoadBG2Scr(DEBUG_PRINT_SCREEN, 0, sizeof(DEBUG_PRINT_SCREEN));
            GX_LoadBG2Char(data_0212b29c, 0, 0x2000);
            GX_LoadBGPltt(data_0212b0a4, 0, 0x1f8);
        }
        REG_DISPCNT = (REG_DISPCNT & ~0x1f00) | 0x400;
    }
    if (DEBUG_PRINT_BG == 3) {
        GX_SetGraphicsMode(1, 0, 0);
        GX_SetBankForBG(0x40);
        REG_BG3CNT = (REG_BG3CNT & 0x43) | 0x400;
        REG_BG3CNT &= ~0x3;
        REG_BG3OFS = 0;
        if (VRAM_TRANSFER_END != NULL) {
            copy.src  = data_0212b29c;
            copy.dest = (void *) G2_GetBG3CharPtr();
            copy.size = 0x2000;
            queueVramTransfer(&copy);
            copy.src  = DEBUG_PRINT_SCREEN;
            copy.dest = (void *) G2_GetBG3ScrPtr();
            copy.size = 0x600;
            queueVramTransfer(&copy);
            loadMainPalette(0, 0x1f8, (s32) data_0212b0a4);
        } else {
            GX_LoadBG3Scr(DEBUG_PRINT_SCREEN, 0, sizeof(DEBUG_PRINT_SCREEN));
            GX_LoadBG3Char(data_0212b29c, 0, 0x2000);
            GX_LoadBGPltt(data_0212b0a4, 0, 0x1f8);
        }
        REG_DISPCNT = (REG_DISPCNT & ~0x1f00) | 0x800;
    }
    if (DEBUG_PRINT_BG == 4) {
        GXS_SetGraphicsMode(0);
        GX_SetBankForSubBG(0x80);
        REG_DB_BG0CNT = (REG_DB_BG0CNT & 0x43) | 0x400;
        REG_DB_BG0CNT &= ~0x3;
        REG_DB_BG0OFS = 0;
        if (VRAM_TRANSFER_END != NULL) {
            copy.src  = data_0212b29c;
            copy.dest = (void *) G2S_GetBG0CharPtr();
            copy.size = 0x2000;
            queueVramTransfer(&copy);
            copy.src  = DEBUG_PRINT_SCREEN;
            copy.dest = (void *) G2S_GetBG0ScrPtr();
            copy.size = 0x600;
            queueVramTransfer(&copy);
            loadSubPalette(0, 0x1f8, (s32) data_0212b0a4);
        } else {
            GXS_LoadBG0Scr(DEBUG_PRINT_SCREEN, 0, sizeof(DEBUG_PRINT_SCREEN));
            GXS_LoadBG0Char(data_0212b29c, 0, 0x2000);
            GXS_LoadBGPltt(data_0212b0a4, 0, 0x1f8);
        }
        REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0x1f00) | 0x100;
    }
    if (DEBUG_PRINT_BG == 5) {
        GXS_SetGraphicsMode(0);
        GX_SetBankForSubBG(0x80);
        REG_DB_BG1CNT = (REG_DB_BG1CNT & 0x43) | 0x400;
        REG_DB_BG1CNT &= ~0x3;
        REG_DB_BG1OFS = 0;
        if (VRAM_TRANSFER_END != NULL) {
            copy.src  = data_0212b29c;
            copy.dest = (void *) G2S_GetBG1CharPtr();
            copy.size = 0x2000;
            queueVramTransfer(&copy);
            copy.src  = DEBUG_PRINT_SCREEN;
            copy.dest = (void *) G2S_GetBG1ScrPtr();
            copy.size = 0x600;
            queueVramTransfer(&copy);
            loadSubPalette(0, 0x1f8, (s32) data_0212b0a4);
        } else {
            GXS_LoadBG1Scr(DEBUG_PRINT_SCREEN, 0, sizeof(DEBUG_PRINT_SCREEN));
            GXS_LoadBG1Char(data_0212b29c, 0, 0x2000);
            GXS_LoadBGPltt(data_0212b0a4, 0, 0x1f8);
        }
        REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0x1f00) | 0x200;
    }
    if (DEBUG_PRINT_BG == 6) {
        GXS_SetGraphicsMode(0);
        GX_SetBankForSubBG(0x80);
        REG_DB_BG2CNT = (REG_DB_BG2CNT & 0x43) | 0x400;
        REG_DB_BG2CNT &= ~0x3;
        REG_DB_BG2OFS = 0;
        if (VRAM_TRANSFER_END != NULL) {
            copy.src  = data_0212b29c;
            copy.dest = (void *) G2S_GetBG2CharPtr();
            copy.size = 0x2000;
            queueVramTransfer(&copy);
            copy.src  = DEBUG_PRINT_SCREEN;
            copy.dest = (void *) G2S_GetBG2ScrPtr();
            copy.size = 0x600;
            queueVramTransfer(&copy);
            loadSubPalette(0, 0x1f8, (s32) data_0212b0a4);
        } else {
            GXS_LoadBG2Scr(DEBUG_PRINT_SCREEN, 0, sizeof(DEBUG_PRINT_SCREEN));
            GXS_LoadBG2Char(data_0212b29c, 0, 0x2000);
            GXS_LoadBGPltt(data_0212b0a4, 0, 0x1f8);
        }
        REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0x1f00) | 0x400;
    }
    if (DEBUG_PRINT_BG == 7) {
        GXS_SetGraphicsMode(0);
        GX_SetBankForSubBG(0x80);
        REG_DB_BG3CNT = (REG_DB_BG3CNT & 0x43) | 0x400;
        REG_DB_BG3CNT &= ~0x3;
        REG_DB_BG3OFS = 0;
        if (VRAM_TRANSFER_END != NULL) {
            copy.src  = data_0212b29c;
            copy.dest = (void *) G2S_GetBG3CharPtr();
            copy.size = 0x2000;
            queueVramTransfer(&copy);
            copy.src  = DEBUG_PRINT_SCREEN;
            copy.dest = (void *) G2S_GetBG3ScrPtr();
            copy.size = 0x600;
            queueVramTransfer(&copy);
            loadSubPalette(0, 0x1f8, (s32) data_0212b0a4);
        } else {
            GXS_LoadBG3Scr(DEBUG_PRINT_SCREEN, 0, sizeof(DEBUG_PRINT_SCREEN));
            GXS_LoadBG3Char(data_0212b29c, 0, 0x2000);
            GXS_LoadBGPltt(data_0212b0a4, 0, 0x1f8);
        }
        REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0x1f00) | 0x800;
    }
}

/* Clears the BG VRAM of the debug console's screen. */
void clearDebugPrintBg(void) {
    if (((s32) DEBUG_PRINT_BG >= 0) && ((s32) DEBUG_PRINT_BG <= 3)) {
        MI_CpuClearFast((void *) HW_BG_VRAM, HW_BG_VRAM_SIZE);
    }
    if (((s32) DEBUG_PRINT_BG >= 4) && ((s32) DEBUG_PRINT_BG <= 7)) {
        MI_CpuClearFast((void *) HW_DB_BG_VRAM, HW_DB_BG_VRAM_SIZE);
    }
    GX_ResetBankForBG();
}

/* Clears the debug console's text screen. */
void clearDebugPrintScreen(void) {
    MI_CpuClearFast(DEBUG_PRINT_SCREEN, sizeof(DEBUG_PRINT_SCREEN));
}

/* The debug console's task: copies its text screen into the map of its BG
 * (0-3 the main screen's BG0-BG3, 4-7 the sub screen's), then clears it for
 * the next frame's prints. */
void tickDebugPrint(void) {
    DC_FlushRange(DEBUG_PRINT_SCREEN, sizeof(DEBUG_PRINT_SCREEN));
    switch (DEBUG_PRINT_BG) {
        default:
            break;
        case 0:
            GX_LoadBG0Scr(DEBUG_PRINT_SCREEN, 0, sizeof(DEBUG_PRINT_SCREEN));
            break;
        case 1:
            GX_LoadBG1Scr(DEBUG_PRINT_SCREEN, 0, sizeof(DEBUG_PRINT_SCREEN));
            break;
        case 2:
            GX_LoadBG2Scr(DEBUG_PRINT_SCREEN, 0, sizeof(DEBUG_PRINT_SCREEN));
            break;
        case 3:
            GX_LoadBG3Scr(DEBUG_PRINT_SCREEN, 0, sizeof(DEBUG_PRINT_SCREEN));
            break;
        case 4:
            GXS_LoadBG0Scr(DEBUG_PRINT_SCREEN, 0, sizeof(DEBUG_PRINT_SCREEN));
            break;
        case 5:
            GXS_LoadBG1Scr(DEBUG_PRINT_SCREEN, 0, sizeof(DEBUG_PRINT_SCREEN));
            break;
        case 6:
            GXS_LoadBG2Scr(DEBUG_PRINT_SCREEN, 0, sizeof(DEBUG_PRINT_SCREEN));
            break;
        case 7:
            GXS_LoadBG3Scr(DEBUG_PRINT_SCREEN, 0, sizeof(DEBUG_PRINT_SCREEN));
            break;
    }
    clearDebugPrintScreen();
}

/* Sets the attribute of the text printed next: its palette in the low bits,
 * DEBUG_PRINT_BLINK to blink. A fixed attribute, while set, wins. */
void setDebugPrintAttr(s16 attr) {
    if ((s32) DEBUG_PRINT_FIXED_ATTR >= 0) {
        DEBUG_PRINT_ATTR = DEBUG_PRINT_FIXED_ATTR;
        return;
    }
    DEBUG_PRINT_ATTR = attr;
}

/* The attribute the debug console prints with. */
u16 getDebugPrintAttr(void) {
    return DEBUG_PRINT_ATTR;
}

/* Prints formatted text on the debug console at the given column and row.
 * Blinking text is left out every other half second. */
void printDebugf(s16 x, s16 y, const char *fmt, ...) {
    char text[DEBUG_PRINT_COLUMNS + 1];
    char *args;
    s32 hidden;

    if (getDebugPrintAttr() & DEBUG_PRINT_BLINK) {
        hidden = (getFrameCount() / 30) & 1;
        if (hidden != 0) {
            return;
        }
    }
    /* MSL's va_start: the arguments after fmt. */
    args = (char *) (((u32) &fmt & ~3) + 4);
    vsnprintf(text, sizeof(text), fmt, args);
    printDebug(x, y, (u8 *) text);
}

/* Prints a string on the debug console at column x and row y. */
void printDebug(s16 x, s16 y, u8 *text) {
    u16 attr;
    u16 color;

    if (x < 0 || x >= DEBUG_PRINT_COLUMNS || y < 0 || y >= DEBUG_PRINT_ROWS) {
        return;
    }
    if (getDebugPrintAttr() & DEBUG_PRINT_BLINK) {
        if ((getFrameCount() / 30) & 1) {
            return;
        }
    }
    if (*text == '\0') {
        return;
    }
    attr  = DEBUG_PRINT_ATTR;
    color = (u16) ((attr & 0xFF) << 12);
    do {
        DEBUG_PRINT_SCREEN[y][x] = color | *text;
        x++;
        if (x >= DEBUG_PRINT_COLUMNS) {
            return;
        }
        text++;
    } while (*text != '\0');
}

/* Opens the debug console on a BG (0-3 the main screen's BG0-BG3, 4-7 the
 * sub screen's) and starts its task. */
void openDebugPrint(s32 bg) {
    DEBUG_PRINT_BG = bg;
    initDebugPrintBg();
    createTask(&tickDebugPrint, DEBUG_PRINT_TASK_PRIORITY);
}

/* Closes the debug console and clears its BG's VRAM. */
void closeDebugPrint(void) {
    endTasksOfPriority(DEBUG_PRINT_TASK_PRIORITY);
    clearDebugPrintBg();
}

/* Closes the debug console and unsets the fixed attribute. */
void stopDebugPrint(void) {
    endTasksOfPriority(DEBUG_PRINT_TASK_PRIORITY);
    DEBUG_PRINT_FIXED_ATTR = -1;
}

/* Starts the touch panel with the calibration of the user's settings (TP_Init,
 * TP_GetUserInfo, TP_SetCalibrateParam); the game stops if there is none. */
void initTouchPanel(void) {
    s32 calibration[3];

    TP_Init();
    if (TP_GetUserInfo(calibration) == 0) {
        OS_Terminate();
    }
    TP_SetCalibrateParam(calibration);
    clearTouch();
}
