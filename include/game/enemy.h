#ifndef GAME_ENEMY_H
#define GAME_ENEMY_H

#include "actor.h"
#include "common.h"
#include "game/script.h"

#define ACTOR_MAX 129 /* actor slots in ActorList, including the player */

/* Loaded enemy files; a slot's key is the enemy id, -1 free. */
typedef struct {
    s32 key;
    s32 loaded;
    ResTask *task;
    s32 ref_count;
    s32 file_size;
    s32 file_offset;
    MemPoolBlock *data_handle;
    MdlRes **textures;
    s32 lz_pending;
    s32 pad_24;
} EnemyDataEntry;

enum {
    ENEMY_DATA_CAPACITY = 11
};

typedef struct {
    EnemyDataEntry entries[ENEMY_DATA_CAPACITY];
} EnemyDataTable;

/* Every actor's handle by slot, the free slots (ActorList_Init, EnemyData_Alloc,
 * Enemy_Destroy) and the actor being updated. */
typedef struct ActorList {
    Actor **handles[ACTOR_MAX];
    s16 free_count;
    u16 free_slots[ACTOR_MAX]; /* a stack of the slots not in use */
    Actor *current;
} ActorList;

/* EnemyScr_GetGroundHeight's out_mode: the base Y the caller adds to the script's dy.
 * Modes 0-3 also add ActorMoveParams.ground_height_offset; mode 4 does not. */
typedef enum EnemyGroundHeightMode {
    ENEMY_GROUND_HEIGHT_ROUTE = 0, /* actor->enemy.route_pos.y */
    ENEMY_GROUND_HEIGHT_TARGET = 1, /* actor->enemy.target_pos.y */
    ENEMY_GROUND_HEIGHT_HOME = 2, /* actor->enemy.home_pos.y */
    ENEMY_GROUND_HEIGHT_AREA_WITH_OFFSET = 3, /* area offset y, plus ground_height_offset */
    ENEMY_GROUND_HEIGHT_AREA = 4 /* area offset y only */
} EnemyGroundHeightMode;

/* EnemyState.air_state: how Actor_UpdatePhysics moves the actor vertically. */
typedef enum EnemyAirState {
    ENEMY_AIR_GROUND = 0, /* on the ground: gravity applies, Enemy_IsActive requires on_ground */
    ENEMY_AIR_FALL = 1, /* after Enemy_JumpInline: gravity applies until it lands */
    ENEMY_AIR_HOVER =
            2, /* Actor_UpdatePhysics zeroes velocity.y; turning or attacking sets jump_pending */
    ENEMY_AIR_SCRIPT = 3 /* Actor_UpdatePhysics follows EnemyScr_GetGroundHeight */
} EnemyAirState;

/* EnemyState.move_kind: how Enemy_UpdateMovement builds the goal it walks to. */
typedef enum EnemyMoveKind {
    ENEMY_MOVE_COPY_ROT = 0, /* keep the goal rotation */
    ENEMY_MOVE_AIM = 1, /* Enemy_CalcAimOffset */
    ENEMY_MOVE_CIRCLE = 2, /* a point 200 units around the actor */
    ENEMY_MOVE_BACK = 3 /* 8 units back from the goal */
} EnemyMoveKind;

/* EnemyState.turn_speed: the multiplier Enemy_TurnTowardTarget uses. */
typedef enum EnemyTurnSpeed {
    ENEMY_TURN_NONE = 0, /* x0 */
    ENEMY_TURN_HALF = 1, /* x0.5 */
    ENEMY_TURN_NORMAL = 2, /* x1 */
    ENEMY_TURN_FAST = 3 /* x1.5 */
} EnemyTurnSpeed;

/* EnemyState.target_kind: what Enemy_SelectTarget looks for (docs/FUNCTION_NAMES.md). */
typedef enum EnemyTargetKind {
    ENEMY_TARGET_PLAYER = 0, /* Enemy_CanSensePlayer */
    ENEMY_TARGET_PARTNER = 1, /* the script's partner ids (0x1068-0x1079) */
    ENEMY_TARGET_GRUNDAM = 2 /* the nearest ENEMY_MI_GRUNDAM..ENEMY_MI_GRUNDAMIS */
} EnemyTargetKind;

