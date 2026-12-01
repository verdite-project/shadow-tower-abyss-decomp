#include "game/data.h"

extern volatile s32 timer_ticks_sbss_00202020, timer_init_sbss_0020201C, timer_init_sbss_00202024;

void Timer_Update(void) {
    timer_init_sbss_0020201C += *(volatile s32 *)0x10000000 + timer_ticks_sbss_00202020 * 5000;
    *(volatile s32 *)0x10000000 = 0;
    timer_ticks_sbss_00202020 = 0;
    timer_init_sbss_00202024 = 0;
}

s32 Timer_GetTicks(void) {
    return *(volatile s32 *)0x10000000 + timer_ticks_sbss_00202020 * 5000;
}
