#include <libdev_internal.h>

void sceDevVu0Start(unsigned int addr) {
    CTC2((addr & 0xFFFF), vi27);
    __asm__ __volatile__("vcallmsr $vi27");
}