/* ActorStats.status_resist's four percentages, in the order Combat_RollStatusEffects tests the
   attack inflict bytes. */
typedef enum EnemyStatusResist {
    ENEMY_RESIST_POISON = 0, /* attack inflict[ITEM_STATUS_POISON] */
    ENEMY_RESIST_DARK = 1, /* ITEM_STATUS_DARK */
    ENEMY_RESIST_CURSE = 2, /* ITEM_STATUS_CURSE */
    ENEMY_RESIST_SEAL = 3 /* ITEM_STATUS_SEAL */
} EnemyStatusResist;

/* EnemyState.status: the status effects on the actor, in the order Combat_RollStatusEffects
   applies them (attack inflict bytes in item order, docs/GAME.md). */
typedef enum EnemyStatus {
    ENEMY_STATUS_POISON = 1, /* loses HP every 30 frames (Enemy_UpdateTimers) */
    ENEMY_STATUS_DARK = 2, /* halves the sight weight (EnemyScr_GetSightWeights) */
    ENEMY_STATUS_CURSE = 4, /* motions play at 3/4 speed (Enemy_PlayMotion) */
    ENEMY_STATUS_SEAL = 8 /* suppresses effect ids 100-0x102 (Combat_UpdateProjectile) */
} EnemyStatus;

extern ActorList actor_list;
extern s32 actor_list_cursor;
extern s8 enemy_ai_disabled;
extern s8 enemy_camera_focused;
extern ScriptOpFn enemy_cmd_table[100];
extern s32 enemy_data_loading;
extern volatile EnemyDataTable enemy_data_table;
extern MdlPool *enemy_mdl_pool;
extern u8 enemy_next_spawn_id;
extern MemPool *enemy_pool;
extern u8 *enemy_type_file;

