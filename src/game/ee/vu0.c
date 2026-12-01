/* The VU0 helpers (0x1DC328-0x1DC900). */
#include "game/vu0.h"

void Vu0_CopyQword(void *d, void *s) {
    VU0_COPY_QWORD(d, s);
}

void Vu0_CopyQwordB(void *d, void *s) {
    VU0_COPY_QWORD(d, s);
}

void Vu0_LoadMatrixVf1(Mtx *m) {
    VU0_LOAD_MATRIX_VF1(m);
}

void Vu0_LoadLightVf5(Mtx *m) {
    VU0_LOAD_LIGHT_VF5(m);
}

void Vu0_LoadMatrixVf8(Mtx *m) {
    VU0_LOAD_MATRIX_VF8(m);
}

void Vu0_LoadVf12Vf13(Vec *a, Vec *b) {
    VU0_LOAD_VF12_VF13(a, b);
}

void Vu0_ProjectToScreen(void *d, Vec *s) {
    VU0_PROJECT_TO_SCREEN(d, s);
}

void Vu0_ProjectToScreenFog(void *d, Vec *s) {
    VU0_PROJECT_TO_SCREEN_FOG(d, s);
}

void Vu0_ProjectToScreen3(void *d0, void *d1, void *d2, Vec *s0, Vec *s1, Vec *s2) {
    VU0_PROJECT_TO_SCREEN3(d0, d1, d2, s0, s1, s2);
}

void Vu0_ProjectToScreenFog3(void *d0, void *d1, void *d2, Vec *s0, Vec *s1, Vec *s2) {
    VU0_PROJECT_TO_SCREEN_FOG3(d0, d1, d2, s0, s1, s2);
}

void Vu0_LightColor(void *d, Vec *n, Vec *c) {
    VU0_LIGHT_COLOR(d, n, c);
}

void Vu0_LightColor3(
        void *d0, void *d1, void *d2, Vec *n0, Vec *n1, Vec *n2, Vec *c0, Vec *c1, Vec *c2) {
    VU0_LIGHT_COLOR3(d0, d1, d2, n0, n1, n2, c0, c1, c2);
}

void Matrix_Multiply(Mtx *d, Mtx *a, Mtx *b) {
    VU0_MATRIX_MULTIPLY(d, a, b);
}

void Vector_WeightedSum4(Vec *d, Mtx *m, Vec *v) {
    VU0_VECTOR_WEIGHTED_SUM4(d, m, v);
}

void Vector_Mul(Vec *d, Vec *a, Vec *b) {
    VU0_VECTOR_MUL(d, a, b);
}

void Vector_FtoI4(void *d, Vec *s) {
    VU0_VECTOR_FTO_I4(d, s);
}

void Vector_FtoI0(void *d, Vec *s) {
    VU0_VECTOR_FTO_I0(d, s);
}

void Vector_ItoF4(Vec *d, void *s) {
    VU0_VECTOR_ITO_F4(d, s);
}

void Vector_ItoF0(Vec *d, void *s) {
    VU0_VECTOR_ITO_F0(d, s);
}

void Vector_Add3(Vec *d, Vec *a, Vec *b) {
    VU0_VECTOR_ADD3(d, a, b);
}

void Vector_Add4(Vec *d, Vec *a, Vec *b) {
    VU0_VECTOR_ADD4(d, a, b);
}

void Vector_Sub3(Vec *d, Vec *a, Vec *b) {
    VU0_VECTOR_SUB3(d, a, b);
}

void Vector_Sub4(Vec *d, Vec *a, Vec *b) {
    VU0_VECTOR_SUB4(d, a, b);
}

void Vector_Scale3(Vec *d, Vec *s, f32 f) {
    VU0_VECTOR_SCALE3(d, s, f);
}

void Vector_Scale4(Vec *d, Vec *s, f32 f) {
    VU0_VECTOR_SCALE4(d, s, f);
}

void Vector_Cross(Vec *d, Vec *a, Vec *b) {
    VU0_VECTOR_CROSS(d, a, b);
}

void Vector_ApplyMatrix(Vec *d, Vec *a, Vec *b, Vec *c, Vec *e, Vec *v) {
    VU0_VECTOR_APPLY_MATRIX(d, a, b, c, e, v);
}

void Vector_Normalize(Vec *d, Vec *s) {
    VU0_VECTOR_NORMALIZE(d, s);
}
