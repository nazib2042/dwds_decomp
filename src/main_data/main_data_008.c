#include "types.h"

/* The main program's data object sections, in mwccarm's section order. */
extern u8 G2S_GetBG3CharPtr[];
extern u8 G2_GetBG3CharPtr[];
extern u8 G2S_GetBG2CharPtr[];
extern u8 G2_GetBG2CharPtr[];
extern u8 G2S_GetBG1CharPtr[];
extern u8 G2_GetBG1CharPtr[];
extern u8 G2S_GetBG0CharPtr[];
extern u8 G2_GetBG0CharPtr[];

u8 data_0213bdf4[4];
u8 data_0213bdf8[4];
u8 data_0213be00[4];
u8 data_0213bdfc[4];
u8 data_0213bdf0[4];
u8 data_0213be04[8];
u8 data_0213be0c[16];
u8 data_0213be1c[16];
u8 data_0213be2c[56];
u8 data_0213be64[260];

const u32 data_0210ad10[4] = {
    (u32) G2S_GetBG0CharPtr,
    (u32) G2S_GetBG1CharPtr,
    (u32) G2S_GetBG2CharPtr,
    (u32) G2S_GetBG3CharPtr,
};
const u32 data_0210ad30[4] = {
    (u32) G2_GetBG0CharPtr,
    (u32) G2_GetBG1CharPtr,
    (u32) G2_GetBG2CharPtr,
    (u32) G2_GetBG3CharPtr,
};
const u32 data_0210ad20[4] = {
    (u32) G2S_GetBG0CharPtr,
    (u32) G2S_GetBG1CharPtr,
    (u32) G2S_GetBG2CharPtr,
    (u32) G2S_GetBG3CharPtr,
};
const u32 data_0210ad50[4] = {
    (u32) G2_GetBG0CharPtr,
    (u32) G2_GetBG1CharPtr,
    (u32) G2_GetBG2CharPtr,
    (u32) G2_GetBG3CharPtr,
};
const u32 data_0210ad40[4] = {
    (u32) G2_GetBG0CharPtr,
    (u32) G2_GetBG1CharPtr,
    (u32) G2_GetBG2CharPtr,
    (u32) G2_GetBG3CharPtr,
};
const u32 data_0210ad00[4] = {
    (u32) G2_GetBG0CharPtr,
    (u32) G2_GetBG1CharPtr,
    (u32) G2_GetBG2CharPtr,
    (u32) G2_GetBG3CharPtr,
};
const u32 data_0210ad60[8] = {
    (u32) G2_GetBG0CharPtr,  (u32) G2_GetBG1CharPtr,  (u32) G2_GetBG2CharPtr,  (u32) G2_GetBG3CharPtr,
    (u32) G2S_GetBG0CharPtr, (u32) G2S_GetBG1CharPtr, (u32) G2S_GetBG2CharPtr, (u32) G2S_GetBG3CharPtr,
};
u32 data_0212888c[12] = {
    0x20656854u, 0x6e6e6f63u, 0x69746365u, 0x68206e6fu, 0x61207361u, 0x6165726cu,
    0x62207964u, 0x206e6565u, 0x63736964u, 0x656e6e6fu, 0x64657463u, 0x2eu,
};
