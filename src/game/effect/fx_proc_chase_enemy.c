#include "game/fx.h"
#include "sdk/math.h"
#include "game/math.h"
#include "game/enemy.h"

typedef union {
    u32 w;
    struct {
        u8 s : 3;
        u8 r : 5;
    } f;
} ST;

void *ActorList_Next(void *);
u16 Enemy_GetCurrentParamIdx(s8 *);
void sceVu0RotMatrixY(f32, Mtx *, Mtx *);
void sceVu0ApplyMatrix(Vec *, Mtx *, Vec *);
void sceVu0AddVector(Vec *, Vec *, Vec *);
void sceVu0SubVector(Vec *, Vec *, Vec *);
f32 sceVu0InnerProduct(Vec *, Vec *);
void sceVu0Normalize(Vec *, Vec *);
void sceVu0ScaleVector(Vec *, Vec *, f32);
void sceVu0CopyVector(Vec *, Vec *);
f32 Vec_Distance(Vec *, Vec *);
void EnemyScr_Event2015(s8 *, u8, s32, s32);

extern Vec zero_vec_003139A0;
extern Mtx matrix_from_data_001F2170;
extern s32 **player_sbss_002022BC;

static inline Actor *find(u16 id) {
    s32 it = 0;
    Actor *p;

    for (p = ActorList_Next(&it); p; p = ActorList_Next(&it)) {
        if (p->id != 0 && (u16)Enemy_GetCurrentParamIdx(p) == id) {
            return p;
        }
    }
    return 0;
}

static inline f32 wrapAngle(f32 a) {
    f32 bias;
    f32 offset;
    f32 remainder;

    if (PI + a < 0.0f) {
        bias = TWO_PI;
    } else {
        bias = 0.0f;
    }
    offset = PI + (f32)a;
    remainder = offset - (TWO_PI * (s32)(INV_TWO_PI * offset));
    return (remainder + bias) - PI;
}

static inline void orbit(Vec *v, f32 t, Actor *p, FxParticle *o) {
    Mtx m;
    f32 a = PI * t;

    v->y = 100.0f * Angle_Wrap2PiB(a);
    v->z = 0.0f;
    v->w = 1.0f;
    sceVu0RotMatrixY(wrapAngle(a), &m, &matrix_from_data_001F2170);
    sceVu0ApplyMatrix(v, &m, v);
    sceVu0AddVector(v, Enemy_Ptr6F0(p), v);
    v->y += o->unk_50.y;
    v->w = 1.0f;
}

static inline s32 ok(void) {
    return player_sbss_002022BC && *player_sbss_002022BC;
}

void FxProc_ChaseEnemy(FxParticle *o, f32 dt) {
    ST st;
    u16 id;
    Actor *p;
    s32 done;
    s32 s;
    f32 sp;
    f32 r;
    f32 h;
    f32 t;
    Vec v;
    Vec d;

    st.w = o->unk_A8;
    id = (u32)o->unk_B0.z;
    if (id) {
        p = find(id);
    } else {
        p = 0;
    }
    if (p == 0) {
        o->life = (f32)(u32)(o->b1 = 0);
        return;
    }
    s = ((volatile ST *)&st)->f.s;
    switch (s) {
    case 0:
        o->vel.x = 0.0f;
        o->vel.y = -100.0f;
        o->vel.z = 0.0f;
        o->vel.w = 0.0f;
        done = 2.0f < o->unk_B0.y;
        if (done) {
            sceVu0CopyVector(&o->vel, &zero_vec_003139A0);
        }
        break;
    case 1:
    case 2:
    case 3:
    case 4:
        sp = o->unk_60[0];
        r = o->unk_60[2];
        h = o->unk_60[3];
        t = o->unk_B0.y;
        switch (s) {
        case 0:
        case 1:
        case 2:
            v.x = r;
            orbit(&v, t, p, o);
            break;
        case 3:
            v.x = 2.0f * r;
            orbit(&v, t, p, o);
            break;
        case 4:
            sceVu0CopyVector(&v, Enemy_Ptr6F0(p));
            break;
        }
        sp *= dt;
        sceVu0SubVector(&d, &v, &o->pos);
        if (sp < sqrtf(sceVu0InnerProduct(&d, &d))) {
            sceVu0Normalize(&d, &d);
            sceVu0ScaleVector(&d, &d, sp);
        }
        sceVu0AddVector(&o->pos, &o->pos, &d);
        sceVu0CopyVector(&o->vel, &zero_vec_003139A0);
        if (s == 1) {
            done = Vec_Distance((Vec *)(&v), &o->pos) < 300.0f;
        }
        if (s == 2) {
            done = h < o->unk_B0.y;
        }
        if (s == 3) {
            done = 1.8f * r < Vec_Distance((Vec *)(Enemy_Ptr6F0(p)), &o->pos);
        }
        if (s == 4) {
            done = Vec_Distance((Vec *)(Enemy_Ptr6F0(p)), &o->pos) < 100.0f;
            if (done) {
                EnemyScr_Event2015(p, ok() ? **player_sbss_002022BC : 0, 3, 0);
                o->life = (f32)(u32)(o->b1 = 0);
            }
        }
        break;
    }
    if (done) {
        st.f.s++;
        o->unk_B0.y = 0.0f;
    } else {
        o->unk_B0.y += dt;
    }
    o->unk_A8 = st.w;
}