Actor *ActorList_FirstActive(void);
Actor **ActorList_FirstAllocated(void);
Actor *ActorList_GetCurrent(void);
void ActorList_Init(MemPool *pool, MdlPool *models);
Actor *ActorList_Next(s32 *it);
Actor *ActorList_NextActive(void);
Actor **ActorList_NextAllocated(void);
Actor *ActorList_SetCurrent(Actor *actor);
void ActorList_TranslateAll(Vec *delta);
Actor **Actor_GetHandle(Actor *actor);
s32 Actor_IsPlayer(Actor *actor);
void Actor_SegmentToRay(Vec *from, Vec *to, Vec *out_start, Vec *out_dir, f32 radius);
void Actor_TransformRay(Vec *out_start, Vec *out_dir, Mtx *m, Vec *start, Vec *dir);
void Enemies_DrawAll(void);
void Enemies_RebindData(void);
void EnemyCmd_AddHp(ScriptCmd *cmd);
void EnemyCmd_BreakPart(ScriptCmd *cmd);
void EnemyCmd_BroadcastMessage(ScriptCmd *cmd);
void EnemyCmd_ChooseActionByMode(ScriptCmd *cmd);
void EnemyCmd_ChooseAttack(ScriptCmd *cmd);
void EnemyCmd_ClampHpFromFlag(ScriptCmd *cmd);
void EnemyCmd_DisableRewards(ScriptCmd *cmd);
void EnemyCmd_EndMotion(ScriptCmd *cmd);
void EnemyCmd_GetAreaOffset(ScriptCmd *cmd);
void EnemyCmd_GetAreaSpawnId(ScriptCmd *cmd);
void EnemyCmd_GetFloorType(ScriptCmd *cmd);
void EnemyCmd_GetHomePos(ScriptCmd *cmd);
void EnemyCmd_GetHpPercent(ScriptCmd *cmd);
void EnemyCmd_GetItemCount(u16 *cmd);
void EnemyCmd_GetMotionSet(ScriptCmd *cmd);
void EnemyCmd_GetNewGamePlus(ScriptCmd *cmd);
void EnemyCmd_GetPosition(ScriptCmd *cmd);
void EnemyCmd_GetSpawnGroup(ScriptCmd *cmd);
void EnemyCmd_GetType(ScriptCmd *cmd);
void EnemyCmd_HealPercent(ScriptCmd *cmd);
void EnemyCmd_HidePart(ScriptCmd *cmd);
void EnemyCmd_InitPart(ScriptCmd *cmd);
void EnemyCmd_IsPlayerRunning(ScriptCmd *cmd);
void EnemyCmd_KillNoCause(ScriptCmd *cmd);
void EnemyCmd_KillWithCause(ScriptCmd *cmd);
void EnemyCmd_Nop(ScriptCmd *cmd);
void EnemyCmd_PlaySe(ScriptCmd *cmd);
void EnemyCmd_Random(ScriptCmd *cmd);
void EnemyCmd_RecordDefeat(ScriptCmd *cmd);
void EnemyCmd_RegisterFight(ScriptCmd *cmd);
void EnemyCmd_RegisterKill(ScriptCmd *cmd);
void EnemyCmd_Remove(ScriptCmd *cmd);
void EnemyCmd_Reposition(ScriptCmd *cmd);
void EnemyCmd_ResetVectors(ScriptCmd *cmd);
void EnemyCmd_RestoreHpMp(ScriptCmd *cmd);
void EnemyCmd_ReturnToTitle(ScriptCmd *cmd);
void EnemyCmd_RunGiveItem(ScriptCmd *cmd);
void EnemyCmd_RunReceiveItem(ScriptCmd *cmd);
void EnemyCmd_SelectMotion(ScriptCmd *cmd);
void EnemyCmd_SelectMotionB(ScriptCmd *cmd);
void EnemyCmd_SendMessage(ScriptCmd *cmd);
void EnemyCmd_SetActionFlags(ScriptCmd *cmd);
void EnemyCmd_SetAiStopsOnDeath(ScriptCmd *cmd);
void EnemyCmd_SetAirState(ScriptCmd *cmd);
void EnemyCmd_SetAlphaTarget(ScriptCmd *cmd);
void EnemyCmd_SetAlwaysActive(ScriptCmd *cmd);
void EnemyCmd_SetCameraFocus(ScriptCmd *cmd);
void EnemyCmd_SetCameraTarget(ScriptCmd *cmd);
void EnemyCmd_SetForceVisible(ScriptCmd *cmd);
void EnemyCmd_SetGameFlag(ScriptCmd *cmd);
void EnemyCmd_SetIgnorePlayer(ScriptCmd *cmd);
void EnemyCmd_SetImmovable(ScriptCmd *cmd);
void EnemyCmd_SetInMotion(ScriptCmd *cmd);
void EnemyCmd_SetInvulnerable(ScriptCmd *cmd);
void EnemyCmd_SetLookBlendRising(ScriptCmd *cmd);
void EnemyCmd_SetMode(ScriptCmd *cmd);
void EnemyCmd_SetMotionSet(ScriptCmd *cmd);
void EnemyCmd_SetMovement(ScriptCmd *cmd);
void EnemyCmd_SetNoActorCollision(ScriptCmd *cmd);
void EnemyCmd_SetNoObjectCollision(ScriptCmd *cmd);
void EnemyCmd_SetNoWallCollision(ScriptCmd *cmd);
void EnemyCmd_SetOneHitKill(ScriptCmd *cmd);
void EnemyCmd_SetOverlayAlpha(ScriptCmd *cmd);
void EnemyCmd_SetSplatterKind(ScriptCmd *cmd);
void EnemyCmd_SetTalkable(ScriptCmd *cmd);
void EnemyCmd_SetTargetKind(ScriptCmd *cmd);
void EnemyCmd_SetUnk0Bit1(ScriptCmd *cmd);
void EnemyCmd_SetUnk0Bit2(ScriptCmd *cmd);
void EnemyCmd_SetAltEvents(ScriptCmd *cmd);
void EnemyCmd_SetUnk1Bit3(ScriptCmd *cmd);
void EnemyCmd_SetUnk1Bit4(ScriptCmd *cmd);
void EnemyCmd_SetBusy(ScriptCmd *cmd);
void EnemyCmd_ShowMessage(ScriptCmd *cmd);
void EnemyCmd_StartDying(ScriptCmd *cmd);
void EnemyCmd_StartFadeIn(ScriptCmd *cmd);
void EnemyCmd_StoreHpToFlag(ScriptCmd *cmd);
void EnemyCmd_TestGameFlag(ScriptCmd *cmd);
void EnemyCmd_TestItemBit(ScriptCmd *cmd);
void EnemyCmd_UpdatePartStat(ScriptCmd *cmd);
Actor **EnemyData_Alloc(u16 id);
void EnemyData_GetFile(s32 id, char *out_path, s32 *out_size);
MdlRes **EnemyData_LoadTextures(MemPoolBlock *data);
void EnemyData_ParseWrap(Actor **handle, MdlRes **model);
void EnemyMgr_Init(void);
void EnemyMgr_ReleaseData(Actor **handle);
void EnemyMgr_RequestData(Actor **handle);
void EnemyMgr_Update(void);
void EnemyScr_AIUpdate(Actor *actor, s32 has_target, f32 dist, f32 cos_angle, f32 dy, f32 dt);
u8 EnemyScr_Attack(Actor *actor, u8 motion, s32 part);
u8 EnemyScr_BroadcastQuery(u32 param0, u32 param1);
void EnemyScr_CameraFocus(Actor *actor);
void EnemyScr_DeathEnd(Actor *actor);
void EnemyScr_EventInit(Actor *actor);
void EnemyScr_GetGroundHeight(Actor *actor, u8 *out_mode, f32 *out_max_step, f32 *out_dy);
u16 EnemyScr_GetMoveCmd(Actor *actor, s32 cmd, f32 *out_x, f32 *out_y, f32 *out_z);
u16 EnemyScr_GetMoveCmdAlt(Actor *actor, s32 cmd, f32 *out_x, f32 *out_y, f32 *out_z);
void EnemyScr_GetScriptPath(u8 type, char *path);
void EnemyScr_GetSightWeights(Actor *actor, f32 *out_sight, f32 *out_active, f32 *out_scale_c,
        f32 *out_scale_d, f32 *out_near);
