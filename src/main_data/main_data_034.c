#include "types.h"

/* The main program's data object sections, in mwccarm's section order. */
extern u8 tickActorRoute[];
extern u8 tickActorWalk[];
extern u8 tickActorWander[];
extern u8 tickActorAnimate[];
extern u8 tickActorFollow[];
extern u8 tickActorLead[];
extern u8 tickActorStand[];

u8 data_021a0010[548];
u8 data_021a0234[12472];

const u32 data_021282a0[1] = {
    0x3d2f2bu,
};
const u32 data_02128298[1] = {
    0x5f5d5bu,
};
const u32 data_0212829c[1] = {
    0x3d5f2du,
};
u32 data_02128d18[2] = {
    0x6769735cu,
    0x5cu,
};
u32 data_02128d20[2] = {
    0x67736d5cu,
    0x5cu,
};
const u32 ACTOR_STATE_HANDLERS[7] = {
    (u32) tickActorStand,  (u32) tickActorLead, (u32) tickActorFollow, (u32) tickActorAnimate,
    (u32) tickActorWander, (u32) tickActorWalk, (u32) tickActorRoute,
};
const u32 data_021282c0[69] = {
    0x5a002cu, 0x26u,     0x22005au, 0x5a0001u, 0x20022u,  0x22005au, 0x5a0003u, 0x40022u,  0x22005au, 0x5a0005u,
    0x60022u,  0x22005au, 0x5a0007u, 0x80022u,  0x22005au, 0x5a0009u, 0xa0022u,  0x22005au, 0x5a000bu, 0xc0022u,
    0x22005au, 0x5a000du, 0xe0022u,  0x22005au, 0x5a000fu, 0x100022u, 0x22005au, 0x5a0011u, 0x120022u, 0x22005au,
    0x5a0013u, 0x140022u, 0x22005au, 0x5a0015u, 0x160022u, 0x22005au, 0x5a0017u, 0x180022u, 0x22005au, 0x5a0019u,
    0x1a0022u, 0x22005au, 0x5a001bu, 0x1c0022u, 0x22005au, 0x5a001du, 0x1e0022u, 0x22005au, 0x5a001fu, 0x200022u,
    0x22005au, 0x5a0021u, 0x220022u, 0x22005au, 0x5a0023u, 0x240022u, 0x22005au, 0x5a0025u, 0x260022u, 0x22005au,
    0x5a0027u, 0x280022u, 0x22005au, 0x5a0029u, 0x2a0022u, 0x22005au, 0x5a002bu, 0x2d0022u, 0x3a0001u,
};
