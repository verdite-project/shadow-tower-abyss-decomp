#include "game/data.h"
#include "game/ee.h"
#include "sdk/string.h"
#include "sdk/stdio.h"
#include "sdk/libmc.h"
#include "game/save.h"

typedef struct {
    u8 p0[0x10];
    s32 x10;
    u8 p14[0xC];
    u8 name[0x20];
} E;

typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
    s32 xC;
    s32 x10;
    s32 x14;
    s32 x18;
    s32 x1C;
    s32 x20;
    u8 pad24[0x1C];
    s8 x40[0x380];
    s32 x3C0;
    s32 x3C4;
    u8 q[0x38];
} S_SaveSys_StepScan;

typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
    s32 xC;
    s32 x10;
    s32 x14;
    s32 x18;
    s32 x1C;
    s32 x20;
    u8 pad[0x39C];
    s32 x3C0;
    s32 x3C4;
    u8 q[0x38];
} S_SaveSys_StepCheckSpace;

typedef struct {
    s32 x0[8];
    s32 n;
    u8 p24[0x1C];
    E e[14];
    u8 pad[0x40];
} S_SaveSys_ClassifyEntry;

typedef union {
    s32 raw[0x200];
    s32 a[1];
    S_SaveSys_StepScan b[1];
    S_SaveSys_StepCheckSpace c[1];
    S_SaveSys_ClassifyEntry d[1];
} U_gSaveSystemStepBss_004BC380;

extern U_gSaveSystemStepBss_004BC380 save_system_step_bss_004BC380;
extern s32 save_system_step_bss_004BC384[];
extern s32 save_system_step_bss_004BC388[];
extern s32 save_system_step_bss_004BC38C[];
extern s32 save_system_step_bss_004BC394[];
extern s32 save_system_step_bss_004BC39C[];

/* .bss, from the top down (CodeWarrior writes it in reverse) */
/* .rodata */
/* .bss */
u8 save_system_step_bss_004BCF40[0x3d0];
u8 save_system_step_bss_004BCBC0[0x380];
char D_004BCB80[0x40];
/* .bss */
U_gSaveSystemStepBss_004BC380 save_system_step_bss_004BC380;
u8 save_system_step_bss_004BC360[0x20];
s32 save_system_step_sbss_002023D8;
s32 save_system_step_sbss_002023D4;
s32 save_system_start_sbss_002023D0;
s32 save_system_start_sbss_002023CC;
s32 save_system_step_sbss_002023C8;
s32 save_system_step_sbss_002023C4;
s32 save_system_step_sbss_002023C0;
s32 save_system_step_sbss_002023BC;
s32 save_system_start_sbss_002023B8;
s32 save_system_step_sbss_002023B4;

extern s32 D_004BC740[];
extern s32 D_004BC3A0[];
extern s32 save_system_step_bss_004BC390[];
extern s32 D_004BC744[];

void SaveSys_ClassifyEntry(s32 idx, s32 *pa, s32 *pb);

#define FAIL()                                                                  \
    {                                                                           \
        save_system_step_sbss_002023D8 = -1;                                    \
        save_system_step_bss_004BC39C[save_system_step_sbss_002023E4 << 8] = 1; \
    }

static inline s32 chk(s32 r) {
    s32 s = save_system_step_sbss_002023D8;

    if (r != 0) {
        if (!(++save_system_step_sbss_002023B4 < 5)) {
            return 2;
        }
        return 1;
    }
    save_system_step_sbss_002023D8 = s + 1;
    save_system_step_sbss_002023B4 = 0;
    return 0;
}

