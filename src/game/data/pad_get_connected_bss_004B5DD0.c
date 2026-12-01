#include "common.h"

/* bss_004B6380: the game's .bss from 0x004B6380, defined from the top down
   (CodeWarrior writes uninitialised objects in reverse order). */
/* used by: mc_check_room, mc_get_card_status, mc_get_card_type_raw,
   mc_get_format_raw, mc_get_free_clusters, mc_get_info_status,
   mc_get_result, mc_get_state, mc_init, mc_set_error_status, mc_start_chdir,
   mc_start_check, mc_start_copy_file, mc_start_format, mc_start_get_dir,
   mc_start_mkdir, mc_start_read, mc_start_read_b, mc_start_read_checked,
   mc_start_write, mc_start_write_checked, mc_step_chdir, mc_step_check,
   mc_step_copy_file, mc_step_find_file, mc_step_format, mc_step_get_dir,
   mc_step_get_info, mc_step_mkdir, mc_step_read, mc_step_read_checked,
   mc_step_write, mc_step_write_checked, mc_update, pad_clear_repeat,
   pad_get_buttons, pad_get_connected, pad_get_mode, pad_get_record,
   pad_get_stick_lx, pad_get_stick_ly, pad_get_stick_r, pad_get_trigger,
   pad_init, pad_is_analog, pad_port_open, pad_request_analog,
   pad_request_digital, pad_set_act_buffer, pad_set_enabled, pad_set_repeat,
   pad_set_rumble, pad_set_rumble_large, pad_update_all, sound_driver_call,
   stats */

s32 mc_step_write_checked_bss_004B68D0[0xc];
u8 mc_dir_buf_004B68C0[0x10];

u8 mc_step_read_checked_bss_004B6474[0x44c] __attribute__((aligned(4))); /* also D_004B6478 */

s32 mc_set_error_status_bss_004B6450[0x9];
s32 mc_get_result_bss_004B644C[0x1];

u8 mc_step_read_bss_004B63B4[0x98]
        __attribute__((aligned(4))); /* also mc_state_004B63B8, D_004B6418 */

s32 mc_step_copy_file_bss_004B63B0[0x1];
s32 mc_step_copy_file_bss_004B63AC[0x1];
s32 mc_step_copy_file_bss_004B63A8[0x1];
s32 mc_step_copy_file_bss_004B63A4[0x1];
s32 mc_step_write_bss_004B63A0[0x1];
u32 mc_step_write_bss_004B639C[0x1];
s32 mc_step_read_checked_bss_004B6398[0x1];
s32 mc_step_read_checked_bss_004B6394[0x1];
s32 mc_step_read_checked_bss_004B6390[0x1];
s32 mc_step_read_checked_bss_004B638C[0x1];
u8 mc_step_write_checked_bss_004B6388[0x4];
u8 mc_step_write_checked_bss_004B6384[0x4];
u8 mc_step_write_checked_bss_004B6380[0x4];
