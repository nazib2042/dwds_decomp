#include "battle/characters/chr_draw.h"
#include "battle/battle_mode/battle_map.h"
#include "battle/battle_mode/data.h"
#include "battle/battle_mode/map_scroll.h"
#include "battle/characters/chr.h"
#include "battle/characters/data.h"
#include "engine/libs.h"
#include "engine/sprite/sprite.h"
#include "engine/sprite/sprite_draw.h"
#include "engine/system/display.h"
#include "engine/system/setup.h"

/* The same for the main screen, at the battle map's scroll. */
void tickMainBattleChrs(void) {
    struct VramCopy copy = {0};
    s32 i;
    s16 x;
    s16 y;
    struct CellData *cell;
    struct BattleChr *chr;
    struct CellAnimEntry *anim;
    struct CellOamAttr *oamAttr;
    u8 *data;
    union OamAttr attr;
    union OamAttr oam;
    s16 xpos;
    s16 ypos;
    s32 width;
    s32 height;
    s32 j;

    sortMainBattleChrs();
    for (i = 0; i < BATTLE_CHR_COUNT; i++) {
        chr = MAIN_BATTLE_CHR_ORDER[i];
        if (!(chr->flags & BATTLE_CHR_IN_USE)) {
            continue;
        }
        if (data_ov001_02208ce0 != 0) {
            chr->time++;
        }
        chr->animDone = 0;
        x             = chr->x - BATTLE_MAP_SCROLL.x[0].part.whole;
        y             = chr->y - BATTLE_MAP_SCROLL.y[0].part.whole;
        if (chr->sprite != BATTLE_CHR_NO_SPRITE) {
            setMainSpritePos(chr->sprite, x, y + 0x60);
            if (chr->flags & BATTLE_CHR_HIDDEN) {
                addMainSpriteFlags(chr->sprite, BATTLE_CHR_HIDDEN);
            } else {
                clearMainSpriteFlags(chr->sprite, BATTLE_CHR_HIDDEN);
            }
        }
        if (chr->flags & BATTLE_CHR_HIDDEN) {
            continue;
        }
        data      = (u8 *) chr->chrData->data;
        chr->cell = getBattleChrCell(chr);
        if (chr->cell == -1) {
            chr->loops++;
            if (chr->loopLimit == -1) {
                chr->loops = 0;
                chr->time  = 0;
                chr->frame = 0;
                chr->cell  = getBattleChrCell(chr);
            } else if (chr->loops >= chr->loopLimit) {
                chr->time--;
                chr->frame    = 0;
                chr->cell     = getBattleChrCell(chr);
                chr->animDone = 1;
            } else {
                chr->time  = 0;
                chr->frame = 0;
                chr->cell  = getBattleChrCell(chr);
            }
        }
        cell = chr->unk48->cell;
        if (chr->cell != chr->prevCell || MAIN_BATTLE_CHR_RELOAD[chr->slot] != 0) {
            copy.src  = data + chr->cell * chr->anim->size * 64;
            copy.dest = (void *) (0x06400000 + ((chr->tileOffset + MAIN_BATTLE_CHR_VRAM) << 7));
            copy.size = chr->anim->size << 6;
            queueVramTransfer(&copy);
            MAIN_BATTLE_CHR_RELOAD[chr->slot] = 0;
        }
        anim = NNS_G2dGetAnimSequenceByIdx(chr->unk50, chr->seq);
        if (anim == NULL) {
            anim = NNS_G2dGetAnimSequenceByIdx(chr->unk50, 0);
        }
        NNS_G2dSetCellAnimationSequence(chr->unk4C, anim);
        NNS_G2dTickCellAnimation(chr->unk4C, chr->frame);
        for (j = cell->numOAMAttrs - 1; j >= 0; j--) {
            oamAttr           = &chr->unk4C->cell->oamAttrs[(u16) j];
            oam.halfwords[0]  = oamAttr->attr0;
            oam.halfwords[1]  = oamAttr->attr1;
            oam.halfwords[2]  = oamAttr->attr2;
            oamAttr           = &cell->oamAttrs[(u16) j];
            attr.halfwords[0] = oamAttr->attr0;
            attr.halfwords[1] = oamAttr->attr1;
            attr.halfwords[2] = oamAttr->attr2;
            xpos              = attr.bits.x - ((u32) attr.bits.x >= 0x100 ? 0x200 : 0);
            ypos              = attr.bits.y - ((u32) attr.bits.y >= 0x80 ? 0x100 : 0);
            switch (attr.words[0] & 0xC000C000) {
                case 0x00000000:
                    width  = 8;
                    height = 8;
                    break;
                case 0x40000000:
                    width  = 16;
                    height = 16;
                    break;
                case 0x80000000:
                    width  = 32;
                    height = 32;
                    break;
                case 0xC0000000:
                    width  = 64;
                    height = 64;
                    break;
                case 0x00004000:
                    width  = 16;
                    height = 8;
                    break;
                case 0x40004000:
                    width  = 32;
                    height = 8;
                    break;
                case 0x80004000:
                    width  = 32;
                    height = 16;
                    break;
                case 0xC0004000:
                    width  = 64;
                    height = 32;
                    break;
                case 0x00008000:
                    width  = 8;
                    height = 16;
                    break;
                case 0x40008000:
                    width  = 8;
                    height = 32;
                    break;
                case 0x80008000:
                    width  = 16;
                    height = 32;
                    break;
                case 0xC0008000:
                    width  = 32;
                    height = 64;
                    break;
            }
            if (xpos + x >= 0x100) {
                continue;
            }
            if (xpos + x + width <= 0) {
                continue;
            }
            if (ypos + y >= 0xC0) {
                continue;
            }
            if (ypos + y + height <= 0) {
                continue;
            }
            attr.bits.x    = x + oam.bits.x;
            attr.bits.y    = oam.bits.y + y;
            attr.bits.tile = attr.bits.tile * chr->unk40 >> 7;
            attr.bits.tile += chr->tileOffset + MAIN_BATTLE_CHR_VRAM;
            attr.bits.palette  = chr->palette;
            attr.bits.priority = chr->priority;
            addMainOamEntry(&attr, 8);
        }
        chr->prevCell = chr->cell;
    }
}