static inline void clean(void) {
    s32 len;
    s32 d;
    s32 i;
    s32 n;
    E *e;

    d = save_system_step_sbss_002023D4;
    e = (E *)((u8 *)&save_system_step_bss_004BC380.a[save_system_step_sbss_002023E4 << 8] + 0x40);
    n = D_004BC3A0[save_system_step_sbss_002023E4 << 8];
    for (i = 2; i < n; i++) {
        s32 c;

        len = strlen("GAMEDATA");
        if (strncmp(e[i].name, "GAMEDATA", len) == 0) {
            c = e[i].name[len] - '0';
            if (c == d) {
                e[i].x10 = 0;
            }
        }
    }
    SaveSys_ClassifyEntry(save_system_step_sbss_002023E4,
            (s32 *)((u8 *)&save_system_step_bss_004BC380.a[save_system_step_sbss_002023E4 << 8] +
                    0x3C0),
            (s32 *)((u8 *)&save_system_step_bss_004BC380.a[save_system_step_sbss_002023E4 << 8] +
                    0x3C4));
}

void SaveSys_StepSave(s32 arg0) {
    s32 r;
    s32 e;
    s32 r2;
    s32 f, f4;

    switch (save_system_step_sbss_002023D8) {
    case 0:
        Mc_StartFormat(save_system_step_sbss_002023E4, save_system_step_sbss_002023E0);
        save_system_step_sbss_002023D8++;
        break;
    case 1:
        r = Mc_GetCardStatus(save_system_step_sbss_002023E4, 0);
        if (r < 0) {
            save_system_step_bss_004BC384[save_system_step_sbss_002023E4 << 8] = 0;
            save_system_step_bss_004BC388[save_system_step_sbss_002023E4 << 8] = 0;
        } else if (r == 2) {
            save_system_step_bss_004BC384[save_system_step_sbss_002023E4 << 8] = 1;
            save_system_step_bss_004BC388[save_system_step_sbss_002023E4 << 8] = 0;
        }
        if (r == 0) {
            save_system_step_bss_004BC384[save_system_step_sbss_002023E4 << 8] = 1;
            r2 = Mc_GetState();
            save_system_step_bss_004BC388[save_system_step_sbss_002023E4 << 8] = 1;
            switch (r2) {
            case 3:
                save_system_step_bss_004BC388[save_system_step_sbss_002023E4 << 8] = 0;
                break;
            }
        } else {
            save_system_step_bss_004BC384[save_system_step_sbss_002023E4 << 8] = 0;
            save_system_step_bss_004BC388[save_system_step_sbss_002023E4 << 8] = 0;
        }
        e = *(volatile s32 *)&save_system_step_sbss_002023E4 << 8;
        save_system_step_bss_004BC394[e] =
                Mc_GetFreeClusters(save_system_step_sbss_002023E4, save_system_step_sbss_002023E0);
        save_system_step_bss_004BC380.a[e] = 1;
        if (save_system_step_bss_004BC388[e] == 0) {
            save_system_step_sbss_002023D8 = -1;
            save_system_step_bss_004BC39C[e] = 1;
            return;
        }
        save_system_step_sbss_002023D8++;
        break;
    case 2:
        if (chk(Mc_StartRead(save_system_step_sbss_002023E4, save_system_step_sbss_002023E0,
                    "BISLPS-25217", 0, 0xE, save_system_step_bss_004BCBC0)) == 2) {
            FAIL();
            return;
        }
        break;
    case 3:
        r = Mc_GetResult() > 0;
        save_system_step_bss_004BC38C[save_system_step_sbss_002023E4 << 8] = r;
        if (r) {
            sprintf(D_004BCB80, "/%s/*", "BISLPS-25217");
            save_system_step_sbss_002023D8 = 8;
        } else {
            sprintf(D_004BCB80, "%s", "BISLPS-25217");
            Mc_StartChdir(
                    save_system_step_sbss_002023E4, save_system_step_sbss_002023E0, D_004BCB80);
            save_system_step_sbss_002023D8++;
        }
        break;
    case 4:
        if (Mc_GetState() == 0x64) {
            FAIL();
            return;
        }
        if (arg0 != 0) {
            FAIL();
            return;
        }
        save_system_step_bss_004BC38C[save_system_step_sbss_002023E4 << 8] = 1;
        sprintf(D_004BCB80, "/%s/*", "BISLPS-25217");
        save_system_step_sbss_002023D8++;
        break;
    case 5:
        if (chk(Mc_StartRead(save_system_step_sbss_002023E4, save_system_step_sbss_002023E0,
                    D_004BCB80, 0, 0xE,
                    (u8 *)&save_system_step_bss_004BC380.a[save_system_step_sbss_002023E4 << 8] +
                            0x40)) == 2) {
            FAIL();
            return;
        }
        break;
    case 6:
        if (Mc_GetState() == 0x64) {
            FAIL();
            return;
        }
        if (arg0 != 0) {
            FAIL();
            return;
        }
        e = save_system_step_sbss_002023E4;
        D_004BC3A0[e << 8] = Mc_GetResult();
        SaveSys_ClassifyEntry(e, &save_system_step_sbss_002023C0,
                (s32 *)((u8 *)&save_system_step_bss_004BC380.a[e << 8] + 0x3C4));
        D_004BC740[save_system_step_sbss_002023E4 << 8] = save_system_step_sbss_002023C0;
        save_system_step_sbss_002023D8++;
    case 7:
        f4 = save_system_step_sbss_002023C0 & 4;
        if (!(save_system_step_sbss_002023C0 & 1)) {
            sprintf(D_004BCB80, "/%s/%s", "BISLPS-25217", "BISLPS-25217");
            Mc_StartWriteChecked(save_system_step_sbss_002023E4, save_system_step_sbss_002023E0,
                    D_004BCB80, 0, 0);
            while (0 < (r = Mc_Update())) {
            }
            if (r < 0) {
                FAIL();
                return;
            }
            save_system_step_sbss_002023C0 |= 1;
            return;
        }
        if (!f4) {
            sprintf(D_004BCB80, "/%s/%s", "BISLPS-25217", "sta_abyss.ico");
            Mc_StartWrite(save_system_step_sbss_002023E4, save_system_step_sbss_002023E0,
                    D_004BCB80, (void *)save_system_step_sbss_002023C8,
                    save_system_step_sbss_002023C4);
            while (0 < (r = Mc_Update())) {
            }
            if (r < 0) {
                FAIL();
                return;
            }
            save_system_step_sbss_002023C0 |= 4;
            return;
        }
        save_system_step_sbss_002023D8++;
        break;
    case 8:
        if (save_system_step_sbss_002023D4 < 0) {
            sprintf(D_004BCB80, "/%s/%s", "BISLPS-25217", "SYSTEMDATA",
                    save_system_step_sbss_002023D4);
        } else {
            sprintf(D_004BCB80, "/%s/%s%d", "BISLPS-25217", "GAMEDATA",
                    save_system_step_sbss_002023D4);
        }
        save_system_step_sbss_002023D8++;
    case 9:
        if (chk(Mc_StartWriteChecked(save_system_step_sbss_002023E4, save_system_step_sbss_002023E0,
                    D_004BCB80, save_system_start_sbss_002023D0,
                    save_system_start_sbss_002023CC)) == 2) {
            FAIL();
            return;
        }
        break;
    case 10:
        r = Mc_GetState();
        if (r != 0x3E) {
            FAIL();
        }
        if (r == 0x64) {
            clean();
            FAIL();
            return;
        }
        if (arg0 != 0) {
            clean();
            FAIL();
            return;
        }
        sprintf(D_004BCB80, "/%s/*", "BISLPS-25217");
        save_system_step_sbss_002023D8++;
        break;
    case 11:
        if (chk(Mc_StartRead(save_system_step_sbss_002023E4, save_system_step_sbss_002023E0,
                    D_004BCB80, 0, 0xE,
                    (u8 *)&save_system_step_bss_004BC380.a[save_system_step_sbss_002023E4 << 8] +
                            0x40)) == 2) {
            FAIL();
            return;
        }
        break;
    case 12:
        if (!(save_system_step_sbss_002023C0 & 2)) {
            sprintf(D_004BCB80, "/%s/icon.sys", "BISLPS-25217");
            Mc_StartWrite(save_system_step_sbss_002023E4, save_system_step_sbss_002023E0,
                    D_004BCB80, save_system_step_bss_004BCF40, 0x3C4);
            while (0 < (r = Mc_Update())) {
            }
            if (r < 0) {
                FAIL();
                return;
            }
            save_system_step_sbss_002023C0 |= 2;
            return;
        }
        save_system_step_sbss_002023D8++;
        break;
    case 13:
        f = Mc_GetState();
        e = save_system_step_sbss_002023E4;
        save_system_step_bss_004BC394[e << 8] =
                Mc_GetFreeClusters(e, save_system_step_sbss_002023E0);
        D_004BC3A0[e << 8] = Mc_GetResult();
        SaveSys_ClassifyEntry(e, (s32 *)((u8 *)&save_system_step_bss_004BC380.a[e << 8] + 0x3C0),
                (s32 *)((u8 *)&save_system_step_bss_004BC380.a[e << 8] + 0x3C4));
        if (f == 0x64) {
            clean();
            FAIL();
            return;
        }
        if (arg0 != 0) {
            clean();
            FAIL();
            return;
        }
        save_system_step_bss_004BC39C[save_system_step_sbss_002023E4 << 8] = 0;
        save_system_step_sbss_002023D8 = -1;
        break;
    }
}

