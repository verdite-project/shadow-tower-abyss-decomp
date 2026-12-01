#include "sdk/libvu0.h"
#include "sdk/math.h"
#include "game/map.h"
#include "game/math.h"
#include "game/enemy.h"

void *ActorList_Next(void *);
s32 Enemy_IsBusy(u16 *);
f32 Vec_Distance(Vec *, Vec *);

u16 *Proj_FindEnemyInCone(
        Vec *pos, Vec *dir, s32 checkLineOfSight, f32 maxDistance, f32 pitchSpan, f32 yawSpan) {
    f32 yawError;
    f32 pitchError;
    s32 iterator;
    Vec toEnemy;
    Vec normalizedDir;
    Vec enemyPos;
    Vec hitPos;
    u16 *target;
    u16 *enemy;
    f32 pitchLimit;
    f32 yawLimit;
    f32 range;
    f32 bestScore;
    f32 distance;
    f32 score;
    s32 visible;

    range = maxDistance;
    pitchLimit = (f32)pitchSpan;
    yawLimit = (f32)yawSpan;
    target = NULL;
    bestScore = 65535.0f;
    iterator = 0;
    enemy = (u16 *)ActorList_Next((void *)(&iterator));
    sceVu0Normalize(&normalizedDir, dir);
    if (enemy != NULL) {
        do {
            if (*enemy != 0 && Enemy_IsBusy(enemy) == 0) {
                sceVu0CopyVector(&enemyPos, Enemy_Ptr6F0(enemy));
                distance = Vec_Distance(&enemyPos, pos);
                if (!(range < distance)) {
                    sceVu0SubVector(&toEnemy, &enemyPos, pos);
                    sceVu0Normalize(&toEnemy, &toEnemy);
                    Vec_GetYawPitchBetween(pos, dir, &enemyPos, &yawError, &pitchError);
                    yawError = fabsf(yawError);
                    pitchError = fabsf(pitchError);
                    if (!(0.5f * pitchLimit < pitchError) && !(0.5f * yawLimit < yawError)) {
                        score = (1.0f + pitchError) * (distance * (1.0f + yawError));
                        if (score < 0.0f) {
                            score = -score;
                        }
                        if (score < bestScore) {
                            if (checkLineOfSight != 0) {
                                visible = !Map_LineTest(pos, &enemyPos, 3, 0x26, 0, &hitPos);
                            } else {
                                visible = 1;
                            }
                            if (visible != 0) {
                                bestScore = score;
                                target = enemy;
                            }
                        }
                    }
                }
            }
            enemy = (u16 *)ActorList_Next((void *)(&iterator));
        } while (enemy != NULL);
    }
    return target;
}
