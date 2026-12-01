#include "common.h"
#include "game/player.h"
#include "sdk/stdlib.h"

typedef struct {
    u16 v[6];
    f32 xC;
} P;

s32 Combat_RandomizeDamage(s8 *a0_in, u16 *a1, s32 a2) {
    P *a0 = (P *)a0_in;
    s32 i;
    f32 s1;
    f32 s2;
    f32 v;
    f32 r;
    u8 b;

    s1 = 0.0f;
    s2 = 0.0f;
    for (i = 0; i < 3; i++) {
        v = u2f(a0->v[i]) * (200.0f - u2f(a1[i + 1])) / 200.0f;
        if (v > 0.0f) {
            s1 += v;
        }
    }
    for (i = 3; i < 6; i++) {
        v = u2f(a0->v[i]) * (200.0f - u2f(a1[i + 2])) / 200.0f;
        if (v > 0.0f) {
            s2 += v;
        }
    }
    if (a2) {
        s1 *= 0.3f;
    } else {
        s2 *= 0.3f;
    }
    r = s1 + s2;
    if (!a2) {
        r *= a0->xC;
    }
    if (Player_GetEquipEffect(0xE, &b, 1, 1)) {
        if (rand() % 100 < b) {
            r *= 1.5f;
        }
    }
    return r;
}

s32 Combat_SumResist(void *a_in, void *b_in) {
    u16 *a = (u16 *)a_in;
    u16 *b = (u16 *)b_in;
    f32 sum = 0.0f;
    f32 v;
    s32 i;

    for (i = 0; i < 3; i++) {
        v = (f32)a[i] * (200.0f - (f32)b[i + 1]) / 200.0f;
        if (v > 0.0f) {
            sum += v;
        }
    }
    for (i = 3; i < 6; i++) {
        v = (f32)a[i] * (200.0f - (f32)b[i + 2]) / 200.0f;
        if (v > 0.0f) {
            sum += v;
        }
    }
    return sum;
}
