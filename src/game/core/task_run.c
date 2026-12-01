#include "common.h"
#include "game/core.h"
#include "game/data.h"

void Task_SetPriority(void);

void Task_InitWrap(void) {
    Task_Init();
}

void Task_RunWrap(s32 arg0) {
    Task_Run((void *)arg0);
}

void Task_FlushWrap(s32 unused0, s32 unused1) {
    Task_SetPriority();
}

void Task_AddWrap(s32 arg0) {
    Task_Add((void *)arg0);
}

void Task_RemoveWrap(s32 arg0) {
    Task_Remove((void *)arg0);
}

void Task_KillWrap(s32 arg0) {
    Task_GetState((s8 *)arg0);
}

void Task_SetPriorityWrap(s32 arg0, s16 arg1, s32 arg2) {
    Task_Find(arg0, arg1, arg2);
}

void Task_Register(s32 arg0) {
    if (arg0 != 0) {
        task_run_bss_002F0F40[task_run_sbss_00201F20] = arg0;
        task_run_sbss_00201F20 += 1;
        Task_SetCallback(task_run_bss_002F0F40, task_run_sbss_00201F20);
    }
}

/* .bss */
u8 task_run_bss_002F0F50[0x10];
s32 task_run_bss_002F0F40[0x4];
s32 task_run_sbss_00201F20;
