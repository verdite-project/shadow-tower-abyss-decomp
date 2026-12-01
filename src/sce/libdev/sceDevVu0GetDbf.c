#include <libdev_internal.h>

int sceDevVu0GetDbf(void) {
    unsigned int s;

    CFC2(s, vi28);
    return (s >> 3) & 1;
}
