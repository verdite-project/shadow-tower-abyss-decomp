#include "m2c.h"
#include "game/effect.h"
#include "game/input.h"
#include "game/math.h"
#include "game/player.h"
#include "game/data.h"
#include "game/enemy.h"
#include "sdk/libvu0.h"
#include "sdk/string.h"
#include "sdk/math.h"
#include "game/collision.h"
#include "game/core.h"
#include "game/map_object.h"
#include "game/entity.h"

typedef union {
    u64 d;
    struct {
        u8 b0 : 1;
        u8 b1 : 1;
        u8 b2 : 1;
        u8 b3 : 1;
        u8 b4 : 1;
        u8 b5 : 1;
        u8 b6 : 1;
        u8 b7 : 1;
    } b;
} F;

/* a view of MdlInst, not merged */
typedef struct {
    u8 pad[6];
    u16 h6;
    u8 pad8[0x1C];
    u8 lo : 6;
    u8 c : 2;
    u8 pad25[0xB];
    Vec x30;
} Hdr;

typedef struct {
    u8 pad[0x2A];
    u8 x2A;
    u8 pad2B;
    u8 t : 3;
} Res_Actor_UpdateBones;

/* a view of ActorBody, not merged */
typedef struct {
    u8 pad[0x180];
    u8 x180[0x1C];
    s8 *x19C;
    u8 pad1A0[8];
    Hdr *x1A8;
} Sub;

/* a view of Actor, not merged */
typedef struct {
    u8 pad[0x9A];
    u8 x9A[0x47E];
    Sub *x518;
} A;

typedef struct {
    u8 pad[0x2AD];
    u8 lo : 3;
    u8 b3 : 1;
} Q_Actor_UpdateBones;

typedef struct {
    u8 pad[6];
    u16 n;
} H;

typedef struct {
    Vec a;
    Vec b;
    u8 pad20[4];
    s32 x24;
    u8 pad28[0x18];
} Big;

typedef struct {
    u128 q[3];
} R3;

typedef struct {
    u8 pad[0x2C];
    u8 lo : 3;
    u8 x2Cr : 5;
    u8 b0 : 5;
    u8 b5 : 1;
} El_Combat_TraceWeaponHit;

typedef struct {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 rest : 6;
} BFa;

typedef struct {
    s8 pad[0x31];
    BFa f31;
} A2;

typedef struct {
    s32 a, b, c;
    f32 dist;
    s8 pad[0x3C - 0x10];
} R;

typedef struct {
    u8 pad[0x40];
    Vec a, b, c, d;
} Ent_Combat_UpdateAttack;

typedef struct {
    Vec a, b;
    f32 m[4][4];
    Vec pad;
} Buf;

typedef struct {
    u8 r : 7;
    u8 b7 : 1;
} F7;

typedef struct {
    u8 pad[0xE];
    u16 xE;
} E;

typedef struct {
    u8 pad[0x20];
    u8 x20;
    u8 pad21[0x27];
    s32 x48;
} Hit_Actor_ProcessHitEvents;

/* a view of MapObjArea, not merged */
typedef struct {
    u8 pad[0x8C];
    s16 x8C;
    u8 pad8E[0x1E];
    Hit_Actor_ProcessHitEvents *xAC;
    Hit_Actor_ProcessHitEvents *xB0;
} Obj;

typedef struct {
    u8 pad[0xC0];
    MapObjArea *xC0;
    Hit_Actor_ProcessHitEvents *xC4;
    Hit_Actor_ProcessHitEvents *xC8;
    Hit_Actor_ProcessHitEvents *xCC;
    u8 padD0[0x40];
    s32 x110;
    s32 x114;
} St;

typedef struct {
    u8 pad[0xC];
    u8 lo : 4;
    u8 hi : 4;
    u8 t : 3;
} Ev;

typedef struct {
    u8 pad[0x2AC];
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 b4 : 1;
    u8 b5 : 1;
} Sub4B0;

/* a view of ActorBody, not merged */
typedef struct {
    u8 pad[0xB4];
    u8 xB4;
    u8 xB5;
} Q_Actor_ResolveGround;

typedef struct {
    u128 q[2];
} SegQ;

/* a view of ActorCtl, not merged */
typedef struct {
    u8 pad0[0x10];
    f32 *x10;
    u8 pad14[4];
    Q_Actor_ResolveGround *x18;
    u8 pad1C[0x10];
    s8 *x2C;
    u8 pad30[0x10];
    Vec x40;
    u8 pad50[0x60];
    Rec20D xB0;
    Rec40b xD0;
} P;

typedef struct {
    f32 f;
    u8 pe[316];
} El_Actor_ResolveGround;

typedef struct {
    u8 pd[564];
    El_Actor_ResolveGround e[4];
} Tb;

typedef union {
    s32 raw[0x14];
    Rec10C v;
} U_gActorData_001F1C80;

extern U_gActorData_001F1C80 actor_data_001F1C80;
extern Mtx matrix_from_data_001F2170;
extern f32 D_00222A48[];
extern MapObjArea **map_sbss_00201E80[2];
extern F7 D_00222A51[];
extern s16 script_data_001F1C50[];

extern s16 actor_data_001F1C30[0x10] __attribute__((aligned(4)));
extern s16 actor_data_001F1C10[0x10] __attribute__((aligned(4)));
s32 Player_GetBody(void);
u8 Enemy_Get81(void *);
s32 Enemy_GetCollider(Actor *, u8, Vec **, Vec **);
s32 Enemy_GetPositionPtr(void *);
/* The definition returns u8 (lbu); this unit compares the result at s32, and a u8
   result or a cast or a local changes the code here. */
s32 Enemy_IsAiDisabled(void);
s32 Enemy_IsDead(Actor *);
u8 Ent_GetTypeByte(u16 *);
u8 EnemyScr_Event2001(Actor *, u8);
void EnemyScr_Event200B(s8 *, u8);
void EnemyScr_Event200COnHit(s8 *, u8, u8);
void Player_OnHitEnemy(s8 *, s32, s32, u8);
Actor *ActorList_Next(s32 *);
void Actor_ClosestOnSegment(f32, f32 *, f32 *, Vec *, Vec *);
void Draw_ShadowDisc(void *);
void *Player_GetPosition(void);
s8 *Attack_SpawnSfx(s32, s8 *, s32, f32, u8, Rec10a *, s32, s32);
void Attack_PlaySe(void *, u8, void *, void *, s32);
s32 Enemy_GetAttachMatrix(s8 *, ActorCtl *, void *);
s32 Enemy_GetRotationPtr(void *);
E *MapObj_FindCollider(MapObjArea *, void *);
Hit_Actor_ProcessHitEvents *MapObj_GetSection(MapObjArea *, void *, Hit_Actor_ProcessHitEvents **);

/* .data */
s16 actor_data_001F1C60[0x8] = { 0x1f9, 0x1fa, 0x1fb, 0x1f9, 0x1fa, 0x1fb, 0, 0 };

static inline void rot(Vec *o, Vec *a, Vec *v, f32 c, f32 s, f32 t) {
    o->x = v->x * (c + t * (a->x * a->x)) + v->y * (t * (a->y * a->x) - a->z * s) +
           v->z * (t * (a->z * a->x) + a->y * s);
    o->y = v->x * (t * (a->y * a->x) + a->z * s) + v->y * (c + t * (a->y * a->y)) +
           v->z * (t * (a->z * a->y) - a->x * s);
    o->z = v->x * (t * (a->z * a->x) - a->y * s) + v->y * (t * (a->z * a->y) + a->x * s) +
           v->z * (c + t * (a->z * a->z));
}

