#include <libdev_internal.h>

unsigned int sceDevVif0GetErr(void) {
    return *VIF0_ERR;
}
