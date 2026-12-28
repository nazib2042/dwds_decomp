#ifndef EGGS_EGG_BREEDING_H
#define EGGS_EGG_BREEDING_H

/* DigiEggs: making them from two parents, the DigiEgg gallery and the
 * conditions to hatch. */

#include "engine/data.h"
#include "types.h"

extern struct LinkRecords data_021e0af8;
#define EGG_GALLERY ((struct EggRecord *) (&data_021e0af8 + 1))

/* The DigiEgg gallery's task (runEggGallery), as far as the code in C reads
 * it. */
struct EggGallery {
    /* 0x00 */ struct Task task;
    /* 0x1C */ s16 state;
    /* 0x1E */ s16 wait;
    /* 0x20 */ s8 unk20; /* freed with stopMainPaletteEffects */
    /* 0x21 */ s8 unk21; /* freed with stopSubPaletteEffects */
    /* 0x22 */ u16 unk22; /* freed with popMainVramToMark */
    /* 0x24 */ u16 unk24; /* freed with popSubVramToMark */
};

BOOL isGrandparentSpecies(s32 species, struct Digimon *digimon);
BOOL isParentSpecies(s32 species, struct Digimon *digimon);
void closeEggGallery(void);
void runEggGallery(void);
void openEggGallery(void);
void showOtherDsDigimonInFarm(s32 id, s32 unk2D, s32 unk30);
BOOL isEggGalleryOpen(void);
s32 createEgg(s8 kind, s16 size, struct Digimon *parentA, u16 *tamerA, struct Digimon *parentB, u16 *tamerB);
BOOL matchesBreedingCondition(s32 condition, s32 value, struct Digimon *digimon, struct Digimon *other);
s16 getEggSize(struct Digimon *parentA, struct Digimon *parentB);
s32 getParentEggGrade(struct Digimon *digimon);

#endif /* EGGS_EGG_BREEDING_H */
