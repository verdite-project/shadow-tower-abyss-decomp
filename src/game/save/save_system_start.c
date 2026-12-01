#include "game/data.h"

typedef struct {
    u8 p[0x3C0];
    s32 x3C0;
    s32 x3C4;
    u8 q[0x38];
} S_SaveSys_GetSlotCount;

typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
    s32 pC[3];
    s32 x18;
    s32 x1C;
    s32 x20;
    u8 p24[0x1C];
    u8 x40[0x3C0];
} S_SaveSys_StartRead;

typedef struct {
    int a, b, c;
    char pad[0x400 - 12];
} Rec;

typedef struct {
    s32 a;
    s32 b;
    char pad[0x3F8];
} R;

typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
    s32 pC[3];
    s32 x18;
    s32 x1C;
    u8 pad[0x3A0];
    s32 x3C0;
    u8 q[0x3C];
} S_SaveSys_StartWrite;

typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
    s32 xC;
    s32 x10;
    s32 x14;
    s32 x18;
    s32 x1C;
    u8 pad[0x3A0];
    s32 x3C0;
    u8 pad2[0x3C];
} S_SaveSys_StartLoad;

typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
    s32 pC[3];
    s32 x18;
    s32 x1C;
    u8 pad[0x3E0];
} S_SaveSys_StartFormat;

typedef union {
    S_SaveSys_StartRead a;
    S_SaveSys_StartWrite b;
    S_SaveSys_StartLoad c;
    S_SaveSys_StartFormat d;
} U_gSaveSystemStepBss_004BC380;

extern U_gSaveSystemStepBss_004BC380 save_system_step_bss_004BC380[];
extern s32 save_system_start_sbss_002023DC;
extern Rec save_system_step_bss_004BC394[];
extern R save_system_step_bss_004BC384[];

s32 SaveSys_GetSlotCount(s32 *o) {
    S_SaveSys_GetSlotCount *s;
    s32 i;
    s32 *a;
    s32 k;
    s32 *b;

    k = save_system_step_sbss_002023E4;
    if (save_system_start_sbss_002023B8 == 0) {
        return -1;
    }
    s = &((S_SaveSys_GetSlotCount *)save_system_step_bss_004BC380)[k];
    a = &s->x3C4;
    b = &s->x3C0;
    for (i = 0; i < 12; i++, o++) {
        if ((*a >> i) & 1) {
            *o = 2;
        } else if ((*b >> i) & 1) {
            *o = 1;
        } else {
            *o = 0;
        }
    }
    return 0;
}

static inline s32 st_SaveSys_StartRead(void) {
    if (save_system_step_bss_004BC380[save_system_step_sbss_002023E4].a.x4 == 0) {
        return 1;
    }
    if (save_system_step_bss_004BC380[save_system_step_sbss_002023E4].a.x8 != 0) {
        return 0;
    }
    return 2;
}

s32 SaveSys_StartRead(s32 arg0_in, s32 arg1_in) {
    u8 **arg0 = (u8 **)arg0_in;
    s32 *arg1 = (s32 *)arg1_in;
    s32 a = save_system_start_sbss_002023DC != 2;
    s32 z = st_SaveSys_StartRead() == 0;
    s32 ok;

    ok = save_system_start_sbss_002023B8 && (a || !z);
    if (!ok) {
        return -1;
    }
    save_system_step_sbss_002023D8 = 0;
    save_system_start_sbss_002023DC = 2;
    save_system_step_bss_004BC380[save_system_step_sbss_002023E4].a.x18 = 2;
    save_system_step_bss_004BC380[save_system_step_sbss_002023E4].a.x1C = 2;
    if (arg0 != NULL) {
        *arg0 = save_system_step_bss_004BC380[save_system_step_sbss_002023E4].a.x40;
    }
    if (arg1 != NULL) {
        *arg1 = save_system_step_bss_004BC380[save_system_step_sbss_002023E4].a.x20;
    }
    return 0;
}

/* The first word of 0x400-byte record `index`. */

int SaveSys_GetSlotState(int index) {
    return save_system_step_bss_004BC394[index].a;
}

/* The first word of the current record (index at 0x2023E4). cf. SaveSys_GetSlotState. */

int SaveSys_GetCurSlotState(void) {
    return save_system_step_bss_004BC394[save_system_step_sbss_002023E4].a;
}

/* The current record's second word, and its third through `third`. */

int SaveSys_GetResult(s32 *third) {
    int i = save_system_step_sbss_002023E4;

    if (third) {
        *third = save_system_step_bss_004BC394[i].c;
    }
    return save_system_step_bss_004BC394[i].b;
}

s32 SaveSys_GetCardKind(s32 i) {
    s32 r;

    if (save_system_step_bss_004BC384[i].a == 0) {
        return 1;
    }
    if (save_system_step_bss_004BC384[i].b) {
        r = 0;
    } else {
        r = 2;
    }
    return r;
}