static inline s32 retry(s32 r) {
    s32 s = save_system_step_sbss_002023D8;

    if (r != 0) {
        if (++save_system_step_sbss_002023B4 >= 5) {
            return 2;
        }
        return 1;
    }
    save_system_step_sbss_002023D8 = s + 1;
    save_system_step_sbss_002023B4 = 0;
    return 0;
}

void SaveSys_StepLoad(s32 arg0) {
    s32 r;
    s32 t;
    s32 i;

    switch (save_system_step_sbss_002023D8) {
    case 0:
        Mc_StartFormat(save_system_step_sbss_002023E4, save_system_step_sbss_002023E0);
        save_system_step_sbss_002023D8++;
        break;
    case 1:
        r = Mc_GetCardStatus(save_system_step_sbss_002023E4, 0);
        if (r < 0) {
            t = save_system_step_sbss_002023E4 << 8;
            save_system_step_bss_004BC384[t] = 0;
            save_system_step_bss_004BC388[t] = 0;
        } else if (r == 2) {
            t = save_system_step_sbss_002023E4 << 8;
            save_system_step_bss_004BC384[t] = 1;
            save_system_step_bss_004BC388[t] = 0;
        }
        if (r == 0) {
            t = save_system_step_sbss_002023E4 << 8;
            save_system_step_bss_004BC384[t] = 1;
            save_system_step_bss_004BC388[t] = 1;
        } else {
            t = save_system_step_sbss_002023E4 << 8;
            save_system_step_bss_004BC384[t] = 0;
            save_system_step_bss_004BC388[t] = 0;
        }
        save_system_step_bss_004BC394[t] =
                Mc_GetFreeClusters(save_system_step_sbss_002023E4, save_system_step_sbss_002023E0);
        save_system_step_bss_004BC380.a[t] = 1;
        if (*(s32 *)((s32)save_system_step_bss_004BC388 + t * 4) == 0) {
            save_system_step_sbss_002023D8 = -1;
            save_system_step_bss_004BC39C[t] = 1;
        } else {
            save_system_step_sbss_002023D8++;
        }
        break;
    case 2:
        if (retry(Mc_StartRead(save_system_step_sbss_002023E4, save_system_step_sbss_002023E0,
                    "BISLPS-25217", 0, 0xE, save_system_step_bss_004BCBC0)) == 2) {
            save_system_step_sbss_002023D8 = -1;
            save_system_step_bss_004BC39C[save_system_step_sbss_002023E4 << 8] = 1;
        }
        break;
    case 3:
        r = Mc_GetResult() > 0;
        save_system_step_bss_004BC38C[save_system_step_sbss_002023E4 << 8] = r;
        sprintf(D_004BCB80, "/%s/*", "BISLPS-25217", r);
        save_system_step_sbss_002023D8++;
        break;
    case 4:
        if (retry(Mc_StartRead(save_system_step_sbss_002023E4, save_system_step_sbss_002023E0,
                    D_004BCB80, 0, 0xE,
                    (s32 *)((s32)&save_system_step_bss_004BC380
                                    .a[save_system_step_sbss_002023E4 << 8] +
                            0x40))) == 2) {
            save_system_step_sbss_002023D8 = -1;
            save_system_step_bss_004BC39C[save_system_step_sbss_002023E4 << 8] = 1;
        }
        break;
    case 5:
        Mc_GetState();
        i = save_system_step_sbss_002023E4;
        t = i << 8;
        D_004BC3A0[t] = Mc_GetResult();
        SaveSys_ClassifyEntry(i, &save_system_step_sbss_002023BC,
                (s32 *)((s32)&save_system_step_bss_004BC380.a[t] + 0x3C4));
        t = save_system_step_sbss_002023E4 << 8;
        D_004BC740[t] = save_system_step_sbss_002023BC;
        if ((save_system_step_sbss_002023D4 < 0
                            ? (save_system_step_sbss_002023BC & 8) != 0
                            : (save_system_step_sbss_002023BC &
                                      (1 << (save_system_step_sbss_002023D4 + 4))) != 0) == 0) {
            save_system_step_sbss_002023D8 = -1;
            save_system_step_bss_004BC39C[t] = 1;
            break;
        }
        if (save_system_step_sbss_002023D4 < 0) {
            sprintf(D_004BCB80, "/%s/%s", "BISLPS-25217", "SYSTEMDATA",
                    save_system_step_sbss_002023D4);
        } else {
            sprintf(D_004BCB80, "/%s/%s%d", "BISLPS-25217", "GAMEDATA",
                    save_system_step_sbss_002023D4);
        }
        save_system_step_sbss_002023D8++;
        break;
    case 6:
        r = *(volatile s32 *)&save_system_start_sbss_002023CC;
        if (retry(Mc_StartReadChecked(save_system_step_sbss_002023E4,
                    save_system_step_sbss_002023E0, (s32)D_004BCB80,
                    save_system_start_sbss_002023D0, r)) == 2) {
            save_system_step_sbss_002023D8 = -1;
            save_system_step_bss_004BC39C[save_system_step_sbss_002023E4 << 8] = 1;
        }
        break;
    case 7:
        r = Mc_GetState();
        if (r == 0x64) {
            save_system_step_sbss_002023D8 = -1;
            save_system_step_bss_004BC39C[save_system_step_sbss_002023E4 << 8] = 1;
        } else if (r == 1) {
            t = save_system_step_sbss_002023E4 << 8;
            save_system_step_bss_004BC384[t] = 0;
            save_system_step_sbss_002023D8 = -1;
            save_system_step_bss_004BC39C[t] = 1;
        } else if (arg0 != 0) {
            save_system_step_sbss_002023D8 = -1;
            save_system_step_bss_004BC39C[save_system_step_sbss_002023E4 << 8] = 1;
        } else {
            save_system_step_bss_004BC39C[save_system_step_sbss_002023E4 << 8] = 0;
            save_system_step_sbss_002023D8 = -1;
        }
        break;
    }
}

