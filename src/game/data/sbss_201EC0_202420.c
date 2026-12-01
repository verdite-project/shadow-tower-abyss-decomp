#include "common.h"

/* sbss_00201E80: the game's .sbss from 0x00201E80, defined from the top down
   (CodeWarrior writes uninitialised objects in reverse order). */
/* used by: actor, actor_attachments, actor_bone, actors, attack_play, bgm,
   cd, chest, coll_ray_vs_model, coll_sweep_segments_init, collision,
   collision_test, combat, credits, databook, databook_char_draw,
   databook_char_update_wrap, databook_item_draw, databook_item_reset, door,
   draw, ending_draw, ending_play, enemy_ai, enemy_data_alloc, enemy_global,
   enemy_init_part_state, enemy_list, enemy_manager, enemy_mgr_update,
   enemy_model, enemy_reset, enemy_script, enemy_state, equip_draw,
   equip_reset, file, font_draw, font_find, font_load, fx, fx_eval, fx_proc,
   fx_proc_chase_enemy, fx_spawn, fx_update_emitter, game_main,
   game_over_reset, game_over_update, game_request, gfx_upload, glow,
   glow_fx, gs_packet, gs_packet_end, hud_draw, hud_draw_compass, hud_marker,
   hud_warning, iop, item_menu_draw, item_obj_save_state, item_object,
   item_object_spawn, light, load_menu, load_menu_draw, loading_draw,
   loading_visible, lz_decompress, map, map_area, map_area_load, map_capsule,
   map_collision, map_command, map_free, map_load_area,
   map_obj_snap_to_ground, map_object, map_object_all, map_object_find,
   map_object_sfx, map_raycast, map_se_load, map_se_stream, map_sheet,
   mdl_draw_meshes, mdl_emit_strip_d, memory, menu, menu_draw, menu_proc,
   message, model_animate, model_draw, model_emit, model_layer, model_load,
   movie, option, option_lerp, pause_menu_entry, pause_menu_open, play_time,
   player, player_flag, player_se, player_stats, player_status,
   projectile_target, resource, save_menu, save_menu_slot, save_system_start,
   save_system_step, save_system_update, screen_fx, screen_fx_begin,
   screen_fx_draw, screen_fx_flash, screen_fx_model, screen_fx_update,
   script, script_command, script_event, se, se_dma, se_flush, sfx, sfx_all,
   sfx_draw, sfx_draw_billboard, sfx_sort_by_depth, sfx_system, shop_draw,
   shop_menu, sound, sound_bank_load, sound_driver_call, sound_driver_flush,
   sound_emitter, sound_start, stream, task_all, task_callback, task_run,
   task_step, tex_resident, text_00145A80.s, text_001787C0.s,
   text_001E8C50.s, texture, texture_anim, timer_init, timer_ticks, title,
   trap, ui_anim, ui_draw, ui_gauge, ui_global */

u8 ending_draw_sbss_00202420[0x60];