/* The sub screen's character draw task: steps the characters' sequences in
 * draw order, copies a changed cell to sprite VRAM, and adds the OAM entries
 * of each character's cells within reach of the screen. */
void tickSubBattleChrs(void) {
    struct VramCopy copy = {0};
    s32 i;
    s16 x;
    s16 y;
    struct CellData *cell;
    struct BattleChr *chr;
    struct CellAnimEntry *anim;
    struct CellOamAttr *oamAttr;
    u8 *data;
    union OamAttr attr;
    union OamAttr oam;
    s16 xpos;
    s16 ypos;
    s32 width;
    s32 height;
    s32 j;

    sortSubBattleChrs();
    for (i = 0; i < BATTLE_CHR_COUNT; i++) {
        chr = SUB_BATTLE_CHR_ORDER[i];
        if (!(chr->flags & BATTLE_CHR_IN_USE)) {
            continue;
        }
        if (data_ov001_02208ce0 != 0) {
            chr->time++;
        }
        chr->animDone = 0;
        x             = chr->x;
        y             = chr->y;
        if (chr->sprite != BATTLE_CHR_NO_SPRITE) {
            setSubSpritePos(chr->sprite, x, y + 0x60);
            if (chr->flags & BATTLE_CHR_HIDDEN) {
                addSubSpriteFlags(chr->sprite, BATTLE_CHR_HIDDEN);
            } else {
                clearSubSpriteFlags(chr->sprite, BATTLE_CHR_HIDDEN);
            }
        }
        if (chr->flags & BATTLE_CHR_HIDDEN) {
            continue;
        }
        data      = (u8 *) chr->chrData->data;
        chr->cell = getBattleChrCell(chr);
        if (chr->cell == -1) {
            chr->loops++;
            if (chr->loopLimit == -1) {
                chr->loops = 0;
                chr->time  = 0;
                chr->frame = 0;
                chr->cell  = getBattleChrCell(chr);
            } else if (chr->loops >= chr->loopLimit) {
                chr->time--;
                chr->frame    = 0;
                chr->cell     = getBattleChrCell(chr);
                chr->animDone = 1;
            } else {
                chr->time  = 0;
                chr->frame = 0;
                chr->cell  = getBattleChrCell(chr);
            }
        }
        cell = chr->unk48->cell;
        if (chr->cell != chr->prevCell || SUB_BATTLE_CHR_RELOAD[chr->slot] != 0) {
            copy.src  = data + chr->cell * chr->anim->size * 64;
            copy.dest = (void *) (0x06600000 + ((chr->tileOffset + SUB_BATTLE_CHR_VRAM) << 7));
            copy.size = chr->anim->size << 6;
            queueVramTransfer(&copy);
            SUB_BATTLE_CHR_RELOAD[chr->slot] = 0;
        }
        anim = NNS_G2dGetAnimSequenceByIdx(chr->unk50, chr->seq);
        if (anim == NULL) {
            anim = NNS_G2dGetAnimSequenceByIdx(chr->unk50, 0);
        }
        NNS_G2dSetCellAnimationSequence(chr->unk4C, anim);
        NNS_G2dTickCellAnimation(chr->unk4C, chr->frame);
        for (j = cell->numOAMAttrs - 1; j >= 0; j--) {
            oamAttr           = &chr->unk4C->cell->oamAttrs[(u16) j];
            oam.halfwords[0]  = oamAttr->attr0;
            oam.halfwords[1]  = oamAttr->attr1;
            oam.halfwords[2]  = oamAttr->attr2;
            oamAttr           = &cell->oamAttrs[(u16) j];
            attr.halfwords[0] = oamAttr->attr0;
            attr.halfwords[1] = oamAttr->attr1;
            attr.halfwords[2] = oamAttr->attr2;
            xpos              = attr.bits.x - ((u32) attr.bits.x >= 0x100 ? 0x200 : 0);
            ypos              = attr.bits.y - ((u32) attr.bits.y >= 0x80 ? 0x100 : 0);
            switch (attr.words[0] & 0xC000C000) {
                case 0x00000000:
                    width  = 8;
                    height = 8;
                    break;
                case 0x40000000:
                    width  = 16;
                    height = 16;
                    break;
                case 0x80000000:
                    width  = 32;
                    height = 32;
                    break;
                case 0xC0000000:
                    width  = 64;
                    height = 64;
                    break;
                case 0x00004000:
                    width  = 16;
                    height = 8;
                    break;
                case 0x40004000:
                    width  = 32;
                    height = 8;
                    break;
                case 0x80004000:
                    width  = 32;
                    height = 16;
                    break;
                case 0xC0004000:
                    width  = 64;
                    height = 32;
                    break;
                case 0x00008000:
                    width  = 8;
                    height = 16;
                    break;
                case 0x40008000:
                    width  = 8;
                    height = 32;
                    break;
                case 0x80008000:
                    width  = 16;
                    height = 32;
                    break;
                case 0xC0008000:
                    width  = 32;
                    height = 64;
                    break;
            }
            if (xpos + x >= 0x100) {
                continue;
            }
            if (xpos + x + width <= 0) {
                continue;
            }
            if (ypos + y >= 0xC0) {
                continue;
            }
            if (ypos + y + height <= 0) {
                continue;
            }
            attr.bits.x    = x + oam.bits.x;
            attr.bits.y    = oam.bits.y + y;
            attr.bits.tile = attr.bits.tile * chr->unk40 >> 7;
            attr.bits.tile += chr->tileOffset + SUB_BATTLE_CHR_VRAM;
            attr.bits.palette  = chr->palette;
            attr.bits.priority = chr->priority;
            addSubOamEntry(&attr, 8);
        }
        chr->prevCell = chr->cell;
    }
}

