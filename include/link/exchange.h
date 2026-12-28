#ifndef LINK_EXCHANGE_H
#define LINK_EXCHANGE_H

/* The exchange: the link session's task that trades Digimon or lends them for
 * training (runExchange), its fonts, and the Digimon it moves. */

#include "engine/data.h"
#include "types.h"

/* The exchange's two Digimon panels: their tile positions, palettes, text
 * images, sprites and actors. */
struct ExchangePanels {
    /* 0x00 */ s16 x[2];
    /* 0x04 */ s16 y[2];
    /* 0x08 */ u16 palette[2]; /* passed to createSubDigimonIconSprite */
    /* 0x0C */ u16 actorPalette[2]; /* passed to createSubActorInFreeSlot */
    /* 0x10 */ struct WindowImage names[2];
    /* 0x60 */ struct WindowImage levels[2];
    /* 0xB0 */ s32 nameSprites[2];
    /* 0xB8 */ s32 levelSprites[2];
    /* 0xC0 */ s32 actors[2];
};

/* The exchange's work block, 0x13C bytes. */
struct ExchangeWork {
    /* 0x000 */ struct BgGraphics bgs[3];
    /* 0x048 */ struct ExchangePanels panels;
    /* 0x110 */ s32 sprites[3]; /* the Digimon panels' sprite slots, freed by freeSubSprite */
    /* 0x11C */ u8 unk11C[0x20];
};

/* The exchange, a task. */
struct Exchange {
    /* 0x00 */ struct Task task;
    /* 0x1C */ struct ExchangeWork *work;
    /* 0x20 */ u8 *unk20; /* filled by the partner's packets of type 2 */
    /* 0x24 */ void *unk24;
    /* 0x28 */ u8 *unk28; /* filled by the partner's packets of type 3 */
    /* 0x2C */ void *unk2C;
    /* 0x30 */ void *unk30; /* the same as unk2C */
    /* 0x34 */ void *unk34;
    /* 0x38 */ void *unk38;
    /* 0x3C */ u8 unk3C[4];
    /* 0x40 */ void *unk40;
    /* 0x44 */ s32 unk44;
    /* 0x48 */ s32 unk48;
    /* 0x4C */ u16 *unk4C;
    /* 0x50 */ void *unk50;
    /* 0x54 */ void *unk54;
    /* 0x58 */ u16 state;
    /* 0x5A */ u16 subState;
    /* 0x5C */ s16 wait;
    /* 0x5E */ u16 unk5E;
    /* 0x60 */ s32 packetType;
    /* 0x64 */ s8 fonts[4];   /* font slots, freed by releaseFontSlot */
    /* 0x68 */ u8 windows[4]; /* window slots, or NO_WINDOW */
    /* 0x6C */ u8 unk6C[4];
    /* 0x70 */ s32 buttons; /* the Digimon panels' button group's task id, or -1 */
    /* 0x74 */ s32 unk74[2]; /* freed by stopSubPaletteEffectsButFades */
    /* 0x7C */ s32 unk7C[2]; /* freed by stopMainPaletteEffectsButFades */
};

/* A window slot that is not open (closeWindow closes the others). */
#define NO_WINDOW 0xFF

/* A packet from the partner, as getReceivedPacket returns it: size bytes of data
 * for offset in the block its type names. */
struct LinkPacket {
    /* 0x0 */ u8 unk0[4];
    /* 0x4 */ u8 type;
    /* 0x5 */ u8 size;
    /* 0x6 */ u16 offset;
    /* 0x8 */ u8 data[1];
};

extern s32 EXCHANGE_TASK_ID; /* the exchange's task id */
extern s32 EXCHANGE_ACTIVE; /* the exchange's task, 0 for none */
extern u16 data_021b77b4;
extern u16 data_021b77b8;

void freeExchangeFonts(void);
void loadExchangeFonts(void);
void runExchange(void);
void receiveTrainingGuest(struct Digimon *lent, struct Digimon *guest);
void receiveTrainedDigimon(struct Digimon *guest, struct Digimon *home);
u8 readPartnerPacket(struct Exchange *exchange);

#endif /* LINK_EXCHANGE_H */
