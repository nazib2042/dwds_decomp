#ifndef ENGINE_WINDOW_DIALOGUE_WINDOW_H
#define ENGINE_WINDOW_DIALOGUE_WINDOW_H

/* The dialogue windows' text boxes, their tasks and their rectangles. */

#include "engine/data.h"
#include "types.h"

struct Rect;

BOOL func_020a7538(void);
void func_020a725c(void);
void func_020a74a0(u16 unk2E, u16 unk26);
void func_020a74ec(u16 unk2E, u16 unk26);
void func_020a7554(struct Rect *out, struct Rect rect, s32 mode);
void func_020a76fc(struct Rect *out, u16 sprite, s32 mode);
void func_020a77d0(struct Rect *out, u16 sprite, s32 mode);
void func_020a78a4(void);

#endif /* ENGINE_WINDOW_DIALOGUE_WINDOW_H */