void SaveSys_StepScan(s32 unused0) {
    s32 r;
    s32 c;

    switch (save_system_step_sbss_002023D8) {
    case 0:
        Mc_StartFormat(save_system_step_sbss_002023E4, save_system_step_sbss_002023E0);
        save_system_step_sbss_002023D8++;
        break;
    case 1:
        r = Mc_GetState();
        save_system_step_bss_004BC380.b[save_system_step_sbss_002023E4].x4 = 1;
        save_system_step_bss_004BC380.b[save_system_step_sbss_002023E4].x8 = 1;
        switch (r) {
        case 3:
            save_system_step_bss_004BC380.b[save_system_step_sbss_002023E4].x8 = 0;
        }
        r = Mc_GetCardStatus(save_system_step_sbss_002023E4, 0);
        if (r < 0) {
            save_system_step_bss_004BC380.b[save_system_step_sbss_002023E4].x4 = 0;
            save_system_step_bss_004BC380.b[save_system_step_sbss_002023E4].x8 = 0;
        } else if (r == 2) {
            save_system_step_bss_004BC380.b[save_system_step_sbss_002023E4].x4 = 1;
            save_system_step_bss_004BC380.b[save_system_step_sbss_002023E4].x8 = 0;
        }
        save_system_step_bss_004BC380.b[save_system_step_sbss_002023E4].x14 =
                Mc_GetFreeClusters(save_system_step_sbss_002023E4, save_system_step_sbss_002023E0);
        save_system_step_bss_004BC380.b[save_system_step_sbss_002023E4].x0 = 1;
        if (save_system_step_bss_004BC380.b[save_system_step_sbss_002023E4].x8 == 0) {
            save_system_step_sbss_002023D8 = -1;
            save_system_step_bss_004BC380.b[save_system_step_sbss_002023E4].x1C = 1;
            break;
        }
        Mc_StartRead(save_system_step_sbss_002023E4, save_system_step_sbss_002023E0, "BISLPS-25217",
                0, 0xE, save_system_step_bss_004BCBC0);
        save_system_step_sbss_002023D8++;
        break;
    case 2:
        if (Mc_GetState() == 0x64) {
            save_system_step_sbss_002023D8 = -1;
            save_system_step_bss_004BC380.b[save_system_step_sbss_002023E4].x1C = 1;
            break;
        }
        c = Mc_GetResult() > 0;
        save_system_step_bss_004BC380.b[save_system_step_sbss_002023E4].xC = c;
        if (c == 0) {
            save_system_step_sbss_002023D8 = -1;
            save_system_step_bss_004BC380.b[save_system_step_sbss_002023E4].x10 = 1;
            save_system_step_bss_004BC380.b[save_system_step_sbss_002023E4].x1C = 0;
            break;
        }
        sprintf(D_004BCB80, "/%s/*", "BISLPS-25217");
        Mc_StartRead(save_system_step_sbss_002023E4, save_system_step_sbss_002023E0, D_004BCB80, 0,
                0xE, save_system_step_bss_004BC380.b[save_system_step_sbss_002023E4].x40);
        save_system_step_sbss_002023D8++;
        break;
    case 3:
        if (Mc_GetState() == 0x64) {
            save_system_step_sbss_002023D8 = -1;
            save_system_step_bss_004BC380.b[save_system_step_sbss_002023E4].x1C = 1;
            break;
        }
        r = Mc_GetResult();
        save_system_step_bss_004BC380.b[save_system_step_sbss_002023E4].x20 = r;
        save_system_step_bss_004BC380.b[save_system_step_sbss_002023E4].x10 = 1;
        SaveSys_ClassifyEntry(save_system_step_sbss_002023E4,
                &save_system_step_bss_004BC380.b[save_system_step_sbss_002023E4].x3C0,
                &save_system_step_bss_004BC380.b[save_system_step_sbss_002023E4].x3C4);
        save_system_step_bss_004BC380.b[save_system_step_sbss_002023E4].x1C = 0;
        save_system_step_sbss_002023D8 = -1;
        break;
    }
}

