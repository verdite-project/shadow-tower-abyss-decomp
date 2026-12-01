#include "m2c.h"
#include "actor.h"
#include "game/data.h"
#include "game/effect.h"
#include "sdk/math.h"
#include "sdk/libvu0.h"

extern s8 matrix_from_data_001F2160[];
extern f32 matrix_from_data_001F2170[0x10];
extern u8 sfx_bss_003406D0[0x10];

s16 Tex_Release(void *);
void Vec_GetYawPitchBetween(Vec *, Vec *, Vec *, f32 *, f32 *);
s32 ActorList_FromHandle(u16 *p);
void Mtx_RotateToward(void *, f32, f32);
void Mtx_FromTransform(Mtx *, Mtx *);

/* .bss, from the top down (CodeWarrior writes it in reverse) */
char D_0042C910[0xED0];
FxInstance sfx_system_bss_003407E0[0xFF];
u8 sfx_system_bss_003406E0[0x100];
u8 sfx_bss_003406D0[0x10];
u32 sfx_system_sbss_00201FAC;

s32 Sfx_Release(void *p) {
    FxInstance *o = p;

    if (p < (void *)sfx_system_bss_003407E0 || p > (void *)D_0042C910) {
        return 0;
    }
    Sfx_Free(o);
    o->active = 1;
    o->b4 = 1;
    o->stop = 1;
    return 1;
}

void Sfx_Free(FxInstance *o) {
    u32 n;
    u32 i;
    FxNode *s;

    if (o->active) {
        if (!o->b4) {
            n = o->node_count;
            for (i = 1; i < n; i++) {
                s = &o->nodes[i];
                switch (o->emitters[i]->type) {
                case 1:
                    if (s->res) {
                        Tex_Release(s->res);
                        s->res = NULL;
                    }
                    break;
                case 2:
                    break;
                }
            }
        }
        o->active = 0;
        o->visible = 0;
        o->stop = 0;
        o->b4 = 0;
        o->b16 = 0;
    }
}

void Sfx_RequestStop(FxInstance *o) {
    o->stop = 1;
}

f32 Sfx_GetScale(FxInstance *o) {
    return o->scale;
}

void Sfx_SetScale(FxInstance *o, f32 scale) {
    o->scale = scale;
}

f32 Sfx_GetAlpha(FxInstance *o) {
    return o->alpha;
}

void Sfx_SetAlpha(FxInstance *o, f32 alpha) {
    o->alpha = alpha;
}

Word16 *Sfx_GetAttack(FxInstance *o) {
    return &o->attack;
}

s32 Sfx_SetAttack(FxInstance *o, Word16 *attack) {
    if (!o) {
        return 0;
    }
    o->attack = *attack;
    o->b17 = 1;
    return 1;
}

inline s32 has(void) {
    s32 r = 0;

    if (player_sbss_002022E4 != NULL && player_sbss_002022E4->body != NULL) {
        r = 1;
    }
    return r;
}

inline s32 sgn(f32 v) {
    s32 s = 1;

    if (v < 0.0f) {
        s = -1;
    }
    return s;
}

void Sfx_AimMatrix(s8 *m0, f32 mx, f32 my) {
    f32 *m;
    f32 a;
    f32 b;
    f32 t[4][4];
    f32 r[4][4];
    f32 x;
    f32 y;
    s32 s;

    if (m0 != NULL) {
        m = m0;
        Vec_GetYawPitchBetween(m + 12, m + 8,
                has() ? &player_sbss_002022E4->body->ctl.pos : matrix_from_data_001F2160, &a, &b);
        x = a;
        x = fabsf(x) < mx ? x : mx * (f32)(x < 0.0f ? -1 : 1);
        y = b;
        y = fabsf(y) < my ? y : my * (f32)(y < 0.0f ? -1 : 1);
        sceVu0RotMatrixX(r, matrix_from_data_001F2170, WRAP(y));
        sceVu0RotMatrixY(r, r, WRAP(x));
        sceVu0CopyMatrix(t, m);
        sceVu0CopyVector(t[3], (f32 *)matrix_from_data_001F2160);
        sceVu0MulMatrix(t, t, r);
        sceVu0CopyVector(m, t[0]);
        sceVu0CopyVector(m + 4, t[1]);
        sceVu0CopyVector(m + 8, t[2]);
    }
}

