#include "m2c.h"
#include "game/enemy.h"

void Enemy_Set5B3b7(Actor *, int);

static inline u8 cls(f32 f) {
    if (!(f <= 0.5f)) {
        return 2;
    }
    if (!(f <= 0.1f)) {
        return 1;
    }
    return 0;
}

void Combat_ApplyHitEffect(s32 a0_in, u8 a1_in, s8 *a2_in, s8 *a3_in, s8 *t0_in, s8 *t1_in) {
    s8 *a0 = (s8 *)a0_in;
    s32 a1 = (s32)a1_in;
    u8 *a2 = (u8 *)a2_in;
    u8 *a3 = (u8 *)a3_in;
    u8 *t0 = (u8 *)t0_in;
    u8 *t1 = (u8 *)t1_in;
    u8 c;
    s32 b;
    u16 m;

    b = 0;
    c = 0;
    m = Enemy_GetSelPartValue(a0);
    switch (cls(Enemy_Get6BC(a0))) {
    case 0:
        *a2 = 0;
        *a3 = 0;
        c = 0;
        *t0 = 0;
        b = 0;
        *t1 = 0;
        break;
    case 1:
        if (m & 1) {
            c = 0;
            *a2 = 3;
            b = 0;
            *a3 = 0;
            *t0 = 0;
            *t1 = 2;
        }
        break;
    case 2:
        if (m & 2) {
            *a2 = 3;
            *a3 = 1;
            c = 0;
            b = 0;
            *t0 = 0;
            *t1 = 3;
        } else if (m & 4) {
            *a2 = 3;
            *a3 = 1;
            c = 1;
            b = 0;
            *t0 = 0;
            *t1 = 3;
        } else if (m & 1) {
            c = 0;
            *a2 = 3;
            b = 0;
            *a3 = 0;
            *t0 = 0;
            *t1 = 2;
        }
        break;
    }
    Enemy_SelectMotion(a0, *a2, *a3, 1);
    Enemy_Set5B1b5(a0, c);
    Enemy_Set5B3b7(a0, b);
}
