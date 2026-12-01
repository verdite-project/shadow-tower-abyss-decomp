#include "game/interrupt.h"
#include "game/data.h"
#include "sdk/eekernel.h"

extern volatile s32 timer_ticks_sbss_00202020, timer_init_sbss_0020201C, timer_init_sbss_00202024;

s32 AddIntcHandler(s32 cause, void (*f)(void), s32 next);

void Timer_IntrHandler(void) {
    timer_ticks_sbss_00202020++;
    *(volatile s32 *)0x10000010 |= 0x400;
    ExitHandler();
}

void Timer_Init(void) {
    *(volatile s32 *)0x10000010 = 0x1C1;
    *(volatile s32 *)0x10000020 = 5000;
    timer_init_sdata_00201CC0 = AddIntcHandler(9, Timer_IntrHandler, -1);
    EnableIntc(9);
    timer_init_sbss_0020201C += *(volatile s32 *)0x10000000 + timer_ticks_sbss_00202020 * 5000;
    *(volatile s32 *)0x10000000 = 0;
    timer_ticks_sbss_00202020 = 0;
    timer_init_sbss_00202024 = 0;
}