/* Sorts the main screen's draw list by y, the characters not in use last. */
void sortMainBattleChrs(void) {
    s16 i;
    s16 j;
    struct BattleChr *chr;
    BOOL swap;

    for (i = 0; i < BATTLE_CHR_COUNT - 1; i++) {
        for (j = BATTLE_CHR_COUNT - 1; j > i; j--) {
            swap = FALSE;
            if (!(MAIN_BATTLE_CHR_ORDER[j - 1]->flags & BATTLE_CHR_IN_USE)) {
                swap = TRUE;
            } else if ((MAIN_BATTLE_CHR_ORDER[j]->flags & BATTLE_CHR_IN_USE) &&
                       MAIN_BATTLE_CHR_ORDER[j]->y < MAIN_BATTLE_CHR_ORDER[j - 1]->y) {
                swap = TRUE;
            }
            if (swap) {
                chr                          = MAIN_BATTLE_CHR_ORDER[j];
                MAIN_BATTLE_CHR_ORDER[j]     = MAIN_BATTLE_CHR_ORDER[j - 1];
                MAIN_BATTLE_CHR_ORDER[j - 1] = chr;
            }
        }
    }
}

/* Sorts the sub screen's draw list by y, the characters not in use last. */
void sortSubBattleChrs(void) {
    s16 i;
    s16 j;
    struct BattleChr *chr;
    BOOL swap;

    for (i = 0; i < BATTLE_CHR_COUNT - 1; i++) {
        for (j = BATTLE_CHR_COUNT - 1; j > i; j--) {
            swap = FALSE;
            if (!(SUB_BATTLE_CHR_ORDER[j - 1]->flags & BATTLE_CHR_IN_USE)) {
                swap = TRUE;
            } else if ((SUB_BATTLE_CHR_ORDER[j]->flags & BATTLE_CHR_IN_USE) &&
                       SUB_BATTLE_CHR_ORDER[j]->y < SUB_BATTLE_CHR_ORDER[j - 1]->y) {
                swap = TRUE;
            }
            if (swap) {
                chr                         = SUB_BATTLE_CHR_ORDER[j];
                SUB_BATTLE_CHR_ORDER[j]     = SUB_BATTLE_CHR_ORDER[j - 1];
                SUB_BATTLE_CHR_ORDER[j - 1] = chr;
            }
        }
    }
}

