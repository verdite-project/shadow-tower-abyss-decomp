#include <eekernel.h>
#include <eetypes.h>
#include <stdio.h>
#include <libgraph.h>

int sceGsSetDefLoadImage(
        sceGsLoadImage *lp, short dbp, short dbw, short dpsm, short x, short y, short w, short h) {
    int size = 0;

    switch (dpsm) {
    case 0:
    case 48:
        size = (w * h) >> 2;
        break;
    case 1:
    case 49:
        size = (w * h * 3) >> 4;
        break;
    case 2:
    case 10:
    case 50:
    case 58:
        size = (w * h) >> 3;
        break;
    case 19:
    case 27:
        size = (w * h) >> 4;
        break;
    case 20:
    case 36:
    case 44:
        size = (w * h) >> 5;
        break;
    }
    if (size > 0x7FFF) {
        scePrintf("sceGsSetDefLoadImage: too big size\r\n");
        return 0;
    }
    SCE_GIF_CLEAR_TAG(&lp->giftag0);
    lp->giftag0.NLOOP = 4;
    lp->giftag0.NREG = 1;
    lp->giftag0.REGS0 = 0xE;
    lp->bitbltbuf = ((long long)dbp << 32) | ((long long)dbw << 48) | ((long long)dpsm << 56);
    lp->bitbltbufaddr = 0x50;
    lp->trxpos = ((long long)x << 32) | ((long long)y << 48);
    lp->trxposaddr = 0x51;
    lp->trxreg = (long long)w | ((long long)h << 32);
    lp->trxregaddr = 0x52;
    lp->trxdir = 0;
    lp->trxdiraddr = 0x53;
    SCE_GIF_CLEAR_TAG(&lp->giftag1);
    lp->giftag1.NLOOP = size;
    lp->giftag1.EOP = 1;
    lp->giftag1.FLG = 2;
    __asm__ __volatile__("sync" : : : "memory");
    return 6;
}
