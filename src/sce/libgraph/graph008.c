#include <eekernel.h>
#include <stdio.h>
#include <libgraph.h>
#include <eeregs.h>

int sceGsPutDrawEnv(sceGifTag *giftag) {
    unsigned int count;
    int qwc;

    count = 0;
    while (*D2_CHCR & 0x100) {
        if (count++ > 0x1000000) {
            scePrintf("sceGsPutDrawEnv: DMA Ch.2 does not terminate\r\n");
            return -1;
        }
    }
    qwc = giftag->NLOOP;
    *D2_QWC = qwc + 1;
    if (((unsigned int)giftag & 0x70000000) == 0x70000000) {
        *D2_MADR = ((unsigned int)giftag & 0xFFFFFFF) | 0x80000000;
    } else {
        *D2_MADR = (unsigned int)giftag & 0xFFFFFFF;
    }
    *D2_CHCR = 0x101;
    return 0;
}