void SaveSys_StepCheckSpace(s32 unused0) {
    s32 r;

    switch (save_system_step_sbss_002023D8) {
    case 0:
        Mc_StartFormat(save_system_step_sbss_002023E8, save_system_step_sbss_002023E0);
        save_system_step_sbss_002023D8++;
        break;
    case 1:
        r = Mc_GetState();
        if (r == 1) {
            save_system_step_bss_004BC380.c[save_system_step_sbss_002023E8].x4 = 0;
            save_system_step_bss_004BC380.c[save_system_step_sbss_002023E8].x8 = 0;
            save_system_step_bss_004BC380.c[save_system_step_sbss_002023E8].x10 = 0;
            save_system_step_bss_004BC380.c[save_system_step_sbss_002023E8].x20 = 0;
            save_system_step_bss_004BC380.c[save_system_step_sbss_002023E8].x3C0 = 0;
            save_system_step_bss_004BC380.c[save_system_step_sbss_002023E8].x3C4 = 0;
        } else if (r == 3 || r == 4 || r == 0x15) {
            save_system_step_bss_004BC380.c[save_system_step_sbss_002023E8].x4 = 1;
            save_system_step_bss_004BC380.c[save_system_step_sbss_002023E8].x8 = 0;
            save_system_step_bss_004BC380.c[save_system_step_sbss_002023E8].x10 = 0;
            save_system_step_bss_004BC380.c[save_system_step_sbss_002023E8].x20 = 0;
            save_system_step_bss_004BC380.c[save_system_step_sbss_002023E8].x3C0 = 0;
            save_system_step_bss_004BC380.c[save_system_step_sbss_002023E8].x3C4 = 0;
        } else {
            save_system_step_bss_004BC380.c[save_system_step_sbss_002023E8].x4 = 1;
            save_system_step_bss_004BC380.c[save_system_step_sbss_002023E8].x8 = 1;
        }
        save_system_step_bss_004BC380.c[save_system_step_sbss_002023E8].x14 =
                Mc_GetFreeClusters(save_system_step_sbss_002023E8, save_system_step_sbss_002023E0);
        save_system_step_bss_004BC380.c[save_system_step_sbss_002023E8].x0 = 1;
        save_system_step_sbss_002023D8 = -1;
        save_system_step_sbss_002023E8 = !(save_system_step_sbss_002023E8 != 0);
        break;
    }
}

