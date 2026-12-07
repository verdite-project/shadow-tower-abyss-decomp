#ifndef GAME_PLAYER_H
#define GAME_PLAYER_H

#include "actor.h"
#include "common.h"
#include "game/fx.h"
#include "game/save.h"

#define STAT_MAX 999 /* player stat, damage and weight cap */
#define SURFACE_WATER 0x10 /* ActorCtl.surface's water pseudo-value (landing and footstep SEs) */

/* Player_RecalcStats' and Stats_CalcHandsAttack's hands: whose weapon attack values count. */
#define STATS_HAND_RIGHT 0x1 /* equip[EQUIP_WEAPON_R] */
#define STATS_HAND_LEFT 0x2 /* equip[EQUIP_WEAPON_L] */

typedef struct Obj3D Obj3D;

/* Frames between the status-effect sounds, by level (Player_UpdateStatusSounds). */
typedef union {
    u64 d;
    u32 w[2];
} StatusSeInterval;

/* PlayerInput.axis: what each amount asks for. Player_MapControls fills them by the control type:
 * the left stick, D-pad and shoulder pressures for moving and turning, the right stick for the
 * attack directions (or the look, in types 3 and 4; "reverse" swaps up and down). */
typedef enum PlayerAxis {
    PLAYER_AXIS_TURN_RIGHT = 0, /* rot.y up */
    PLAYER_AXIS_TURN_LEFT = 1,
    PLAYER_AXIS_FORWARD = 2,
    PLAYER_AXIS_BACK = 3,
    PLAYER_AXIS_STRAFE_LEFT = 4, /* along body m[0] */
    PLAYER_AXIS_STRAFE_RIGHT = 5,
    PLAYER_AXIS_LOOK_UP = 6,
    PLAYER_AXIS_LOOK_DOWN = 7,
    PLAYER_AXIS_ATTACK_RIGHT = 8, /* the melee attack directions (Player_HandleMeleeInput) */
    PLAYER_AXIS_ATTACK_LEFT = 9,
    PLAYER_AXIS_ATTACK_UP = 10,
    PLAYER_AXIS_ATTACK_DOWN = 11,
    PLAYER_AXIS_COUNT = 12
} PlayerAxis;

/* The player's controls for one frame: Player_MapControls maps the pad to twelve amounts from 0
 * to 1 by the control type (Option_GetControlType), and copies the pad's button words. */
typedef struct PlayerInput {
    f32 axis[PLAYER_AXIS_COUNT];
    u32 pressed; /* InputPort.pressed */
    u32 held; /* InputPort.buttons */
} PlayerInput;

typedef union {
    u128 q[4];
    struct {
        Vec a;
        Vec b;
        Vec c;
        s32 hit;
        f32 t1;
        f32 t2;
    } s;
} AttackHit;

/* The equipment menu's state (Equip_Draw, Equip_Update). */
typedef struct EquipMenuState {
    s32 cursor; /* the selected equipment slot */
    s32 slot_change;
    s32 next_slot;
    f32 input_delay;
    union {
        u32 flags; /* cleared together when the menu opens */
        struct {
            u8 unk_10_0 : 1;
            u8 accept_input : 1; /* Equip_Update runs while it is set */
            u8 show_stats : 1; /* the stat ring instead of the stat bars */
            u8 list_open : 1; /* the item list is shown */
        };
    };
    u8 pad_14[0xC];
} EquipMenuState;

/* player_held_item_step: the phase of the give and receive hand animations (Player_StepGiveItem,
   Player_StepReceiveItem). */
typedef enum PlayerHeldItemStep {
    PLAYER_HELD_ITEM_SETTLE = 1, /* waits for the item object to finish loading */
    PLAYER_HELD_ITEM_TO_HAND = 2, /* moves it toward the hand */
    PLAYER_HELD_ITEM_FINISH =
            3 /* give: to the target pose; receive: back to the hand; then frees it */
} PlayerHeldItemStep;

extern PlayerData *cur_player_data;
extern EquipMenuState equip_menu;
extern f32 equip_menu_fade;
extern f32 equip_menu_frame_offset;
extern f32 equip_menu_frame_timer;
extern s32 equip_menu_item_count;
extern f32 *equip_menu_item_pos;
extern s32 *equip_menu_items;
extern f32 equip_menu_list_fade;
extern s32 equip_menu_place_mode;
extern s32 equip_menu_slot;
extern s32 equip_menu_slot_pos;
extern f32 equip_menu_slots_fade;
extern Actor *player_actor;
extern PlayerData player_data_storage;
extern Obj3D *player_held_item;
extern s32 player_held_item_frames;
extern s32 player_held_item_step;
extern MdlLights player_lights;
extern u32 status_durations[2][8];
extern StatusSeInterval status_se_intervals;

