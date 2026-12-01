#ifndef LIBVU0_H
#define LIBVU0_H

typedef float sceVu0FVECTOR[4] __attribute__((aligned(16)));
typedef float sceVu0FMATRIX[4][4] __attribute__((aligned(16)));

void sceVu0ApplyMatrix(void *v0, void *m0, void *v1);
void sceVu0MulMatrix(void *m0, void *m1, void *m2);
void sceVu0OuterProduct(void *v0, void *v1, void *v2);
float sceVu0InnerProduct(void *v0, void *v1);
void sceVu0Normalize(void *v0, void *v1);
void sceVu0TransposeMatrix(void *m0, void *m1);
void sceVu0InversMatrix(void *m0, void *m1);
void sceVu0DivVector(void *v0, void *v1, float q);
void sceVu0DivVectorXYZ(void *v0, void *v1, float q);
void sceVu0InterVector(void *v0, void *v1, void *v2, float t);
void sceVu0AddVector(void *v0, void *v1, void *v2);
void sceVu0SubVector(void *v0, void *v1, void *v2);
void sceVu0MulVector(void *v0, void *v1, void *v2);
void sceVu0ScaleVector(void *v0, void *v1, float t);
void sceVu0TransMatrix(void *m0, void *m1, void *tv);
void sceVu0CopyVector(void *v0, void *v1);
void sceVu0CopyMatrix(void *m0, void *m1);
void sceVu0FTOI4Vector(void *v0, void *v1);
void sceVu0FTOI0Vector(void *v0, void *v1);
void sceVu0ITOF4Vector(void *v0, void *v1);
void sceVu0ITOF0Vector(void *v0, void *v1);
void sceVu0UnitMatrix(void *m0);
void sceVu0RotMatrixZ(void *m0, void *m1, float rz);
void sceVu0RotMatrixX(void *m0, void *m1, float rx);
void sceVu0RotMatrixY(void *m0, void *m1, float ry);
void sceVu0RotMatrix(void *m0, void *m1, float *rot);
void sceVu0ClampVector(void *v0, void *v1, float min, float max);
void sceVu0CameraMatrix(void *m, void *p, void *zd, void *yd);
void sceVu0NormalLightMatrix(void *m, void *l0, void *l1, void *l2);
void sceVu0LightColorMatrix(void *m, void *c0, void *c1, void *c2, void *a);
void sceVu0ViewScreenMatrix(float *m, float scrz, float ax, float ay, float cx, float cy,
        float zmin, float zmax, float nearz, float farz);
void sceVu0DropShadowMatrix(float *m, float *lp, int para, float a, float b, float c);
void sceVu0RotTransPersN(void *v0, void *m0, void *v1, int n, int mode);
void sceVu0RotTransPers(void *v0, void *m0, void *v1, int mode);
void sceVu0CopyVectorXYZ(void *v0, void *v1);
void sceVu0InterVectorXYZ(void *v0, void *v1, void *v2, float r);
void sceVu0ScaleVectorXYZ(void *v0, void *v1, float s);
int sceVu0ClipScreen(void *v0);
int sceVu0ClipScreen3(void *v0, void *v1, void *v2);
int sceVu0ClipAll(void *minv, void *maxv, void *ms, void *v0, int n);
void sceVpu0Reset(void);
#endif