void SaveSys_StepUnformat(s32 unused0) {
    s32 sp1C;
    s32 temp_11;
    s32 temp_12;

    switch (save_system_step_sbss_002023D8) { /* irregular */
    case 0:
        Mc_StartFormat(save_system_step_sbss_002023E4, save_system_step_sbss_002023E0);
        save_system_step_sbss_002023D8 += 1;
        break;
    case 1:
        sp1C = Mc_GetCardStatus(save_system_step_sbss_002023E4, 0);
        if (sp1C < 0) {
            temp_11 = save_system_step_sbss_002023E4 << 8;
            save_system_step_bss_004BC384[temp_11] = 0;
            save_system_step_bss_004BC388[temp_11] = 0;
            save_system_step_bss_004BC380.a[temp_11] = 0;
            save_system_step_bss_004BC390[temp_11] = 0;
            save_system_step_bss_004BC394[temp_11] = -1;
            save_system_step_bss_004BC39C[temp_11] = 1;
            save_system_step_sbss_002023D8 = -1;
            break;
        }
        sceMcUnformat(save_system_step_sbss_002023E4, save_system_step_sbss_002023E0);
        sceMcSync(0, 0, &sp1C);
        save_system_step_sbss_002023D8 += 1;
        break;
    case 2:
        temp_12 = save_system_step_sbss_002023E4 << 8;
        save_system_step_bss_004BC384[temp_12] = 1;
        save_system_step_bss_004BC388[temp_12] = 0;
        save_system_step_bss_004BC390[temp_12] = 0;
        D_004BC3A0[temp_12] = 0;
        D_004BC740[temp_12] = 0;
        D_004BC744[temp_12] = 0;
        save_system_step_bss_004BC39C[temp_12] = 0;
        save_system_step_sbss_002023D8 = -1;
        break;
    }
}