u8 Attack_GetCollFlags(FxHitRule *rule);
FxHitRule *Attack_GetHitRules(FxParticle *o);
void Attack_HandleSfxEvent(
        FxParticle *o, s32 id, FxEvent *e, Mtx *m, Actor *target, CollHit *hit, s32 part);
void Attack_PlaySe(
        MdlInst *inst, u8 bone, MdlMotionEvent *ev, MdlMotionParam *params, s32 starting);
s32 Attack_Ricochet(FxParticle *o, CollHit *hit);
s32 Attack_SpawnHitEffect(FxParticle *o, Actor *target, s32 part, AttackHit *hit, s32 mode);
s8 *Attack_SpawnSfx(MdlInst *inst, MdlRes **list, s32 motion, f32 t, u8 bone, MdlMotionEvent *ev,
        MdlMotionParam *params, s32 starting);
s32 Attack_TraceProjectile(FxParticle *o, f32 unused1);
void Attack_TriggerSfxEvent(FxParticle *o, s32 id);
void Camera_SetLookAt(Vec *target, f32 speed);
void Camera_StartShake(f32 amp_x, f32 amp_y, f32 decay, f32 frames);
void Camera_Update(Mtx *view);
s32 Equip_AddWear(s16 id, s32 wear);
void Equip_Assign(s16 *slots, s32 slot, s16 id);
void Equip_CalcStatBars(u16 *bonus, u16 *damage, u16 *bonus_diff, u16 *damage_diff, s32 item_id);
void Equip_Draw(MenuEvent *ev);
s32 Equip_GetMainDamageType(s32 item_id);
InventoryEntry *Equip_GetSlotEntry(s32 slot);
s32 Equip_GetSlotItem(s32 slot);
s32 Equip_IsStatusImmune(s32 status);
void Equip_MarkWornItems(s32 in_stock);
void Equip_Open(MenuEvent *ev);
void Equip_Reset(MenuEvent *ev);
void Equip_SetSlot(s32 slot, s16 item_id);
void Equip_WearActiveWeapon(void);
void Equip_WearArmor(s32 damage, u32 solvent, s32 material, s32 part);
void Equip_WearRing(u32 concentration);
void Equip_WearWeaponOnHit(s32 wear, s32 material);
InventoryEntry *Inventory_GetEntry(s16 item_id);
StockEntry *Inventory_GetSlot(s16 item_id);
void PlayerData_ClearStatus(s32 status);
PlayerData *PlayerData_Get(void);
s32 PlayerData_GetCunes(void);
InventoryEntry *PlayerData_GetEquipEntry(void);
s32 PlayerData_GetStatusLevel(s32 status);
void PlayerData_InitNew(void);
void PlayerData_Load(PlayerData *src);
void PlayerData_TickBuffs(void);
void PlayerData_TickStatus(void);
void Player_AddBaseStats(u16 *add);
void Player_AddHp(s32 amount);
void Player_AddStatus(s32 status, u32 level, s32 unused);
s32 Player_ApplyDamage(s32 damage, s32 flash, s32 vibrate, s32 hurt_se);
void Player_CalcAttack(Attack *attack, u32 *inflict, s32 attack_kind);
void Player_CalcStats(u16 *stats, u16 *attack, s32 *weight, s32 *hp_max, s32 *mp_max, s32 slot,
        s32 item_id, s32 from_stock);
void Player_CalcStatsFor(u16 *stats, u32 *resist, u16 *attack, u32 *inflict, s16 *equip,
        InventoryEntry *entries, u32 hands);
