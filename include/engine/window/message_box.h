#ifndef ENGINE_WINDOW_MESSAGE_BOX_H
#define ENGINE_WINDOW_MESSAGE_BOX_H

/* The message window (struct Menu), opening the title menu, and clearing a
 * screen's graphics. */

#include "engine/data.h"
#include "types.h"

extern s32 data_021e5ae0;

void func_020ac068(void);
void func_020ac11c(void);
void func_020ac1cc(void);
void func_020ac1f8(void);
void func_020ac6f8(void);
void openTitleMenu(void);
void func_020ac220(void *text0, void *text1);
void func_020ac2ec(void *text, s32 cursor, s32 flags);
void func_020ac650(s32 index, s32 value, s32 value2);
s32 func_020ac678(void);
s32 func_020ac6b8(void);

#endif /* ENGINE_WINDOW_MESSAGE_BOX_H */
