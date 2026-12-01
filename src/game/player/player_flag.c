#include "common.h"
#include "actor.h"
#include "game/player.h"
#include "sdk/libvu0.h"
#include "sdk/math.h"

u64 Player_GetFlag521b5(void) {
    return (u64)((s64)player_sbss_002022E4->body->ctl.unk_3A1.b << 0x3A) >> 0x3F;
}

void Player_GetRightVector(f32 *v) {
    f32 a = player_sbss_002022E4->body->rot.y;

    a += 1.5707964f;
    v[0] = -sinf(a);
    v[1] = 0.0f;
    v[2] = -cosf(a);
}

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x0, 0x10, 0x14, 0x18, 0x1c, 0x20, 0x24], gap at: 0x8. */
void Player_GetForwardVector(Vec *arg0) {
    f32 temp_f20;

    temp_f20 = player_sbss_002022E4->body->rot.y;
    M2C_FIELD(arg0, f32 *, 0) = (f32)-sinf(temp_f20);
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, f32 *, 8) = (f32)-cosf(temp_f20);
}

Vec *Player_GetRotationPtr(void) {
    return &player_sbss_002022E4->body->rot;
}

void Player_CopyRotation(Vec *v) {
    sceVu0CopyVector(v, &player_sbss_002022E4->body->rot);
}

/* .bss, from the top down (CodeWarrior writes it in reverse) */
s32 D_00270550[0x4];

void *Player_GetPosition(void) {
    Player_GetPos(D_00270550);
    return D_00270550;
}

void Player_CopyPosition(Vec *arg0) {
    Player_GetPos(arg0);
}

ActorBody *Player_GetBody(void) {
    return player_sbss_002022E4->body;
}

void Player_CopyVec(Vec *v) {
    sceVu0CopyVector(v, &player_sbss_002022E4->body->pos);
}