/* Takes size tiles from the main screen's pool, returning where they start or
 * -1 when they don't fit. */
s16 allocMainBattleChrTiles(s16 size) {
    s16 offset;

    offset                     = MAIN_BATTLE_CHR_TILES_USED;
    MAIN_BATTLE_CHR_TILES_USED = offset + size;
    if (MAIN_BATTLE_CHR_TILES_USED > BATTLE_CHR_POOL_TILES) {
        MAIN_BATTLE_CHR_TILES_USED -= size;
        return -1;
    }
    return offset;
}

/* Gives back the main screen pool's tiles from offset on. */
void freeMainBattleChrTiles(s16 offset) {
    if (MAIN_BATTLE_CHR_TILES_USED > offset) {
        MAIN_BATTLE_CHR_TILES_USED = offset;
    }
}

/* Takes size tiles from the sub screen's pool, returning where they start or
 * -1 when they don't fit. */
s16 allocSubBattleChrTiles(s16 size) {
    s16 offset;

    offset                    = SUB_BATTLE_CHR_TILES_USED;
    SUB_BATTLE_CHR_TILES_USED = offset + size;
    if (SUB_BATTLE_CHR_TILES_USED > BATTLE_CHR_POOL_TILES) {
        SUB_BATTLE_CHR_TILES_USED -= size;
        return -1;
    }
    return offset;
}

/* Gives back the sub screen pool's tiles from offset on. */
void freeSubBattleChrTiles(s16 offset) {
    if (SUB_BATTLE_CHR_TILES_USED > offset) {
        SUB_BATTLE_CHR_TILES_USED = offset;
    }
}

