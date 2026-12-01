#include <libdev_internal.h>

int sceDevVif0PutFifo(void *src, int qwc) {
    u_long128 *addr = src;
    int n = qwc;
    int i = 0;

    while (n--) {
        if (*VIF0_STAT & 0x10000000) {
            return i;
        }
        *VIF0_FIFO = *addr++;
        i++;
    }
    return i;
}
