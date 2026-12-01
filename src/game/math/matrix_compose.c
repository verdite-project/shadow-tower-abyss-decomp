#include "common.h"
#include "sdk/libvu0.h"

extern Mtx mdl_create_instance_data_001F2340[];

void Mtx_Compose(Mtx *m, Vec *t, Vec *r, Vec *s) {
    sceVu0CopyMatrix(m, &mdl_create_instance_data_001F2340);
    m->m[0].x = s->x;
    m->m[1].y = s->y;
    m->m[2].z = s->z;
    sceVu0RotMatrixX(m, m, WRAP(r->x));
    sceVu0RotMatrixZ(m, m, WRAP(r->z));
    sceVu0RotMatrixY(m, m, WRAP(r->y));
    sceVu0TransMatrix(m, m, t);
}
