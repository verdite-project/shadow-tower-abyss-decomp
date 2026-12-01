#include "game/data.h"
#include "game/math.h"
#include "actor.h"
#include "sdk/libvu0.h"
#include "sdk/math.h"
#include "sdk/stdlib.h"

typedef struct {
    u8 pad[0x1F8];
    Flags8 f;
    u8 rest[0x140 - 0x1F9 + 0x140];
} E_Enemy_ResetPartAnim;

typedef struct {
    u8 pad[6];
    u16 h6;
} Hdr;

typedef struct {
    u8 b[0x140];
} N;

typedef Bits8 F;

extern Vec matrix_from_data_001F2130;
extern Vec matrix_from_data_001F2140;
extern Vec matrix_from_data_001F2150;
extern Vec matrix_from_data_001F2160;

void Enemy_ResetPartAnim(Actor *a, u8 i) {
    MdlInst *h;
    s32 off;
    s32 z;
    s8 *v;

    h = *a->body->inst;
    v = h->datas;
    off = (a->part_defs[i]->unk_2A + 1) * 0x140;
    z = 0;
    ((E_Enemy_ResetPartAnim *)(v + off))->f.f.b4 = z;
    ((E_Enemy_ResetPartAnim *)(v + (h->boneCount * 0x140 + 0x200) + off))->f.f.b4 = z;
}

void Enemy_ScatterPart(Actor *a, u8 idx) {
    u8 *nb;
    ActorPart *e;
    u8 *na;
    s32 off;
    u8 pk;
    s32 sz;
    u8 *src;
    s32 k;
    Vec *m1;
    u8 *b;
    Vec *m2;
    Hdr *h;
    F *f;
    u8 *p;
    Mtx m;
    Vec c;
    Vec r;
    Vec t1;
    Vec t2;
    Vec t3;

    e = (ActorPart *)(&a->parts[idx]);
    k = a->part_defs[idx]->unk_2A;
    h = **(Hdr ***)&a->body->inst;
    sz = h->h6 * 0x140 + 0x200;
    na = (u8 *)((s32)h + 0x40) + sfx_all_sbss_00201F2C * sz;
    nb = (u8 *)((s32)h + 0x40) + !sfx_all_sbss_00201F2C * sz;
    off = (k + 1) * 0x140;
    f = (F *)(na + off + 0x1F8);
    if (!f->b6) {
        a->pad_520[a->unk_80] = idx;
        a->unk_80++;
        b = nb + off;
        p = &((N *)(na + 0x331))[k].b[0];
        pk = *p;
        f->b6 = 1;
        src = nb + pk * 0x140 + 0xC0;
        ((F *)(b + 0x1F8))->b6 = 1;
        sceVu0CopyMatrix(&m, src);
        sceVu0CopyVector(&e->unk_A0, &m.m[3]);
        sceVu0CopyVector(&e->unk_B0, &e->unk_A0);
        e->unk_C0.x = sqrtf(sceVu0InnerProduct(&m.m[0], &m.m[0]));
        m1 = &m.m[1];
        e->unk_C0.y = sqrtf(sceVu0InnerProduct(m1, m1));
        m2 = &m.m[2];
        e->unk_C0.z = sqrtf(sceVu0InnerProduct(m2, m2));
        sceVu0CopyVector(&e->unk_D0, &zero_vec_003139A0);
        sceVu0Normalize(&e->unk_E0.m[0], &m.m[0]);
        sceVu0Normalize(&e->unk_E0.m[1], m1);
        sceVu0Normalize(&e->unk_E0.m[2], m2);
        sceVu0CopyVector(&e->unk_E0.m[3], &matrix_from_data_001F2160);
        sceVu0CopyVector(&e->unk_120, &zero_vec_003139A0);
        sceVu0CopyVector(&e->unk_130, &matrix_from_data_001F2160);
        sceVu0CopyMatrix((Mtx *)((s32)na + off + 0x100), &m);
        sceVu0CopyMatrix((Mtx *)(b + 0x100), &m);
        sceVu0CopyVector(&c, (Vec *)(na + *p * 0x140 + 0xE0));
        sceVu0Normalize(&c, &c);
        sceVu0ScaleVector(&c, &c, 250.0f);
        c.y += -350.0f;
        sceVu0CopyVector(&e->unk_D0, &c);
        sceVu0ScaleVector(&r, &matrix_from_data_001F2130, 0.0625f * (f32)(rand() % 256 - 128));
        sceVu0ScaleVector(&t1, &matrix_from_data_001F2140, 0.0078125f * (f32)(rand() % 256 - 128));
        sceVu0AddVector(&r, &t1, &r);
        sceVu0ScaleVector(&t2, &matrix_from_data_001F2150, 0.0078125f * (f32)(rand() % 256 - 128));
        sceVu0AddVector(&r, &t2, &r);
        sceVu0Normalize(&r, &r);
        Quat_FromAxisAngle(&e->unk_130, &r, 0.09424778f);
        sceVu0ScaleVector(&e->unk_120, &matrix_from_data_001F2150, 50.0f);
        sceVu0ScaleVector(&t3, &matrix_from_data_001F2140, -30.0f);
        sceVu0AddVector(&e->unk_120, &t3, &e->unk_120);
    }
}

void Enemy_HidePart(Actor *a, u8 id) {
    MdlInst *m;
    s32 o;
    s8 *t;

    m = *a->body->inst;
    t = (s8 *)m->data;
    o = (a->part_defs[id]->unk_2A + 1) * 0x140;
    ((Flags8 *)(t + o))[0x1F8].f.b4 = 1;
    ((Flags8 *)(t + (m->boneCount * 0x140 + 0x200) + o))[0x1F8].f.b4 = 1;
}
