#include "common.h"

/* bss_0030D9A0: the game's .bss from 0x0030D9A0, defined from the top down
   (CodeWarrior writes uninitialised objects in reverse order). */
/* used by: coll_ray_vs_model, coll_sphere_vs_mesh, coll_sweep_segments_init,
   collision_vs, enemy_effect, enemy_model, enemy_reset, fx_proc,
   fx_proc_chase_enemy, game_main, glow, glow_add, glow_fx, item_object,
   light, lightning, map_area, map_area_load, map_object_check, map_state,
   player, player_se, point_light, quat, screen_fx_update, sfx_draw,
   sfx_system, sound_bank_load, text_colour */

u8 text_colour_bss_0030D9A0[0x6000];
