#include "m2c.h"
#include "common.h"
#include "game/player.h"

s32 Player_UpdateEquipModel(s32, s32);
s32 Player_RecalcStats(s32, u16, s32);

void Player_AddBaseStats(void *arg0) {
    s32 temp_v0;
    s32 var_v0;
    s32 var_a2;
    s8 *new_var;
    u16 *var_s0;
    u16 temp_a1;

    var_s0 = arg0;
    var_v0 = PlayerData_Get();
    var_a2 = 0;
    do {
        new_var = (s8 *)var_v0;
        temp_a1 = *((u16 *)(new_var + 0x20));
        *((u16 *)(new_var + 0x20)) = (u16)(temp_a1 + (*var_s0));
        if (((s16)(*((u16 *)(new_var + 0x20)))) < 0) {
            *((u16 *)(new_var + 0x20)) = 0U;
        }
        if (((s16)(*((u16 *)(new_var + 0x20)))) > (0x3E8 - 1)) {
            *((u16 *)(new_var + 0x20)) = 0x3E7U;
        }
        var_a2 += 1;
        var_s0 += 1;
        var_v0 += 2;
    } while (var_a2 < 8);
    Player_RecalcStats(3, temp_a1, var_a2);
    temp_v0 = (s32)Player_GetBodyState();
    if (temp_v0 != 0) {
        Player_UpdateEquipModel(temp_v0, 0);
        Player_UpdateEquipModelA((s8 *)temp_v0, 0);
    }
}

s64 PlayerData_GetCunes(void) {
    return (s64)((s64)M2C_FIELD(PlayerData_Get(), u8 *, 0xA6) << 0x30) >> 0x30;
}
