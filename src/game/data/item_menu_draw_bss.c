#include "common.h"

/* bss_004A1A50: the game's .bss from 0x004A1A50, defined from the top down
   (CodeWarrior writes uninitialised objects in reverse order). */
/* used by: equip_draw, equip_reset, hud_draw, item_menu_draw */

u8 item_menu_draw_bss_004A32AC[0x4];
u8 item_menu_draw_bss_004A32A8[0x4];
u8 item_menu_draw_bss_004A32A4[0x4];
u8 item_menu_draw_bss_004A32A0[0x4];
s32 item_menu_draw_bss_004A3290[0x4];
u8 item_menu_proc_draw_info_bss_004A3280[0x10];
u8 item_menu_proc_draw_info_bss_004A3250[0x30];
s8 item_menu_proc_draw_info_bss_004A3150[0x100];
u8 item_menu_proc_draw_info_bss_004A3140[0x10]; /* also D_004A3144 */
u8 item_menu_proc_draw_info_bss_004A3130[0x10]; /* also D_004A3134 */
u8 item_menu_proc_draw_info_bss_004A3120[0x10]; /* also D_004A3124 */
u8 item_menu_proc_draw_info_bss_004A3110[0x10];
u8 item_menu_proc_draw_info_bss_004A3100[0x10];
u8 item_menu_proc_draw_info_bss_004A30F0[0x10];
u8 item_menu_proc_draw_info_bss_004A30E0[0x10];
u8 hud_draw_bss_004A30D0[0x10];
u8 hud_draw_bss_004A2CE0[0x3f0];
u8 hud_draw_bss_004A2CD0[0x10];
u8 hud_draw_bss_004A28E0[0x3f0];
u8 equip_draw_bss_004A28D0[0x10];
s32 equip_draw_bss_004A28C0[0x4];

u8 equip_draw_bss_004A1A50[0xe70] __attribute__((aligned(4)));