void SaveSys_StepCheckCard(s32 unused0) {
    s32 r;
    s32 t;

    switch (save_system_step_sbss_002023D8) {
    case 0:
        Mc_StartFormat(save_system_step_sbss_002023E4, save_system_step_sbss_002023E0);
        save_system_step_sbss_002023D8 += 1;
        break;
    case 1:
        switch (Mc_GetState()) {
        case 3:
            if (++save_system_step_sbss_002023B4 >= 5) {
                save_system_step_sbss_002023B4 = 0;
                save_system_step_sbss_002023D8 += 1;
            }
            break;
        default:
            t = save_system_step_sbss_002023E4 << 8;
            save_system_step_bss_004BC384[t] = 0;
            save_system_step_bss_004BC388[t] = 0;
            save_system_step_bss_004BC380.a[t] = 0;
            save_system_step_bss_004BC390[t] = 0;
            save_system_step_bss_004BC394[t] = -1;
            save_system_step_bss_004BC39C[t] = 1;
            save_system_step_sbss_002023D8 = -1;
            break;
        }
        break;
    case 2:
        if (Mc_GetCardStatus(save_system_step_sbss_002023E4, 0) < 0) {
            t = save_system_step_sbss_002023E4 << 8;
            save_system_step_bss_004BC384[t] = 0;
            save_system_step_bss_004BC388[t] = 0;
            save_system_step_bss_004BC380.a[t] = 0;
            save_system_step_bss_004BC390[t] = 0;
            save_system_step_bss_004BC394[t] = -1;
            save_system_step_bss_004BC39C[t] = 1;
            save_system_step_sbss_002023D8 = -1;
            break;
        }
        Mc_StartCheck(save_system_step_sbss_002023E4, save_system_step_sbss_002023E0);
        save_system_step_sbss_002023D8 += 1;
        break;
    case 3:
        r = Mc_GetState();
        if (r == 0x32) {
            t = save_system_step_sbss_002023E4 << 8;
            save_system_step_bss_004BC388[t] = 0;
            save_system_step_sbss_002023D8 = -1;
            save_system_step_bss_004BC39C[t] = 1;
        } else if (r != 0x33) {
            t = save_system_step_sbss_002023E4 << 8;
            save_system_step_bss_004BC380.a[t] = 1;
            save_system_step_bss_004BC384[t] = 1;
            save_system_step_bss_004BC388[t] = 1;
            save_system_step_bss_004BC38C[t] = 0;
            save_system_step_bss_004BC390[t] = 1;
            save_system_step_bss_004BC39C[t] = 0;
            D_004BC3A0[t] = 0;
            D_004BC740[t] = 0;
            D_004BC744[t] = 0;
            save_system_step_sbss_002023D8 = -1;
        }
        break;
    }
}