void Actor_BuildLookMatrix(s8 *a0, Vec *mat) {
    Vec e;
    Rec10C up;
    Vec m[4];
    Vec t80;
    Vec t70;
    f32 d;
    f32 r;

    up = actor_data_001F1C80.v;
    sceVu0SubVector(&m[2], &mat[3], ((Vec *)Player_GetBody()));
    sceVu0Normalize(&m[2], &m[2]);
    sceVu0Normalize(&e, &mat[2]);
    d = sceVu0InnerProduct(&e, &m[2]);
    if (d < 0.0f) {
        sceVu0ScaleVector(&t80, &e, -2.0f * d);
        sceVu0AddVector(&m[2], &m[2], &t80);
        sceVu0Normalize(&m[2], &m[2]);
        d = sceVu0InnerProduct(&e, &m[2]);
    }
    if (d < 0.5f) {
        sceVu0OuterProduct(&t70, &e, &m[2]);
        sceVu0Normalize(&t70, &t70);
        rot(&m[2], &t70, &e, 0.5f, 0.8660254f, 0.5f);
        sceVu0Normalize(&m[2], &m[2]);
    }
    sceVu0OuterProduct(&m[0], &up.v, &m[2]);
    sceVu0Normalize(&m[0], &m[0]);
    sceVu0OuterProduct(&m[1], &m[2], &m[0]);
    sceVu0CopyVector(&m[3], &mat[3]);
    m[0].w = 0.0f;
    m[1].w = 0.0f;
    m[2].w = 0.0f;
    sceVu0ScaleVector(&m[0], &m[0], sqrtf(sceVu0InnerProduct(&mat[0], &mat[0])));
    sceVu0ScaleVector(&m[1], &m[1], sqrtf(sceVu0InnerProduct(&mat[1], &mat[1])));
    sceVu0ScaleVector(&m[2], &m[2], sqrtf(sceVu0InnerProduct(&mat[2], &mat[2])));
    r = Enemy_Get5CC(a0);
    sceVu0CopyVector(&m[3], &mat[3]);
    Mtx_LerpScaled(mat, mat, m, 1.0f - r);
}

void Actor_UpdateBones(Actor *a_in) {
    A *a = (A *)a_in;
    F f0;
    F pf;
    F f;
    MdlBone *bones;
    u8 done;
    u8 i;
    MdlBone *b;
    u8 *s7;
    u8 c;
    Hdr *h;

    done = 0;
    h = a->x518->x1A8;
    s7 = a->x518->x180;
    bones = (MdlBone *)((u8 *)((s32)h + 0x40) + sfx_all_sbss_00201F2C * (h->h6 * 0x140 + 0x200) +
                        0xC0);
    c = h->c;
    if (c) {
        h->c--;
    }
    sceVu0CopyMatrix(bones, &matrix_from_data_001F2170);
    sceVu0AddVector(&bones->m.m[3], &bones->m.m[3], &h->x30);
    sceVu0CopyVector(Enemy_Ptr6E0(a), &bones->m.m[3]);
    sceVu0CopyVector(Enemy_Ptr6F0(a), &bones->m.m[3]);
    f0.d = bones->x138;
    f0.b.b5 = 0;
    f0.b.b2 = 0;
    if (f0.b.b4) {
        f0.b.b5 = 1;
    }
    if (f0.b.b1) {
        f0.b.b2 = 1;
    }
    bones->x138 = f0.d;
    for (i = 1; i < h->h6 + 1; i++) {
        b = &bones[i];
        f.d = b->x138;
        pf.d = bones[b->parent].x138;
        f.b.b5 = 0;
        f.b.b2 = 0;
        if (f.b.b4) {
            f.b.b5 = 1;
        }
        if (f.b.b1) {
            f.b.b2 = 1;
        }
        if (!f.b.b6) {
            u8 k;
            Res_Actor_UpdateBones *r;

            sceVu0MulMatrix(b, &bones[b->parent], &b->base);
            if (pf.b.b5) {
                f.b.b5 = 1;
            }
            if (pf.b.b2) {
                f.b.b2 = 1;
            }
            b->x138 = f.d;
            k = b->index;
            r = (Res_Actor_UpdateBones *)Enemy_GetPartValue(a, a->x9A[k]);
            if (r->x2A == k) {
                if (r->t == 2) {
                    if (done == 0) {
                        sceVu0CopyVector(Enemy_Ptr6E0(a), &b->m.m[3]);
                    }
                    sceVu0CopyVector(Enemy_Ptr6F0(a), &b->m.m[3]);
                }
                if (r->t == 5) {
                    if (((Q_Actor_UpdateBones *)*(s8 **)(s7 + 0x1C))->b3) {
                        Actor_BuildLookMatrix(a, b);
                    }
                    sceVu0CopyVector(Enemy_Ptr6E0(a), &b->m.m[3]);
                    done = 1;
                }
            }
        } else {
            u8 k;
            Res_Actor_UpdateBones *r;

            sceVu0MulMatrix(b, &b->x40, &b->base);
            b->x138 = f.d;
            k = b->index;
            r = (Res_Actor_UpdateBones *)Enemy_GetPartValue(a, a->x9A[k]);
            if (r->x2A == k && r->t == 5) {
                sceVu0CopyVector(Enemy_Ptr6E0(a), &bones[b->parent].m.m[3]);
                done = 1;
            }
        }
    }
}

void Actor_SpawnEffect(s8 *arg0, s8 *arg1, s8 *arg2, s8 *arg3) {
    s8 *v;
    s32 id;
    f32 k;

    if (arg0 == NULL) {
        return;
    }
    if (arg1 == NULL) {
        v = Map_GetDefaultLight();
    } else {
        id = -1;
        if (Ent_IsNull0(arg0)) {
            if (arg2 != NULL) {
                id = M2C_FIELD(arg2, s8 *, 0x25);
            } else if (arg3 != NULL) {
                id = M2C_FIELD(arg3, s8 *, 0x22);
            }
        } else if (arg2 != NULL && ((u64)((s64)M2C_FIELD(arg2, u8 *, 0x28) << 58) >> 63)) {
            id = M2C_FIELD(arg2, s8 *, 0x25);
        } else if (arg3 != NULL && ((u64)((s64)M2C_FIELD(arg3, u8 *, 0x24) << 58) >> 63)) {
            id = M2C_FIELD(arg3, s8 *, 0x22);
        }
        v = Map_FindSfxEntry(arg1, id);
        if (v == NULL) {
            v = Map_GetDefaultLight();
        }
    }
    if (v != NULL) {
        if ((M2C_FIELD(arg0, u8 *, 0x5B3) & 3) < 3) {
            M2C_FIELD(arg0, f32 *, 0x550) = M2C_FIELD(v, f32 *, 0x10);
            M2C_FIELD(arg0, f32 *, 0x554) = M2C_FIELD(v, f32 *, 0x14);
            M2C_FIELD(arg0, f32 *, 0x558) = M2C_FIELD(v, f32 *, 0x18);
            M2C_FIELD(arg0, f32 *, 0x55C) = M2C_FIELD(v, f32 *, 0x1C);
            M2C_FIELD(arg0, f32 *, 0x560) = M2C_FIELD(v, f32 *, 0x20);
            M2C_FIELD(arg0, f32 *, 0x564) = M2C_FIELD(v, f32 *, 0x24);
            M2C_FIELD(arg0, f32 *, 0x568) = M2C_FIELD(v, f32 *, 0x28);
            M2C_FIELD(arg0, f32 *, 0x56C) = M2C_FIELD(v, f32 *, 0x2C);
            M2C_FIELD(arg0, f32 *, 0x570) = M2C_FIELD(v, f32 *, 0x30);
        } else {
            M2C_FIELD(arg0, f32 *, 0x550) =
                    M2C_FIELD(arg0, f32 *, 0x550) +
                    D_00222A48[0] * (M2C_FIELD(v, f32 *, 0x10) - M2C_FIELD(arg0, f32 *, 0x550));
            M2C_FIELD(arg0, f32 *, 0x554) =
                    M2C_FIELD(arg0, f32 *, 0x554) +
                    D_00222A48[0] * (M2C_FIELD(v, f32 *, 0x14) - M2C_FIELD(arg0, f32 *, 0x554));
            M2C_FIELD(arg0, f32 *, 0x558) =
                    M2C_FIELD(arg0, f32 *, 0x558) +
                    D_00222A48[0] * (M2C_FIELD(v, f32 *, 0x18) - M2C_FIELD(arg0, f32 *, 0x558));
            M2C_FIELD(arg0, f32 *, 0x55C) =
                    M2C_FIELD(arg0, f32 *, 0x55C) +
                    D_00222A48[0] * (M2C_FIELD(v, f32 *, 0x1C) - M2C_FIELD(arg0, f32 *, 0x55C));
            M2C_FIELD(arg0, f32 *, 0x560) =
                    M2C_FIELD(arg0, f32 *, 0x560) +
                    D_00222A48[0] * (M2C_FIELD(v, f32 *, 0x20) - M2C_FIELD(arg0, f32 *, 0x560));
            M2C_FIELD(arg0, f32 *, 0x564) =
                    M2C_FIELD(arg0, f32 *, 0x564) +
                    D_00222A48[0] * (M2C_FIELD(v, f32 *, 0x24) - M2C_FIELD(arg0, f32 *, 0x564));
            M2C_FIELD(arg0, f32 *, 0x568) =
                    M2C_FIELD(arg0, f32 *, 0x568) +
                    D_00222A48[0] * (M2C_FIELD(v, f32 *, 0x28) - M2C_FIELD(arg0, f32 *, 0x568));
            M2C_FIELD(arg0, f32 *, 0x56C) =
                    M2C_FIELD(arg0, f32 *, 0x56C) +
                    D_00222A48[0] * (M2C_FIELD(v, f32 *, 0x2C) - M2C_FIELD(arg0, f32 *, 0x56C));
            M2C_FIELD(arg0, f32 *, 0x570) =
                    M2C_FIELD(arg0, f32 *, 0x570) +
                    D_00222A48[0] * (M2C_FIELD(v, f32 *, 0x30) - M2C_FIELD(arg0, f32 *, 0x570));
        }
    }
}

