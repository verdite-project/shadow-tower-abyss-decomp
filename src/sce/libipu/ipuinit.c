#include <eekernel.h>
#include <eeregs.h>
#include <libipu.h>

static void setD4_CHCR(int chcr) {
    DIntr();
    *D_ENABLEW = *D_ENABLER | 0x10000;
    *D4_CHCR = chcr;
    *D_ENABLEW = *D_ENABLER & 0xFFFEFFFF;
    EIntr();
}

static char sceIpuVersion[16] = "PsIIlibipu  2500";

/* the MPEG default intra quantiser matrix, then one quadword of the flat
   non-intra matrix */
static union {
    unsigned char b[80];
    volatile u_long128 q[5];
} ipuQuantMatrix = { { 8, 16, 16, 19, 16, 19, 22, 22, 22, 22, 22, 22, 26, 24, 26, 27, 27, 27, 26,
        26, 26, 26, 27, 27, 27, 29, 29, 29, 34, 34, 34, 29, 29, 29, 27, 27, 29, 29, 32, 32, 34, 34,
        37, 38, 37, 35, 35, 34, 35, 38, 38, 40, 40, 40, 48, 48, 46, 46, 56, 56, 58, 69, 69, 83, 16,
        16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16 } };

/* the colour table for the VQ conversion */
static union {
    unsigned short c[16];
    u_long128 q[2];
} ipuColorTable = { { 0x0000, 0x0421, 0x0842, 0x03E0, 0x1084, 0x14A5, 0x18C6, 0x1CE7, 0x001F,
        0x2529, 0x294A, 0x7C00, 0x318C, 0x35AD, 0x7FFF, 0x39CE } };

void sceIpuInit(void) {
    setD4_CHCR(1);
    *IPU_CTRL = 0x40000000;
    while (*IPU_CTRL < 0) {
    }
    *IPU_CMD = 0;
    while (*IPU_CTRL < 0) {
    }
    *IPU_in_FIFO = ipuQuantMatrix.q[0];
    *IPU_in_FIFO = ipuQuantMatrix.q[1];
    *IPU_in_FIFO = ipuQuantMatrix.q[2];
    *IPU_in_FIFO = ipuQuantMatrix.q[3];
    *IPU_in_FIFO = ipuQuantMatrix.q[4];
    *IPU_in_FIFO = ipuQuantMatrix.q[4];
    *IPU_in_FIFO = ipuQuantMatrix.q[4];
    *IPU_in_FIFO = ipuQuantMatrix.q[4];
    *IPU_CMD = 0x50000000;
    while (*IPU_CTRL < 0) {
    }
    *IPU_CMD = 0x58000000;
    while (*IPU_CTRL < 0) {
    }
    *IPU_in_FIFO = ipuColorTable.q[0];
    *IPU_in_FIFO = ipuColorTable.q[1];
    *IPU_CMD = 0x60000000;
    while (*IPU_CTRL < 0) {
    }
    *IPU_CMD = 0x90000000;
    while (*IPU_CTRL < 0) {
    }
    *IPU_CTRL = 0x40000000;
    while (*IPU_CTRL < 0) {
    }
    *IPU_CMD = 0;
    while (*IPU_CTRL < 0) {
    }
}