/* The same, offset by the character's unk1C and unk1E. */
void getChrPlacePosWithUnk1COffset(u16 place, s16 *x, s16 *y) {
    s32 i;
    struct BattleChr *chr;

    for (i = 0; i < BATTLE_CHR_COUNT; i++) {
        chr = &MAIN_BATTLE_CHRS[i];
        if ((chr->flags & BATTLE_CHR_IN_USE) && chr->place == place) {
            break;
        }
    }
    if (i != BATTLE_CHR_COUNT) {
        if (data_021ab8e8[0].anim != NULL) {
            *x = chr->unk1C + ((struct BattleChrPos *) data_021ab8e8[0].anim)[place].x;
            *y = chr->unk1E + ((struct BattleChrPos *) data_021ab8e8[0].anim)[place].y;
        } else if (data_021ab868[0].anim != NULL) {
            *x = chr->unk1C + ((struct BattleChrPos *) data_021ab868[0].anim)[place].x;
            *y = chr->unk1E + ((struct BattleChrPos *) data_021ab868[0].anim)[place].y;
        } else {
            *x = 0;
            *y = 0;
        }
        return;
    }
    if (data_021ab8e8[0].anim != NULL) {
        *x = ((struct BattleChrPos *) data_021ab8e8[0].anim)[place].x;
        *y = ((struct BattleChrPos *) data_021ab8e8[0].anim)[place].y;
    } else if (data_021ab868[0].anim != NULL) {
        *x = ((struct BattleChrPos *) data_021ab868[0].anim)[place].x;
        *y = ((struct BattleChrPos *) data_021ab868[0].anim)[place].y;
    } else {
        *x = 0;
        *y = 0;
    }
}

/* Puts the place's position in x and y, offset by the unk18 and unk1A of the
 * character in use there when there is one. */
void getChrPlacePosWithUnk18Offset(u16 place, s16 *x, s16 *y) {
    s32 i;
    struct BattleChr *chr;

    for (i = 0; i < BATTLE_CHR_COUNT; i++) {
        chr = &MAIN_BATTLE_CHRS[i];
        if ((chr->flags & BATTLE_CHR_IN_USE) && chr->place == place) {
            break;
        }
    }
    if (i != BATTLE_CHR_COUNT) {
        if (data_021ab8e8[0].anim != NULL) {
            *x = chr->unk18 + ((struct BattleChrPos *) data_021ab8e8[0].anim)[place].x;
            *y = chr->unk1A + ((struct BattleChrPos *) data_021ab8e8[0].anim)[place].y;
        } else if (data_021ab868[0].anim != NULL) {
            *x = chr->unk18 + ((struct BattleChrPos *) data_021ab868[0].anim)[place].x;
            *y = chr->unk1A + ((struct BattleChrPos *) data_021ab868[0].anim)[place].y;
        } else {
            *x = 0;
            *y = 0;
        }
        return;
    }
    if (data_021ab8e8[0].anim != NULL) {
        *x = ((struct BattleChrPos *) data_021ab8e8[0].anim)[place].x;
        *y = ((struct BattleChrPos *) data_021ab8e8[0].anim)[place].y;
    } else if (data_021ab868[0].anim != NULL) {
        *x = ((struct BattleChrPos *) data_021ab868[0].anim)[place].x;
        *y = ((struct BattleChrPos *) data_021ab868[0].anim)[place].y;
    } else {
        *x = 0;
        *y = 0;
    }
}

/* Whether a character in use and not hidden sits at place, and puts the place's
 * position in x and y with the character's vertical offset when one does. */
u8 findVisibleChrPlacePos(u16 place, s16 *x, s16 *y) {
    s32 i;
    struct BattleChr *chr;

    for (i = 0; i < BATTLE_CHR_COUNT; i++) {
        chr = &MAIN_BATTLE_CHRS[i];
        if ((chr->flags & BATTLE_CHR_IN_USE) && !(chr->flags & BATTLE_CHR_HIDDEN) && chr->place == place) {
            break;
        }
    }
    if (i != BATTLE_CHR_COUNT) {
        if (data_021ab8e8[0].anim != NULL) {
            *x = ((struct BattleChrPos *) data_021ab8e8[0].anim)[place].x;
            *y = chr->unk1A + ((struct BattleChrPos *) data_021ab8e8[0].anim)[place].y;
        } else if (data_021ab868[0].anim != NULL) {
            *x = ((struct BattleChrPos *) data_021ab868[0].anim)[place].x;
            *y = chr->unk1A + ((struct BattleChrPos *) data_021ab868[0].anim)[place].y;
        } else {
            *x = 0;
            *y = 0;
        }
        return 1;
    }
    if (data_021ab8e8[0].anim != NULL) {
        *x = ((struct BattleChrPos *) data_021ab8e8[0].anim)[place].x;
        *y = ((struct BattleChrPos *) data_021ab8e8[0].anim)[place].y;
    } else if (data_021ab868[0].anim != NULL) {
        *x = ((struct BattleChrPos *) data_021ab868[0].anim)[place].x;
        *y = ((struct BattleChrPos *) data_021ab868[0].anim)[place].y;
    } else {
        *x = 0;
        *y = 0;
    }
    return 0;
}

