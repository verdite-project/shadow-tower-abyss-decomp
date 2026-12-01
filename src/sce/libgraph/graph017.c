#include <eekernel.h>
#include <stdio.h>
#include <eeregs.h>
#include <libgraph.h>

int sceGsExecLoadImage(sceGsLoadImage *lp, const void *srcaddr) {
    unsigned int count = 0;

    while (*D2_CHCR & 0x100) {
        if (count++ > 0x1000000) {
            scePrintf("sceGsExecLoadImage: DMA Ch.2 does not terminate\r\n");
            return -1;
        }
    }
    *D2_QWC = 6;
    if (((unsigned int)lp & 0x70000000) == 0x70000000) {
        *D2_MADR = ((unsigned int)lp & 0x0FFFFFFF) | 0x80000000;
    } else {
        *D2_MADR = (unsigned int)lp & 0x0FFFFFFF;
    }
    *D2_CHCR = 0x101;
    while (*D2_CHCR & 0x100) {
        if (count++ > 0x1000000) {
            scePrintf("sceGsExecLoadImage: DMA Ch.2 does not terminate\r\n");
            return -1;
        }
    }
    *D2_QWC = lp->giftag1.NLOOP;
    if (((unsigned int)srcaddr & 0x70000000) == 0x70000000) {
        *D2_MADR = ((unsigned int)srcaddr & 0x0FFFFFFF) | 0x80000000;
    } else {
        *D2_MADR = (unsigned int)srcaddr & 0x0FFFFFFF;
    }
    *D2_CHCR = 0x101;
    return 0;
}
