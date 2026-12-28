#include "types.h"

/* The main program's data object sections, in mwccarm's section order. */
extern u8 setSubSpriteAnim[];
extern u8 setMainSpriteAnim[];

u8 data_0213c8ec[4];
u8 data_0213c900[4];
u8 data_0213c8f8[4];
u8 data_0213c904[4];
u8 data_0213c8f0[4];
u8 data_0213c8f4[4];
u8 data_0213c8fc[4];
u8 data_0213c908[24];

const u32 data_021167d4[1] = {
    0xffff0000u,
};
const u32 data_021167d8[2] = {
    (u32) setMainSpriteAnim,
    (u32) setSubSpriteAnim,
};
u32 data_021289ac[3] = {
    0x6165725cu,
    0x5c6e6f73u,
    0x0u,
};
const u32 UNIT_PANEL_OFFSETS[8] = {
    0x680008u, 0x680038u, 0x680068u, 0x680098u, 0x6800c8u, 0x980068u, 0x980098u, 0x9800c8u,
};
const u32 data_02116800[32] = {
    0x0u,      0x10000fu, 0x20u,     0x10000fu, 0x10u,     0x10000fu, 0x30u,     0x11000fu, 0x180000u, 0xe001cu,  0x180000u,
    0xe001eu,  0x18001fu, 0xe000eu,  0x18001fu, 0xe0010u,  0x270000u, 0xa0010u,  0x270010u, 0x80010u,  0x340000u, 0x70020u,
    0x340020u, 0x6000eu,  0x3b0000u, 0x4001cu,  0x270020u, 0xa001eu,  0x2f0010u, 0x40010u,  0x110000u, 0x60014u,
};
