#include "common.h"
#include "game/core.h"
#include "game/ui.h"
#include "game/save.h"
#include "game/player.h"

/* sdata_00201B80: the game's data at 0x00201B80..., one object per label. */
/* used by: combat, credits, credits_cb_draw_text, credits_load, databook,
   databook_char_draw, databook_char_list, databook_item_draw,
   databook_item_reset, enemy_list, enemy_manager, enemy_mgr_update,
   enemy_script, equip_draw, equip_reset, file, font_find, font_load,
   frame_inc, game_main, game_request, gs_packet, gs_text_alloc,
   gs_text_begin, gs_text_draw_string, gs_text_emit_glyph, gs_text_emit_quad,
   gs_text_emit_tag, gs_text_end, gs_text_find_glyph, gs_text_flush_packet,
   gs_text_get_color, gs_text_get_count, gs_text_get_pos, gs_text_init,
   gs_text_kick, gs_text_measure, gs_text_parse_escape, gs_text_print_id,
   gs_text_print_id_at, gs_text_printf, gs_text_printf_at,
   gs_text_reset_state, gs_text_set_align, gs_text_set_buffer,
   gs_text_set_color, gs_text_set_color_idx, gs_text_set_color_q,
   gs_text_set_flag, gs_text_set_flag_a, gs_text_set_flag_b,
   gs_text_set_flag_c, gs_text_set_line_height, gs_text_set_pos,
   gs_text_set_priority, gs_text_set_qword, gs_text_set_range,
   gs_text_set_scale, gs_text_set_scale_uniform, gs_text_set_scale_vec,
   gs_text_set_spacing, gs_text_set_vertex, gs_text_set_vram,
   gs_text_wait_dma, hud_draw, hud_warning, item_clear, item_menu_draw,
   map_se_stream, map_sheet, map_state, menu, model_emit, movie, noise_fbm,
   option, option_mode, player, player_stat, player_status, random_next,
   save_byte, save_parse, se_dma, se_flush, sfx_all, sfx_create,
   sfx_sort_by_depth, sfx_system, shop_draw, shop_menu, sound_driver_call,
   sound_emitter, status, storage_draw, text_0016C350.s, texture_hash,
   timer_init, title, ui_anim, ui_draw, ui_gauge, ui_scroll */
#pragma explicit_zero_data on

extern u8 option_rodata_001FCEF0[];
extern u8 option_rodata_001FD090[];
extern u8 equip_draw_bss_00495B60[0x1000];
extern u8 equip_draw_bss_00496B60[0x1000];
extern u8 D_004A4880[];
extern u8 option_mode_bss_004A48A0[0xe0];
extern u8 save_byte_bss_004A5A60[0x49e0];
extern u8 map_state_bss_004AA440[0x2160];

s32 sound_emitter_sdata_00201C38[0x2] = { 1, 0 };
s32 combat_sdata_00201C40[0x2] = { 0x64006400, 0x64006400 };
s32 combat_sdata_00201C48[0x2] = { 1, 0 };
f32 enemy_script_sdata_00201C50[0x2] = { 5000.0f, 0.0f };
s32 gs_packet_sdata_00201C58 = -1;
s32 gs_packet_sdata_00201C5C[0x1] = { -0x80000000 };
f32 gs_packet_sdata_00201C60 = 3000.0f;
f32 gs_packet_sdata_00201C64[0x1] = { 3.141592f };
f32 gs_packet_sdata_00201C68[0x1] = { 3.0f };
f32 gs_packet_sdata_00201C6C[0x1] = { 0.03125f };
f32 gs_packet_sdata_00201C70[0x1] = { 3.141592f };
f32 gs_packet_sdata_00201C74[0x1] = { 3.0f };
f32 gs_packet_sdata_00201C78[0x1] = { 0.03125f };
s32 file_sdata_00201C7C = 3;
s32 frame_inc_sdata_00201C80 = 0x532525;
s32 random_next_sdata_00201C84 = 0x74915435;
s32 random_next_sdata_00201C88 = -0x17cacaac;
