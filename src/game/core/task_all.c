#include "game/data.h"
#include "game/core.h"

extern Qword task_all_data_001F2010;

/* .bss, from the top down (CodeWarrior writes it in reverse) */
char D_002F0F60[0x1c0];

void Task_InitAll(void) {
    Qword q = task_all_data_001F2010;
    s32 i;

    for (i = 7; i >= 0; i--) {
        task_run_bss_002F0F40[i] = 0;
    }
    task_run_sbss_00201F20 = 0;
    Task_SetCallback(task_run_bss_002F0F40, 0);
    Task_Start(D_002F0F60, 0x38, 8, &q);
}

s32 Res_Free(void);
s32 Res_Open(void);

/* .data */
Qword task_all_data_001F2010 = { .w = { (u32)Res_Open, (u32)Res_Read, (u32)Res_Free,
                                         (u32)Res_ReleaseHandle } };
