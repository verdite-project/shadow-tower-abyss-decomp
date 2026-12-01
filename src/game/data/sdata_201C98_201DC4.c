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

s32 save_byte_sdata_00201DC4[0x1] = { (s32)save_byte_bss_004A5A60 };

s32 map_state_sdata_00201DC8[0xe] __attribute__((aligned(8))) = { (s32)map_state_bss_004AA440, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

s32 save_parse_sdata_00201E00[0x4] = { (s32)D_004A4880, 0, 0, 0 };
s32 option_mode_sdata_00201E10[0x4] = { (s32)option_mode_bss_004A48A0, 0, 0, 0 };
PlayerData *player_sdata_00201E20 = &player_bss_004B4D10;
s32 player_sdata_00201E24[0x1] = { 0x80 };
u16 hud_warning_sdata_00201E28[0x4] = { 0x6040, 0, 0, 0 };
StatusSeInterval player_status_sdata_00201E30 = { .w = { 90, 45 } };
