#include "game/effect.h"
#include "game/enemy.h"
#include "game/entity.h"

/* data_001F1CD0: the game's data at 0x001F1CD0..., one object per label. */
/* used by: actor, fx_proc, script_op */

FxProcFlags fx_proc_flags_001F1E60[0x20] = { { 0 }, { 0 }, { 0 }, { 0 }, { 0 }, { 0 }, { 0 }, { 0 },
    { 0 }, { 0 }, { 0 }, { 0 }, { 0 }, { 1 }, { 0 }, { 0 }, { 0 }, { 0 }, { 0 }, { 0 }, { 0 },
    { 0 }, { 0 }, { 0 }, { 0 }, { 0 }, { 3 }, { 3 }, { 0 }, { 0 }, { 0 }, { 0 } };

FxProc fx_proc_table_001F1EA0[29] = { { FxProc_InitAtOrigin, FxProc_NopC, FxProc_NopA },
    { FxProc_InitAtOrigin, FxProc_NopB, FxProc_NopA },
    { FxProc_InitSeekCone, FxProc_SeekEnemyInCone, FxProc_NopA },
    { FxProc_InitTowardEnemy, FxProc_MoveToward, FxProc_NopA },
    { FxProc_AimAtBestTarget, FxProc_NopC, FxProc_NopA },
    { FxProc_SlideOnSurface, FxProc_StopAtWall, FxProc_NopA },
    { FxProc_AimAtEnemyCone, FxProc_NopC, FxProc_NopA },
    { FxProc_RandomJitter, FxProc_NopC, FxProc_NopA },
    { FxProc_SetDone, FxProc_ScaleByDistance, FxProc_NopA },
    { FxProc_RandomWander, FxProc_NopC, FxProc_NopA },
    { FxProc_AttachRotatedB, FxProc_AttachRotated, FxProc_NopA },
    { FxProc_SnapToGround, FxProc_SpawnTimed, FxProc_NopA },
    { FxProc_TrackEnemyBone, FxProc_PullTowardEnemy, FxProc_NopA },
    { FxProc_InitHoming, FxProc_HomingProjectile, FxProc_ReleaseChild },
    { FxProc_AimAlongGround, FxProc_NopC, FxProc_NopA },
    { FxProc_RandomRingPos, FxProc_NopC, FxProc_NopA },
    { FxProc_SeekNearestEnemy, FxProc_FollowPlayer, FxProc_NopA },
    { FxProc_InitLight, FxProc_UpdateLight, FxProc_StopLight },
    { FxProc_InitAtOrigin, FxProc_SplashDamage, FxProc_NopA },
    { FxProc_ScatterAround, FxProc_NopC, FxProc_NopA },
    { FxProc_RandomBounce, FxProc_DropToGround, FxProc_NopA },
    { FxProc_InitAreaDamage, FxProc_AreaDamageWrap, FxProc_NopA },
    { FxProc_InitAtOrigin, FxProc_FireAtTarget, FxProc_NopA },
    { FxProc_InitChase, FxProc_ChaseEnemy, FxProc_NopA },
    { FxProc_InitAtOrigin, FxProc_SpawnRandomChild, FxProc_NopA },
    { FxProc_FollowEnemy, FxProc_NopC, FxProc_NopA },
    { FxProc_RandomSpin, FxProc_OrientToVelocity, FxProc_NopA },
    { Proj_Update, Proj_UpdateHoming, Proj_ReleaseEffect },
    { Proj_AttachToBoneB, Proj_AttachToBone, FxProc_NopA } };
