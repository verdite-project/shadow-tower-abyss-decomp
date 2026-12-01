#include "game/core.h"
#include "game/data.h"

typedef struct {
    u8 *base;
    s32 stride;
    u32 n;
    s32 st;
    void (**fn)(s32);
    u32 cnt;
    u32 cur;
    u8 fl;
    Flags8 f;
} L;

typedef struct {
    u16 a : 1;
    u16 b : 8;
    u16 c : 1;
    u16 r : 6;
} BF;

typedef struct {
    u8 a;
    u8 b;
    u8 pad2[6];
    s32 x8;
    u16 xC;
    u8 padE[10];
    s32 x18;
} Ent;

typedef s32 (*Fn)(Ent *);

typedef struct {
    u8 x0;
    u8 x1;
    u8 p2[6];
    s32 x8;
    u8 pC[2];
    u16 xE;
    s32 x10;
    s32 x14;
} T;

typedef union {
    L a;
    u8 b[1];
} U_gTaskCallbackBss_004BAC30;

extern U_gTaskCallbackBss_004BAC30 task_callback_bss_004BAC30;
extern s32 task_callback_bss_004BAC40[];
extern s32 task_callback_bss_004BAC44[];
extern u8 task_callback_bss_004BAC20[0x10];
extern s32 task_callback_bss_004BAC34[];
extern s32 task_callback_bss_004BAC38[];
extern BF task_callback_bss_004BAC4C[];
extern Fn task_callback_bss_004BAC28[];
extern Fn task_callback_bss_004BAC2C[];
extern u8 task_callback_bss_004BAC24[];

void Task_Schedule(void);
s32 Task_Dispatch(T *p);

/* round 2 near-miss: 8 words: li constants scheduled between the two lw of the loop-2 preheader */
static inline u8 *get_Task_Init(u32 i) {
    L *l = &task_callback_bss_004BAC30.a;

    return l->base + l->stride * i;
}

void Task_Init(void) {
    u32 i;
    s32 j;
    u32 n;

    if (!task_callback_bss_004BAC30.a.f.f.b1) {
        for (i = 0; i < task_callback_bss_004BAC30.a.cnt; i++) {
            task_callback_bss_004BAC30.a.cur = i;
            task_callback_bss_004BAC30.a.fn[i](0);
        }
        task_callback_bss_004BAC30.a.cur = -1;
    } else if (task_callback_bss_004BAC30.a.cur != -1) {
        task_callback_bss_004BAC30.a.fn[task_callback_bss_004BAC30.a.cur](0);
    }
    task_callback_bss_004BAC30.a.st = 0;
    n = task_callback_bss_004BAC30.a.n;
    for (j = 0; j < n; j++) {
        u8 c = *get_Task_Init(j);

        if (c == 1) {
            task_callback_bss_004BAC30.a.st = 1;
            break;
        }
        if (c == 3) {
            task_callback_bss_004BAC30.a.st = 3;
        }
        if (c == 6) {
            task_callback_bss_004BAC30.a.st = 6;
        }
        if (c == 2 && task_callback_bss_004BAC30.a.st != 3 &&
                task_callback_bss_004BAC30.a.st != 6) {
            task_callback_bss_004BAC30.a.st = 2;
        }
    }
    if (!(task_callback_bss_004BAC30.a.fl & 1)) {
        Task_Schedule();
    }
}

void Task_SetCallback(s32 *arg0_in, s32 arg1) {
    s32 arg0 = (s32)arg0_in;

    if (arg0 != 0) {
        (*task_callback_bss_004BAC40) = arg0;
        (*task_callback_bss_004BAC44) = arg1;
        (*task_callback_bss_004BAC48) = -1;
    }
}

void Task_Start(void *a0_in, s32 a1, s32 a2, Qword *v_in) {
    s32 a0 = (s32)a0_in;
    Vec *v = (Vec *)v_in;

    if (task_callback_sbss_002023A8 == 0 && a0 != 0 && v != NULL) {
        ((Vec *)task_callback_bss_004BAC20)[0] = *v;
        task_callback_bss_004BAC38[0] = a2;
        task_callback_bss_004BAC34[0] = a1;
        ((s32 *)task_callback_bss_004BAC30.b)[0] = a0;
        task_callback_bss_004BAC4C[0].a = 0;
        task_callback_bss_004BAC4C[0].b = 0;
        task_callback_bss_004BAC4C[0].c = 0;
        Task_RunAll(0);
        task_callback_sbss_002023A8 = 1;
    }
}

static inline s32 cb(Ent *e) {
    Fn f = task_callback_bss_004BAC2C[0];

    return f ? f(e) : 0;
}

