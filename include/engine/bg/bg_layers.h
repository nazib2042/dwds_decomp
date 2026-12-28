#ifndef ENGINE_BG_BG_LAYERS_H
#define ENGINE_BG_BG_LAYERS_H

/* The background layers, their VRAM stacks, copies and offsets, and the sound
 * task. */

#include "engine/data.h"
#include "engine/system/system.h"
#include "types.h"

extern s32 SOUND_TASK_ID;
extern struct BgOffset MAIN_BG_OFFSETS[BG_LAYER_COUNT];
extern struct BgOffset SUB_BG_OFFSETS[BG_LAYER_COUNT];
extern struct VramStack SUB_VRAM_TOP_STACKS[VRAM_STACK_COUNT];
extern struct VramStack MAIN_VRAM_TOP_STACKS[VRAM_STACK_COUNT];
extern struct VramStack SUB_VRAM_STACKS[VRAM_STACK_COUNT];
extern struct VramStack MAIN_VRAM_STACKS[VRAM_STACK_COUNT];
extern s16 BG_SCREEN_LOWER_OFFSETS[];
extern u8 SOUND_GROUPS[];
extern struct BgmEntry BGM_SEQS[];
extern struct ScreenSize data_021365c8[];
#define BG_SCREEN_RIGHT_OFFSETS (&data_021365c8[4].height)

/* What the screen writer copyBgScreenRect returns, and the BG layer loaders
 * with it: unk0 * unk2 bytes of data, which the callers flush to memory. */
/* The sound task (runSoundTask) plays the BGM and a sound beside it from the
 * requests it is given, loading what they need into the sound heap
 * SOUND_HEAP and keeping the heap's levels to unload it. */
struct SoundTask {
    /* 0x00 */ struct Task task;
    /* 0x1C */ s16 state;      /* enum SoundTaskState */
    /* 0x1E */ s16 bgm;        /* playing, or SOUND_NONE */
    /* 0x20 */ s16 nextBgm;    /* to play, SOUND_NONE or SOUND_STOP */
    /* 0x22 */ s16 sound;      /* playing, or SOUND_NONE */
    /* 0x24 */ s16 nextSound;  /* to play, SOUND_NONE or SOUND_STOP */
    /* 0x26 */ s16 soundGroup; /* loaded for the sound, or SOUND_NONE */
    /* 0x28 */ s16 fadeTimer;
    /* 0x2A */ s16 fadeFrames;
    /* 0x2C */ s32 baseLevel;  /* the heap's level with group 0 loaded */
    /* 0x30 */ s32 soundLevel; /* with the sound's group loaded */
    /* 0x34 */ s32 bgmLevel;   /* with the BGM loaded */
    /* 0x38 */ s32 unk38;      /* passed to NNS_SndPlayerPauseAll, then flipped */
    /* 0x3C */ s32 bgmHandle;
    /* 0x40 */ s32 soundHandle;      /* for sounds with no group of their own */
    /* 0x44 */ s32 groupSoundHandle; /* for sounds with a group */
};

enum SoundTaskState {
    SOUND_TASK_RUN,        /* starts and stops what the requests say */
    SOUND_TASK_FADE_OUT,   /* waits for the BGM to fade out */
    SOUND_TASK_SET_UNK38,  /* passes unk38 to NNS_SndPlayerPauseAll */
};

#define SOUND_NONE (-1)
#define SOUND_STOP (-2)
#define SOUND_FADE_FRAMES 16

static inline struct SoundTask *getSoundTask(void) {
    return findTask(SOUND_TASK_ID);
}

struct BgData {
    /* 0x0 */ u16 unk0;
    /* 0x2 */ u16 unk2;
    /* 0x4 */ u8 data[];
};

/* What loadSubBg and loadMainBg load: a background layer's characters, map
 * and palette. */
struct BgLayer {
    /* 0x00 */ u8 bg;
    /* 0x01 */ u8 unk1;
    /* 0x02 */ s16 charBase;
    /* 0x04 */ s8 unk4;
    /* 0x05 */ s8 paletteCount;
    /* 0x06 */ s16 x;
    /* 0x08 */ s16 y;
    /* 0x0A */ s16 width;
    /* 0x0C */ s16 height;
    /* 0x0E */ s16 srcX;
    /* 0x10 */ s16 srcY;
    /* 0x12 */ u8 unk12[2];
    /* 0x14 */ struct NNSG2dPaletteData *palette;
    /* 0x18 */ struct CharacterData *chars;
    /* 0x1C */ struct ScreenData *screen;
};

void unloadSoundGroup(void);
void loadSoundGroup(s16 group);
/* Takes nothing, but cmdPlaySound passes it an argument. */
void stopSound();
void playSound(s16 sound);
s16 getBgm(void);
void resumeSoundPlayers(void);
void pauseSoundPlayers(void);
void stopBgm(void);
void playBgm(s16 bgm);
#ifdef ENGINE_BG_BG_LAYERS_SOURCE
void updateSound(struct SoundTask *task);
void updateBgm(struct SoundTask *task);
void popSubVramTopToMark(s32 index, u16 mark);
void popMainVramTopToMark(s32 index, u16 mark);
void popSubVramToMark(s32 index, u16 mark);
void popMainVramToMark(s32 index, u16 mark);
void initSubVramTopStacks(s16 base0, s16 base1, s16 base2, s16 base3, s16 base4);
void initMainVramTopStacks(s16 base0, s16 base1, s16 base2, s16 base3, s16 base4);
void initSubVramStacks(s16 base0, s16 base1, s16 base2, s16 base3, s16 base4);
void initMainVramStacks(s16 base0, s16 base1, s16 base2, s16 base3, s16 base4);
void setSubBgOffset(s32 index, s16 x, s16 y);
void setMainBgOffset(s32 index, s16 x, s16 y);
void applyBgOffsets(void);
struct BgData *loadSubBg(void *params);
struct BgData *loadMainBg(void *params);
u16 loadMainBgLayer(struct BgGraphics *gfx, u8 bg, s16 charBase, s8 unk4, s16 x, s16 y, s16 width, s16 height, s16 srcX,
                    s16 srcY);
