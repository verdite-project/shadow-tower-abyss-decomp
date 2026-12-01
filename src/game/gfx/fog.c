#include "game/data.h"
#include "game/gfx.h"

typedef struct {
    Vec x0;
    Vec x10;
    Vec x20;
    Vec x30;
    Vec x40;
    Vec x50;
    Vec x60;
    Vec x70;
    Vec x80;
    Vec x90;
} O;

typedef struct {
    Vec v0;
    Vec a[4];
    Vec b[4];
    Vec c;
} D30;

extern Mtx matrix_from_data_001F2170;
extern f32 fog_data_001F2060[4];
extern Vec player_data_001F2080[0x4];
extern Vec player_data_001F20C0[0x4];
extern Vec matrix_from_data_001F2110[];
extern D30 glow_init_bss_0030D0E0;

void sceVu0RotMatrixZ(f32, Mtx *, Mtx *);
void sceVu0RotMatrixY(f32, Mtx *, Mtx *);
void sceVu0CopyVector(Vec *, Vec *);

#define DEG(d) (PI * (d) / 180.0f)

void Fog_BuildPlanes(O *o, Vec *a, Vec *b, Vec *c, Vec *d, Vec *pa, Vec *pb, Vec *pc, Vec *q0,
        Vec *q1, Vec *q2) {
    Mtx m1;
    Mtx m2;
    Mtx m3;
    Mtx m4;

    sceVu0RotMatrixZ(WRAP(DEG(a->y)), &m1, &matrix_from_data_001F2170);
    sceVu0RotMatrixY(WRAP(DEG(a->x)), &m1, &m1);
    o->x10.x = m1.m[0].x;
    o->x10.y = m1.m[0].y;
    o->x10.z = m1.m[0].z;
    o->x10.w = a->w;
    sceVu0CopyVector(&o->x50, pa);
    sceVu0RotMatrixZ(WRAP(DEG(b->y)), &m2, &matrix_from_data_001F2170);
    sceVu0RotMatrixY(WRAP(DEG(b->x)), &m2, &m2);
    o->x20.x = m2.m[0].x;
    o->x20.y = m2.m[0].y;
    o->x20.z = m2.m[0].z;
    o->x20.w = b->w;
    sceVu0CopyVector(&o->x60, pb);
    sceVu0RotMatrixZ(WRAP(DEG(c->y)), &m3, &matrix_from_data_001F2170);
    sceVu0RotMatrixY(WRAP(DEG(c->x)), &m3, &m3);
    o->x30.x = m3.m[0].x;
    o->x30.y = m3.m[0].y;
    o->x30.z = m3.m[0].z;
    o->x30.w = c->w;
    sceVu0CopyVector(&o->x70, pc);
    sceVu0RotMatrixZ(WRAP(DEG(d->y)), &m4, &matrix_from_data_001F2170);
    sceVu0RotMatrixY(WRAP(DEG(d->x)), &m4, &m4);
    o->x40.x = m4.m[0].x;
    o->x40.y = m4.m[0].y;
    o->x40.z = m4.m[0].z;
    o->x40.w = d->w;
    sceVu0CopyVector(&o->x80, q0);
    sceVu0CopyVector(&o->x0, q1);
    sceVu0CopyVector(&o->x90, q2);
}

#define DEG(d) (PI * (d) / 180.0f)

void Fog_UpdatePlanes(void) {
    Mtx m;
    s32 i;

    for (i = 0; i < 4; i++) {
        sceVu0RotMatrixZ(WRAP(DEG(player_data_001F2080[i].y)), &m, &matrix_from_data_001F2170);
        sceVu0RotMatrixY(WRAP(DEG(player_data_001F2080[i].x)), &m, &m);
        glow_init_bss_0030D0E0.a[i].x = m.m[0].x;
        glow_init_bss_0030D0E0.a[i].y = m.m[0].y;
        glow_init_bss_0030D0E0.a[i].z = m.m[0].z;
        glow_init_bss_0030D0E0.a[i].w = player_data_001F2080[i].w;
        glow_init_bss_0030D0E0.b[i].x = player_data_001F20C0[i].x;
        glow_init_bss_0030D0E0.b[i].y = player_data_001F20C0[i].y;
        glow_init_bss_0030D0E0.b[i].z = player_data_001F20C0[i].z;
    }
    matrix_from_data_001F2110[0].x = ((Vec *)fog_data_001F2060)[0].x;
    matrix_from_data_001F2110[0].y = ((Vec *)fog_data_001F2060)[0].y;
    matrix_from_data_001F2110[0].z = ((Vec *)fog_data_001F2060)[0].z;
    matrix_from_data_001F2110[0].w = ((Vec *)fog_data_001F2060)[0].w;
    glow_init_bss_0030D0E0.v0.x = player_data_001F2070[0].x;
    glow_init_bss_0030D0E0.v0.y = player_data_001F2070[0].y;
    glow_init_bss_0030D0E0.v0.z = player_data_001F2070[0].z;
    glow_init_bss_0030D0E0.v0.w = player_data_001F2070[0].w;
    sceVu0CopyVector(&glow_init_bss_0030D0E0.c, matrix_from_data_001F2100);
}

/* .data */
f32 fog_data_001F2060[4] = { 1.0f, 0.0f, 0.0f, 0.0f };
/* .data */
Vec player_data_001F2070[1] = { { 2.0f, 0.0f, 1.0f, 0.0f } };

/* .data */
Vec player_data_001F2080[0x4] = { 0.0f, -90.0f, 0.0f, 0.7f, 0.0f, 0.0f, 0.0f, 0.7f, 0.0f, 0.0f,
    0.0f, -1.0f, 0.0f, 0.0f, 0.0f, -1.0f };

Vec player_data_001F20C0[0x4] = { 128.0f, 128.0f, 128.0f, 128.0f, 1.0f, 1.0f, 1.0f, 128.0f, 0.0f,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };
