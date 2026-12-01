#include "common.h"
#include "sdk/math.h"

typedef struct {
    f32 m[3][4];
    f32 t[4];
} X;

extern s8 matrix_from_data_001F2130[];
extern s8 matrix_from_data_001F2140[];
extern s8 matrix_from_data_001F2160[];
extern s8 matrix_from_data_001F2170[];
extern f32 matrix_from_data_001F2150[];
extern f32 matrix_from_data_001F2154[];
extern f32 matrix_from_data_001F2158[];

void sceVu0CopyVector(void *, void *);
void Mtx_AxisAngle(f32 (*m)[4], f32 *axis, f32 a);
void sceVu0MulMatrix(f32 (*m0)[4], f32 (*m1)[4], f32 (*m2)[4]);
void sceVu0CopyMatrix(Mtx *, void *);
void sceVu0Normalize(Vec *, Vec *);
void sceVu0OuterProduct(Vec *, void *, Vec *);
void sceVu0SubVector(Vec *, Vec *, void *);
void sceVu0RotMatrixY(s32, void *, f32);

void Mtx_FromTransform(void *out_in, void *in_in) {
    X *out = (X *)out_in;
    X *in = (X *)in_in;
    f32 m[4][4];
    f32 t[4];

    sceVu0CopyVector(t, in->t);
    Mtx_AxisAngle(m, in->m[1], PI);
    sceVu0MulMatrix((f32(*)[4])out, m, (f32(*)[4])in);
    sceVu0CopyVector(out->t, t);
}

void Mtx_LookDir(Mtx *m, f32 x, f32 y, f32 z) {
    Vec u;
    Vec s;
    Vec d;

    if (x == 0.0f && y == 0.0f && z == 0.0f) {
        sceVu0CopyMatrix(m, matrix_from_data_001F2170);
        return;
    }
    d.x = x;
    d.y = y;
    d.z = z;
    *(s32 *)&d.w = 0;
    sceVu0Normalize(&d, &d);
    if (0.9999f < fabsf(d.y)) {
        sceVu0CopyVector(&u, matrix_from_data_001F2130);
    } else {
        sceVu0OuterProduct(&u, matrix_from_data_001F2140, &d);
    }
    sceVu0Normalize(&u, &u);
    sceVu0OuterProduct(&s, &d, &u);
    sceVu0CopyVector(&m->m[0], &u);
    sceVu0CopyVector(&m->m[1], &s);
    sceVu0CopyVector(&m->m[2], &d);
    sceVu0CopyVector(&m->m[3], matrix_from_data_001F2160);
}

void Mtx_RotateToward(void *arg0_in, f32 x, f32 z) {
    s32 arg0 = (s32)arg0_in;
    volatile f32 d2;
    Vec v;
    Vec r;
    f32 a;
    f32 b;
    f32 d;
    f32 e;

    v.x = x;
    v.w = 1.0f;
    v.z = z;
    v.y = 0.0f;
    sceVu0SubVector(&r, &v, matrix_from_data_001F2160);
    sceVu0Normalize(&r, &r);
    a = atan2f(matrix_from_data_001F2150[0], matrix_from_data_001F2158[0]);
    asinf(matrix_from_data_001F2154[0]);
    b = atan2f(r.x, r.z);
    asinf(r.y);
    d = b - a;
    d = d - TWO_PI * (s32)(d / TWO_PI);
    if (d > PI) {
        d -= TWO_PI;
    } else if (d < -PI) {
        d += TWO_PI;
    }
    d2 = d;
    e = PI + d;
    sceVu0RotMatrixY(arg0, matrix_from_data_001F2170,
            (e - TWO_PI * (s32)(INV_TWO_PI * e)) + (e < 0.0f ? TWO_PI : 0.0f) - PI);
}
