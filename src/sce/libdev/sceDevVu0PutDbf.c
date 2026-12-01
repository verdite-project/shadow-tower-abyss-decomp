#include <libdev_internal.h>

void sceDevVu0PutDbf(int on) {
    unsigned int s;

    CFC2(s, vi28);
    if (on == 1) {
        s |= 0x8;
    } else {
        s &= ~0x8;
    }
    CTC2(s, vi28);
}
