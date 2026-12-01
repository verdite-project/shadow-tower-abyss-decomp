#include "common.h"
#include "game/dma.h"
#define REG(a) (*(volatile u32 *)(a))
#define D_STAT 0x1000E010
#define D_PCR 0x1000E020
#define D8 0x1000D000 /* fromSPR */
#define D9 0x1000D400 /* toSPR */
#define CHCR 0x00
#define MADR 0x10
#define QWC 0x20
#define SADR 0x80
#define SPR 0x70000000

extern s32 dma_bss_00483100[0xc00];

static inline void Dma_Wait(void) {
    DMA_WAIT_CPCOND0();
}

/* qwc quadwords from src to dst through the scratchpad */
void Dma_SprCopy(u32 dst, u32 src, u32 qwc) {
    while (qwc > 0x300) {
        REG(D_PCR) = 0xFFFFFC00;
        REG(D_STAT) = 0x200;
        REG(D9 + MADR) = src;
        src += 0x3000;
        REG(D9 + QWC) = 0x300;
        REG(D9 + SADR) = SPR;
        REG(D_PCR) |= 0x200;
        REG(D9 + CHCR) = 0x101;
        Dma_Wait();
        REG(D_PCR) = 0xFFFFFC00;
        qwc -= 0x300;
        REG(D_STAT) = 0x100;
        REG(D8 + MADR) = dst;
        dst += 0x3000;
        REG(D8 + QWC) = 0x300;
        REG(D8 + SADR) = SPR;
        REG(D_PCR) |= 0x100;
        REG(D8 + CHCR) = 0x100;
        Dma_Wait();
    }
    REG(D_PCR) = 0xFFFFFC00;
    REG(D_STAT) = 0x200;
    REG(D9 + MADR) = src;
    REG(D9 + QWC) = qwc;
    REG(D9 + SADR) = SPR;
    REG(D_PCR) |= 0x200;
    REG(D9 + CHCR) = 0x101;
    src += qwc << 4;
    Dma_Wait();
    REG(D_PCR) = 0xFFFFFC00;
    REG(D_STAT) = 0x100;
    REG(D8 + MADR) = dst;
    REG(D8 + QWC) = qwc;
    REG(D8 + SADR) = SPR;
    REG(D_PCR) |= 0x100;
    REG(D8 + CHCR) = 0x100;
    dst += qwc << 4;
    Dma_Wait();
}

/* fill size bytes at dst from the scratchpad */
void Dma_SprClear(u32 dst, u32 size) {
    u32 qwc;

    while (size >= 0x3000) {
        REG(D_PCR) = 0xFFFFFC00;
        REG(D_STAT) = 0x100;
        REG(D8 + MADR) = dst;
        REG(D8 + QWC) = 0x300;
        REG(D8 + SADR) = SPR;
        REG(D_PCR) |= 0x100;
        REG(D8 + CHCR) = 0x100;
        Dma_Wait();
        dst += 0x3000;
        size -= 0x3000;
    }
    if (size >= 0x10) {
        qwc = size >> 4;
        REG(D_PCR) = 0xFFFFFC00;
        REG(D_STAT) = 0x100;
        REG(D8 + MADR) = dst;
        REG(D8 + QWC) = qwc;
        REG(D8 + SADR) = SPR;
        REG(D_PCR) |= 0x100;
        REG(D8 + CHCR) = 0x100;
        Dma_Wait();
    }
}

/* load the scratchpad from dma_bss_00483100 */
void Dma_SprInit(void) {
    REG(D_PCR) = 0xFFFFFC00;
    REG(D_STAT) = 0x200;
    REG(D9 + MADR) = (u32)dma_bss_00483100;
    REG(D9 + QWC) = 0x300;
    REG(D9 + SADR) = SPR;
    REG(D_PCR) |= 0x200;
    REG(D9 + CHCR) = 0x101;
    Dma_Wait();
}

void memset(s32 *, s32, s32); /* extern */

void Dma_ClearBuffer(void) {
    memset(dma_bss_00483100, 0, 0x3000);
}

/* .bss */
s32 dma_bss_00483100[0xc00];
