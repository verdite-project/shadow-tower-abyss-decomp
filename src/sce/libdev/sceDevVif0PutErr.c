#include <libdev_internal.h>

unsigned int sceDevVif0PutErr(unsigned int me0, unsigned int me1, unsigned int mii) {
    unsigned int v = me0 | me1 << 1 | mii << 2;

    *VIF0_ERR = v;
    return v;
}