s32 SaveSys_GetPort(void) {
    return save_system_step_sbss_002023E4;
}

s32 SaveSys_SetPort(s32 a) {
    volatile s32 t;

    if (a < 0 || a > 1) {
        return 0;
    }
    t = save_system_step_bss_004BC39C[save_system_step_sbss_002023E4 * 256];
    if (t == 2) {
        return 0;
    }
    save_system_step_sbss_002023E4 = a;
    return 1;
}

void SaveSys_ClassifyEntry(s32 idx, s32 *pa, s32 *pb) {
    s32 n;
    s32 i;
    s32 a;
    s32 b;
    s32 len;
    s32 z;
    s32 c;

    i = 2;
    a = 0;
    n = save_system_step_bss_004BC380.d[idx].n;
    b = 0;
    for (; i < n; i++) {
        z = save_system_step_bss_004BC380.d[idx].e[i].x10 == 0;
        if (strcmp((char *)save_system_step_bss_004BC380.d[idx].e[i].name, "BISLPS-25217") == 0) {
            a |= 1;
        }
        if (strcmp((char *)save_system_step_bss_004BC380.d[idx].e[i].name, "icon.sys") == 0) {
            if (z) {
                b |= 2;
            } else {
                a |= 2;
            }
        }
        if (strcmp((char *)save_system_step_bss_004BC380.d[idx].e[i].name, "sta_abyss.ico") == 0) {
            if (z) {
                b |= 4;
            } else {
                a |= 4;
            }
        }
        if (strcmp((char *)save_system_step_bss_004BC380.d[idx].e[i].name, "SYSTEMDATA") == 0) {
            if (z) {
                b |= 8;
            } else {
                a |= 8;
            }
        }
        len = strlen("GAMEDATA");
        if (strncmp((char *)save_system_step_bss_004BC380.d[idx].e[i].name, "GAMEDATA", len) == 0) {
            c = save_system_step_bss_004BC380.d[idx].e[i].name[len] - '0';
            if (z) {
                b |= 1 << (c + 4);
            } else {
                a |= 1 << (c + 4);
            }
        }
    }
    if (pa != NULL) {
        *pa = a;
    }
    if (pb != NULL) {
        *pb = b;
    }
}
