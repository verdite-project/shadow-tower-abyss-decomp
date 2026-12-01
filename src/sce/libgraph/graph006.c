#include <eetypes.h>
#include <libgraph.h>

int sceGsSetDefDrawEnv(sceGsDrawEnv1 *draw, short psm, short w, short h, short ztest, short zpsm) {
    draw->frame1addr = 0x4C;
    draw->frame1 = ((u_long)(((w + 63) >> 6) & 0x3F) << 16) | ((u_long)(psm & 0xF) << 24);
    draw->zbuf1addr = 0x4E;
    if (ztest == 0) {
        draw->zbuf1 = (u_long)(short)sceGszbufaddr(psm, w, h) | ((u_long)(zpsm & 0xF) << 24) |
                      ((u_long)1 << 32);
    } else {
        draw->zbuf1 = (u_long)(short)sceGszbufaddr(psm, w, h) | ((u_long)(zpsm & 0xF) << 24);
    }
    draw->xyoffset1addr = 0x18;
    draw->xyoffset1 =
            (((u_long)0x800 - (short)(w >> 1)) << 4) | (((u_long)0x800 - (short)(h >> 1)) << 36);
    draw->scissor1addr = 0x40;
    draw->scissor1 = ((u_long)(w - 1) << 16) | ((u_long)(h - 1) << 48);
    draw->prmodecontaddr = 0x1A;
    draw->prmodecont |= 1;
    draw->colclampaddr = 0x46;
    draw->colclamp |= 1;
    draw->dtheaddr = 0x45;
    if (psm & 2) {
        draw->dthe |= 1;
    } else {
        draw->dthe &= ~1;
    }
    draw->test1addr = 0x47;
    if (ztest) {
        draw->test1 = ((u_long)(ztest & 3) << 17) | 0x00010000;
    } else {
        draw->test1 = 0x00030000;
    }
    __asm__ __volatile__("sync");
    return 8;
}