static inline void get3(Ent **pe, u32 i) {
    *pe = (Ent *)(((u8 **)task_callback_bss_004BAC30.b)[0] + task_callback_bss_004BAC34[0] * i);
}

static inline Ent *get_Task_SetCallback(u32 i) {
    return (Ent *)(((u8 **)task_callback_bss_004BAC30.b)[0] + task_callback_bss_004BAC34[0] * i);
}

void Task_Schedule(void) {
    u32 i;
    Ent *p;
    u32 k;
    Ent *q;
    Ent *e;
    s32 j;
    s32 foundv;
    s32 minv;
    u32 found;
    u32 mi;

    minv = foundv = 0x10000;
    mi = found = -1;
    {
        for (j = 0; j < ((u32 *)task_callback_bss_004BAC38)[0]; j++) {
            get3(&e, j);
            if (e->a == 1 || e->a == 4) {
                if (found != -1) {
                    return;
                }
                foundv = e->xC;
                found = j;
            } else if (e->b == 2 && e->xC < minv) {
                minv = e->xC;
                mi = j;
            }
        }
    }
    if (mi != -1 && minv < foundv) {
        if (found == -1) {
            e = get_Task_SetCallback(mi);
            e->a = 1;
            Task_Dispatch((void *)e);
        } else {
            e = get_Task_SetCallback(found);
            if (e->b == 2) {
                e->b = 3;
            }
        }
    } else if (found != -1) {
        e = get_Task_SetCallback(found);
        if (cb(e) == 0 && e->b == 2) {
            Task_Dispatch((void *)e);
        }
    }
    for (i = 0; i < ((u32 *)task_callback_bss_004BAC38)[0]; i++) {
        q = get_Task_SetCallback(i);
        if (q->b == 1) {
            if (q->a == 1 || q->a == 4) {
                if (cb(q) == 0) {
                    q->a = 0;
                    q->b = 0;
                    q->x18 = -1;
                    if (task_callback_bss_004BAC28[0]) {
                        task_callback_bss_004BAC28[0](q);
                    }
                }
            } else {
                q->a = 0;
                q->b = 0;
                q->x18 = -1;
                if (task_callback_bss_004BAC28[0]) {
                    task_callback_bss_004BAC28[0](q);
                }
            }
        }
    }
    for (k = 0; k < ((u32 *)task_callback_bss_004BAC38)[0]; k++) {
        p = get_Task_SetCallback(k);
        if (p->b == 3) {
            if (p->a == 1) {
                if (cb(p) == 0) {
                    p->a = 2;
                    p->b = 0;
                }
            } else if (p->a == 4) {
                if (cb(p) == 0) {
                    p->a = 5;
                }
            } else {
                p->b = 0;
            }
        }
    }
    for (k = 0; k < ((u32 *)task_callback_bss_004BAC38)[0]; k++) {
        p = get_Task_SetCallback(k);
        if (p->b == 4) {
            if (p->a == 6) {
                if (task_callback_bss_004BAC28[0]) {
                    task_callback_bss_004BAC28[0](p);
                }
                p->a = 3;
                p->b = 0;
                p->x8 = 0;
            } else {
                p->b = 0;
            }
        }
    }
}

s32 Task_Dispatch(T *p) {
    if (p == NULL) {
        return -1;
    }
    if (p->x14 == 0) {
        return -1;
    }
    if (p->x0 != 1) {
        return -1;
    }
    if (p->x1 != 2) {
        return -1;
    }
    if (((s32(**)(T *, s32))task_callback_bss_004BAC24)[0] != NULL) {
        if (((s32(**)(T *, s32))task_callback_bss_004BAC24)[0](p, 0x20000) != 0) {
            if (p->xE != 0) {
                p->x14 += 0x20000;
                p->x8 -= 0x20000;
            } else {
                p->x14 = p->x10;
                p->x8 -= 0x20000;
                p->x0 = 4;
                p->x1 = 3;
            }
            return 0;
        }
        if (((s32(**)(T *))task_callback_bss_004BAC28)[0] != NULL) {
            if (((s32(**)(T *))task_callback_bss_004BAC28)[0](p) != 0) {
                p->x0 = 3;
            } else {
                p->x0 = 6;
            }
        } else {
            p->x0 = 6;
        }
        p->x1 = 0;
        p->x8 = 0;
        return 1;
    }
    return -1;
}

/* .bss */
u8 task_callback_bss_004BB010[0x40];
u8 task_callback_bss_004BAC80[0x390];
u8 glow_fx_slots_004BAC50[0x30];
U_gTaskCallbackBss_004BAC30 task_callback_bss_004BAC30;
u8 task_callback_bss_004BAC20[0x10];
s32 task_callback_sbss_002023A8;