u8 Player_CopyLightPos(Vec *v);
void Player_CopyPosition(Vec *out);
void Player_CopyRotation(Vec *v);
void Player_CopyVec(Vec *v);
void Player_Destroy(void);
void Player_DrawArms(Actor *actor);
s32 Player_Exists(void);
void Player_FillAttackGauge(ActorCtl *ctl);
void Player_FillMagicGauge(ActorCtl *ctl);
s32 Player_GetAreaSlot(void);
ActorBody *Player_GetBody(void);
ActorCtl *Player_GetCtl(void);
s32 Player_GetEquipEffect(s32 effect, u8 *out, s32 hand_only, s32 want_max);
void Player_GetFootPos(Vec *out);
void Player_GetForwardVector(Vec *v);
void Player_GetHandMatrix(Mtx *out, Obj3D *obj, s32 flag, u32 frame);
void Player_GetHeadPos(Vec *out);
s16 Player_GetHp(void);
MdlLights *Player_GetLights(void);
s32 Player_GetOverweightStage(void);
Vec *Player_GetPosition(void);
void Player_GetPrevFootPos(Vec *out);
void Player_GetPrevHeadPos(Vec *out);
void Player_GetRightVector(f32 *v);
Vec *Player_GetRotationPtr(void);
s32 Player_GetWeaponSegment(CollSegment *out);
s32 Player_GetWorstStatus(s8 *status, s8 *level);
void Player_InitActor(Actor *actor, f32 dt);
void Player_InitAttack(Attack *attack);
u32 Player_IsActionLocked(void);
s32 Player_IsAttacking(void);
s32 Player_IsBusy(void);
s32 Player_IsCasting(void);
u8 Player_IsHitTarget(u16 *actor);
u64 Player_IsRunning(void);
void Player_LoadStartPos(MapObjArea *area);
void Player_Nop(s8 *unused0, s32 unused1, s32 unused2, u8 unused3);
void Player_OnHitEnemy(Actor *target, u32 damage, s32 part, u8 flag);
void Player_PlayBowReleaseSe(void);
void Player_PlayDrawBowSe(void);
void Player_PlayFallSe(void);
void Player_PlayGunshotSe(void);
s32 Player_PlayHitEnemySe(s32 attack_kind, s32 material);
s32 Player_PlayHitObjectSe(s32 attack_kind, s32 material);
void Player_PlayHurtSe(s32 unused0);
s32 Player_PlayLandingSe(s32 surface);
void Player_PlayLevelUpSe(s32 variant);
s32 Player_PlayMeleeSwingSe(s32 kind);
void Player_PlayNullSe(void);
void Player_PlayRaiseGunSe(void);
void Player_PlayReloadSe(void);
s32 Player_PlayStatusSe(u32 status);
void Player_Push(Vec *impulse);
void Player_RecalcStats(s32 hands);
void Player_ReleaseHeldItem(void);
void Player_Respawn(void);
s32 Player_RollStatusEffect(u32 *inflict);
f32 Player_ScaleByPitch(f32 value);
void Player_SetNewGamePlus(s32 value);
void Player_SetPosAndYaw(Vec *pos);
void Player_SetStartPos(Vec *pos, Vec *rot);
void Player_SetupAttackGauge(ActorCtl *ctl, s32 reset);
void Player_SetupGauges(s32 reset);
void Player_SetupMagicGauge(ActorCtl *ctl, s32 reset);
s32 Player_StartGiveItem(s32 item_id, s32 count, Vec *pos, Vec *rot);
s32 Player_StartReceiveItem(s32 item_id, Vec *pos, Vec *rot, s32 unused);
s8 Player_StepGiveItem(void);
s32 Player_StepReceiveItem(void);
void Player_StorePosition(void);
s32 Player_TakeMagicHit(Attack *attack);
s32 Player_TakePhysicalHit(Attack *attack, Actor *by);
s32 Player_TraceAttack(ActorPart *part, Attack *attack);
void Player_UpdateArmBones(Actor *actor);
void Player_UpdateEquipEffects(void);
void Player_UpdateStatusDamage(void);
void Player_UpdateStatusSounds(void);
void Stats_AddWeighted(u16 *damage, u16 *stats);
void Stats_CalcAttack(AttackDamage *out, u32 *inflict, u16 *stats, s16 *equip,
        InventoryEntry *entries, s32 hand, s32 attack_kind);
void Stats_CalcBase(u16 *stats, u32 *resist, s16 *equip, InventoryEntry *entries);
void Stats_CalcHandsAttack(
        u16 *attack, u32 *inflict, u16 *stats, s16 *equip, InventoryEntry *entries, u32 hands);
u16 Stats_CalcMaxHp(u16 *stats);
u16 Stats_CalcMaxMp(u16 *stats);
s32 Stats_CalcWeight(void);

static inline u32 Player_StatusLevelInline(s32 status) {
    PlayerData *pd = PlayerData_Get();

    if (pd->immunity[status] == 0 && pd->status[status] != 0) {
        return pd->status[status] >> 24;
    }

    return 0;
}

static inline s16 Equip_SlotItemInline(s32 slot) {
    PlayerData *pd = PlayerData_Get();

    if (slot >= 0 && slot < EQUIP_SLOT_COUNT) {
        return pd->equip[slot];
    }

    return -1;
}

static inline ActorCtl *Player_GetCtlInline(void) {
    if (player_actor == 0) {
        return 0;
    }

    if (player_actor->body == 0) {
        return 0;
    }

    return &player_actor->body->ctl;
}
#endif
