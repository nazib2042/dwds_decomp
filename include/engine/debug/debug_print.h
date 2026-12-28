#ifndef ENGINE_DEBUG_DEBUG_PRINT_H
#define ENGINE_DEBUG_DEBUG_PRINT_H

/* The debug console: text printed on a BG of either screen, 32 columns by
 * 24 rows, redrawn each frame by a task. */

#include "engine/data.h"
#include "types.h"

extern u16 DEBUG_PRINT_ATTR;
extern u8 data_0212b0a4[];
extern u8 data_0212b29c[];
extern s16 DEBUG_PRINT_FIXED_ATTR;
extern u32 DEBUG_PRINT_BG;
extern u16 DEBUG_PRINT_SCREEN[24][32]; /* the debug console's text screen */

#define DEBUG_PRINT_COLUMNS 32
#define DEBUG_PRINT_ROWS 24
#define DEBUG_PRINT_BLINK 0x100 /* an attribute bit */
#define DEBUG_PRINT_TASK_PRIORITY 0xF00A

void stopDebugPrint(void);
void closeDebugPrint(void);
u16 getDebugPrintAttr(void);
void setDebugPrintAttr(s16 attr);
void tickDebugPrint(void);
void clearDebugPrintBg(void);
void openDebugPrint(s32 bg);
void initDebugPrintBg(void);
void clearDebugPrintScreen(void);
void initTouchPanel(void);
void printDebug(s16 x, s16 y, u8 *text);
void printDebugf(s16 x, s16 y, const char *fmt, ...);

#endif /* ENGINE_DEBUG_DEBUG_PRINT_H */
