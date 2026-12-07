#include "game/enemy.h"

/* As this unit calls them: the callers disagree on u8/s16 versus s32, so no header has them. */
void Enemy_SetBonusStats(Actor *, s32);

/* Combat_ThresholdClass's result, Enemy_GetHomeExtent's distance from home. */
typedef enum CombatHomeClass {
    COMBAT_HOME_CLOSE = 0, /* <= 0.1 */
    COMBAT_HOME_NEAR = 1, /* <= 0.5 */
    COMBAT_HOME_FAR = 2
} CombatHomeClass;

static inline u8 Combat_ThresholdClass(f32 value) {
    if (!(value <= 0.5f)) {
        return 2;
    }

    if (!(value <= 0.1f)) {
        return 1;
    }

    return 0;
}

void Combat_ChooseHomeAction(
        Actor *actor, u8 mode_in, u8 *out_motion, u8 *out_variant, u8 *out_c, u8 *out_d) {
    u8 flag_a;
    s32 flag_b;
    u16 part_mask;

    flag_b = 0;
    flag_a = 0;
    part_mask = Enemy_GetActionFlags(actor);
    switch (Combat_ThresholdClass(Enemy_GetHomeExtent(actor))) {
    case COMBAT_HOME_CLOSE:
        *out_motion = 0;
        *out_variant = 0;
        flag_a = 0;
        *out_c = 0;
        flag_b = 0;
        *out_d = 0;
        break;
    case COMBAT_HOME_NEAR:
        if (part_mask & 1) {
            flag_a = 0;
            *out_motion = 3;
            flag_b = 0;
            *out_variant = 0;
            *out_c = 0;
            *out_d = 2;
        }

        break;
    case COMBAT_HOME_FAR:
        if (part_mask & 2) {
            *out_motion = 3;
            *out_variant = 1;
            flag_a = 0;
            flag_b = 0;
            *out_c = 0;
            *out_d = 3;
        } else if (part_mask & 4) {
            *out_motion = 3;
            *out_variant = 1;
            flag_a = 1;
            flag_b = 0;
            *out_c = 0;
            *out_d = 3;
        } else if (part_mask & 1) {
            flag_a = 0;
            *out_motion = 3;
            flag_b = 0;
            *out_variant = 0;
            *out_c = 0;
            *out_d = 2;
        }

        break;
    }

    Enemy_SelectMotion(actor, *out_motion, *out_variant, 1);
    Enemy_SetInMotion(actor, flag_a);
    Enemy_SetBonusStats(actor, flag_b);
}
