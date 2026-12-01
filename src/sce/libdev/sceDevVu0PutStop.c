#include <libdev_internal.h>

void sceDevVu0PutStop(int on) {
    unsigned int s;

    CFC2(s, vi28);
    if (on == 1) {
        s |= 0x4;
    } else {
        s &= ~0x4;
    }
    CTC2(s, vi28);
}