void EnemyScr_GetStatScale(Actor *actor, f32 *out_a, f32 *out_b, f32 *out_physical, f32 *out_magic);
u8 EnemyScr_GetTargeting(
        Actor *actor, s32 prev, u32 targeting, f32 angle, f32 threshold, f32 extent, f32 dist);
s32 EnemyScr_IsAlwaysActive(Actor *actor);
s32 EnemyScr_IsHidden(Actor *actor);
u32 EnemyScr_MotionEnd(Actor *actor);
u32 EnemyScr_MotionEndAlt(Actor *actor);
void EnemyScr_MotionSetChanged(Actor *actor);
u8 EnemyScr_Move(Actor *actor, s32 motion);
u8 EnemyScr_Notify(Actor *actor, u32 area_id, u32 param0, u32 param1);
void EnemyScr_OnDeath(Actor *actor, s32 cause);
u8 EnemyScr_Talk(Actor *actor);
void EnemyScr_Update(Actor *actor, f32 dt);
EnemyType *EnemyType_Get(s32 id);
s32 EnemyType_LoadTable(MemPool *pool);
u16 Enemy_AddHp(Actor *actor, s32 delta);
u16 Enemy_AddPartValue(Actor *actor, u8 idx, s32 delta);
void Enemy_AddStatusFlags(Actor *actor, u8 flags);
void Enemy_BreakPart(Actor *actor, u8 hit_part, s32 flag);
f32 Enemy_CalcAlpha(Actor *actor);
s32 Enemy_CanAct(Actor *actor);
s32 Enemy_CheckOutOfRange(Actor *actor);
void Enemy_ClearFlash(Actor *actor);
void Enemy_CopyHomePos(Actor *actor, Vec *out);
void Enemy_CopyHomeRot(Actor *actor, Vec *out);
void Enemy_CopyPosition(Actor *actor, Vec *out);
void Enemy_CopyRotation(Actor *actor, Vec *out);
void Enemy_CopyTargetPos(Actor *actor, Vec *out);
void Enemy_CopyTargetRot(Actor *actor, Vec *out);
void Enemy_CountHitLanded(Actor *actor);
void Enemy_CountHitTaken(Actor *actor);
void Enemy_Despawn(Actor *actor);
void Enemy_Destroy(Actor **handle);
void Enemy_DropItems(Actor *actor);
u8 Enemy_FindNearestWaypoint(MapRoute *route, Vec *pos);
u8 Enemy_FindWaypointDir(MapRoute *route, Vec *pos, u8 from, u8 to);
u16 Enemy_GetActionFlags(Actor *actor);
u64 Enemy_GetAiStopsOnDeath(Actor *actor);
u64 Enemy_GetAirState(Actor *actor);
f32 Enemy_GetAngleToPlayer(Actor *actor);
s32 Enemy_GetAreaId(Actor *actor);
Vec *Enemy_GetAreaOffset(Actor *actor);
u32 Enemy_GetAreaSpawnId(Actor *actor);
u64 Enemy_GetAttackActive(Actor *actor);
Attack *Enemy_GetAttacks(Actor *actor);
Vec *Enemy_GetBodyPosPtr(Actor *actor);
Vec *Enemy_GetBoneMatrix(Actor *actor, u8 idx);
Vec *Enemy_GetCameraTargetPtr(Actor *actor);
u8 Enemy_GetColliderCount(Actor *actor);
f32 Enemy_GetDistToPlayer(Actor *actor);
u64 Enemy_GetEndMotion(Actor *actor);
s8 Enemy_GetFloorType(Actor *actor);
void Enemy_GetForwardVector(Actor *actor, Vec *out);
Vec *Enemy_GetHeadPosPtr(Actor *actor);
f32 Enemy_GetHeightAboveFloor(Actor *actor);
s32 Enemy_GetHitsLanded(Actor *actor);
s32 Enemy_GetHitsTaken(Actor *actor);
void Enemy_GetHomeAreaSize(Actor *actor, f32 *out_width, f32 *out_height);
f32 Enemy_GetHomeExtent(Actor *actor);
Vec *Enemy_GetHomePosPtr(Actor *actor);
Vec *Enemy_GetHomeRotPtr(Actor *actor);
u16 Enemy_GetHp(Actor *actor);
u32 Enemy_GetHpPercent(Actor *actor);
u8 Enemy_GetHpVariance(Actor *actor);
s8 Enemy_GetLastAttackKind(Actor *actor);
f32 Enemy_GetLookBlend(Actor *actor);
u16 Enemy_GetMaxHp(Actor *actor);
s32 Enemy_GetMotion(Actor *actor);
f32 Enemy_GetMotionLength(Actor *actor, s32 motion);
s32 Enemy_GetMotionSet(Actor *actor);
ActorMoveParams *Enemy_GetMoveParams(Actor *actor);
s32 Enemy_GetNoActorCollision(Actor *actor);
u64 Enemy_GetNoObjectCollision(Actor *actor);
u64 Enemy_GetNoWallCollision(Actor *actor);
void Enemy_GetParamAngles(Actor *actor, f32 *out_a, f32 *out_cos);
ActorPart *Enemy_GetPart(Actor *actor, u8 idx);
u32 Enemy_IsPartFatal(Actor *actor, u8 idx);
u16 Enemy_GetPartMaxValue(Actor *actor, u8 part);
s16 Enemy_GetPartMotionBase(Actor *actor, u8 idx);
ActorPartDef *Enemy_GetPartValue(Actor *actor, u8 idx);
Vec *Enemy_GetPositionPtr(Actor *actor);
f32 Enemy_GetRevealTime(Actor *actor);
void Enemy_GetRightVector(Actor *actor, Vec *out);
Vec *Enemy_GetRotationPtr(Actor *actor);
MapRoute *Enemy_GetRoute(Actor *actor);
ActorSenses *Enemy_GetSenses(Actor *actor);
s32 Enemy_GetSpawnGroup(Actor *actor);
s32 Enemy_GetSpawnId(Actor *actor);
s8 Enemy_GetSplatterKind(Actor *actor);
ActorStats *Enemy_GetStats(Actor *actor);
u8 Enemy_GetStatus(Actor *actor);
f32 Enemy_GetStatusPulse(Actor *actor);
u64 Enemy_GetStatusTint(Actor *actor);
u8 Enemy_GetTargetKind(Actor *actor);
f32 Enemy_GetTurnRateRad(Actor *actor);
u64 Enemy_GetAltEvents(Actor *actor);
u64 Enemy_GetUnk1Bit3(Actor *actor);
u64 Enemy_GetUnk1Bit4(Actor *actor);
f32 Enemy_GetYawToPlayer(Actor *actor);
s32 Enemy_HasCameraFocus(Actor *actor);
s32 Enemy_HasHitActor(Actor *actor);
s32 Enemy_HasHitWall(Actor *actor);
void Enemy_HidePart(Actor *actor, u8 idx);
void Enemy_HidePartWrap(Actor *actor, u8 idx);
void Enemy_InitPart(Actor *actor, u8 idx);
void Enemy_InitState(Actor *actor);
s32 Enemy_IsBusy(Actor *actor);
u8 Enemy_IsCameraFocused(void);
s32 Enemy_IsDead(Actor *actor);
u64 Enemy_IsDying(Actor *actor);
u64 Enemy_IsFlashing(Actor *actor);
u64 Enemy_IsFrameInvulnerable(Actor *actor);
u64 Enemy_IsFrameUnhittable(Actor *actor);
u64 Enemy_IsIgnoringPlayer(Actor *actor);
u64 Enemy_IsImmovable(Actor *actor);
u8 Enemy_IsInHomeArea(Actor *actor, f32 *out);
u64 Enemy_IsInMotion(Actor *actor);
s32 Enemy_IsInvulnerable(Actor *actor);
u64 Enemy_IsOnGround(Actor *actor);
u64 Enemy_IsOneHitKill(Actor *actor);
u64 Enemy_IsOutOfRange(Actor *actor);
u64 Enemy_IsRemoved(Actor *actor);
u64 Enemy_IsSightTick(Actor *actor);
u64 Enemy_IsTalkable(Actor *actor);
u32 Enemy_IsTargetingPlayer(Actor *actor);
u8 Enemy_IsWaypointReachable(MapRoute *route, Vec *origin, Vec *pos, u8 wp);
u32 Enemy_PartSwitchesMotionSet(Actor *actor, u8 idx);
u8 Enemy_PickNearestWaypointToward(MapRoute *route, Vec *origin, Vec *pos);
u8 Enemy_PickRandomWaypoint(MapRoute *route, Vec *pos);
u8 Enemy_PickWaypointDir(MapRoute *route, Vec *origin, Vec *pos, u8 from, u8 to);
u8 Enemy_PickWaypointToward(MapRoute *route, Vec *origin, Vec *pos);
s32 Enemy_RaycastMapA(MapObjArea *area, CollHit *hit, CollSegment *seg, u8 mask, u8 flags);
s32 Enemy_RaycastMapB(MapObjArea *area, CollHit *hit, CollLine *ray, u8 mask, u8 flags);
s32 Enemy_RaycastMapC(MapObjArea *area, CollHit *hit, CollLine *src, u8 mask, u8 flags);
void Enemy_ReattachPart(void *actor, u8 index);
void Enemy_RecordDefeat(Actor *actor, u8 count_kill);
void Enemy_ResetVectors(Actor *actor, u8 unused);
void Enemy_Respawn(Actor *actor);
void Enemy_ScaleStats(Actor *actor, ActorStats *stats, u16 *out);
void Enemy_ScatterPart(Actor *actor, u8 idx);
void Enemy_SelectMotion(Actor *actor, u8 kind, s16 value, s32 flags);
u8 Enemy_SelectTarget(Actor *actor, f32 *out_dist, f32 *out_cos, f32 *out_dy);
void Enemy_SetActionFlags(Actor *actor, u8 set, s32 flags);
void Enemy_SetAiDisabled(s32 value);
void Enemy_SetAiStopsOnDeath(Actor *actor, u8 value);
void Enemy_SetAirState(Actor *actor, u8 value);
void Enemy_SetAlphaTarget(Actor *actor, f32 value);
void Enemy_SetAlwaysActive(Actor *actor, u8 value);
void Enemy_SetAttackActive(Actor *actor, s32 value);
void Enemy_SetCameraFocus(Actor *actor, s32 value);
void Enemy_SetCameraFocused(s32 value);
void Enemy_SetDying(Actor *actor, u8 value);
void Enemy_SetEndMotion(Actor *actor, s32 value);
void Enemy_SetFade(Actor *actor, f32 value);
void Enemy_SetFadeInTime(Actor *actor, f32 value);
void Enemy_SetFadingIn(Actor *actor, s32 value);
void Enemy_SetFloorType(Actor *actor, s8 value);
void Enemy_SetForceVisible(Actor *actor, u8 value);
void Enemy_SetFrameInvulnerable(Actor *actor, s32 value);
void Enemy_SetFrameUnhittable(Actor *actor, s32 value);
void Enemy_SetHitActor(Actor *actor, s32 value);
void Enemy_SetHitWall(Actor *actor, s32 value);
void Enemy_SetIgnorePlayer(Actor *actor, u8 value);
void Enemy_SetImmovable(Actor *actor, u8 value);
void Enemy_SetInMotion(Actor *actor, u8 value);
void Enemy_SetInvulnerable(Actor *actor, u8 value);
void Enemy_SetLastAttackKind(Actor *actor, s32 value);
void Enemy_SetLookBlendRising(Actor *actor, u8 value);
void Enemy_SetMode(Actor *actor, u8 mode);
void Enemy_SetMotionSet(Actor *actor, u8 value);
void Enemy_SetNoActorCollision(Actor *actor, u8 value);
void Enemy_SetNoDrops(Actor *actor, s32 value);
void Enemy_SetNoObjectCollision(Actor *actor, u8 value);
void Enemy_SetNoReward(Actor *actor, s32 value);
void Enemy_SetNoWallCollision(Actor *actor, u8 value);
void Enemy_SetOnGround(Actor *actor, s32 value);
void Enemy_SetOneHitKill(Actor *actor, s32 value);
void Enemy_SetOutOfRange(Actor *actor, s32 value);
void Enemy_SetRemovePending(Actor *actor, s32 value);
void Enemy_SetRevealTimer(Actor *actor, f32 value);
void Enemy_SetSightTick(Actor *actor, s32 value);
void Enemy_SetSpawn(Actor *actor, MapObjArea **area, u16 spawn_idx);
void Enemy_SetTalkable(Actor *actor, u8 value);
void Enemy_SetTargetKind(Actor *actor, u8 value);
void Enemy_SetTargetingPlayer(Actor *actor, s32 value);
void Enemy_SetUnk0Bit1(Actor *actor, u8 value);
void Enemy_SetUnk0Bit2(Actor *actor, u8 value);
void Enemy_SetAltEvents(Actor *actor, u8 value);
void Enemy_SetUnk1Bit3IfIdle(Actor *actor, s32 value);
void Enemy_SetUnk1Bit4IfIdle(Actor *actor, s32 value);
void Enemy_SetBusy(Actor *actor, u8 value);
void Enemy_ShowPart(Actor *actor, u8 idx);
void Enemy_Spawn(Actor **handle);
s32 Enemy_StartIdleMotion(Actor *actor);
void Enemy_SyncPosition(Actor *actor);
u8 Enemy_TryStartAttackMotion(Actor *actor, u8 part, u8 variant);
u8 Enemy_TryStartMoveMotion(Actor *actor);
u8 Enemy_TryStartReactMotion(Actor *actor, u8 part);
u8 Enemy_TryStartTurnMotion(Actor *actor);
void Enemy_UpdateAI(Actor *actor, f32 dt);
void Enemy_UpdateAlpha(Actor *actor, f32 dt);
void Enemy_UpdateDeath(Actor *actor, f32 dt);
void Enemy_UpdateFade(Actor *actor, f32 dt);
void Enemy_UpdateFadeIn(Actor *actor, f32 dt);
void Enemy_UpdateLookBlend(Actor *actor, f32 dt);
void Enemy_UpdateModelMatrix(Actor *actor);
void Enemy_UpdateMotion(Actor *actor, f32 dt);
void Enemy_UpdatePartStat(Actor *actor, u8 idx);
void Enemy_UpdateSfxTransform(Actor *actor);
void Enemy_UpdateTimers(Actor *actor, f32 dt);
Vec *Waypoint_Get(MapRoute *route, u8 wp);
u8 Waypoint_GetLink(MapRoute *route, u8 from, u8 to);
#endif
