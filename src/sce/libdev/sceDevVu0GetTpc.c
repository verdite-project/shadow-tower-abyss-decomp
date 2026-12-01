#include <libdev_internal.h>

unsigned int sceDevVu0GetTpc(void) {
    unsigned int t;

    CFC2(t, vi26);
    return t & 0xFFFF;
}
