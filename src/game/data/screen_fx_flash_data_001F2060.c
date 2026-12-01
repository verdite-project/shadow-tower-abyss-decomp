#include "game/script.h"

/* data_001F2100: the game's data at 0x001F2100..., one object per label. */
/* used by: actor, actor_attachments, actor_bone, attack_trace, draw,
   enemy_list, enemy_model, enemy_reset, fog, fx_proc, fx_proc_chase_enemy,
   fx_proc_random, fx_spawn, fx_update_emitter, game_main, glow_fx,
   gs_packet, item_object_spawn, light, map_area, map_area_load, map_command,
   map_object_check, matrix_from, matrix_lerp, mdl_emit_strip_d, model_emit,
   player, point_light, projectile_target, script_op, sfx, sfx_all,
   sfx_create, sfx_draw, sfx_draw_billboard, sound_emitter */
void ScrCmd_SetVar(void);

Vec matrix_from_data_001F2100 = { 1.0f, 0.0f, 0.0f, 128.0f };
Vec matrix_from_data_001F2110 = { 1.0f, 0.0f, 1.0f, 0.0f };
Vec matrix_from_data_001F2120 = { 1.0f, 1.0f, 1.0f, 1.0f };
f32 matrix_from_data_001F2130[0x4] = { 1.0f, 0.0f, 0.0f, 0.0f };
f32 matrix_from_data_001F2140[0x4] = { 0.0f, 1.0f, 0.0f, 0.0f };
Vec matrix_from_data_001F2150 = { 0.0f, 0.0f, 1.0f, 0.0f };
f32 matrix_from_data_001F2160[0x4] = { 0.0f, 0.0f, 0.0f, 1.0f };

f32 matrix_from_data_001F2170[0x10] = { 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f };

s32 matrix_from_data_001F21B0[0x54] = { (s32)ScrCmd_NopE, (s32)ScrCmd_NopD, (s32)ScrCmd_NopD,
    (s32)ScrCmd_NopC, (s32)ScrCmd_NopB, (s32)ScrCmd_ResetAllSlots, (s32)ScrCmd_SendEvent,
    (s32)ScrCmd_NopD, (s32)ScrCmd_SetVar, (s32)ScrCmd_GetVar, (s32)ScrCmd_Nop, (s32)ScrCmd_GetArg0,
    (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE,
    (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE,
    (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE,
    (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE,
    (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE,
    (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE,
    (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE,
    (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE,
    (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE,
    (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE,
    (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE,
    (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE,
    (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE,
    (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE,
    (s32)ScrCmd_NopE, (s32)ScrCmd_NopE };
