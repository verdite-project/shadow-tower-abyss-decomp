#include <libdev_internal.h>

void sceDevVu0Pause(void) {
    unsigned int s;

    CFC2(s, vi28);
    s |= 0x2;
    CTC2(s, vi28);
}
