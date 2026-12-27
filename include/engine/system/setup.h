#ifndef ENGINE_SYSTEM_SETUP_H
#define ENGINE_SYSTEM_SETUP_H

/* The one-time system setup: its flags, palette loading and rotated OAM cells. */

#include "types.h"

struct NNSG2dPaletteData;
struct BgGraphics;
union OamAttr;

/* A cell's scale and rotation, as the sprite drawing passes them: probably
 * NitroSystem's NNSG2dSRTControl. */
struct CellTransform {
    /* 0x0 */ u16 unk0;
    /* 0x2 */ u16 angle;  /* in 65536ths of a turn */
    /* 0x4 */ s32 scaleX; /* 20.12 fixed point */
    /* 0x8 */ s32 scaleY;
    /* 0xC */ u16 unkC;
    /* 0xE */ u16 unkE;
};

/* The flags of the systems set up once (isSystemSetUp), cleared when the game
 * starts. */
enum SystemFlag {
    SYSTEM_MAIN_MAP     = 0,
    SYSTEM_SUB_MAP      = 1,
    SYSTEM_MOVE_SCRIPTS = 8,
    SYSTEM_MOVIE_BUFFER = 9,
    SYSTEM_MOVIE_TASK   = 10,
};

void loadBgPalette(s32 bg, struct NNSG2dPaletteData *palette);
void clearSystemSetUp(s32 flag);
void setSystemSetUp(s32 flag);
void func_02044654(void);
s8 allocSubOamRotation(struct CellTransform *transform);
s8 allocMainOamRotation(struct CellTransform *transform);
s32 isSystemSetUp(s32 flag);
s8 allocSubOamAffine(struct CellTransform *transform);
s8 allocMainOamAffine(struct CellTransform *transform);
void setSubOamAffine(u8 index, s16 scaleX, s16 scaleY, u8 angle);
void setMainOamAffine(u8 index, s16 scaleX, s16 scaleY, u8 angle);
void initSystems(void);
void setSubOamRotation(s32 index, s32 angle);
void setMainOamRotation(s32 index, s32 angle);
void sortSubOam(void);
void sortMainOam(void);
void flushSubOam(void);
void flushMainOam(void);
void addSubOamEntry(union OamAttr *attr, u16 key);
void addMainOamEntry(union OamAttr *attr, u16 key);
void func_0204448c(s32 index, struct BgGraphics *gfx, s32 offset, u16 size);

#endif /* ENGINE_SYSTEM_SETUP_H */
