#include <eetypes.h>
#include <libgraph.h>

int sceGsSetDefClear(sceGsClear *cp, short ztest, short x, short y, short w, short h,
        unsigned char r, unsigned char g, unsigned char b, unsigned char a, unsigned int z) {
    cp->testaaddr = 0x47;
    cp->testa = 0x00030000;
    cp->primaddr = 0;
    cp->prim = 6;
    cp->rgbaqaddr = 1;
    cp->rgbaq = (u_long)r | ((u_long)g << 8) | ((u_long)b << 16) | ((u_long)a << 24) |
                ((u_long)0x3F800000 << 32);
    cp->xyz2aaddr = 5;
    cp->xyz2a = (u_long)(x << 4) | ((u_long)(y << 4) << 16) | ((u_long)z << 32);
    cp->xyz2baddr = 5;
    cp->xyz2b = (u_long)((x + w) << 4) | ((u_long)((y + h) << 4) << 16) | ((u_long)z << 32);
    cp->testbaddr = 0x47;
    if (ztest) {
        cp->testb = ((u_long)(ztest & 3) << 17) | 0x00010000;
    } else {
        cp->testb = 0x00030000;
    }
    __asm__ __volatile__("sync");
    return 6;
}
