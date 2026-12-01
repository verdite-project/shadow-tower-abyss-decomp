#include "game/effect.h"
#include "game/enemy.h"
#include "game/entity.h"

/* data_001F1CD0: the game's data at 0x001F1CD0..., one object per label. */
/* used by: actor, fx_proc, script_op */

void Proj_ReleaseEffect(void);
void FxProc_SpawnRandomChild(void);

s32 script_op_data_001F1CD0[0x64] = { (s32)EnemyCmd_ResetVectors, (s32)EnemyCmd_Nop,
    (s32)EnemyCmd_Nop, (s32)EnemyCmd_Nop, (s32)EnemyCmd_ShakeCamera, (s32)EnemyCmd_SpawnItem,
    (s32)EnemyCmd_GetModelPos, (s32)EnemyCmd_PlaySe, (s32)EnemyCmd_SetMapObjFlag,
    (s32)EnemyCmd_Set609, (s32)EnemyCmd_SelectMotionB, (s32)EnemyCmd_SetMode,
    (s32)EnemyCmd_GetHpPercent, (s32)EnemyCmd_AddPartValue, (s32)EnemyCmd_Get5B0b0,
    (s32)EnemyCmd_AddHp, (s32)EnemyCmd_Set5B0b1, (s32)EnemyCmd_GetType, (s32)EnemyCmd_Random,
    (s32)EnemyCmd_KillNow, (s32)EnemyCmd_Set5B0b7, (s32)EnemyCmd_SetDead,
    (s32)EnemyCmd_TestGameFlag, (s32)EnemyCmd_SetGameFlag, (s32)EnemyCmd_Set5B1b0,
    (s32)EnemyCmd_RegisterSeen, (s32)EnemyCmd_RegisterKill, (s32)EnemyCmd_UpdateParamFlags,
    (s32)EnemyCmd_Set5B1b1, (s32)EnemyCmd_GetParamIdx, (s32)EnemyCmd_Set5B1b2Notify,
    (s32)EnemyCmd_Set5B1b3, (s32)EnemyCmd_Set5B1b5, (s32)EnemyCmd_HealPercent,
    (s32)EnemyCmd_Set5B0b0, (s32)EnemyCmd_BreakPart, (s32)EnemyCmd_Set5B1b6, (s32)EnemyCmd_Set5B1b7,
    (s32)EnemyCmd_BroadcastFrame, (s32)EnemyCmd_Set5B2b0, (s32)EnemyCmd_Set5B3b3,
    (s32)EnemyCmd_ResetState, (s32)EnemyCmd_SpawnEffectB, (s32)EnemyCmd_StopEffect,
    (s32)EnemyCmd_SpawnEffect, (s32)EnemyCmd_GetPosition, (s32)EnemyCmd_Set5B2b4,
    (s32)EnemyCmd_FindSpawnPoint, (s32)EnemyCmd_Set5B1b4, (s32)EnemyCmd_StoreHpToFlag,
    (s32)EnemyCmd_ClampHpFromFlag, (s32)EnemyCmd_Set5B0b2, (s32)EnemyCmd_Set5B2b1,
    (s32)EnemyCmd_Set5B2b2, (s32)EnemyCmd_Set5B2b6w2, (s32)EnemyCmd_ReturnToTitle,
    (s32)EnemyCmd_SetHiddenFlags, (s32)EnemyCmd_Kill, (s32)EnemyCmd_BroadcastMotion,
    (s32)EnemyCmd_GetTargetPos, (s32)EnemyCmd_InitPart, (s32)EnemyCmd_LoadPart,
    (s32)EnemyCmd_UpdatePartStat, (s32)EnemyCmd_GetVec660, (s32)EnemyCmd_SetPartValue,
    (s32)EnemyCmd_ResolveHit, (s32)EnemyCmd_GetMotionFrame, (s32)EnemyCmd_StartTimer,
    (s32)EnemyCmd_Set5B4b4, (s32)EnemyCmd_Set5A1b5, (s32)EnemyCmd_SelectMotion,
    (s32)EnemyCmd_GetPlayerValue, (s32)EnemyCmd_Get608, (s32)EnemyCmd_GetRelativePos,
    (s32)EnemyCmd_Set60B, (s32)EnemyCmd_Set5B8, (s32)EnemyCmd_Set5B4b5, (s32)EnemyCmd_Set5B4b6,
    (s32)EnemyCmd_GetGlobal, (s32)EnemyCmd_GetFlag, (s32)EnemyCmd_Set5B5b7, (s32)EnemyCmd_Nop,
    (s32)EnemyCmd_Nop, (s32)EnemyCmd_Nop, (s32)EnemyCmd_Nop, (s32)EnemyCmd_Nop, (s32)EnemyCmd_Nop,
    (s32)EnemyCmd_Nop, (s32)EnemyCmd_Nop, (s32)EnemyCmd_Nop, (s32)EnemyCmd_Nop, (s32)EnemyCmd_Nop,
    (s32)EnemyCmd_Nop, (s32)EnemyCmd_Nop, (s32)EnemyCmd_Nop, (s32)EnemyCmd_Nop, (s32)EnemyCmd_Nop,
    (s32)EnemyCmd_Nop, (s32)EnemyCmd_Nop, (s32)EnemyCmd_Nop };