void Sfx_ReleaseOwned(Actor *p) {
    s32 id = ActorList_FromHandle(p);
    s32 i = 0;
    FxInstance *e = sfx_system_bss_003407E0;

    do {
        if ((s32)e->owner == (s32)id) {
            e->owner = 0;
        }
        i++;
        e++;
    } while (i < 0x100);
}

s32 Sfx_GetOwner(FxInstance *o) {
    s32 *owner;

    if (o == NULL) {
        return 0;
    }
    owner = o->owner;
    if (owner != NULL) {
        return *owner;
    }
    return 0;
}

void Sfx_SetOwner(void *e, Actor *p) {
    FxInstance *o = e;

    if (e && p) {
        o->owner = (s32 *)ActorList_FromHandle(p);
    }
}

void Sfx_SetFlag(FxInstance *o, int v) {
    if (o) {
        o->b2 = v;
    }
}

void Sfx_SetLine(FxInstance *o, FxLine *line) {
    if (o) {
        if (line) {
            o->line = *line;
            o->b15 = 1;
            return;
        }
        {
            int v = 0;

            o->b15 = v;
        }
    }
}

void Sfx_GetMatrix(void *e, Mtx *dst) {
    FxInstance *o = e;

    if (e) {
        sceVu0CopyMatrix(dst, &o->m);
    }
}

void Sfx_SetPosition(FxInstance *o, Vec *pos) {
    if (o != 0) {
        sceVu0CopyVector(&o->m.m[3], pos);
    }
}

void Sfx_SetMatrixOrAim(void *e, void *mtx) {
    Mtx *m = mtx;
    FxInstance *o = e;

    if (e != NULL) {
        if (o->header->aim) {
            Mtx_RotateToward(&o->m, m->m[2].x, m->m[2].z);
            sceVu0CopyVector(&o->m.m[3], &m->m[3]);
            return;
        }
        sceVu0CopyMatrix(&o->m, m);
    }
}

void Sfx_SetTransform(FxInstance *o, Mtx *src) {
    Mtx m;

    if (o != NULL) {
        Mtx_FromTransform(&m, src);
        if (o != NULL) {
            if (o->header->aim) {
                Mtx_RotateToward(&o->m, m.m[2].x, m.m[2].z);
                sceVu0CopyVector(&o->m.m[3], &m.m[3]);
                return;
            }
            sceVu0CopyMatrix(&o->m, &m);
        }
    }
}

void Sfx_OffsetAll(f32 *arg0) {
    s32 i;
    FxInstance *a;

    a = sfx_system_bss_003407E0;
    for (i = 0; i < 0x100; i++, a++) {
        if (a->active) {
            sceVu0AddVector(&a->m.m[3], &a->m.m[3], arg0);
            a->m.m[3].w = 1.0f;
        }
    }
    sceVu0CopyVector(sfx_bss_003406D0, arg0);
    for (i = 0; i < sfx_system_sbss_00201FAC; i++) {
        if (sfx_system_sbss_00201FC0[i].active && !sfx_system_sbss_00201FC0[i].local) {
            sceVu0AddVector(&sfx_system_sbss_00201FC0[i], &sfx_system_sbss_00201FC0[i], arg0);
            sceVu0AddVector(&sfx_system_sbss_00201FC0[i].unk_100,
                    &sfx_system_sbss_00201FC0[i].unk_100, arg0);
            sfx_all_sbss_00201FD0[i][sfx_all_sbss_00201F2C].x += arg0[0];
            sfx_all_sbss_00201FD0[i][sfx_all_sbss_00201F2C].y += arg0[1];
            sfx_all_sbss_00201FD0[i][sfx_all_sbss_00201F2C].z += arg0[2];
        }
    }
}
