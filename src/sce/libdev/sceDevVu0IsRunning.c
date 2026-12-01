#include <libdev_internal.h>

int sceDevVu0IsRunning(void) {
    unsigned int s;

    CFC2(s, vi29);
    return (s & 0xF) == 1;
}