u16 fx_proc_data_001F1E60[0x20] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 3, 3, 0, 0, 0, 0 };

s32 fx_proc_data_001F1EA0[0x1] = { (s32)FxProc_InitAtOrigin };
s32 fx_proc_data_001F1EA4[0x1] = { (s32)FxProc_NopC };

s32 fx_proc_data_001F1EA8[0x56] __attribute__((aligned(8))) = { (s32)FxProc_NopA,
    (s32)FxProc_InitAtOrigin, (s32)FxProc_NopB, (s32)FxProc_NopA, (s32)FxProc_InitSeekCone,
    (s32)FxProc_SeekEnemyInCone, (s32)FxProc_NopA, (s32)FxProc_InitTowardEnemy,
    (s32)FxProc_MoveToward, (s32)FxProc_NopA, (s32)FxProc_AimAtBestTarget, (s32)FxProc_NopC,
    (s32)FxProc_NopA, (s32)FxProc_SlideOnSurface, (s32)FxProc_StopAtWall, (s32)FxProc_NopA,
    (s32)FxProc_AimAtEnemyCone, (s32)FxProc_NopC, (s32)FxProc_NopA, (s32)FxProc_RandomJitter,
    (s32)FxProc_NopC, (s32)FxProc_NopA, (s32)FxProc_SetDone, (s32)FxProc_ScaleByDistance,
    (s32)FxProc_NopA, (s32)FxProc_RandomWander, (s32)FxProc_NopC, (s32)FxProc_NopA,
    (s32)FxProc_AttachRotatedB, (s32)FxProc_AttachRotated, (s32)FxProc_NopA,
    (s32)FxProc_SnapToGround, (s32)FxProc_SpawnTimed, (s32)FxProc_NopA, (s32)FxProc_TrackEnemyBone,
    (s32)FxProc_PullTowardEnemy, (s32)FxProc_NopA, (s32)FxProc_InitHoming,
    (s32)FxProc_HomingProjectile, (s32)FxProc_ReleaseChild, (s32)FxProc_AimAlongGround,
    (s32)FxProc_NopC, (s32)FxProc_NopA, (s32)FxProc_RandomRingPos, (s32)FxProc_NopC,
    (s32)FxProc_NopA, (s32)FxProc_SeekNearestEnemy, (s32)FxProc_FollowPlayer, (s32)FxProc_NopA,
    (s32)FxProc_InitLight, (s32)FxProc_UpdateLight, (s32)FxProc_StopLight, (s32)FxProc_InitAtOrigin,
    (s32)FxProc_SplashDamage, (s32)FxProc_NopA, (s32)FxProc_ScatterAround, (s32)FxProc_NopC,
    (s32)FxProc_NopA, (s32)FxProc_RandomBounce, (s32)FxProc_DropToGround, (s32)FxProc_NopA,
    (s32)FxProc_InitAreaDamage, (s32)FxProc_AreaDamageWrap, (s32)FxProc_NopA,
    (s32)FxProc_InitAtOrigin, (s32)FxProc_FireAtTarget, (s32)FxProc_NopA, (s32)FxProc_InitChase,
    (s32)FxProc_ChaseEnemy, (s32)FxProc_NopA, (s32)FxProc_InitAtOrigin,
    (s32)FxProc_SpawnRandomChild, (s32)FxProc_NopA, (s32)FxProc_FollowEnemy, (s32)FxProc_NopC,
    (s32)FxProc_NopA, (s32)FxProc_RandomSpin, (s32)FxProc_OrientToVelocity, (s32)FxProc_NopA,
    (s32)Proj_Update, (s32)Proj_UpdateHoming, (s32)Proj_ReleaseEffect, (s32)Proj_AttachToBoneB,
    (s32)Proj_AttachToBone, (s32)FxProc_NopA, 0 };
