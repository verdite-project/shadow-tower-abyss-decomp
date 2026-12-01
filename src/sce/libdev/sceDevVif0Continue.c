#include <libdev_internal.h>

int sceDevVif0Continue(void) {
    if (sceDevVif0GetStat() != 1) {
        return 0;
    }
    *VIF0_FBRST = 8;
    return 1;
}
