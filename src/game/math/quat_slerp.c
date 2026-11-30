#include "common.h"

/* FLT_EPSILON (2^-23) as a double constant: the test below is a double compare */
#define EPSILON 1.1920928955078125e-07

f32 sinf(f32);
f32 acosf(f32);
double fabs(double);
void sceVu0CopyVector(Vec *, Vec *);

/* The float to double conversion and the double compare are the compiler's
 * own (fptodp, _dpfgt). The unit is compiled after glow.c, as in retail
 * (config/game_cflags.txt): mwccps2 generates the conversion with the
 * argument registers left by Glow_OffsetAll's double division (a0, a1), and
 * `a` staying live in a1 up to it is what orders the loads of the first dot
 * product. */
void Quat_Slerp_2_0015DFA0(Vec *out, Vec *a, Vec *b, f32 t) {
    Vec A;
    Vec B;
    f32 s, inv, k1, k2;

    if (!(EPSILON > fabs(sinf(a->x * b->x + a->y * b->y + a->z * b->z + a->w * b->w)))) {
        sceVu0CopyVector(&A, a);
        sceVu0CopyVector(&B, b);
        s = acosf(A.x * B.x + A.y * B.y + A.z * B.z + A.w * B.w);
        inv = 1.0f / sinf(s);
        k1 = sinf((1.0f - t) * s);
        k2 = sinf(t * s);
        out->x = inv * (A.x * k1 + B.x * k2);
        out->y = inv * (A.y * k1 + B.y * k2);
        out->z = inv * (A.z * k1 + B.z * k2);
        out->w = inv * (A.w * k1 + B.w * k2);
    }
}