s32 SaveSys_IsCardReady(void) {
    s32 r;

    if (save_system_step_bss_004BC384[save_system_step_sbss_002023E4].a == 0) {
        r = 1;
    } else if (save_system_step_bss_004BC384[save_system_step_sbss_002023E4].b != 0) {
        r = 0;
    } else {
        r = 2;
    }
    return r;
}

static inline s32 st_SaveSys_StartWrite(void) {
    if (save_system_step_bss_004BC380[save_system_step_sbss_002023E4].b.x4 == 0) {
        return 1;
    }
    if (save_system_step_bss_004BC380[save_system_step_sbss_002023E4].b.x8 != 0) {
        return 0;
    }
    return 2;
}

s32 SaveSys_StartWrite(s32 arg0, void *arg1_in, s32 arg2) {
    s32 arg1 = (s32)arg1_in;
    s32 a;
    s32 z;
    s32 ok;

    if (arg0 < -1 || arg0 > 7) {
        return -3;
    }
    a = save_system_start_sbss_002023DC != 2;
    z = st_SaveSys_StartWrite() == 0;
    ok = save_system_start_sbss_002023B8 && (a || !z);
    if (!ok) {
        return -1;
    }
    if (!((save_system_step_bss_004BC380[save_system_step_sbss_002023E4].b.x3C0 >> (arg0 + 4)) &
                1)) {
        return -2;
    }
    save_system_start_sbss_002023D0 = arg1;
    save_system_step_sbss_002023D4 = arg0;
    save_system_start_sbss_002023CC = arg2;
    save_system_step_sbss_002023D8 = 0;
    save_system_start_sbss_002023DC = 6;
    save_system_step_bss_004BC380[save_system_step_sbss_002023E4].b.x18 = 6;
    save_system_step_bss_004BC380[save_system_step_sbss_002023E4].b.x1C = 2;
    return 0;
}

static inline s32 st_SaveSys_StartLoad(void) {
    if (save_system_step_bss_004BC380[save_system_step_sbss_002023E4].c.x4 == 0) {
        return 1;
    }
    if (save_system_step_bss_004BC380[save_system_step_sbss_002023E4].c.x8 != 0) {
        return 0;
    }
    return 2;
}

s32 SaveSys_StartLoad(s32 a0, void *a1_in, s32 a2) {
    s32 a1 = (s32)a1_in;
    s32 a;
    s32 z;
    s32 ok;
    s32 n;
    s32 lim;

    if (a0 < -1 || a0 > 7) {
        return -3;
    }
    a = save_system_start_sbss_002023DC != 2;
    z = st_SaveSys_StartLoad() == 0;
    ok = save_system_start_sbss_002023B8 && (a || !z);
    if (!ok) {
        return -1;
    }
    if (!((save_system_step_bss_004BC380[save_system_step_sbss_002023E4].c.x3C0 >> (a0 + 4)) & 1)) {
        lim = save_system_step_bss_004BC380[save_system_step_sbss_002023E4].c.x14;
        n = a2 + 0x800;
        if (save_system_step_bss_004BC380[save_system_step_sbss_002023E4].c.xC == 0) {
            n += 0x15E70;
        }
        if (n >= lim << 10) {
            return -2;
        }
    }
    save_system_start_sbss_002023D0 = a1;
    save_system_step_sbss_002023D4 = a0;
    save_system_start_sbss_002023CC = a2;
    save_system_step_sbss_002023D8 = 0;
    save_system_start_sbss_002023DC = 5;
    save_system_step_bss_004BC380[save_system_step_sbss_002023E4].c.x18 = 5;
    save_system_step_bss_004BC380[save_system_step_sbss_002023E4].c.x1C = 2;
    return 0;
}

static inline s32 st_SaveSys_StartFormat(void) {
    if (save_system_step_bss_004BC380[save_system_step_sbss_002023E4].d.x4 == 0) {
        return 1;
    }
    if (save_system_step_bss_004BC380[save_system_step_sbss_002023E4].d.x8 != 0) {
        return 0;
    }
    return 2;
}

s32 SaveSys_StartFormat(s32 unused0) {
    s32 a = save_system_start_sbss_002023DC != 2;
    s32 z = st_SaveSys_StartFormat() == 0;
    s32 ok;

    ok = save_system_start_sbss_002023B8 && (a || !z);
    if (!ok) {
        return -1;
    }
    save_system_step_sbss_002023D8 = 0;
    save_system_start_sbss_002023DC = 3;
    save_system_step_bss_004BC380[save_system_step_sbss_002023E4].d.x18 = 3;
    save_system_step_bss_004BC380[save_system_step_sbss_002023E4].d.x1C = 2;
    return 0;
}