struct BgData *loadSubBgAndFlush(void *params);
struct BgData *loadMainBgAndFlush(void *params);
void queueBgTiles(s16 x, s16 y, s16 width, s16 height, u16 *src, s32 screen, s32 size);
void queueSubBgTiles(s32 layer, s16 x, s16 y, s16 width, s16 height, s32 src);
void queueMainBgTiles(s32 layer, s16 x, s16 y, s16 width, s16 height, s32 src);
void copyBgTilesRectFromParams(s16, s16, s16, s16, s16, void *, void *, s16, u16);
void copyBgTilesRect(struct Rect rect, s16 tileWidth, void *data, s16 x, s16 y, s16 width, void *map, s32 size, u16 attr);
struct BgData *buildBgTileBuffer(s16 x, s16 y, s16 width, s16 height, u8 *params);
void clipBgRect(struct Rect *rect, s32 size);
void clearSubBgRect(s32 bg, s16 x, s16 y, s16 width, s16 height, u16 data);
void clearMainBgRect(s32 bg, s16 x, s16 y, s16 width, s16 height, u16 data);
struct BgData *copyBgScreenRect(u8 *params, s32 screen, s32 size);
s32 getSubBgScreenSize(s32 index);
s32 getMainBgScreenSize(s32 index);
s32 getSubBgScreen(s32 index);
s32 getMainBgScreen(s32 index);
struct BgData *copySubBgScreen(u8 *params);
struct BgData *copyMainBgScreen(u8 *params);
void runSoundTask(void);
void startSoundTask(void);
s16 allocMainVram(s32 index, s32 size);
void clearBgOffsets(void);
s16 allocSubVram(s32 index, s32 size);
void getSubBgOffset(s32 index, s16 *x, s16 *y);
void getMainBgOffset(s32 index, s16 *x, s16 *y);
s32 getBgMapOffset(s32 size, s16 x, s16 y, s16 width);
s32 getBgScreenOffset(s32 size, s16 x, s16 y);
s16 allocSubVramTop(s32 index, s16 size);
s16 allocMainVramTop(s32 index, s16 size);
void popMainVram(s32 index);
u8 pushSubVram(s32 index, s32 size);
u8 pushMainVram(s32 index, s32 size);
u16 loadSubBgLayer(struct BgGraphics *gfx, u8 bg, s16 charBase, s8 unk4, s16 x, s16 y, s16 width, s16 height, s16 srcX,
                   s16 srcY);
#else
s32 popSubVramTopToMark();
s32 popMainVramTopToMark();
s32 popSubVramToMark();
s32 popMainVramToMark();
void initSubVramTopStacks(s16 base0, s16 base1, s16 base2, s16 base3, s16 base4);
void initMainVramTopStacks(s16 base0, s16 base1, s16 base2, s16 base3, s16 base4);
void initSubVramStacks(s16 base0, s16 base1, s16 base2, s16 base3, s16 base4);
void initMainVramStacks(s16 base0, s16 base1, s16 base2, s16 base3, s16 base4);
s32 setSubBgOffset();
s32 setMainBgOffset();
void applyBgOffsets(void);
struct BgData *loadSubBg(void *params);
struct BgData *loadMainBg(void *params);
s16 loadMainBgLayer();
struct BgData *loadSubBgAndFlush(void *params);
struct BgData *loadMainBgAndFlush(void *params);
s32 queueBgTiles();
void queueSubBgTiles(s32 layer, s32 x, s32 y, s32 width, s16 height, s32 src);
void queueMainBgTiles(s32 layer, s32 x, s32 y, s32 width, s16 height, s32 src);
void copyBgTilesRectFromParams(s16, s16, s16, s16, s16, void *, void *, s16, u16);
struct BgData *copyBgScreenRect(u8 *params, s32 screen, s32 size);
s32 clearSubBgRect();
s32 clearMainBgRect();
s32 getSubBgScreenSize();
s32 getMainBgScreenSize();
s32 getSubBgScreen();
s32 getMainBgScreen();
struct BgData *copySubBgScreen(u8 *params);
struct BgData *copyMainBgScreen(u8 *params);
s32 runSoundTask();
void startSoundTask(void);
s16 allocMainVram();
s32 clearBgOffsets();
s16 allocSubVram();
void getSubBgOffset();
void getMainBgOffset();
s32 getBgMapOffset(s32 size, s32 x, s32 y, s32 width);
s32 getBgScreenOffset(s32 size, s32 x, s32 y);
s16 allocSubVramTop();
s16 allocMainVramTop();
s16 loadSubBgLayer();
#endif

#endif /* ENGINE_BG_BG_LAYERS_H */
