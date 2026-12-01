#include "game/interrupt.h"
#include "game/data.h"
#include "sdk/eekernel.h"

extern volatile s32 timer_ticks_sbss_00202020, timer_init_sbss_0020201C, timer_init_sbss_00202024;
extern volatile s32 timer_init_sbss_0020201C;
extern volatile s32 timer_ticks_sbss_00202020;

volatile s32 timer_init_sbss_00202024;
volatile s32 timer_ticks_sbss_00202020;
volatile s32 timer_init_sbss_0020201C;

void Timer_IntrHandler(void) {
    (*(volatile s32 *)&timer_ticks_sbss_00202020)++;
    *(volatile s32 *)0x10000010 |= 0x400;
    ExitHandler();
}

void Timer_Init(void) {
    *(volatile s32 *)0x10000010 = 0x1C1;
    *(volatile s32 *)0x10000020 = 5000;
    timer_init_sdata_00201CC0 = AddIntcHandler(9, Timer_IntrHandler, -1);
    EnableIntc(9);
    (*(volatile s32 *)&timer_init_sbss_0020201C) +=
            *(volatile s32 *)0x10000000 + (*(volatile s32 *)&timer_ticks_sbss_00202020) * 5000;
    *(volatile s32 *)0x10000000 = 0;
    (*(volatile s32 *)&timer_ticks_sbss_00202020) = 0;
    timer_init_sbss_00202024 = 0;
}
