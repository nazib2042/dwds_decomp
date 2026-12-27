#ifndef LINK_FARM_VISIT_H
#define LINK_FARM_VISIT_H

/* The visit of another DS's farm, with the data the exchange brought
 * (data_021da40c), and the DigiEggs' table. */

#include "engine/data.h"
#include "types.h"

extern s32 data_021da408;
extern struct ExchangeData *data_021da40c;
extern struct DigiEgg DIGI_EGGS[48];
extern s16 data_02136c7c[]; /* the farm visit's event scripts */

#ifdef LINK_FARM_VISIT_SOURCE

struct Digimon;
struct DigiEgg;
struct Farm;
struct FarmGoods;

/* The task of a farm visit (func_0209b11c), as the code in C reads it. */
struct FarmVisit {
    /* 0x00 */ struct Task task;
    /* 0x1C */ s16 state;
    /* 0x1E */ s16 wait;
    /* 0x20 */ u8 unk20[8];
    /* 0x28 */ s16 x;
    /* 0x2A */ s16 y;
    /* 0x2C */ u8 unk2C[4];
    /* 0x30 */ s16 iconX;
    /* 0x32 */ s16 iconY;
    /* 0x34 */ s16 picked;
    /* 0x36 */ u16 icon;
    /* 0x38 */ u16 unk38;
    /* 0x3A */ u16 sprite2;
    /* 0x3C */ u8 unk3C[0x14];
    /* 0x50 */ s16 farmPlace;
    /* 0x52 */ s16 farmCount;
    /* 0x54 */ s32 farmId;
    /* 0x58 */ u16 actor;
    /* 0x5A */ s16 actorX;
    /* 0x5C */ s16 actorY;
    /* 0x5E */ s8 gfxSlot;
    /* 0x5F */ u8 unk5F;
    /* 0x60 */ s8 gfxSlot2;
    /* 0x61 */ u8 window;
    /* 0x62 */ u8 unk62[2];
    /* 0x64 */ struct Digimon *digimon;
    /* 0x68 */ struct Digimon *partner;
    /* 0x6C */ s16 eggKind;
    /* 0x6E */ s16 eggSize;
    /* 0x70 */ u8 thread;
    /* 0x71 */ u8 unk71;
    /* 0x72 */ s16 check;
};

/* The task of func_0209aa2c (func_0209a694). */
struct Task0209a694 {
    /* 0x00 */ struct Task task;
    /* 0x1C */ s16 state;
    /* 0x1E */ s16 wait;
    /* 0x20 */ s16 unk20;
    /* 0x24 */ s32 unk24;
    /* 0x28 */ s32 textTask;
    /* 0x2C */ u16 sprite1;
    /* 0x2E */ u16 sprite2;
};

/* The task of func_0209ae94: picks a farm to visit and fades its screen in. */
struct Task0209ae94 {
    /* 0x00 */ struct Task task;
    /* 0x1C */ s16 state;
    /* 0x1E */ s16 wait;
    /* 0x20 */ u8 unk20[0x30];
    /* 0x50 */ s32 farm;
};

struct FarmGoods *func_0209a524(s32 index);
struct FarmGoods *func_0209a560(s32 id);
struct Digimon *func_0209a5d8(s32 id);
struct Farm *func_0209a628(s32 id);
void func_0209a694(void);
void func_0209aa2c(s16 unk20, s32 unk24);
void func_0209aa78(s32 id);
void func_0209abf8(void);
void func_0209ac04(s32 id);
void func_0209ad9c(void);
void func_0209adfc(void);
BOOL isFarmVisitRunning(void);
s32 func_0209ae38(struct Digimon *digimon);
s32 func_0209ae68(struct Digimon *digimon);
void func_0209ae94(void);
void func_0209b11c(void);
struct DigiEgg *getDigiEgg(s16 kind);

#else

/* The task of a farm visit (func_0209b11c), as far as the callers read it. */
struct FarmVisit {
    /* 0x00 */ struct Task task;
    /* 0x1C */ s16 state;
    /* 0x1E */ s16 wait;
    /* 0x20 */ u8 unk20[0x3E];
    /* 0x5E */ s8 gfxSlot;
};

/* The task of func_0209a694, as far as func_0209aa2c sets it. */
struct Task0209a694 {
    /* 0x00 */ struct Task task;
    /* 0x1C */ s16 state;
    /* 0x1E */ s16 wait;
    /* 0x20 */ s16 unk20;
    /* 0x24 */ s32 unk24;
};

struct FarmGoods *func_0209a524(s32 index);
void func_0209abf8(void);
BOOL isFarmVisitRunning(void);
void func_0209ad9c(void);
void func_0209adfc(void);
void *func_0209a560();
struct Digimon *func_0209a5d8(s32 id);
struct Farm *func_0209a628(s32 id);
void func_0209a694(void);
void func_0209aa2c(s16 unk20, s32 unk24);
s32 func_0209ae38(struct Digimon *digimon);
s32 func_0209ae68(struct Digimon *digimon);
void func_0209b11c(void);
struct DigiEgg *getDigiEgg(s16 kind);

#endif

#endif /* LINK_FARM_VISIT_H */
