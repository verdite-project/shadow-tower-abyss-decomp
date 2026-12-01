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