void Actor_OffsetColliders(Actor *a, Vec *m) {
    Vec *p[4];
    Vec *q[4];
    u8 i;
    u8 n;
    H *h;
    s8 *e;

    n = Enemy_Get81(a);
    m->w = 0.0f;
    for (i = 0; i < n; i++) {
        p[0] = 0;
        q[0] = 0;
        if ((u8)Enemy_GetCollider(a, i, p, q)) {
            sceVu0AddVector(p[0], p[0], m);
        }
    }
    h = a->body->ctl.inst;
    e = (s8 *)((s32)h + 0x40) + sfx_all_sbss_00201F2C * (h->n * 0x140 + 0x200) + 0xC0;
    sceVu0AddVector(((Vec *)(e + 0x1F0)), ((Vec *)(e + 0x1F0)), m);
    i = 1;
    if (i < h->n + 1) {
        e += 0x140;
        do {
            if (!((Flags8 *)(e + 0x138))->f.b6) {
                sceVu0AddVector(((Vec *)(e + 0x30)), ((Vec *)(e + 0x30)), m);
            }
            e += 0x140;
            i++;
        } while (i < h->n + 1);
    }
}

s32 Actor_CollideCapsules(Actor *a, Actor *b, CollisionVector out) {
    Vec *aEnd[4];
    Vec *bEnd[4];
    Vec *aStart[4];
    Vec *bStart[4];
    f32 value;
    f32 penetration;
    Vec segment;
    Vec separation;
    Vec samplePosition;
    Vec contact;
    Vec offset;
    Vec lower;
    Vec upper;
    u8 countB;
    u8 countA;
    f32 length;
    u8 j;
    f32 radiusSquared;
    u32 sampleCount;
    f32 radius;
    u8 i;
    u32 sample;

    countA = Enemy_Get81(a);
    countB = Enemy_Get81(b);
    for (i = 0; i < countA; i++) {
        Enemy_GetCollider(a, i, aEnd, aStart);
        sceVu0SubVector(&segment, aEnd[0], aStart[0]);
        length = sqrtf(sceVu0InnerProduct(&segment, &segment));
        if (!(length <= 0.9f * aEnd[0]->w)) {
            sampleCount = (u32)(length / (0.9f * aEnd[0]->w)) + 1;
            if (sampleCount > 6) {
                sampleCount = 6;
            }
            for (j = 0; j < countB; j++) {
                Enemy_GetCollider(b, j, bEnd, bStart);
                value = aEnd[0]->w + bEnd[0]->w;
                radius = value;
                for (sample = 0; sample < sampleCount; sample = (u8)(sample + 1)) {
                    radiusSquared = radius * radius;
                    value = u2f(sample) / u2f(sampleCount);
                    sceVu0ScaleVector(&samplePosition, &segment, value);
                    sceVu0AddVector(&samplePosition, &samplePosition, aStart[0]);
                    sceVu0SubVector(&separation, bEnd[0], &samplePosition);
                    separation.y = 0.0f;
                    if (sceVu0InnerProduct(&separation, &separation) - radiusSquared <= 0.0f) {
                        Player_GetPosB(&lower);
                        Player_GetPos(&upper);
                        if (samplePosition.y < lower.y) {
                            if (samplePosition.y < lower.y - radius) {
                                continue;
                            }
                            sceVu0CopyVector(&contact, &lower);
                        } else if (!(samplePosition.y <= upper.y)) {
                            if (!(samplePosition.y <= upper.y + radius)) {
                                continue;
                            }
                            sceVu0CopyVector(&contact, &upper);
                        } else {
                            sceVu0CopyVector(&contact, &lower);
                            contact.y = samplePosition.y;
                        }
                        sceVu0SubVector(&separation, &contact, &samplePosition);
                        penetration = sqrtf(sceVu0InnerProduct(&separation, &separation));
                        penetration = radius - penetration;
                        if (!(penetration <= 0.0f)) {
                            sceVu0ScaleVector(&offset, &segment, value);
                            sceVu0SubVector(out, aEnd[0], &contact);
                            sceVu0Normalize(out, out);
                            sceVu0ScaleVector(out, out, 1.0f + penetration);
                            sceVu0AddVector(out, out, &offset);
                            out->w = 0.0f;
                            return 1;
                        }
                    }
                }
            }
        } else {
            Vec shortSeparation;
            Vec shortContact;
            Vec shortLower;
            Vec shortUpper;

            for (j = 0; j < countB; j++) {
                Enemy_GetCollider(b, j, bEnd, bStart);
                radius = aEnd[0]->w + bEnd[0]->w;
                sceVu0SubVector(&shortSeparation, bEnd[0], aEnd[0]);
                shortSeparation.y = 0.0f;
                if (sceVu0InnerProduct(&shortSeparation, &shortSeparation) - radius * radius <=
                        0.0f) {
                    Player_GetPosB(&shortLower);
                    Player_GetPos(&shortUpper);
                    if (aEnd[0]->y < shortLower.y) {
                        if (aEnd[0]->y < shortLower.y - radius) {
                            continue;
                        }
                        sceVu0CopyVector(&shortContact, &shortLower);
                    } else if (!(aEnd[0]->y <= shortUpper.y)) {
                        if (!(aEnd[0]->y <= shortUpper.y + radius)) {
                            continue;
                        }
                        sceVu0CopyVector(&shortContact, &shortUpper);
                    } else {
                        sceVu0CopyVector(&shortContact, &shortLower);
                        shortContact.y = aEnd[0]->y;
                    }
                    sceVu0SubVector(&shortSeparation, &shortContact, aEnd[0]);
                    radius = radius - sqrtf(sceVu0InnerProduct(&shortSeparation, &shortSeparation));
                    if (!(radius <= 0.0f)) {
                        sceVu0SubVector(out, aEnd[0], &shortContact);
                        sceVu0Normalize(out, out);
                        sceVu0ScaleVector(out, out, 1.0f + radius);
                        out->w = 0.0f;
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

s32 Actor_CollideCapsulesB(Actor *a, Actor *b, CollisionVector out) {
    Vec *aEnd[4];
    Vec *bEnd[4];
    Vec *aStart[4];
    Vec *bStart[4];
    Vec segment;
    Vec separation;
    Vec sampleOffset;
    Vec top;
    Vec bottom;
    Vec contact;
    Vec offset;
    Vec shortSeparation;
    Vec shortTop;
    Vec shortBottom;
    Vec shortContact;
    u8 i;
    u8 j;
    u32 sampleCount;
    u32 sample;
    u8 countB;
    u8 countA;
    f32 radiusSquared;
    f32 penetration;
    f32 sampleFraction;
    f32 radius;
    f32 length;
    f32 value;

    countA = Enemy_Get81(a);
    countB = Enemy_Get81(b);
    for (i = 0; i < countA; i++) {
        Enemy_GetCollider(a, i, aEnd, aStart);
        sceVu0SubVector(&segment, aEnd[0], aStart[0]);
        length = sqrtf(sceVu0InnerProduct(&segment, &segment));
        if (!(length <= 0.9f * aEnd[0]->w)) {
            sampleCount = (u32)(length / (0.9f * aEnd[0]->w)) + 1;
            if (sampleCount > 6) {
                sampleCount = 6;
            }
            for (j = 0; j < countB; j++) {
                Enemy_GetCollider(b, j, bEnd, bStart);
                value = aEnd[0]->w + bEnd[0]->w;
                radius = value;
                for (sample = 0; sample < sampleCount; sample = (u8)(sample + 1)) {
                    radiusSquared = radius * radius;
                    Player_GetHeadPos(&top);
                    Player_SetPosition(&bottom);
                    value = u2f(sample) / u2f(sampleCount);
                    sampleFraction = value;
                    sceVu0ScaleVector(&sampleOffset, &segment, sampleFraction);
                    sceVu0AddVector(&top, &sampleOffset, &top);
                    sceVu0AddVector(&bottom, &sampleOffset, &bottom);
                    sceVu0AddVector(&sampleOffset, &sampleOffset, aStart[0]);
                    sceVu0SubVector(&separation, bEnd[0], &sampleOffset);
                    separation.y = 0.0f;
                    if (sceVu0InnerProduct(&separation, &separation) - radiusSquared <= 0.0f) {
                        if (bEnd[0]->y < top.y) {
                            if (bEnd[0]->y < top.y - radius) {
                                continue;
                            }
                            sceVu0CopyVector(&contact, &top);
                        } else if (!(bEnd[0]->y <= bottom.y)) {
                            if (!(bEnd[0]->y <= bottom.y + radius)) {
                                continue;
                            }
                            sceVu0CopyVector(&contact, &bottom);
                        } else {
                            sceVu0CopyVector(&contact, &top);
                            contact.y = bEnd[0]->y;
                        }
                        sceVu0SubVector(&separation, bEnd[0], &contact);
                        penetration = sqrtf(sceVu0InnerProduct(&separation, &separation));
                        penetration = radius - penetration;
                        if (!(penetration <= 0.0f)) {
                            sceVu0ScaleVector(&offset, &segment, sampleFraction);
                            sceVu0SubVector(out, &contact, bEnd[0]);
                            sceVu0Normalize(out, out);
                            sceVu0ScaleVector(out, out, 1.0f + penetration);
                            sceVu0AddVector(out, out, &offset);
                            out->w = 0.0f;
                            return 1;
                        }
                    }
                }
            }
        } else {
            for (j = 0; j < countB; j++) {
                Enemy_GetCollider(b, j, bEnd, bStart);
                radius = aEnd[0]->w + bEnd[0]->w;
                Player_GetPosB(&shortTop);
                Player_GetPos(&shortBottom);
                sceVu0SubVector(&shortSeparation, bEnd[0], aEnd[0]);
                shortSeparation.y = 0.0f;
                if (sceVu0InnerProduct(&shortSeparation, &shortSeparation) - radius * radius <=
                        0.0f) {
                    if (bEnd[0]->y < shortTop.y) {
                        if (bEnd[0]->y < shortTop.y - radius) {
                            continue;
                        }
                        sceVu0CopyVector(&shortContact, &shortTop);
                    } else if (!(bEnd[0]->y <= shortBottom.y)) {
                        if (!(bEnd[0]->y <= shortBottom.y + radius)) {
                            continue;
                        }
                        sceVu0CopyVector(&shortContact, &shortBottom);
                    } else {
                        sceVu0CopyVector(&shortContact, &shortTop);
                        shortContact.y = bEnd[0]->y;
                    }
                    sceVu0SubVector(&shortSeparation, bEnd[0], &shortContact);
                    radius = radius - sqrtf(sceVu0InnerProduct(&shortSeparation, &shortSeparation));
                    if (!(radius <= 0.0f)) {
                        sceVu0SubVector(out, &shortContact, bEnd[0]);
                        sceVu0Normalize(out, out);
                        sceVu0ScaleVector(out, out, 1.0f + radius);
                        out->w = 0.0f;
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

static inline s32 hit(f32 g) {
    return g <= 0.0f;
}

s32 Actor_PushApart(Actor *a, Actor *b, Vec *out) {
    Vec *p[4];
    Vec *p2[4];
    Vec *q[4];
    Vec *q2[4];
    Vec d;
    Vec e;
    Vec c;
    Vec m;
    Vec h;
    u8 n0;
    u8 n1;
    u8 i;
    u8 k;
    u32 steps;
    u32 j;
    f32 len;
    f32 t;
    f32 r;
    f32 g;
    f32 f;
    Vec *pa;
    Vec *pb;

    n0 = Enemy_Get81(a);
    n1 = Enemy_Get81(b);
    for (i = 0; i < n0; i++) {
        Enemy_GetCollider(a, i, p, q);
        sceVu0SubVector(&d, p[0], q[0]);
        len = sqrtf(sceVu0InnerProduct(&d, &d));
        t = 0.9f * p[0]->w;
        if (!(len <= t)) {
            steps = (u32)(len / t) + 1;
            if (steps > 6) {
                Ent_IsNull0(a);
                steps = 6;
            }
            for (k = 0; k < n1; k++) {
                Enemy_GetCollider(b, k, p2, q2);
                r = p[0]->w + p2[0]->w;
                for (j = 0; j < steps; j = (u8)(j + 1)) {
                    f = u2f(j) / u2f(steps);
                    sceVu0ScaleVector(&c, &d, f);
                    sceVu0AddVector(&c, &c, q[0]);
                    sceVu0SubVector(&e, p2[0], &c);
                    g = sqrtf(sceVu0InnerProduct(&e, &e)) - r;
                    if (!(g <= 0.0f) == 0) {
                        pa = (Vec *)Enemy_GetPositionPtr((void *)(a));
                        pb = (Vec *)Enemy_GetPositionPtr((void *)(b));
                        sceVu0ScaleVector(&m, &d, f - 1.0f);
                        sceVu0AddVector(out, pa, &m);
                        sceVu0SubVector(out, pb, out);
                        sceVu0Normalize(out, out);
                        sceVu0ScaleVector(out, out, g * p[0]->w / r);
                        sceVu0AddVector(out, out, &m);
                        *(s32 *)&out->w = 0;
                        return 1;
                    }
                }
            }
        } else {
            for (k = 0; k < n1; k++) {
                Enemy_GetCollider(b, k, p2, q2);
                r = p[0]->w + p2[0]->w;
                sceVu0SubVector(&h, p2[0], p[0]);
                t = sqrtf(sceVu0InnerProduct(&h, &h)) - r;
                if (!(t <= 0.0f) == 0) {
                    pa = (Vec *)Enemy_GetPositionPtr((void *)(a));
                    pb = (Vec *)Enemy_GetPositionPtr((void *)(b));
                    sceVu0SubVector(out, pb, pa);
                    sceVu0Normalize(out, out);
                    out->x *= t * p[0]->w / r;
                    out->y *= t * p[0]->w / r;
                    out->z *= t * p[0]->w / r;
                    *(s32 *)&out->w = 0;
                    return 1;
                }
            }
        }
    }
    return 0;
}

u8 Actor_CollideSegment(Actor *a, u8 i, s32 m2, s32 m1, Vec *out, u8 n) {
    Vec *p[4];
    Vec *q[4];
    Vec d;
    Vec c[2];
    Big b;
    Vec e;
    u8 ok;
    u32 j;
    u32 steps;
    f32 len;
    f32 t;
    f32 f;

    ok = 0;
    p[0] = 0;
    q[0] = 0;
    if ((u8)Enemy_GetCollider(a, i, p, q)) {
        sceVu0SubVector(&d, p[0], q[0]);
        len = sqrtf(sceVu0InnerProduct(&d, &d));
        t = 0.9f * p[0]->w;
        if (!(len <= t)) {
            steps = (u32)(len / t) + 1;
            if (steps > 8) {
                steps = 8;
            }
            for (j = n; j <= steps; j++) {
                f = (f32)j / (f32)steps;
                sceVu0ScaleVector(c, &d, f);
                sceVu0AddVector(c, c, q[0]);
                c[0].w = p[0]->w;
                memset(&b, 0, 0x40);
                if ((&map_sbss_00201E80)[2]) {
                    Enemy_RaycastMapA((O *)(*(s32 *)(&map_sbss_00201E80)[2]), (Out *)(&b),
                            (Rec20B *)(c), m2, m1);
                }
                if ((&map_sbss_00201E80)[3]) {
                    Enemy_RaycastMapA((O *)(*(s32 *)(&map_sbss_00201E80)[3]), (Out *)(&b),
                            (Rec20B *)(c), m2, m1);
                }
                if (b.x24) {
                    sceVu0ScaleVector(&e, &d, f - 1.0f);
                    sceVu0ScaleVector(out, &b.b, c[0].w);
                    sceVu0AddVector(out, out, &b.a);
                    sceVu0SubVector(out, out, c);
                    sceVu0AddVector(out, out, &e);
                    ok = 1;
                    break;
                }
            }
        } else {
            sceVu0CopyVector(c, p[0]);
            memset(&b, 0, 0x40);
            if ((&map_sbss_00201E80)[2]) {
                Enemy_RaycastMapA(
                        (O *)(*(s32 *)(&map_sbss_00201E80)[2]), (Out *)(&b), (Rec20B *)(c), m2, m1);
            }
            if ((&map_sbss_00201E80)[3]) {
                Enemy_RaycastMapA(
                        (O *)(*(s32 *)(&map_sbss_00201E80)[3]), (Out *)(&b), (Rec20B *)(c), m2, m1);
            }
            if (b.x24) {
                sceVu0ScaleVector(out, &b.b, c[0].w);
                sceVu0AddVector(out, out, &b.a);
                sceVu0SubVector(out, out, c);
                ok = 1;
            }
        }
    }
    return ok;
}

static inline u8 can(Actor *a0, Actor *a2) {
    if (Ent_IsNull0(a0)) {
        if (Ent_IsNull0(a2)) {
            return 0;
        }
        return 1;
    }
    return EnemyScr_Event2001(a0, Ent_GetTypeByte(a2));
}

s32 Combat_TraceWeaponHit(Actor *a0, s8 *a1, Actor *a2, Res_Combat_TraceWeaponHit *a3) {
    Res_Combat_TraceWeaponHit r;
    Rec20 sg;
    Vec v;
    s32 best;
    s32 n;
    s32 i;
    El_Combat_TraceWeaponHit *e;
    s8 *q;
    u8 ok;
    u8 c;

    best = -1;
    n = a2->partCount;
    r.hit = 0;
    a3->hit = 0;
    a3->a.w = 2.0f;
    if (Enemy_IsAiDisabled()) {
        return best;
    }
    if (a0 == a2) {
        return best;
    }
    if (Enemy_IsDead(a2)) {
        return best;
    }
    if (Enemy_Get5B6b3(a2)) {
        return best;
    }
    if (Enemy_IsAiDisabled()) {
        ok = 0;
    } else {
        ok = can(a0, a2);
    }
    if (ok == 0) {
        return -1;
    }
    Coll_ClosestPointA(&sg, a1 + 0x60, a1 + 0x40);
    Enemy_CopyPosition(a2, &v);
    if (!Coll_CylinderVsSegment(&sg, &v, a2->def->radius, a2->def->height)) {
        return -1;
    }
    for (i = 0; i < n; i++) {
        e = (Res_Actor_UpdateBones *)Enemy_GetPartValue(a2, i);
        if (!e->b5) {
            continue;
        }
        if (e->lo == 2) {
            continue;
        }
        c = Ent_IsNull0(a2);
        if (c != (e->lo == 1)) {
            continue;
        }
        q = (s8 *)Enemy_GetPart(a2, i);
        if (*(u8 *)(q + 0x160) & 1) {
            continue;
        }
        Coll_SweepCapsules(&r, a1 + 0x60, a1 + 0x40, q + 0x20, q, 0.95f);
        if (r.hit && i != 0xFF && r.a.w < a3->a.w) {
            best = i;
            *(R3 *)a3 = *(R3 *)&r;
            a3->a.w = r.a.w;
        }
    }
    return best;
}

void Combat_ProcessHit(s8 *a0, A2 *a1, s8 *a2, s32 a3) {
    u8 r;
    u8 q;
    s32 out;

    if (Enemy_IsAiDisabled()) {
        return;
    }
    if (a2 == 0) {
        return;
    }
    if (Ent_IsNull0(a2)) {
        r = 1;
        if (Player_IsBusy()) {
            return;
        }
        if (a1->f31.b1) {
            Player_TakeMagicHit(a1);
        } else {
            r = (u8)Player_TakePhysicalHit(a1, a0);
        }
        if (a0 == 0) {
            return;
        }
        if (Ent_IsNull0(a0)) {
            return;
        }
        Enemy_Set5B0b6(a0, 0);
        if (r) {
            EnemyScr_Event200B(a0, Ent_GetTypeByte(a2));
        } else {
            Enemy_TryStartMoveMotion(a0);
        }
    } else {
        r = (u8)Combat_ApplyDamage(a2, a3, a1, Ent_GetTypeByte(a0), &out);
        q = Enemy_GetHpPercent(a2);
        EnemyScr_Event200COnHit(a2, Ent_GetTypeByte(a0), q);
        if (a0 == 0) {
            return;
        }
        if (!r) {
            return;
        }
        if (Ent_IsNull0(a0)) {
            if (a1->f31.b1) {
                Player_Nop(a2, out, a3, (u8)r - 1);
            } else {
                Player_OnHitEnemy(a2, out, a3, (u8)r - 1);
            }
        } else {
            Enemy_Set5B0b6(a0, 0);
            EnemyScr_Event200B(a0, Ent_GetTypeByte(a2));
        }
    }
}

void Combat_CheckAttackHits(s8 *arg0, s32 arg1, A2 *arg2) {
    s32 it;
    R r;
    f32 best;
    s8 *bestObj;
    s32 bestRes;
    s8 *cur;
    s32 res;

    if (Enemy_IsAiDisabled() == 0) {
        if (Ent_IsNull0(arg0) != 0) {
            Player_TraceAttack((s8 *)arg1, (s32)arg2);
        }
        best = 2.0f;
        it = 0;
        bestObj = NULL;
        bestRes = 0;
        cur = ActorList_Next(&it);
        while (cur != NULL) {
            res = -1;
            if (Ent_IsNull0(arg0) != 0 && arg2->f31.b1 == 0) {
                if (Player_IsHitTarget(cur) <= 0) {
                    res = Combat_TraceWeaponHit(arg0, (void *)arg1, cur, &r);
                }
            } else {
                res = Combat_TraceWeaponHit(arg0, (void *)arg1, cur, &r);
            }
            if (res != -1) {
                if (!(best <= r.dist)) {
                    bestObj = cur;
                    bestRes = res;
                    best = r.dist;
                }
            }
            cur = ActorList_Next(&it);
        }
        Combat_ProcessHit(arg0, arg2, bestObj, (u8)bestRes);
    }
}

static inline Ent_Combat_UpdateAttack *getEnt(Actor *a, u8 i) {
    return (s8 *)Enemy_GetPart(a, a->unk82[i + 0x18]);
}

void Combat_UpdateAttack(
        Arg0 *arg0, s32 arg1, u8 arg2, Key_Combat_UpdateAttack *arg3, f32 *arg4, s32 arg5) {
    Actor *a;
    Ent_Combat_UpdateAttack *e;
    Vec *v;
    f32 *p;
    s8 *base;
    f32 tmp[16];
    Buf buf;

    a = (void *)ActorList_GetCount();
    e = (s8 *)Enemy_GetPart(a, a->unk82[arg2 + 0x18]);
    base = (s8 *)((s32)arg0 + 0x40) + sfx_all_sbss_00201F2C * (arg0->h6 * 0x140 + 0x200);
    v = &e->a;
    p = arg4 + arg3->hE + arg3->bC;
    sceVu0CopyVector(&e->c, v);
    sceVu0CopyVector(&e->d, &e->b);
    if (Ent_IsNull0(a) != 0) {
        if (Player_GetWeaponSegment(v) == 0) {
            Actor_ClosestOnSegment(p[0], p + 1, p + 4, v, v + 1);
            v[1].w = Player_ClampPitch(v[1].w);
        }
        Actor_TransformRay(v, v + 1, base + ((u8)arg2 + 1) * 0x140 + 0xC0, v, v + 1);
    } else {
        Actor_ClosestOnSegment(p[0], p + 1, p + 4, v, v + 1);
        Actor_TransformRay(v, v + 1, base + ((u8)arg2 + 1) * 0x140 + 0xC0, v, v + 1);
    }
    if (arg5 != 0) {
        Enemy_Set5B0b6(a, 1);
    } else if ((u8)Enemy_Get5B0b6(a) == 1) {
        if (Ent_IsNull0(a) != 0) {
            Player_InitAttack(tmp);
            Combat_CheckAttackHits(a, (s32)e, tmp);
        } else {
            Combat_CheckAttackHits(a, (s32)e, (a->unk4B0 + arg3->hA * 0x40 + 0x10));
        }
    }
    if (D_00222A51[0].b7) {
        sceVu0CopyVector(&buf.a, v);
        sceVu0CopyVector(&buf.b, v + 1);
        sceVu0CopyMatrix(&buf.m[0][0], (f32 *)&matrix_from_data_001F2170);
        Draw_ShadowDisc((void *)(&buf));
    }
}

Vec D_001F1C70 = { 1.0f, 1.0f, 1.0f };

void Combat_UpdateProjectile(f32 f, s32 a0, s32 a1, u8 a2, Rec10a *e, s32 *tbl, s32 t1) {
    s8 *a;
    s32 *base;
    s32 id;
    s8 *obj;
    s16 k;
    s8 c;
    f32 d;

    if (t1 == 0) {
        return;
    }
    a = (void *)ActorList_GetCount();
    base = &tbl[e->xE];
    id = base[0];
    obj = 0;
    if (!(u8)Game_GetFlag54b6() && id >= 0x1F2 && id <= 0x24B) {
        return;
    }
    if (id == 0x1D4) {
        t1 = base[1];
        {
            Vec v;
            f32 m[12];
            Vec p = { 0 };
            Vec r = { 0 };
            Vec s;
            Vec w;
            Vec *pv;
            Vec *q;

            s = D_001F1C70;
            p.x = ((f32 *)base)[2];
            p.y = ((f32 *)base)[3];
            p.z = ((f32 *)base)[4];
            Mtx_Compose((Vec *)m, &p, &r, &s);
            base = (s32 *)&v;
            sceVu0AddVector(base, base, ((Vec *)Enemy_GetPositionPtr((void *)(a))));
            switch (t1) {
            case 1:
                Camera_SetParams(10.0f, 30.0f, 0.9f, 10.0f);
                Vibe_StartB(1.0f, 5.0f, 0.0f, 1.0f, 16.0f);
                Vibe_StartA(1.0f, 50.0f, 0.0f, 1.0f, 16.0f);
                break;
            case 2:
                Camera_SetParams(10.0f, 30.0f, 0.9f, 10.0f);
                Vibe_StartB(1.0f, 5.0f, 0.0f, 1.0f, 16.0f);
                Vibe_StartA(1.0f, 50.0f, 0.0f, 1.0f, 16.0f);
                break;
            case 3:
                Camera_SetParams(3.0f, 3.0f, 1.0f, 40.0f);
                Vibe_StartB(50.0f, 10.0f, 0.0f, 0.5f, 40.0f);
                Vibe_StartA(50.0f, 10.0f, 0.0f, 0.5f, 40.0f);
                break;
            case 4:
                Camera_SetParams(10.0f, 30.0f, 0.9f, 10.0f);
                Vibe_StartB(1.0f, 5.0f, 0.0f, 1.0f, 16.0f);
                Vibe_StartA(1.0f, 50.0f, 0.0f, 1.0f, 16.0f);
                break;
            case 100:
                sceVu0SubVector(&w, (Player_GetPosition()), base);
                d = sqrtf(sceVu0InnerProduct(&w, &w));
                if (d < 800.0f) {
                    Camera_SetParams(10.0f, 30.0f, 1.0f, 10.0f);
                    Vibe_StartB(1.0f, 10.0f, 0.0f, 1.0f, 16.0f);
                    Vibe_StartA(1.0f, 50.0f, 0.0f, 1.0f, 16.0f);
                } else if (d < 1600.0f) {
                    d -= 800.0f;
                    d /= 800.0f;
                    f = 1.0f - d;
                    Camera_SetParams(10.0f, 30.0f, f, 10.0f);
                    Vibe_StartB(1.0f, 10.0f, 0.0f, f, 16.0f);
                    Vibe_StartA(1.0f, 50.0f, 0.0f, f, 16.0f);
                }
                break;
            default:
                Camera_SetParams(10.0f, 30.0f, 0.9f, 10.0f);
                Vibe_StartB(1.0f, 5.0f, 0.0f, 1.0f, 16.0f);
                Vibe_StartA(1.0f, 50.0f, 0.0f, 1.0f, 16.0f);
                break;
            }
        }
        return;
    }
    if ((Enemy_Get5B5mF(a) & 8) && id >= 100 && id <= 0x102) {
        return;
    }
    if (id == 0x1E0 || id == 0x1F2 || id == 0x1F3) {
        k = -1;
        if (id == 0x1E0) {
            c = Enemy_Get608(a);
            if (c >= 0 && actor_data_001F1C30[c] >= 0) {
                k = actor_data_001F1C30[c];
            }
        } else if (id == 0x1F3) {
            id = Enemy_Get609(a);
            if (id >= 0) {
                c = Enemy_Get60A(a);
                if (c >= 0 && script_data_001F1C50[c] >= 0) {
                    k = script_data_001F1C50[c] + id * 10;
                }
            }
        } else if (id == 0x1F2) {
            id = Enemy_Get609(a);
            if (id >= 0) {
                c = Enemy_Get60A(a);
                if (c >= 0 && actor_data_001F1C60[c] >= 0) {
                    k = actor_data_001F1C60[c] + id * 10;
                }
            }
        }
        if (k >= 0) {
            Word12 g;
            Rec10a h;

            memcpy(&g, &tbl[e->xE], 0x30);
            memcpy(&h, e, 0x10);
            g.v[0] = k;
            h.xE = 0;
            obj = Attack_SpawnSfx(a0, a + 0x580, a1, f, a2, (Rec10a *)&h, (s32)g.v, t1);
        }
    } else {
        obj = Attack_SpawnSfx(a0, a + 0x580, a1, f, a2, e, (s32)tbl, t1);
    }
    if (obj) {
        Sfx_SetOwner(obj, a);
    }
}

void Combat_DispatchAttack(
        f32 f, s32 a0, s32 a1, u8 a2, Key_Combat_DispatchAttack *a3, s32 *t0, s32 t1) {
    s32 a;

    switch (a3->h8) {
    case 0:
        if (t1 != 0) {
            Attack_PlaySe((void *)(a0), a2, (void *)(a3), (void *)(t0), t1);
        }
        break;
    case 1:
        Combat_UpdateProjectile(f, a0, a1, a2, a3, t0, t1);
        break;
    case 2:
        Combat_UpdateAttack((void *)a0, a1, a2, a3, t0, t1);
        break;
    case 3:
        a = (s32)(void *)ActorList_GetCount();
        t0 += a3->hE;
        if (*t0 == 0) {
            Enemy_Set5B6b3((Actor *)(a), 1);
        }
        if (*t0 == 1) {
            Enemy_Set5B6b2((Actor *)(a), 1);
        }
        break;
    }
}

void Actor_UpdateAttachedColliders(Actor *arg0) {
    u8 spA0[16];
    u8 sp70[48];
    Vec sp60;
    Vec sp50;
    ActorCtl *s0;
    s8 *v0;

    v0 = M2C_FIELD(arg0, s8 **, 0x518);
    s0 = (ActorCtl *)(v0 + 0x180);
    if (M2C_FIELD(v0, s32 *, 0x274) != 0 && Enemy_GetAttachMatrix(arg0, s0, sp70) != 0 &&
            Enemy_Get5B2b5(arg0) != 0) {
        sceVu0SubVector(&sp60, &s0->pos, (void *)(((s32)s0->base) + 0x100));
        sp60.w = 1.0f;
        sceVu0ApplyMatrix(&sp50, sp70, &sp60);
        sceVu0AddVector(&s0->pos, (void *)(((s32)s0->base) + 0x100), &sp50);
        Enemy_GetForwardVector(arg0, &sp60);
        sp60.w = 0.0f;
        sceVu0ApplyMatrix(&sp50, sp70, &sp60);
        {
            f32 f = Vec_YawAngle(&sp50);

            M2C_FIELD(Enemy_GetRotationPtr(arg0), f32 *, 4) = f;
        }
        Actor_OffsetColliders(arg0, spA0);
    }
    if (Enemy_Get5B2b5(arg0) != 0) {
        s0->x50i[1] = 0;
    }
}

#define DE map_sbss_00201E80

void Actor_ProcessHitEvents(Actor *a) {
    s8 *b;
    s8 *u;
    Ev *ev;
    Obj *obj;
    Hit_Actor_ProcessHitEvents *r1;
    Hit_Actor_ProcessHitEvents *r2;
    void *pos;
    Hit_Actor_ProcessHitEvents *hit;

    obj = 0;
    r1 = 0;
    r2 = 0;
    u = a->unk518;
    b = u + 0x180;
    hit = 0;
    ev = *(Ev **)(u + 0x27C);
    pos = b + 0xD0;
    Enemy_Set608(a, -1);
    if (DE[2]) {
        obj = *DE[2];
        r1 = (Hit_Actor_ProcessHitEvents *)MapObj_FindCollider(obj, pos);
        if (!r1) {
            r2 = MapObj_GetSection(obj, pos, &hit);
            if (!r2) {
                obj = 0;
            }
        }
    }
    if (!obj && DE[3]) {
        obj = *DE[3];
        r1 = (Hit_Actor_ProcessHitEvents *)MapObj_FindCollider(obj, pos);
        if (!r1) {
            r2 = MapObj_GetSection(obj, pos, &hit);
            if (!r2) {
                obj = 0;
            }
        }
    }
    if (obj) {
        (*(St **)(b + 0x10))->xC0 = obj;
        (*(St **)(b + 0x10))->xC4 = r1;
        (*(St **)(b + 0x10))->xC8 = r2;
        (*(St **)(b + 0x10))->xCC = hit;
        if (r2) {
            (*(St **)(b + 0x10))->x110 = (*(St **)(b + 0x10))->x114;
            (*(St **)(b + 0x10))->x114 = hit->x48;
        } else {
            (*(St **)(b + 0x10))->x110 = (*(St **)(b + 0x10))->x114;
            (*(St **)(b + 0x10))->x114 = 0;
        }
    }
    Actor_SpawnEffect(a, obj, r1, r2);
    if (Ent_IsNull0(a)) {
        if (DE[2]) {
            Obj *o = *DE[2];

            o->x8C = -1;
            o->xAC = 0;
            o->xB0 = 0;
        }
        if (DE[3]) {
            Obj *o = *DE[3];

            o->x8C = -1;
            o->xAC = 0;
            o->xB0 = 0;
        }
        if (obj) {
            if (r1) {
                obj->x8C = r1->x20;
            }
            if (r2) {
                obj->x8C = r2->x20;
            }
            obj->xAC = r1;
            obj->xB0 = r2;
        }
    }
    if (ev) {
        switch (ev->t) {
        case 2:
            Enemy_Set608(a, ev->lo);
            break;
        case 3:
            break;
        }
    }
}

#undef DE

void Actor_ResolveActorCollisionB(Actor *arg0_in, f32 unused1) {
    s8 *arg0 = (s8 *)arg0_in;
    CollisionVector vec;
    s32 it;
    s8 *o;
    s8 *other;
    f32 *y;

    o = M2C_FIELD(arg0, s8 **, 0x518) + 0x180;
    it = 0;
    sceVu0CopyVector(vec, o + 0x50);
    y = &vec[0].y;
    *y = 0.0f;
    if (sqrtf(sceVu0InnerProduct(vec, vec)) < 0.1f) {
        return;
    }
    it = 0;
    other = ActorList_Next(&it);
    if (other != NULL) {
        do {
            if (other != arg0 && !(Enemy_Get5B2m1(other) & 0xFF)) {
                if (Actor_CollideCapsulesB((Actor *)arg0, (Actor *)other, vec)) {
                    if (*y > 0.0f) {
                        *y = 0.0f;
                    }
                    sceVu0AddVector((o + 0x40), (o + 0x40), vec);
                    Actor_OffsetColliders(arg0, vec);
                }
            }
            other = ActorList_Next(&it);
        } while (other != NULL);
    }
}

void Actor_ResolveActorCollision(Actor *arg0_in, f32 unused1) {
    s8 *arg0 = (s8 *)arg0_in;
    CollisionVector vec;
    s32 it;
    s8 *o;
    s8 *other;

    o = M2C_FIELD(arg0, s8 **, 0x518) + 0x180;
    it = 0;
    if ((Enemy_Get5B2m1(arg0) & 0xFF) != 1 && (Enemy_Get5B1b6(arg0) & 0xFF) != 1) {
        it = 0;
        other = ActorList_Next(&it);
        if (other != NULL) {
            do {
                if (other != arg0 && !(Enemy_Get5B2m1(other) & 0xFF)) {
                    if (Ent_IsNull0(other)) {
                        if (Actor_CollideCapsules((Actor *)arg0, (Actor *)other, vec)) {
                            Enemy_Set5B4b0(arg0, 1);
                            if (vec[0].y > 0.0f) {
                                vec[0].y = 0.0f;
                            }
                            sceVu0AddVector((o + 0x40), (o + 0x40), vec);
                            Actor_OffsetColliders(arg0, vec);
                        }
                    } else if (Actor_PushApart(arg0, other, vec)) {
                        if (vec[0].y > 0.0f) {
                            vec[0].y = 0.0f;
                        }
                        sceVu0AddVector((o + 0x40), (o + 0x40), vec);
                        Actor_OffsetColliders(arg0, vec);
                    }
                }
                other = ActorList_Next(&it);
            } while (other != NULL);
        }
    }
}

void Actor_ResolveWallCollision(Actor *a, f32 unused1) {
    u8 found;
    s8 *base = &a->body->ctl;
    s32 m1 = 1;
    s32 m2 = 2;
    s8 i;
    f32 *w;
    s32 n;
    s32 ok;
    Vec A = { 0 };

    sceVu0CopyVector(&a->x6A0, &A);
    if (((Sub4B0 *)a->unk4B0)->b5 && !Enemy_Get5B2b1(a)) {
        if (!Enemy_Get5B1b7(a)) {
            m1 |= 2;
        }
        if (!(u8)Enemy_Get5B2b6w2(a)) {
            m2 |= 0x10;
        }
        {
            Vec E = { 0 };
            Vec C[2];
            Big B;

            found = 0;
            n = Enemy_Get81(a);
            if (n > 0) {
                w = &A.w;
                for (i = n - 1; i >= 0; i--) {
                    ok = (u8)Actor_CollideSegment(a, i, m2, m1, &A, 1);
                    *w = 0.0f;
                    if (ok) {
                        *w = 0.0f;
                        sceVu0AddVector(((Vec *)(base + 0x40)), ((Vec *)(base + 0x40)), &A);
                        Actor_OffsetColliders(a, &A);
                        Enemy_Set5B4b1(a, 1);
                        sceVu0CopyVector(&a->x6A0, &A);
                    }
                }
            } else {
                sceVu0CopyVector(C, base + 0x40);
                C[0].y -= 100.0f;
                w = &C[0].w;
                *w = 100.0f;
                memset(&B, 0, 0x40);
                if ((&map_sbss_00201E80)[2]) {
                    Enemy_RaycastMapA((O *)(*(s32 *)(&map_sbss_00201E80)[2]), (Out *)(&B),
                            (Rec20B *)(C), m2, m1);
                }
                if ((&map_sbss_00201E80)[3]) {
                    Enemy_RaycastMapA((O *)(*(s32 *)(&map_sbss_00201E80)[3]), (Out *)(&B),
                            (Rec20B *)(C), m2, m1);
                }
                if (B.x24) {
                    sceVu0ScaleVector(&E, &B.b, *w);
                    sceVu0AddVector(&E, &E, &B);
                    sceVu0SubVector(&E, &E, C);
                    found = 1;
                }
            }
            if (found) {
                E.y = 0.0f;
                E.w = 0.0f;
                sceVu0AddVector(((Vec *)(base + 0x40)), ((Vec *)(base + 0x40)), &E);
                Actor_OffsetColliders(a, &E);
                Enemy_Set5B4b1(a, 1);
            }
        }
    }
}

void Actor_ResolveGround(Actor *a, f32 unused1) {
    P *p;
    s32 fl;
    s32 h;
    s32 *q;
    s32 r;
    Vec tmp;
    Rec20D seg;
    Rec40b hit;
    Vec v;
    Mtx m;

    fl = 1;
    p = &a->body->ctl;
    if (!((Flags8 *)(a->unk4B0 + 0x2AC))->f.b4) {
        return;
    }
    if (!Enemy_Get5B1b7(a)) {
        fl |= 2;
    }
    sceVu0CopyVector(&p->xB0.s, &p->x40);
    p->xB0.s.w = 1.0f;
    sceVu0CopyVector(&p->xB0.e, &p->x40);
    p->xB0.e.w = 1.0f;
    p->xB0.s.y = p->x10[5];
    if (!(p->xB0.s.y <= p->xB0.e.y)) {
        sceVu0CopyVector(&tmp, &p->xB0.s);
        sceVu0CopyVector(&p->xB0.s, &p->xB0.e);
        sceVu0CopyVector(&p->xB0.e, &tmp);
    }
    {
        Tb *tb = (Tb *)p->x2C;
        f32 d = tb->e[p->x18->xB5].f - tb->e[p->x18->xB4].f;

        if (d < -80.0f) {
            p->xB0.s.y += d;
        } else {
            p->xB0.s.y += -80.0f;
        }
    }
    p->xB0.e.y += 1000.0f;
    memset(&p->xD0, 0, 0x40);
    if (((s32 **)&map_sbss_00201E80)[2] != NULL) {
        Enemy_RaycastMapC((s8 *)(*((s32 **)&map_sbss_00201E80)[2]), (Word16 *)(&p->xD0),
                (Ray_Enemy_RaycastMapC *)(&p->xB0), (s32)(4), fl);
    }
    q = ((s32 **)&map_sbss_00201E80)[3];
    if (q != NULL) {
        if (p->xD0.hit == 0) {
            Enemy_RaycastMapC((s8 *)(*q), (Word16 *)(&p->xD0), (Ray_Enemy_RaycastMapC *)(&p->xB0),
                    (s32)(4), fl);
        } else if (!(p->xD0.p.y < p->xB0.e.y - 1000.0f)) {
            *(SegQ *)&seg = *(SegQ *)&p->xB0;
            *(Quad4 *)&hit = *(Quad4 *)&p->xD0;
            hit.hit = 0;
            Enemy_RaycastMapC(
                    (s8 *)(*q), (Word16 *)(&hit), (Ray_Enemy_RaycastMapC *)(&seg), (s32)(4), fl);
            if (hit.hit != 0 && hit.p.y < p->xD0.p.y) {
                *(SegQ *)&p->xB0 = *(SegQ *)&seg;
                *(Quad4 *)&p->xD0 = *(Quad4 *)&hit;
            }
        }
    }
    if (p->xD0.hit != 0) {
        if (p->xD0.p.y < p->xB0.e.y - 1000.0f) {
            sceVu0SubVector(&v, &p->xD0, &p->x40);
            v.x = 0.0f;
            v.z = 0.0f;
            v.w = 0.0f;
            sceVu0AddVector(&p->x40, &p->x40, &v);
            Enemy_Set5B2b5(a, 1);
            if (!(Enemy_GetHeightAboveFloor(a) <= 100.0f)) {
                r = Enemy_Get608(a);
                if (r >= 0) {
                    h = actor_data_001F1C10[r];
                    if (h >= 0 && Sfx_IsLoaded(h)) {
                        h = Sfx_Spawn(h, 0, 0, 0);
                        if (h != 0) {
                            sceVu0CopyMatrix(&m, &matrix_from_data_001F2170);
                            sceVu0CopyVector(&m.m[3], &p->x40);
                            Sfx_SetTransform((s8 *)(h), (s8 *)(&m));
                            Sfx_SetOwner((void *)h, a);
                        }
                    }
                }
            }
            Actor_OffsetColliders(a, &v);
        } else {
            Enemy_Set5B2b5(a, 0);
        }
    } else {
        Enemy_Set5B2b5(a, 0);
    }
}

/* .bss */
u8 actor_bss_002704D0[0x80];

/* .data */
U_gActorData_001F1C80 actor_data_001F1C80 = { 0, 0x3f800000, 0, 0, (s32)actor_bss_002704D0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
