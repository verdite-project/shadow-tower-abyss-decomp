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
f32 ending_draw_sbss_0020241C;
f32 ending_draw_sbss_00202418;
f32 ending_draw_sbss_00202414;
s32 ending_draw_sbss_00202410;
f32 ending_draw_sbss_0020240C;
f32 ending_draw_sbss_00202408;
f32 map_sheet_sbss_00202404;
s32 movie_sbss_00202400;
s32 movie_sbss_002023FC;
s32 movie_sbss_002023F8;
s32 movie_sbss_002023F4;
s32 movie_sbss_002023F0;
s32 movie_sbss_002023EC;
s32 save_system_step_sbss_002023E8;
u8 save_system_step_sbss_002023E4[0x4];
s32 save_system_step_sbss_002023E0;
u8 save_system_start_sbss_002023DC[0x4];
s32 save_system_step_sbss_002023D8;
s32 save_system_step_sbss_002023D4;
s32 save_system_start_sbss_002023D0;
s32 save_system_start_sbss_002023CC;
s32 save_system_step_sbss_002023C8;
s32 save_system_step_sbss_002023C4;
s32 save_system_step_sbss_002023C0;
s32 save_system_step_sbss_002023BC;
s32 save_system_start_sbss_002023B8;
s32 save_system_step_sbss_002023B4;
u8 map_se_stream_sbss_002023B0[0x4];
u8 glow_fx_sbss_002023AC[0x4];
s32 task_callback_sbss_002023A8;
u8 play_time_sbss_002023A0[0x8]; /* also D_002023A5, D_002023A6, D_002023A7 */
u8 play_time_sbss_00202398[0x8]; /* also D_00202399, D_0020239A, D_0020239B, D_0020239D */
u8 play_time_sbss_00202390[0x8];
u8 play_time_sbss_00202388[0x8];
u8 play_time_sbss_00202380[0x8]; /* also D_00202385, D_00202386, D_00202387 */
s32 shop_menu_sbss_0020237C;
u8 shop_menu_sbss_00202378[0x4];
u8 shop_menu_sbss_00202370[0x8];
f32 shop_menu_sbss_0020236C;
f32 shop_menu_sbss_00202368;
f32 shop_menu_sbss_00202364;
f32 shop_menu_sbss_00202360;
f32 shop_menu_sbss_0020235C;
s32 shop_menu_sbss_00202358;
u8 credits_sbss_00202354[0x4]; /* also D_00202356 */
u8 credits_sbss_00202350[0x4]; /* also D_00202352 */
u8 credits_sbss_00202348[0x8];
f32 credits_sbss_00202344;
s32 credits_sbss_00202340;
u8 credits_sbss_0020233C[0x4];
f32 credits_sbss_00202338;
u8 credits_sbss_00202334[0x4];
s32 se_dma_sbss_00202330;
s32 se_sbss_0020232C;
u8 se_flush_sbss_00202328[0x4];
s32 se_sbss_00202324;
s32 se_sbss_00202320;
s32 bgm_sbss_0020231C;
s32 sound_driver_flush_sbss_00202318;
u8 bgm_sbss_00202314[0x4];
u8 bgm_sbss_00202310[0x4];
u8 stream_sbss_0020230C[0x4];
s32 sound_driver_flush_sbss_00202308;
u8 sound_driver_call_sbss_00202300[0x8];
s32 sound_driver_call_sbss_002022FC;
s32 player_se_sbss_002022F8;
s32 player_se_sbss_002022F4;
struct Obj3D *player_se_sbss_002022F0;
s32 player_sbss_002022EC;
f32 player_sbss_002022E8;
u8 player_sbss_002022E4[0x4];
s32 hud_warning_sbss_002022E0;
f32 player_sbss_002022DC;
s32 player_sbss_002022D8;
u8 map_object_all_sbss_002022D4[0x4];
u8 map_area_load_sbss_002022D0[0x4];
u8 gfx_build_view_matrices_sbss_002022C0[0x10]; /* also D_002022C4 */
u8 player_sbss_002022BC[0x4];
u8 sound_sbss_002022B8[0x4];
s32 map_area_load_sbss_002022B4;
struct ItemDefinition *item_object_sbss_002022B0;
u8 item_object_sbss_002022A0[0x10]; /* also D_002022A4 */
u8 item_object_sbss_00202290[0x10];
s32 item_object_spawn_sbss_0020228C;
u8 item_object_sbss_00202288[0x4];
u8 enemy_model_sbss_00202284[0x4];
u8 enemy_list_sbss_00202280[0x4];
u8 enemy_list_sbss_00202278[0x8];
s32 enemy_list_sbss_00202274;
s32 title_sbss_00202270;
s32 title_sbss_0020226C;
s32 title_sbss_00202268;
f32 title_sbss_00202264;
s32 title_sbss_00202260;
s32 title_sbss_0020225C;
s32 title_sbss_00202258;
s32 title_sbss_00202254;
s32 title_sbss_00202250;
s32 title_sbss_0020224C;
s32 title_sbss_00202248;
s32 title_sbss_00202244;
s32 title_sbss_00202240;
s32 title_sbss_0020223C;
s32 shop_draw_sbss_00202238;
s32 shop_draw_sbss_00202234;
s32 shop_draw_sbss_00202230;
f32 shop_draw_sbss_0020222C;
f32 shop_draw_sbss_00202228;
s32 shop_draw_sbss_00202224;
s32 shop_draw_sbss_00202220;
u8 game_over_reset_sbss_0020221C[0x4];
s32 game_over_reset_sbss_00202218;
s32 game_over_reset_sbss_00202214;
s32 game_over_reset_sbss_00202210;
s32 game_over_update_sbss_0020220C;
s32 pause_menu_entry_sbss_00202208;
s32 pause_menu_entry_sbss_00202204;
s32 item_menu_draw_sbss_00202200;
s32 item_menu_draw_sbss_002021FC;
s32 item_menu_draw_sbss_002021F8;
s32 item_menu_draw_sbss_002021F4;
s32 item_menu_draw_sbss_002021F0;
s32 item_menu_draw_sbss_002021EC;
s32 item_menu_draw_sbss_002021E8;
s32 item_menu_draw_sbss_002021E4;
s32 item_menu_draw_sbss_002021E0;
s32 hud_draw_sbss_002021DC;
s32 hud_draw_sbss_002021D8;
u8 hud_draw_sbss_002021D0[0x8];
s32 hud_draw_sbss_002021CC;
f32 hud_draw_sbss_002021C8;
f32 hud_draw_sbss_002021C4;
s32 hud_draw_sbss_002021C0;
f32 equip_draw_sbss_002021BC;
f32 equip_draw_sbss_002021B8;
s32 equip_draw_sbss_002021B4;
s32 equip_draw_sbss_002021B0;
s32 equip_draw_sbss_002021AC;
s32 databook_item_reset_sbss_002021A8;
u32 databook_item_reset_sbss_002021A4;
f32 databook_item_draw_sbss_002021A0;
f32 databook_item_draw_sbss_0020219C;
s32 databook_item_draw_sbss_00202198;
s32 databook_item_draw_sbss_00202194;
u32 databook_item_reset_sbss_00202190;
s32 databook_char_update_wrap_sbss_0020218C;
s32 db_char_proc_draw_info_sbss_00202188;
u32 databook_char_update_wrap_sbss_00202184;
s8 *databook_sbss_00202180;
u8 databook_sbss_0020217C[0x4];
s32 *databook_sbss_00202178;
u8 databook_sbss_00202174[0x4];
s32 *databook_sbss_00202170;
s8 *databook_sbss_0020216C;
s8 *databook_sbss_00202168;
u8 databook_sbss_00202164[0x4];
u8 databook_sbss_00202160[0x4];
u8 databook_sbss_0020215C[0x4];
u8 databook_sbss_00202158[0x4];
s32 databook_sbss_00202154;
s32 *ending_play_sbss_00202150;
s32 *ending_play_sbss_0020214C;
s32 ending_play_sbss_00202148;
s32 ending_play_sbss_00202144;
s32 load_menu_sbss_00202140;
f32 load_menu_draw_sbss_0020213C;
s32 option_lerp_sbss_00202138;
s32 option_lerp_sbss_00202134;
s32 option_sbss_00202130;
u8 option_sbss_0020212C[0x4]; /* also D_0020212F */
s32 option_sbss_00202128;
s32 menu_proc_sbss_00202120[0x2];
f32 save_menu_slot_sbss_0020211C;
s32 message_sbss_00202118;
f32 menu_sbss_00202114;
f32 menu_sbss_00202110;
f32 menu_sbss_0020210C;
f32 menu_sbss_00202108;
f32 menu_sbss_00202104;
s32 menu_sbss_00202100;
u8 menu_sbss_002020F8[0x8];
u8 menu_sbss_002020F0[0x8];
u8 menu_sbss_002020E8[0x8];
u8 menu_sbss_002020E0[0x8];
u8 menu_sbss_002020DC[0x4];
f32 menu_sbss_002020D8;
f32 hud_draw_sbss_002020D4;
s32 font_load_sbss_002020D0;
u8 font_load_sbss_002020CC[0x4];
u8 font_load_sbss_002020C8[0x4];
s32 font_load_sbss_002020C4;
s32 menu_draw_sbss_002020C0;
f32 ui_gauge_sbss_002020BC;
f32 ui_gauge_sbss_002020B8;
f32 ui_gauge_sbss_002020B4;
f32 ui_gauge_sbss_002020B0;
u8 ui_gauge_sbss_002020AC[0x4];
u8 ui_gauge_sbss_002020A8[0x4];
f32 ui_gauge_sbss_002020A4;
f32 ui_gauge_sbss_002020A0;
u8 ui_gauge_sbss_0020209C[0x4];
u8 ui_gauge_sbss_00202098[0x4];
u8 ui_gauge_sbss_00202094[0x4];
u8 ui_gauge_sbss_00202090[0x4];
u8 ui_gauge_sbss_0020208C[0x4];
u8 ui_gauge_sbss_00202088[0x4];
f32 ui_gauge_sbss_00202084;
s32 ui_gauge_sbss_00202080;
s32 ui_gauge_sbss_0020207C;
u8 menu_proc_draw_weight_sbss_00202078[0x4];
u8 menu_proc_draw_weight_sbss_00202074[0x4];
s32 ui_global_sbss_00202070;
s32 ui_draw_sbss_0020206C;
void *font_draw_sbss_00202068;
s32 font_draw_sbss_00202064;
s32 font_draw_sbss_00202060;
f32 ui_anim_sbss_0020205C;
f32 ui_anim_sbss_00202058;
f32 ui_anim_sbss_00202054;
f32 ui_anim_sbss_00202050;
s32 ui_anim_sbss_0020204C;
u8 ui_anim_sbss_00202048[0x4];
s32 ui_anim_sbss_00202044;
u8 ui_anim_sbss_00202040[0x4];
s32 ui_anim_sbss_0020203C;
s32 map_command_sbss_00202038;
u8 map_command_sbss_00202034[0x4];
u8 door_sbss_00202030[0x4];
u32 lz_decompress_b_sbss_0020202C;
u8 lz_decompress_b_sbss_00202028[0x4];
u8 timer_init_sbss_00202024[0x4];
s32 timer_ticks_sbss_00202020;
u8 timer_init_sbss_0020201C[0x4];
u8 tex_resident_sbss_00202018[0x4];
u8 texture_sbss_00202010[0x8];
s32 texture_sbss_0020200C;
u8 model_emit_sbss_00202008[0x4];
s32 model_layer_sbss_00202004;
s32 model_layer_sbss_00202000;
s32 model_layer_sbss_00201FFC;
s32 model_layer_sbss_00201FF8;
s32 model_layer_sbss_00201FF4;
s32 model_layer_sbss_00201FF0;
s32 texture_anim_sbss_00201FEC;
u8 sfx_system_sbss_00201FE8[0x4];
s32 sfx_all_sbss_00201FE4;
u8 sfx_all_sbss_00201FE0[0x4];
u8 fx_spawn_sbss_00201FDC[0x4];
u8 sfx_system_sbss_00201FD8[0x4];
u8 sfx_system_sbss_00201FD4[0x4];
u8 sfx_all_sbss_00201FD0[0x4];
u8 sfx_system_sbss_00201FC0[0x10];
u8 sfx_all_sbss_00201FB0[0x10];
u32 sfx_system_sbss_00201FAC;
u8 enemy_script_sbss_00201FA8[0x4];
u8 script_event_sbss_00201FA4[0x4];
u8 fx_sbss_00201FA0[0x4];
s32 fx_sbss_00201F9C;
s32 fx_sbss_00201F98;
u8 fx_sbss_00201F94[0x4];
s32 game_main_sbss_00201F90;
s32 file_sbss_00201F8C;
s32 file_sbss_00201F88;
s32 cd_sbss_00201F84;
u8 file_sbss_00201F80[0x4];
u8 screen_fx_update_sbss_00201F78[0x8];
u8 gfx_build_view_matrices_sbss_00201F74[0x4];
u8 gfx_build_view_matrices_sbss_00201F70[0x4];
u8 gfx_build_view_matrices_sbss_00201F6C[0x4];
u8 gfx_build_view_matrices_sbss_00201F68[0x4];
u8 gfx_build_view_matrices_sbss_00201F64[0x4];
u8 gfx_build_view_matrices_sbss_00201F60[0x4];
u8 gfx_build_view_matrices_sbss_00201F5C[0x4];
u8 gfx_build_view_matrices_sbss_00201F58[0x4];
u32 mdl_emit_strip_d_sbss_00201F54;
u8 model_emit_sbss_00201F50[0x4];
u8 model_emit_sbss_00201F4C[0x4];
s32 model_draw_sbss_00201F48;
u8 gfx_upload_sbss_00201F44[0x4];
u8 sfx_draw_billboard_sbss_00201F40[0x4];
s32 draw_sbss_00201F3C;
u8 gfx_upload_sbss_00201F38[0x4];
u8 gs_packet_sbss_00201F34[0x4];
u8 gs_packet_sbss_00201F30[0x4];
s32 sfx_all_sbss_00201F2C;
s32 gs_packet_sbss_00201F28;
s32 coll_sweep_segments_init_sbss_00201F24;
s32 task_run_sbss_00201F20;
u8 enemy_global_sbss_00201F1C[0x4];
u8 enemy_global_sbss_00201F18[0x4];
u8 actors_sbss_00201F14[0x4];
u8 enemy_ai_sbss_00201F10[0x4];
u8 screen_fx_begin_sbss_00201F0C[0x4];
u8 screen_fx_begin_sbss_00201F08[0x4];
u8 screen_fx_begin_sbss_00201F04[0x4];
u32 screen_fx_draw_sbss_00201F00;
u8 screen_fx_begin_sbss_00201EFC[0x4];
u8 screen_fx_begin_sbss_00201EF8[0x4];
u32 screen_fx_draw_sbss_00201EF4;
u32 screen_fx_begin_sbss_00201EF0;
u8 screen_fx_begin_sbss_00201EEC[0x4];
s32 sound_emitter_sbss_00201EE8;
u8 sound_emitter_sbss_00201EE4[0x4];
u8 sound_emitter_sbss_00201EE0[0x4]; /* also D_00201EE2 */
u8 sound_emitter_sbss_00201ED8[0x8];
u8 sound_sbss_00201ED4[0x4]; /* also D_00201ED5, D_00201ED6, D_00201ED7 */
u8 sound_emitter_sbss_00201ED0[0x4];
u8 sound_bank_load_sbss_00201EC0[0x10]; /* also D_00201EC4 */
