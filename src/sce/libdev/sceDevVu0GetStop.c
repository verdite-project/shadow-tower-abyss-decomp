#include <libdev_internal.h>

int sceDevVu0GetStop(void) {
    unsigned int s;

    CFC2(s, vi28);
    return (s >> 2) & 1;
}
