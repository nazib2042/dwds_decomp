#ifndef FIELD_MAP_DATA_H
#define FIELD_MAP_DATA_H

/* The field map overlay's (ov000) types and data: the map sprites, their
 * animations, the layers' files and the map rectangles. */

#include "types.h"

/* Each screen has 48 map sprites. */
#define MAP_SPRITE_COUNT 48

/* MapSprite.flags */
#define MAP_SPRITE_IN_USE 0x1
#define MAP_SPRITE_HIDDEN 0x1000

/* A frame of a map character's animation: a cell of its graphics and how long
 * it shows. An animation ends with a frame of -1s, though skipping animations
 * looks only at the cell and the duration. */
struct MapAnimFrame {
    /* 0x0 */ s16 x;
    /* 0x2 */ s16 y;
    /* 0x4 */ u16 width;
    /* 0x6 */ u16 height;
    /* 0x8 */ u16 flip; /* 1 horizontal, 2 vertical, 3 both */
    /* 0xA */ u16 cell;
    /* 0xC */ u16 duration; /* in frames */
};

/* A map character's graphics file, /dat/mchr/%xc: its width and height in
 * pixels and a byte of each. */
struct MapGraphics {
    /* 0x0 */ u32 width;
    /* 0x4 */ u32 height;
    /* 0x8 */ u8 pixels[];
};

/* A map character's animation file, /dat/mchr/%xa. */
struct MapAnimFile {
    /* 0x0 */ u16 shape; /* the OAM shape and size of its cells, 0-11 */
    /* 0x2 */ u16 unk2;
    /* 0x4 */ s16 width;
    /* 0x6 */ s16 height;
    /* 0x8 */ u16 unk8;
    /* 0xA */ struct MapAnimFrame frames[1];
};

/* A sprite of a map character, one of MAP_SPRITE_COUNT a screen has, drawn
 * over that screen's map by its task (tickSubMapSprites for the sub screen,
 * tickMainMapSprites for the main one). */
struct MapSprite {
    /* 0x00 */ u8 unk0[2];
    /* 0x02 */ s16 x;
    /* 0x04 */ u8 unk4[2];
    /* 0x06 */ s16 y;
    /* 0x08 */ u8 unk8[0x10];
    /* 0x18 */ s32 index; /* in its screen's array */
    /* 0x1C */ u8 unk1C[2];
    /* 0x1E */ u16 character; /* in the table of map characters, data_02107f34 */
    /* 0x20 */ u32 flags;     /* MAP_SPRITE_* */
    /* 0x24 */ u8 unk24[2];
    /* 0x26 */ s16 halfWidth; /* of the frame showing */
    /* 0x28 */ s16 halfHeight;
    /* 0x2A */ s16 cell; /* of the frame showing */
    /* 0x2C */ s16 drawnCell;
    /* 0x2E */ s16 frameTime; /* frames since the animation started */
    /* 0x30 */ s16 starts;    /* times the animation started: the sprite ends at the second */
    /* 0x32 */ u16 animation; /* in the character's animation file */
    /* 0x34 */ u32 shapeSize; /* the OAM shape (attribute 0) and size (attribute 1 << 16) */
    /* 0x38 */ u16 priority;  /* the sprite's OAM priority */
    /* 0x3A */ u16 unk3A;
    /* 0x3C */ u16 charsPerCell; /* in OAM character names */
    /* 0x3E */ u16 vramBlock;    /* where its graphics are in the sprite VRAM */
    /* 0x40 */ u16 unk40;
    /* 0x42 */ u16 unk42;
    /* 0x44 */ u16 unk44;
    /* 0x46 */ u8 unk46[2];
    /* 0x48 */ void *graphics; /* the character's graphics file, /dat/mchr/%xc */
    /* 0x4C */ struct MapAnimFile *animFile;
    /* 0x50 */ struct MapAnimFrame *animFrame; /* the frame showing */
    /* 0x54 */ u8 unk54[4];
};

/* The files of a map's background layer, from /dat/map/: the palette and the
 * characters are freed once they are in VRAM, the screen is kept. */
struct MapLayerFiles {
    /* 0x0 */ void *palette;
    /* 0x4 */ void *chars;
    /* 0x8 */ void *screen;
};

/* A map's background layer file names from /dat/map/: the names in its .a
 * file for the palette, characters and screen. */
struct MapFileNames {
    /* 0x0 */ char *palette;
    /* 0x4 */ char *chars;
    /* 0x8 */ char *screen;
};

/* A rectangle of a map's tiles, its edges included, as script commands place
 * actors in them (cmdWalkMainActorAcrossToRect). Each screen has 32. */
struct MapRect {
    /* 0x0 */ s16 left;
    /* 0x2 */ s16 top;
    /* 0x4 */ s16 right;
    /* 0x6 */ s16 bottom;
    /* 0x8 */ u16 unk8;
};

/* A map layer's screen data: its size in tiles and its tiles. */
struct MapScreen {
    /* 0x0 */ u16 width;
    /* 0x2 */ u16 height;
    /* 0x4 */ u16 data[];
};

/* A loaded map layer file: its size in bytes and its data. */
struct MapFileBlock {
    /* 0x0 */ u32 size;
    /* 0x4 */ u8 data[];
};

/* A layer of a map's file. */
struct MapFileLayer {
    /* 0x0 */ u16 unk0;
    /* 0x2 */ s16 unk2;
    /* 0x4 */ s16 unk4;
    /* 0x6 */ u16 unk6;
    /* 0x8 */ s16 unk8;
    /* 0xA */ s16 unkA;
};

/* A scrolling palette effect of a map's file. */
struct MapScrollEffect {
    /* 0x0 */ u16 character;
    /* 0x2 */ s16 start;
    /* 0x4 */ s16 end;
    /* 0x6 */ s16 unk6;
    /* 0x8 */ u16 kind;
    /* 0xA */ s16 unkA;
};

/* A map's file: its three layers, blend values and eight scroll effects. */
struct MapFileData {
    /* 0x00 */ struct MapFileLayer layers[3];
    /* 0x24 */ s16 unk24;
    /* 0x26 */ s16 unk26;
    /* 0x28 */ u16 unk28;
    /* 0x2A */ struct MapScrollEffect effects[8];
};

/* A map actor to make when a map loads: its character, place, animation,
 * unk8, priority and palette. */
struct MapActorSpawn {
    /* 0x0 */ u16 character;
    /* 0x2 */ s16 x;
    /* 0x4 */ s16 y;
    /* 0x6 */ s16 animation;
    /* 0x8 */ u16 unk8;
    /* 0xA */ u16 unkA;
    /* 0xC */ u8 unkC;
    /* 0xD */ u8 unkD;
};

#endif /* FIELD_MAP_DATA_H */
