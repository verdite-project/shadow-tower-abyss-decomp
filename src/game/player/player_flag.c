#include "common.h"
#include "sdk/libvu0.h"
#include "sdk/math.h"
/* a view of ActorBody, not merged */
typedef struct {
    char pad[0x24];
    f32 yaw;
} B;

/* a view of Actor, not merged */
typedef struct {
    char pad[0x518];
    B *b;
} S_Player_GetRightVector;

/* a view of Actor, not merged */
typedef struct {
    char pad[0x518];
    u8 *p;
} S_Player_CopyRotation;

/* a view of Actor, not merged */
typedef struct {
    char pad[0x518];
    f32 *v;
} S_Player_CopyVec;

extern void *player_sbss_002022E4;

u64 Player_GetFlag521b5(void) {
    return (u64)((s64)M2C_FIELD(M2C_FIELD(player_sbss_002022E4, void **, 0x518), u8 *, 0x521)
                   << 0x3A) >>
           0x3F;
}

void Player_GetRightVector(f32 *v) {
    f32 a = ((S_Player_GetRightVector *)player_sbss_002022E4)->b->yaw;

    a += 1.5707964f;
    v[0] = -sinf(a);
    v[1] = 0.0f;
    v[2] = -cosf(a);
}

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x0, 0x10, 0x14, 0x18, 0x1c, 0x20, 0x24], gap at: 0x8. */
void Player_GetForwardVector(Vec *arg0) {
    f32 temp_f20;

    temp_f20 = M2C_FIELD(M2C_FIELD(player_sbss_002022E4, void **, 0x518), f32 *, 0x24);
    M2C_FIELD(arg0, f32 *, 0) = (f32)-sinf(temp_f20);
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, f32 *, 8) = (f32)-cosf(temp_f20);
}

s32 Player_GetRotationPtr(void) {
    return M2C_FIELD(player_sbss_002022E4, s32 *, 0x518) + 0x20;
}

void Player_CopyRotation(f32 *v) {
    sceVu0CopyVector(v, (f32 *)(((S_Player_CopyRotation *)player_sbss_002022E4)->p + 0x20));
}

/* .bss, from the top down (CodeWarrior writes it in reverse) */
s32 D_00270550[0x4];

void *Player_GetPosition(void) {
    Player_GetPos(D_00270550);
    return D_00270550;
}

void Player_CopyPosition(s8 *arg0) {
    Player_GetPos((void *)arg0);
}

s32 Player_GetBody(void) {
    return M2C_FIELD(player_sbss_002022E4, s32 *, 0x518);
}

void Player_CopyVec(Vec *v) {
    sceVu0CopyVector(v, ((S_Player_CopyVec *)player_sbss_002022E4)->v);
}