/* Sets a main screen character's BG priority, and its sprite's. */
void setMainBattleChrPriority(u32 slot, s16 priority) {
    if (slot >= BATTLE_CHR_COUNT) {
        return;
    }
    if (!(MAIN_BATTLE_CHRS[slot].flags & BATTLE_CHR_IN_USE)) {
        return;
    }
    MAIN_BATTLE_CHRS[slot].priority = priority;
    if (MAIN_BATTLE_CHRS[slot].sprite == BATTLE_CHR_NO_SPRITE) {
        return;
    }
    setMainSpriteBgPriority(MAIN_BATTLE_CHRS[slot].sprite, priority);
}

/* Sets a sub screen character's BG priority, and its sprite's. */
void setSubBattleChrPriority(u32 slot, s16 priority) {
    if (slot >= BATTLE_CHR_COUNT) {
        return;
    }
    if (!(SUB_BATTLE_CHRS[slot].flags & BATTLE_CHR_IN_USE)) {
        return;
    }
    SUB_BATTLE_CHRS[slot].priority = priority;
    if (SUB_BATTLE_CHRS[slot].sprite == BATTLE_CHR_NO_SPRITE) {
        return;
    }
    setSubSpriteBgPriority(SUB_BATTLE_CHRS[slot].sprite, priority);
}

/* Sets the BG priority of all the main screen's characters. */
void setMainBattleChrsPriority(s16 priority) {
    s32 slot;

    slot = 0;
    do {
        setMainBattleChrPriority(slot, priority);
        slot++;
    } while (slot < BATTLE_CHR_COUNT);
}

/* Whether a main screen character's sequence has played its loops, or there is
 * no character. */
u8 isMainBattleChrSeqDone(u32 slot) {
    if (slot >= BATTLE_CHR_COUNT) {
        return 1;
    }
    if (MAIN_BATTLE_CHRS[slot].flags & BATTLE_CHR_IN_USE) {
        return MAIN_BATTLE_CHRS[slot].animDone;
    }
    return 1;
}

/* Whether a sub screen character's sequence has played its loops, or there is
 * no character. */
u8 isSubBattleChrSeqDone(u32 slot) {
    if (slot >= BATTLE_CHR_COUNT) {
        return 1;
    }
    if (SUB_BATTLE_CHRS[slot].flags & BATTLE_CHR_IN_USE) {
        return SUB_BATTLE_CHRS[slot].animDone;
    }
    return 1;
}

/* Overlay 1's data object sections, in mwccarm's section order. */
u8 data_ov001_02208ce0;
s16 MAIN_BATTLE_CHR_TILES_USED;
s16 SUB_BATTLE_CHR_VRAM;
s16 MAIN_BATTLE_CHR_VRAM;
s16 SUB_BATTLE_CHR_TILES_USED;
struct BattleChr *SUB_BATTLE_CHR_ORDER[BATTLE_CHR_COUNT];
struct BattleChr *MAIN_BATTLE_CHR_ORDER[BATTLE_CHR_COUNT];
struct ChrPlaceTask *MAIN_BATTLE_CHR_PLACE_TASKS[BATTLE_CHR_COUNT];
struct ChrPlaceTask *SUB_BATTLE_CHR_PLACE_TASKS[BATTLE_CHR_COUNT];

char data_ov001_02201300[] = "%d.p";
char data_ov001_02201308[] = "/dat/btchr/";
