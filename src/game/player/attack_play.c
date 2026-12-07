#include "game/enemy.h"
#include "game/effect.h"
#include "game/gfx.h"
#include "sdk/string.h"
#include "game/sound.h"
#include "game/player.h"

InventoryEntry *PlayerData_GetEquipEntry(void) {
    PlayerData *pd = PlayerData_Get();
    s16 item_id;

    if (pd->flags.f.left_hand) {
        item_id = pd->equip[EQUIP_WEAPON_L];
    } else {
        item_id = pd->equip[EQUIP_WEAPON_R];
    }

    if (item_id >= 0 && item_id < ITEM_MAX) {
        return &pd->inventory[item_id];
    }

    return NULL;
}

/* The spawn word of a motion event's effect: Sfx_Spawn's flags. */
typedef union {
    u16 h;
    struct {
        u8 disabled : 1;
        u8 on_camera : 1;
        u8 flag6 : 1;
    } f;
} SpawnFlags;

void Attack_PlaySe(
        MdlInst *inst, u8 bone, MdlMotionEvent *ev, MdlMotionParam *params, s32 starting) {
    Vec pos;
    f32 *volume;
    MdlFrame *frame;

    volume = &params[ev->param].f + ev->offset;
    frame = MDL_FRAME(inst, gs_dbuff_index);
    sceVu0CopyVector(&pos, &frame->bones[bone + 1].m.m[3]);
    Snd_PlaySeAt(ev->id, (s32)*volume, &pos);
}

s8 *Attack_SpawnSfx(MdlInst *inst, MdlRes **list, s32 motion, f32 t, u8 bone, MdlMotionEvent *ev,
        MdlMotionParam *params, s32 starting) {
    SpawnFlags spawn_flags;
    Mtx mtx;
    Attack attack;
    Vec pos;
    Vec rot;
    Vec scl;
    MdlMotionParam *param;
    f32 *xform;
    MdlFrame *frame;
    s32 id;
    s8 *obj;
    EnemyType *type;
    s32 type_id;

    frame = MDL_FRAME(inst, gs_dbuff_index);
    param = &params[ev->param];
    xform = &param[ev->offset].f;
    id = param[0].i;
    spawn_flags.h = param[1].i;
    if (id == 0) {
        return 0;
    }

    if (Sfx_IsLoaded(id)) {
        obj = (s8 *)Sfx_Spawn(
                id, spawn_flags.f.disabled, spawn_flags.f.on_camera, spawn_flags.f.flag6);
    } else {
        obj = (s8 *)Sfx_SpawnFromStam(id, (*inst->res)->file, (MdlRes ***)list,
                spawn_flags.f.disabled, spawn_flags.f.on_camera, spawn_flags.f.flag6);
    }

    if (obj != 0) {
        pos.x = xform[0];
        pos.y = xform[1];
        pos.z = xform[2];
        rot.x = PI * xform[3] / 180.0f;
        rot.y = PI * xform[4] / 180.0f;
        rot.z = PI * xform[5] / 180.0f;
        scl.x = xform[6];
        scl.y = xform[7];
        scl.z = xform[8];
        Mtx_Compose(&mtx, &pos, &rot, &scl);
        sceVu0MulMatrix(&mtx, &frame->bones[bone + 1].m, &mtx);
        Sfx_SetTransform((FxInstance *)obj, &mtx);
        if ((type_id = ev->id) != 0) {
            type = EnemyType_Get((u16)type_id);
            if (type != 0) {
                memset(&attack, 0, sizeof(attack));
                attack.hit.head = type->hit.head;
                attack.hit.tail = type->hit.tail;
                attack.flags = type->flags;
                attack.magic = 1;
                Sfx_SetAttack((void *)obj, &attack);
                Sfx_AimMatrix(obj, type->aim_max_yaw, type->aim_max_pitch);
            }
        }
    }

    return obj;
}

/* The entry is fetched through this accessor at each use (test and address);
 * the CSE'd repeated use is what gives the retail register allocation. */
static inline FxEmitter *Attack_ParticleEmitterInline(FxParticle *o) {
    return o->inst->emitters[o->node];
}

void Attack_TriggerSfxEvent(FxParticle *o, s32 id) {
    Mtx mtx;
    FxEvent *ev;
    s32 i;

    if (Attack_ParticleEmitterInline(o)->events) {
        ev = (FxEvent *)((Attack_ParticleEmitterInline(o)->attack ? 4 : 0) * 16 +
                         (Attack_ParticleEmitterInline(o)->x6 * 12 +
                                 (Attack_ParticleEmitterInline(o)->x5 * 4 +
                                         (sptr)((u8 *)(sptr)(Attack_ParticleEmitterInline(o)
                                                                     ->mod_count *
                                                             20) +
                                                 (sptr)Attack_ParticleEmitterInline(o)))) +
                         0x108);
        Fx_GetWorldMatrix(o, &mtx);
        for (i = 0; i < 4; i++, ev++) {
            if (ev->id == id) {
                Attack_HandleSfxEvent(o, id, ev, &mtx, 0, 0, 0);
            }
        }
    }
}
