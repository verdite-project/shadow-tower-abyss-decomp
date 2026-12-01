#include "game/gfx.h"

void Gfx_ResetBlendState(void) {
    GsPkt_BeginAD();
    GsPkt_SetReg(0x1A, 1);
    GsPkt_SetReg(0x42, 0xAA);
    GsPkt_SetReg(0x43, 0x48);
    GsPkt_SetReg(0x47, 0x50000);
    GsPkt_SetReg(0x48, 0x50000);
    GsPkt_SetReg(1, 0x80000);
    GsPkt_SetReg(0x4E, ((u64)1 << 32) | 0x3A000118);
    GsPkt_SetReg(0x4F, ((u64)1 << 32) | 0x3A000118);
    GsPkt_EndAD();
    Tex_FlushAll();
}
