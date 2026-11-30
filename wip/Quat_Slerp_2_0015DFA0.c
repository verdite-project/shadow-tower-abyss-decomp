// NEAR: 2 of 117 words differ (was 32). Saved registers now match: the eps test is real double
// code (`double fabs(double)` and a double literal compared with `>`), not the m2c
// fptodp/__gtdf2 u64 calls; with those every s-reg and the frame match, no pointer temps needed.
// Remaining: first dot product, the w term's two loads swap: retail `lwc1 f0,0xC(a2)` (b->w)
// before the mula and `lwc1 f1,0xC(a1)` (a->w) after; ours loads a->w first.
// `b->w * a->w` (or `b->z * a->z`) is the closest; plain `a->w * b->w` is 4 words.
// Tried 2026-11-29: all 24 term orders x 16 operand flips (inline, via `s = dot`, and
// `s = sinf(dot); if (eps > fabs(s)) return;`), groupings, temps for single terms or xyz,
// f32 * params/arrays, inline dot(), param copies in every order, t copied to a local,
// float local orders, `<` / `<=` / negated forms (worse), float eps literal, b38 compiler.
#include "m2c.h"
typedef struct { f32 x, y, z, w; } Vec;
f32 sinf(f32);
f32 acosf(f32);
double fabs(double);
void sceVu0CopyVector(Vec *, Vec *);

void Quat_Slerp_2_0015DFA0(Vec *out, Vec *a, Vec *b, f32 t) {
    Vec A;
    Vec B;
    f32 s, inv, k1, k2;

    if (!(1.1920928955078125e-07 > fabs(sinf(a->x * b->x + a->y * b->y + a->z * b->z + b->w * a->w)))) {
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
