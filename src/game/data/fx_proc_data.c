#include "game/effect.h"
#include "game/enemy.h"
#include "game/entity.h"

/* data_001F1CD0: the game's data at 0x001F1CD0..., one object per label. */
/* used by: actor, fx_proc, script_op */

void Proj_ReleaseEffect(void);
void FxProc_SpawnRandomChild(void);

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
