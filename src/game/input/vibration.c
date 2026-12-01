#include "game/math.h"
#include "game/ee.h"
#include "sdk/string.h"
#include "sdk/math.h"

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
    f32 f10;
    f32 f14;
    u8 f18;
    u8 f19;
    u8 pad[6];
} Ent;

extern s32 vibration_bss_003172E0[0x80];
extern Flags8 vibration_bss_003174E0[0x10 / sizeof(Flags8)];

void Vibe_StartA(f32 fparg0, f32 fparg1, f32 fparg2, f32 fparg3, f32 fparg4) {
    u8 *var_4_2;
    s32 var_5;
    s32 *var_4;

    var_5 = 0;
    var_4 = (s32 *)(vibration_bss_003172E0);
loop_1:
    if (M2C_FIELD(var_4, u8 *, 0x19) == 0) {
        var_4_2 = (u8 *)((s32 *)((u8 *)vibration_bss_003172E0 + (var_5 << 5)));
    } else {
        var_5 += 1;
        var_4 = (s32 *)((u8 *)var_4 + 0x20);
        if (var_5 >= 0x10) {
            var_4_2 = (u8 *)(NULL);
        } else {
            goto loop_1;
        }
    }
    if (var_4_2 != NULL) {
        M2C_FIELD(var_4_2, f32 *, 0) = fparg0;
        M2C_FIELD(var_4_2, f32 *, 4) = fparg1;
        M2C_FIELD(var_4_2, f32 *, 8) = fparg2;
        M2C_FIELD(var_4_2, f32 *, 0xC) = fparg3;
        M2C_FIELD(var_4_2, f32 *, 0x10) = (f32)(16.0f * fparg4);
        M2C_FIELD(var_4_2, s32 *, 0x14) = 0;
        M2C_FIELD(var_4_2, s8 *, 0x18) = 1;
        M2C_FIELD(var_4_2, s8 *, 0x19) = 1;
    }
}

void Vibe_StartB(f32 fparg0, f32 fparg1, f32 fparg2, f32 fparg3, f32 fparg4) {
    u8 *var_4_2;
    s32 var_5;
    s32 *var_4;

    var_5 = 0;
    var_4 = (s32 *)(vibration_bss_003172E0);
loop_1:
    if (M2C_FIELD(var_4, u8 *, 0x19) == 0) {
        var_4_2 = (u8 *)((s32 *)((u8 *)vibration_bss_003172E0 + (var_5 << 5)));
    } else {
        var_5 += 1;
        var_4 = (s32 *)((u8 *)var_4 + 0x20);
        if (var_5 >= 0x10) {
            var_4_2 = (u8 *)(NULL);
        } else {
            goto loop_1;
        }
    }
    if (var_4_2 != NULL) {
        M2C_FIELD(var_4_2, f32 *, 0) = fparg0;
        M2C_FIELD(var_4_2, f32 *, 4) = fparg1;
        M2C_FIELD(var_4_2, f32 *, 8) = fparg2;
        M2C_FIELD(var_4_2, f32 *, 0xC) = fparg3;
        M2C_FIELD(var_4_2, f32 *, 0x10) = (f32)(16.0f * fparg4);
        M2C_FIELD(var_4_2, s32 *, 0x14) = 0;
        M2C_FIELD(var_4_2, s8 *, 0x18) = 0;
        M2C_FIELD(var_4_2, s8 *, 0x19) = 1;
    }
}

static inline s32 en_Vibe_Update(void) {
    return !vibration_bss_003174E0[0].f.b1 && vibration_bss_003174E0[0].f.b0;
}

void Vibe_Update(s32 on, f32 dt) {
    f32 r;
    f32 acc[2] = { 0 };
    Noise nz;
    s32 i;
    f32 v;

    vibration_bss_003174E0[0].f.b0 = on != 0;
    nz.f4 = 1;
    nz.f5 = 1;
    nz.idx[0] = 0;
    nz.base = 0;
    for (i = 0; i < 16; i++) {
        if (((Ent *)vibration_bss_003172E0)[i].f19 != 0) {
            nz.w1 = 0.25f * ((Ent *)vibration_bss_003172E0)[i].fC;
            nz.w2 = 0.25f * ((Ent *)vibration_bss_003172E0)[i].fC;
            nz.amp = ((Ent *)vibration_bss_003172E0)[i].f4;
            nz.base = ((Ent *)vibration_bss_003172E0)[i].f8;
            nz.scale = ((Ent *)vibration_bss_003172E0)[i].f0;
            nz.f1C = ((Ent *)vibration_bss_003172E0)[i].f10;
            Noise_Eval(&nz, 1, &r, ((Ent *)vibration_bss_003172E0)[i].f14, 0.0f,
                    ((Ent *)vibration_bss_003172E0)[i].fC);
            acc[((Ent *)vibration_bss_003172E0)[i].f18] += r;
            ((Ent *)vibration_bss_003172E0)[i].f14 += dt;
            if (!(((Ent *)vibration_bss_003172E0)[i].f14 <=
                        ((Ent *)vibration_bss_003172E0)[i].fC)) {
                ((Ent *)vibration_bss_003172E0)[i].f19 = 0;
            }
        }
    }
    if (acc[0] < 0.0f) {
        acc[0] = 0.0f;
    }
    if (acc[1] < 0.0f) {
        acc[1] = 0.0f;
    }
    if (!vibration_bss_003174E0[0].f.b1 && vibration_bss_003174E0[0].f.b0) {
        if (en_Vibe_Update()) {
            Pad_SetRumbleLarge(0, 0, (s32)acc[0]);
        } else {
            Pad_SetRumbleLarge(0, 0, 0);
        }
        v = (f32)(s32)acc[1] / 255.0f;
        if (vibration_bss_003174E0[0].f.b1 || !vibration_bss_003174E0[0].f.b0) {
            Pad_SetRumble(0, 0, 0);
        }
        Pad_SetRumble(0, 0, 255.0f * powf(v, 0.5f));
    }
}

static inline s32 en_Vibe_Enable(void) {
    return !vibration_bss_003174E0[0].f.b1 && vibration_bss_003174E0[0].f.b0;
}

void Vibe_Enable(s32 on) {
    vibration_bss_003174E0[0].f.b1 = on != 0;
    if (on) {
        if (en_Vibe_Enable()) {
            Pad_SetRumbleLarge(0, 0, 0);
        } else {
            Pad_SetRumbleLarge(0, 0, on - on);
        }
        if (vibration_bss_003174E0[0].f.b1 || !vibration_bss_003174E0[0].f.b0) {
            Pad_SetRumble(0, 0, 0);
        }
        Pad_SetRumble(0, 0, 255.0f * powf(0.0f, 0.5f));
    }
}

void Vibe_StopAll(void) {
    Pad_SetRumbleLarge(0, 0, 0);
    Pad_SetRumble(0, 0, 0);
    memset(vibration_bss_003172E0, 0, 0x200);
}

void Vibe_Clear(void) {
    memset(vibration_bss_003172E0, 0, 0x204);
}

/* .bss */
u8 vibration_bss_003174F0[0x27010];
Flags8 vibration_bss_003174E0[0x10 / sizeof(Flags8)];
s32 vibration_bss_003172E0[0x80];
