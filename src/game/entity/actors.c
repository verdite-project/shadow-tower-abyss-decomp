#include "game/enemy.h"
#include "game/core.h"
#include "game/data.h"
#include "sdk/libvu0.h"
#include "game/entity.h"
#include "game/model.h"
#include "game/player.h"

Actor *ActorList_Next(s32 *);
void Enemy_UpdateModelMatrix(Actor *);
void Actor_UpdateCollision(Actor *, f32, s32);

void Actors_UpdateAll(f32 dt) {
    s32 it1;
    s32 it3;
    s32 it4;
    s32 it5;
    s32 it6;
    s32 it7;
    s32 it2;
    Actor *sel;
    u8 flag;
    Actor *o;
    u8 cnt;

    flag = Game_GetBusy();
    it1 = 0;
    o = ActorList_Next(&it1);
    if (o != NULL) {
        do {
            ActorList_SetCount(o);
            Enemy_UpdateModelMatrix(o);
            o = ActorList_Next(&it1);
        } while (o != NULL);
    }
    it2 = 0;
    sel = NULL;
    o = ActorList_Next(&it2);
    if (o != NULL) {
        do {
            ActorList_SetCount(o);
            if (!Enemy_Get5B1b2(o) == 0) {
                EnemyScr_Event2018(o);
                sel = o;
                break;
            }
            o = ActorList_Next(&it2);
        } while (o != NULL);
    }
    if (sel != NULL) {
        Enemy_SetGlobalFlagF1C(1);
        flag = 1;
        Game_SetBusy(1);
        Camera_SetPosition((s32)Enemy_Ptr700(sel), 0.9f);
    } else if (Enemy_GetGlobalFlagF1C()) {
        flag = 0;
        Game_SetBusy(0);
        Enemy_SetGlobalFlagF1C(0);
    }
    if (flag || (u64)Player_IsActionLocked()) {
        Enemy_SetAiDisabled(1);
    } else {
        Enemy_SetAiDisabled(0);
    }
    if (sel != NULL || (!flag && !(u64)Player_IsActionLocked())) {
        it3 = 0;
        cnt = 0;
        o = ActorList_Next(&it3);
        if (sel != NULL) {
            o = sel;
        }
        while (o != NULL) {
            ActorList_SetCount(o);
            if (!Ent_IsNull0(o)) {
                Enemy_UpdateDeath(o, dt);
                Enemy_UpdateTimer5C0(o, dt);
                Enemy_UpdateBlend5CC(o, dt);
                Enemy_UpdateTimers(o, dt);
                Enemy_UpdateFade(o, dt);
                Enemy_UpdateLerp(o, dt);
                if (actors_sbss_00201F14 == cnt % 8) {
                    Enemy_Set5B4b2(o, 1);
                } else {
                    Enemy_Set5B4b2(o, 0);
                }
                Enemy_Set5B6b5(o, Enemy_CheckReachable(o));
            }
            cnt++;
            o = ActorList_Next(&it3);
            if (sel != NULL) {
                break;
            }
        }
        actors_sbss_00201F14++;
        if (actors_sbss_00201F14 >= 8) {
            actors_sbss_00201F14 = 0;
        }
    }
    if (flag || (u64)Player_IsActionLocked()) {
        it4 = 0;
        o = ActorList_Next(&it4);
        if (o != NULL) {
            do {
                ActorList_SetCount(o);
                if (Ent_IsNull0(o) || o == sel) {
                    Actor_UpdateTransform(o, dt, 0);
                } else if (!Ent_IsNull0(o)) {
                    Mdl_ResetBones((MdlInst *)(*(s32 *)&o->body->ctl.inst_handle));
                }
                o = ActorList_Next(&it4);
            } while (o != NULL);
        }
    } else {
        Actor *p;
        s32 k;

        it5 = 0;
        p = ActorList_Next(&it5);
        if (p != NULL) {
            do {
                k = (u8)Enemy_Get5B6b5(p);
                ActorList_SetCount(p);
                Actor_UpdateTransform(p, dt, k);
                p = ActorList_Next(&it5);
            } while (p != NULL);
        }
    }
    if (flag || (u64)Player_IsActionLocked()) {
        it6 = 0;
        o = ActorList_Next(&it6);
        if (o != NULL) {
            do {
                ActorList_SetCount(o);
                if (Ent_IsNull0(o) || o == sel) {
                    Actor_UpdateCollision(o, dt, 0);
                } else {
                    s8 *s = &o->body->ctl;

                    if (!Ent_IsNull0(o)) {
                        sceVu0CopyVector((void *)(*(s32 *)(s + 0x18)), s + 0x40);
                        sceVu0CopyVector((void *)(*(s32 *)(s + 0x18) + 0x40), s + 0x50);
                    }
                }
                o = ActorList_Next(&it6);
            } while (o != NULL);
        }
    } else {
        s32 k;

        it7 = 0;
        o = ActorList_Next(&it7);
        if (o != NULL) {
            do {
                k = (u8)Enemy_Get5B6b5(o);
                ActorList_SetCount(o);
                Actor_UpdateCollision(o, dt, k);
                if ((u8)k == 0) {
                    {
                        Actor *a = (Actor *)o;

                        if (a->d0 < 3) {
                            a->d0 = a->d0 + 1;
                        }
                    }
                }
                o = ActorList_Next(&it7);
            } while (o != NULL);
        }
    }
}

u8 actors_sbss_00201F14;
