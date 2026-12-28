#include "types.h"

/* The main program's data object sections, in mwccarm's section order. */
extern u8 func_020d7840[];
extern u8 func_020d7848[];
extern u8 func_020d7870[];
extern u8 func_020d78ec[];
extern u8 func_020d7cac[];
extern u8 func_020d7ec8[];
extern u8 func_020d7fd8[];
extern u8 func_020d8070[];
extern u8 func_020d80a8[];

u8 data_021a3354[4];
u8 data_021a3350[4];
u8 data_021a3358[4];
u8 MOVIE_FILE[72];
u8 SPRITE_PALETTES[1024];
u8 SPRITE_CELLS[1792];
u8 SPRITE_CHARS[8960];
u8 SUB_SPRITES[11004];

u32 data_02128d4c[3] = {
    0x42697067u,
    0x65666675u,
    0x632e72u,
};
u32 data_02128d64[3] = {
    0x20736f70u,
    0x30203d3eu,
    0x0u,
};
u32 data_02128d70[3] = {
    0x20736f70u,
    0x6c203d3cu,
    0x6e65u,
};
u32 data_02128d58[3] = {
    0x206e656cu,
    0x30203d3eu,
    0x0u,
};
u32 data_02128d7c[6] = {
    0x6b636f73u, 0x203d2120u, 0x41564e49u, 0x5f44494cu, 0x4b434f53u, 0x5445u,
};
const u32 data_02128454[9] = {
    (u32) func_020d80a8, (u32) func_020d8070, (u32) func_020d7fd8, (u32) func_020d7ec8, (u32) func_020d7cac,
    (u32) func_020d78ec, (u32) func_020d7870, (u32) func_020d7848, (u32) func_020d7840,
};
const u32 data_02128478[16] = {
    0xdec00621u, 0x3fce98bau, 0x9de392a6u, 0x1edf246u,  0x8cce376u,  0xfa632356u, 0xdfecd4cau, 0x3478629au,
    0x3c636d8fu, 0x92ca22feu, 0x23978820u, 0xc2aecfd2u, 0xfe8d6732u, 0x986483cau, 0x373efdacu, 0x24584687u,
};
