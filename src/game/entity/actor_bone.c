#include "game/data.h"
#include "game/entity.h"

typedef struct {
    f32 a[8];
    f32 v[4];
    f32 b[4];
} T;

extern Mtx matrix_from_data_001F2170;

void sceVu0CopyVector(void *, void *);
void Mtx_AxisAngle(f32, Mtx *, Vec *);
void sceVu0MulMatrix(Mtx *, Mtx *, MdlBone *);
void sceVu0Normalize(f32 *v0, f32 *v1);
void sceVu0RotMatrixY(f32, Mtx *, Mtx *);
void sceVu0RotMatrixX(f32, Mtx *, Mtx *);
void sceVu0CopyMatrix(Mtx *, Mtx *);

s32 Actor_GetBoneWorldMatrix(s32 a_in, u8 idx, void *out_in) {
    Actor *a = (Actor *)a_in;
    Mtx *out = (Mtx *)out_in;
    Mtx m;
    Vec v;
    MdlInst *h;
    MdlBone *b;

    h = a->body->ctl.inst;
    b = &((MdlBone *)((u8 *)((s32)h + 0x40) +
                      sfx_all_sbss_00201F2C * (h->bone_count * 0x140 + 0x200) + 0xC0))[idx + 1];
    if (b != 0) {
        sceVu0CopyVector(&v, &b->m.m[3]);
        Mtx_AxisAngle(PI, &m, &b->m.m[1]);
        sceVu0MulMatrix(out, &m, b);
        sceVu0CopyVector(&out->m[3], &v);
        return 1;
    }
    return 0;
}

void Actor_GetDirNormalized(Actor *a, f32 *v) {
    T t;

    Actor_BuildRotMatrix(a, (void *)&t);
    sceVu0CopyVector(v, t.v);
    v[1] = 0.0f;
    sceVu0Normalize(v, v);
}

void Actor_GetDir(void *a, f32 *v) {
    T t;

    Actor_BuildRotMatrix(a, (void *)&t);
    sceVu0CopyVector(v, t.v);
}

void Actor_BuildRotMatrix(Actor *a, Mtx *m) {
    ActorCtl *s;

    if (a != NULL) {
        s = &a->body->ctl;
        sceVu0RotMatrixX(WRAP(WRAP(s->body->rot.x)), m, &matrix_from_data_001F2170);
        sceVu0RotMatrixY(WRAP(WRAP(PI + s->body->rot.y)), m, m);
        sceVu0CopyVector(&m->m[3], s->body);
        m->m[3].w = 1.0f;
    } else {
        sceVu0CopyMatrix(m, &matrix_from_data_001F2170);
    }
}

MdlBone *Actor_GetBone(s32 a_in, u32 idx_in) {
    Actor *a = (Actor *)a_in;
    u8 idx = (u8)idx_in;
    MdlInst *h;

    h = a->body->ctl.inst;
    return &((MdlBone *)((u8 *)((s32)h + 0x40) +
                         sfx_all_sbss_00201F2C * (h->bone_count * 0x140 + 0x200) + 0xC0))[idx + 1];
}
