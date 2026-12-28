#include "types.h"

/* The main program's data object sections, in mwccarm's section order. */
extern u8 WctombSingleByte[];
extern u8 MbtowcSingleByte[];
extern u32 data_0212ad10[];
extern u32 data_0212ad14[];
extern u32 data_0212ad18[];
extern u32 data_0212ad20[];
extern u32 data_0212ad28[];
extern u32 data_0212ad40[];
extern u32 data_0212ad4c[];
extern u32 data_0212ad5c[];
extern u32 data_0212ad6c[];
extern u32 data_0212ad8c[];
extern u32 data_0212ade4[];
extern u32 data_0212ae58[];

u32 data_0212ad10[1] = {
    (u32) ((u8 *) data_0212ad10 - 0x0212ad10),
};
u32 data_0212ad14[1] = {
    0x5425u,
};
u32 data_0212ad20[2] = {
    (u32) MbtowcSingleByte,
    (u32) WctombSingleByte,
};
u32 data_0212ad18[2] = {
    0x507c4d41u,
    0x4du,
};
u32 data_0212ad34[3] = {
    (u32) data_0212ad6c,
    (u32) data_0212ad5c,
    (u32) data_0212ad20,
};
u32 data_0212ad40[3] = {
    0x253a4925u,
    0x53253a4du,
    0x702520u,
};
u32 data_0212ad28[3] = {
    0x252f6d25u,
    0x79252f64u,
    0x0u,
};
u32 data_0212ad4c[4] = {
    0x25206125u,
    0x65252062u,
    0x20542520u,
    0x5925u,
};
u32 data_0212ad5c[4] = {
    0x41u,
    0x3au,
    0x0u,
    (u32) data_0212ade4,
};
u32 data_0212ad6c[8] = {
    (u32) data_0212ad18, (u32) data_0212ad4c, (u32) data_0212ad40, (u32) data_0212ad28,
    (u32) data_0212ad14, (u32) data_0212ad8c, (u32) data_0212ae58, (u32) data_0212ad10,
};
u32 data_0212ad8c[22] = {
    0x7c6e7553u, 0x646e7553u, 0x4d7c7961u, 0x4d7c6e6fu, 0x61646e6fu, 0x75547c79u, 0x75547c65u, 0x61647365u,
    0x65577c79u, 0x65577c64u, 0x73656e64u, 0x7c796164u, 0x7c756854u, 0x72756854u, 0x79616473u, 0x6972467cu,
    0x6972467cu, 0x7c796164u, 0x7c746153u, 0x75746153u, 0x79616472u, 0x0u,
};
u32 data_0212ade4[29] = {
    0x40002u,  0x80006u,  0xc000au,  0x10000eu, 0x140012u, 0x180016u, 0x1c001au, 0x20001eu, 0x240022u, 0x280026u,
    0x2c002au, 0x30002eu, 0x340032u, 0x0u,      0x0u,      0x0u,      0x30001u,  0x70005u,  0xb0009u,  0xf000du,
    0x130011u, 0x170015u, 0x1b0019u, 0x1f001du, 0x230021u, 0x270025u, 0x2b0029u, 0x2f002du, 0x330031u,
};
u32 data_0212ae58[34] = {
    0x7c6e614au, 0x756e614au, 0x7c797261u, 0x7c626546u, 0x72626546u, 0x79726175u, 0x72614d7cu, 0x72614d7cu, 0x417c6863u,
    0x417c7270u, 0x6c697270u, 0x79614d7cu, 0x79614d7cu, 0x6e754a7cu, 0x6e754a7cu, 0x754a7c65u, 0x754a7c6cu, 0x417c796cu,
    0x417c6775u, 0x73756775u, 0x65537c74u, 0x65537c70u, 0x6d657470u, 0x7c726562u, 0x7c74634fu, 0x6f74634fu, 0x7c726562u,
    0x7c766f4eu, 0x65766f4eu, 0x7265626du, 0x6365447cu, 0x6365447cu, 0x65626d65u, 0x72u,
};
