#ifndef SDK_LIBVU0_H
#define SDK_LIBVU0_H

#include "types.h"

void sceVu0CopyVector(void *, void *);
void sceVu0CopyMatrix(void *, void *);
void sceVu0UnitMatrix(void *);
void sceVu0AddVector(void *, void *, void *);
void sceVu0SubVector(void *, void *, void *);
void sceVu0MulVector(void *, void *, void *);
void sceVu0ScaleVector(void *, void *, f32);
void sceVu0InterVector(void *, void *, void *, f32);
f32 sceVu0InnerProduct(void *, void *);
void sceVu0OuterProduct(void *, void *, void *);
void sceVu0Normalize(void *, void *);
void sceVu0ApplyMatrix(void *, void *, void *);
void sceVu0MulMatrix(void *, void *, void *);
void sceVu0TransMatrix(void *, void *, void *);
void sceVu0InversMatrix(void *, void *);
void sceVu0RotMatrixX(void *, void *, f32);
void sceVu0RotMatrixY(void *, void *, f32);
void sceVu0RotMatrixZ(void *, void *, f32);
void sceVu0CameraMatrix(void *, void *, void *, void *);
void sceVpu0Reset(void);
void sceVu0ClampVector(void *dst, void *src, float min, float max);
int sceVu0ClipScreen(void *v);
int sceVu0ClipScreen3(void *a, void *b, void *c);
void sceVu0CopyVectorXYZ(void *dst, void *src);
void sceVu0DivVector(void *dst, void *src, float q);
void sceVu0DivVectorXYZ(void *dst, void *src, float q);
void sceVu0DropShadowMatrix(float *m, float *p, int para, float lx, float ly, float lz);
void sceVu0FTOI0Vector(void *dst, void *src);
void sceVu0FTOI4Vector(void *dst, void *src);
void sceVu0ITOF0Vector(void *dst, void *src);
void sceVu0ITOF4Vector(void *dst, void *src);
void sceVu0InterVectorXYZ(void *dst, void *a, void *b, float t);
void sceVu0LightColorMatrix(void *m, void *c0, void *c1, void *c2, void *c3);
void sceVu0NormalLightMatrix(void *m, void *l0, void *l1, void *l2);
void sceVu0RotMatrix(void *dst, void *src, float *fa);
void sceVu0RotTransPers(void *dst, void *m, void *src, int mode);
void sceVu0RotTransPersN(void *dst, void *m, void *src, int n, int mode);
void sceVu0ScaleVectorXYZ(void *dst, void *src, float scale);
void sceVu0ViewScreenMatrix(float *m, float scrz, float ax, float ay, float cx, float cy,
        float zmin, float zmax, float nearz, float farz);
#endif
