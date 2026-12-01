#include "game/core.h"
#include "game/data.h"

typedef struct {
    u8 *base;
    s32 stride;
    u32 n;
} L;

extern void (*volatile task_callback_bss_004BAC28[])(u8 *);

typedef union {
    u8 *volatile a[1];
    L b;
} U_gTaskCallbackBss_004BAC30;

extern U_gTaskCallbackBss_004BAC30 task_callback_bss_004BAC30;
extern volatile s32 task_callback_bss_004BAC34[];
extern volatile u32 task_callback_bss_004BAC38[];
extern u8 task_callback_bss_004BAC4C[];
extern Flags8 D_004BAC4D[];

s32 Task_Step(u8 *p);

static inline void clr_Task_RunAll(u8 *p) {
    void (*f)(u8 *);

    p[0] = 0;
    p[1] = 0;
    *(s32 *)(p + 0x18) = -1;
    f = task_callback_bss_004BAC28[0];
    if (f != NULL) {
        f(p);
    }
}

static inline void mk(u8 *a) {
    u32 i;
    u8 *p;

    if (a == NULL) {
        for (i = 0; i < task_callback_bss_004BAC38[0]; i++) {
            p = task_callback_bss_004BAC30.a[0] + task_callback_bss_004BAC34[0] * i;
            if (p[1] == 2) {
                p[1] = 3;
            }
        }
    } else if (a[1] == 2) {
        a[1] = 3;
    }
}

s32 Task_RunAll(u8 *a) {
    u32 i;
    s32 st;

    if (a == NULL) {
        if (task_callback_sbss_002023A8 != 0) {
            st = task_callback_bss_004BAC3C[0];
            if (st == 1 || st == 4) {
                mk(NULL);
                if (Task_Step(NULL) != 0) {
                    return 1;
                }
            }
        }
        task_callback_bss_004BAC3C[0] = 0;
        for (i = 0; i < task_callback_bss_004BAC38[0]; i++) {
            clr_Task_RunAll(task_callback_bss_004BAC30.a[0] + task_callback_bss_004BAC34[0] * i);
        }
    } else {
        if (a[0] == 1 || a[0] == 4) {
            mk(a);
            if (Task_Step(a) != 0) {
                return 1;
            }
        }
        clr_Task_RunAll(a);
    }
    return 0;
}

static inline void clr_Task_Run(u8 *p) {
    void (*f)(u8 *);

    p[0] = 0;
    p[1] = 0;
    *(s32 *)(p + 0x18) = -1;
    f = task_callback_bss_004BAC28[0];
    if (f != NULL) {
        f(p);
    }
}

s32 Task_Run(u8 *a) {
    u32 i;
    s32 st;

    if (a == NULL) {
        st = task_callback_bss_004BAC3C[0];
        if ((st == 1 || st == 4) && Task_Step(NULL) != 0) {
            return 1;
        }
        task_callback_bss_004BAC3C[0] = 0;
        for (i = 0; i < task_callback_bss_004BAC38[0]; i++) {
            clr_Task_Run(task_callback_bss_004BAC30.a[0] + task_callback_bss_004BAC34[0] * i);
        }
    } else {
        if ((a[0] == 1 || a[0] == 4) && Task_Step(a) != 0) {
            return 1;
        }
        clr_Task_Run(a);
    }
    return 0;
}

s32 Task_Step(u8 *p) {
    s32 s;

    if (!(task_callback_bss_004BAC4C[0] & 1)) {
        if (p == NULL) {
            while ((s = task_callback_bss_004BAC3C[0]) == 1 || s == 4) {
                if (task_callback_bss_004BAC48[0] != -1) {
                    D_004BAC4D[0].f.b1 = 1;
                }
                Task_Init();
            }
            D_004BAC4D[0].f.b1 = 0;
        } else {
            while ((s = *p) == 1 || s == 4) {
                if (task_callback_bss_004BAC48[0] != -1) {
                    D_004BAC4D[0].f.b1 = 1;
                }
                Task_Init();
            }
            D_004BAC4D[0].f.b1 = 0;
        }
        return 0;
    }
    return 0;
}

void Task_SetPriority(void *arg0, s16 arg1) {
    if (arg0 != NULL) {
        M2C_FIELD(arg0, s16 *, 0xE) = arg1;
    }
}

void Task_Add(u8 *a) {
    u32 i;

    if (a == 0) {
        for (i = 0; i < task_callback_bss_004BAC38[0]; i++) {
            (task_callback_bss_004BAC30.a[0] + task_callback_bss_004BAC34[0] * i)[1] = 1;
        }
    } else {
        a[1] = 1;
    }
}

static inline void f(u8 *p) {
    if (p[0] == 2 || p[0] == 5) {
        p[1] = 2;
        p[0] = 2;
    }
}

void Task_Remove(u8 *a) {
    u32 i;

    if (a == NULL) {
        for (i = 0; i < task_callback_bss_004BAC30.b.n; i++) {
            f(task_callback_bss_004BAC30.b.base + task_callback_bss_004BAC30.b.stride * i);
        }
    } else {
        f(a);
    }
}

s32 Task_GetState(s8 *p) {
    if (p == NULL) {
        return ((u8 *)task_callback_bss_004BAC3C)[0];
    }
    return *p;
}
