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

#ifndef NONMATCHING /* the NONMATCHING build defines these in their owners */
u8 gEndingDrawSbss_00202420[0x60];
f32 gEndingDrawSbss_0020241C;
f32 gEndingDrawSbss_00202418;
f32 gEndingDrawSbss_00202414;
s32 gEndingDrawSbss_00202410;
f32 gEndingDrawSbss_0020240C;
f32 gEndingDrawSbss_00202408;
f32 gMapSheetSbss_00202404;
s32 gMovieSbss_00202400;
s32 gMovieSbss_002023FC;
s32 gMovieSbss_002023F8;
s32 gMovieSbss_002023F4;
s32 gMovieSbss_002023F0;
s32 gMovieSbss_002023EC;
s32 gSaveSystemStepSbss_002023E8;
u8 gSaveSystemStepSbss_002023E4[0x4];
s32 gSaveSystemStepSbss_002023E0;
u8 gSaveSystemStartSbss_002023DC[0x4];
s32 gSaveSystemStepSbss_002023D8;
s32 gSaveSystemStepSbss_002023D4;
s32 gSaveSystemStartSbss_002023D0;
s32 gSaveSystemStartSbss_002023CC;
s32 gSaveSystemStepSbss_002023C8;
s32 gSaveSystemStepSbss_002023C4;
s32 gSaveSystemStepSbss_002023C0;
s32 gSaveSystemStepSbss_002023BC;
s32 gSaveSystemStartSbss_002023B8;
s32 gSaveSystemStepSbss_002023B4;
u8 gMapSeStreamSbss_002023B0[0x4];
u8 gGlowFxSbss_002023AC[0x4];
s32 gTaskCallbackSbss_002023A8;
u8 gPlayTimeSbss_002023A0[0x8]; /* also D_002023A5, D_002023A6, D_002023A7 */
u8 gPlayTimeSbss_00202398[0x8]; /* also D_00202399, D_0020239A, D_0020239B, D_0020239D */
u8 gPlayTimeSbss_00202390[0x8];
u8 gPlayTimeSbss_00202388[0x8];
u8 gPlayTimeSbss_00202380[0x8]; /* also D_00202385, D_00202386, D_00202387 */
s32 gShopMenuSbss_0020237C;
u8 gShopMenuSbss_00202378[0x4];
u8 gShopMenuSbss_00202370[0x8];
f32 gShopMenuSbss_0020236C;
f32 gShopMenuSbss_00202368;
f32 gShopMenuSbss_00202364;
f32 gShopMenuSbss_00202360;
f32 gShopMenuSbss_0020235C;
s32 gShopMenuSbss_00202358;
u8 gCreditsSbss_00202354[0x4]; /* also D_00202356 */
u8 gCreditsSbss_00202350[0x4]; /* also D_00202352 */
u8 gCreditsSbss_00202348[0x8];
f32 gCreditsSbss_00202344;
s32 gCreditsSbss_00202340;
u8 gCreditsSbss_0020233C[0x4];
f32 gCreditsSbss_00202338;
u8 gCreditsSbss_00202334[0x4];
s32 gSeDmaSbss_00202330;
s32 gSeSbss_0020232C;
u8 gSeFlushSbss_00202328[0x4];
s32 gSeSbss_00202324;
s32 gSeSbss_00202320;
s32 gBgmSbss_0020231C;
s32 gSoundDriverFlushSbss_00202318;
u8 gBgmSbss_00202314[0x4];
u8 gBgmSbss_00202310[0x4];
u8 gStreamSbss_0020230C[0x4];
s32 gSoundDriverFlushSbss_00202308;
u8 gSoundDriverCallSbss_00202300[0x8];
s32 gSoundDriverCallSbss_002022FC;
s32 gPlayerSeSbss_002022F8;
s32 gPlayerSeSbss_002022F4;
u8 gPlayerSeSbss_002022F0[0x4];
s32 gPlayerSbss_002022EC;
f32 gPlayerSbss_002022E8;
u8 gPlayerSbss_002022E4[0x4];
s32 gHudWarningSbss_002022E0;
f32 gPlayerSbss_002022DC;
s32 gPlayerSbss_002022D8;
u8 gMapObjectAllSbss_002022D4[0x4];
u8 gMapAreaLoadSbss_002022D0[0x4];
u8 gGfxBuildViewMatricesSbss_002022C0[0x10]; /* also D_002022C4 */
u8 gPlayerSbss_002022BC[0x4];
u8 gSoundSbss_002022B8[0x4];
s32 gMapAreaLoadSbss_002022B4;
u8 gItemObjectSbss_002022B0[0x4];
u8 gItemObjectSbss_002022A0[0x10]; /* also D_002022A4 */
u8 gItemObjectSbss_00202290[0x10];
s32 gItemObjectSpawnSbss_0020228C;
u8 gItemObjectSbss_00202288[0x4];
u8 gEnemyModelSbss_00202284[0x4];
u8 gEnemyListSbss_00202280[0x4];
u8 gEnemyListSbss_00202278[0x8];
s32 gEnemyListSbss_00202274;
s32 gTitleSbss_00202270;
s32 gTitleSbss_0020226C;
s32 gTitleSbss_00202268;
f32 gTitleSbss_00202264;
s32 gTitleSbss_00202260;
s32 gTitleSbss_0020225C;
s32 gTitleSbss_00202258;
s32 gTitleSbss_00202254;
s32 gTitleSbss_00202250;
s32 gTitleSbss_0020224C;
s32 gTitleSbss_00202248;
s32 gTitleSbss_00202244;
s32 gTitleSbss_00202240;
s32 gTitleSbss_0020223C;
s32 gShopDrawSbss_00202238;
s32 gShopDrawSbss_00202234;
s32 gShopDrawSbss_00202230;
f32 gShopDrawSbss_0020222C;
f32 gShopDrawSbss_00202228;
s32 gShopDrawSbss_00202224;
s32 gShopDrawSbss_00202220;
u8 gGameOverResetSbss_0020221C[0x4];
s32 gGameOverResetSbss_00202218;
s32 gGameOverResetSbss_00202214;
s32 gGameOverResetSbss_00202210;
s32 gGameOverUpdateSbss_0020220C;
s32 gPauseMenuEntrySbss_00202208;
s32 gPauseMenuEntrySbss_00202204;
s32 gItemMenuDrawSbss_00202200;
s32 gItemMenuDrawSbss_002021FC;
s32 gItemMenuDrawSbss_002021F8;
s32 gItemMenuDrawSbss_002021F4;
s32 gItemMenuDrawSbss_002021F0;
s32 gItemMenuDrawSbss_002021EC;
s32 gItemMenuDrawSbss_002021E8;
s32 gItemMenuDrawSbss_002021E4;
s32 gItemMenuDrawSbss_002021E0;
s32 gHudDrawSbss_002021DC;
s32 gHudDrawSbss_002021D8;
u8 gHudDrawSbss_002021D0[0x8];
s32 gHudDrawSbss_002021CC;
f32 gHudDrawSbss_002021C8;
f32 gHudDrawSbss_002021C4;
s32 gHudDrawSbss_002021C0;
f32 gEquipDrawSbss_002021BC;
f32 gEquipDrawSbss_002021B8;
s32 gEquipDrawSbss_002021B4;
s32 gEquipDrawSbss_002021B0;
s32 gEquipDrawSbss_002021AC;
s32 gDatabookItemResetSbss_002021A8;
u32 gDatabookItemResetSbss_002021A4;
f32 gDatabookItemDrawSbss_002021A0;
f32 gDatabookItemDrawSbss_0020219C;
s32 gDatabookItemDrawSbss_00202198;
s32 gDatabookItemDrawSbss_00202194;
u32 gDatabookItemResetSbss_00202190;
s32 gDatabookCharUpdateWrapSbss_0020218C;
s32 gDbCharProcDrawInfoSbss_00202188;
u32 gDatabookCharUpdateWrapSbss_00202184;
s8 *gDatabookSbss_00202180;
u8 gDatabookSbss_0020217C[0x4];
s32 *gDatabookSbss_00202178;
u8 gDatabookSbss_00202174[0x4];
s32 *gDatabookSbss_00202170;
s8 *gDatabookSbss_0020216C;
s8 *gDatabookSbss_00202168;
u8 gDatabookSbss_00202164[0x4];
u8 gDatabookSbss_00202160[0x4];
u8 gDatabookSbss_0020215C[0x4];
u8 gDatabookSbss_00202158[0x4];
s32 gDatabookSbss_00202154;
s32 *gEndingPlaySbss_00202150;
s32 *gEndingPlaySbss_0020214C;
s32 gEndingPlaySbss_00202148;
s32 gEndingPlaySbss_00202144;
s32 gLoadMenuSbss_00202140;
f32 gLoadMenuDrawSbss_0020213C;
s32 gOptionLerpSbss_00202138;
s32 gOptionLerpSbss_00202134;
s32 gOptionSbss_00202130;
u8 gOptionSbss_0020212C[0x4]; /* also D_0020212F */
s32 gOptionSbss_00202128;
s32 gMenuProcSbss_00202120[0x2];
f32 gSaveMenuSlotSbss_0020211C;
s32 gMessageSbss_00202118;
f32 gMenuSbss_00202114;
f32 gMenuSbss_00202110;
f32 gMenuSbss_0020210C;
f32 gMenuSbss_00202108;
f32 gMenuSbss_00202104;
s32 gMenuSbss_00202100;
u8 gMenuSbss_002020F8[0x8];
u8 gMenuSbss_002020F0[0x8];
u8 gMenuSbss_002020E8[0x8];
u8 gMenuSbss_002020E0[0x8];
u8 gMenuSbss_002020DC[0x4];
f32 gMenuSbss_002020D8;
f32 gHudDrawSbss_002020D4;
s32 gFontLoadSbss_002020D0;
u8 gFontLoadSbss_002020CC[0x4];
u8 gFontLoadSbss_002020C8[0x4];
s32 gFontLoadSbss_002020C4;
s32 gMenuDrawSbss_002020C0;
f32 gUiGaugeSbss_002020BC;
f32 gUiGaugeSbss_002020B8;
f32 gUiGaugeSbss_002020B4;
f32 gUiGaugeSbss_002020B0;
u8 gUiGaugeSbss_002020AC[0x4];
u8 gUiGaugeSbss_002020A8[0x4];
f32 gUiGaugeSbss_002020A4;
f32 gUiGaugeSbss_002020A0;
u8 gUiGaugeSbss_0020209C[0x4];
u8 gUiGaugeSbss_00202098[0x4];
u8 gUiGaugeSbss_00202094[0x4];
u8 gUiGaugeSbss_00202090[0x4];
u8 gUiGaugeSbss_0020208C[0x4];
u8 gUiGaugeSbss_00202088[0x4];
f32 gUiGaugeSbss_00202084;
s32 gUiGaugeSbss_00202080;
s32 gUiGaugeSbss_0020207C;
u8 gMenuProcDrawWeightSbss_00202078[0x4];
u8 gMenuProcDrawWeightSbss_00202074[0x4];
s32 gUiGlobalSbss_00202070;
s32 gUiDrawSbss_0020206C;
void *gFontDrawSbss_00202068;
s32 gFontDrawSbss_00202064;
s32 gFontDrawSbss_00202060;
f32 gUiAnimSbss_0020205C;
f32 gUiAnimSbss_00202058;
f32 gUiAnimSbss_00202054;
f32 gUiAnimSbss_00202050;
s32 gUiAnimSbss_0020204C;
u8 gUiAnimSbss_00202048[0x4];
s32 gUiAnimSbss_00202044;
u8 gUiAnimSbss_00202040[0x4];
s32 gUiAnimSbss_0020203C;
s32 gMapCommandSbss_00202038;
u8 gMapCommandSbss_00202034[0x4];
u8 gDoorSbss_00202030[0x4];
u32 gLzDecompressBSbss_0020202C;
u8 gLzDecompressBSbss_00202028[0x4];
u8 gTimerInitSbss_00202024[0x4];
s32 gTimerTicksSbss_00202020;
u8 gTimerInitSbss_0020201C[0x4];
u8 gTexResidentSbss_00202018[0x4];
u8 gTextureSbss_00202010[0x8];
s32 gTextureSbss_0020200C;
u8 gModelEmitSbss_00202008[0x4];
s32 gModelLayerSbss_00202004;
s32 gModelLayerSbss_00202000;
s32 gModelLayerSbss_00201FFC;
s32 gModelLayerSbss_00201FF8;
s32 gModelLayerSbss_00201FF4;
s32 gModelLayerSbss_00201FF0;
s32 gTextureAnimSbss_00201FEC;
u8 gSfxSystemSbss_00201FE8[0x4];
s32 gSfxAllSbss_00201FE4;
u8 gSfxAllSbss_00201FE0[0x4];
u8 gFxSpawnSbss_00201FDC[0x4];
u8 gSfxSystemSbss_00201FD8[0x4];
u8 gSfxSystemSbss_00201FD4[0x4];
u8 gSfxAllSbss_00201FD0[0x4];
u8 gSfxSystemSbss_00201FC0[0x10];
u8 gSfxAllSbss_00201FB0[0x10];
u32 gSfxSystemSbss_00201FAC;
u8 gEnemyScriptSbss_00201FA8[0x4];
u8 gScriptEventSbss_00201FA4[0x4];
u8 gFxSbss_00201FA0[0x4];
s32 gFxSbss_00201F9C;
s32 gFxSbss_00201F98;
u8 gFxSbss_00201F94[0x4];
s32 gGameMainSbss_00201F90;
s32 gFileSbss_00201F8C;
s32 gFileSbss_00201F88;
s32 gCdSbss_00201F84;
u8 gFileSbss_00201F80[0x4];
u8 gScreenFxUpdateSbss_00201F78[0x8];
u8 gGfxBuildViewMatricesSbss_00201F74[0x4];
u8 gGfxBuildViewMatricesSbss_00201F70[0x4];
u8 gGfxBuildViewMatricesSbss_00201F6C[0x4];
u8 gGfxBuildViewMatricesSbss_00201F68[0x4];
u8 gGfxBuildViewMatricesSbss_00201F64[0x4];
u8 gGfxBuildViewMatricesSbss_00201F60[0x4];
u8 gGfxBuildViewMatricesSbss_00201F5C[0x4];
u8 gGfxBuildViewMatricesSbss_00201F58[0x4];
u32 gMdlEmitStripDSbss_00201F54;
u8 gModelEmitSbss_00201F50[0x4];
u8 gModelEmitSbss_00201F4C[0x4];
s32 gModelDrawSbss_00201F48;
u8 gGfxUploadSbss_00201F44[0x4];
u8 gSfxDrawBillboardSbss_00201F40[0x4];
s32 gDrawSbss_00201F3C;
u8 gGfxUploadSbss_00201F38[0x4];
u8 gGsPacketSbss_00201F34[0x4];
u8 gGsPacketSbss_00201F30[0x4];
s32 gSfxAllSbss_00201F2C;
s32 gGsPacketSbss_00201F28;
s32 gCollSweepSegmentsInitSbss_00201F24;
s32 gTaskRunSbss_00201F20;
u8 gEnemyGlobalSbss_00201F1C[0x4];
u8 gEnemyGlobalSbss_00201F18[0x4];
u8 gActorsSbss_00201F14[0x4];
u8 gEnemyAiSbss_00201F10[0x4];
u8 gScreenFxBeginSbss_00201F0C[0x4];
u8 gScreenFxBeginSbss_00201F08[0x4];
u8 gScreenFxBeginSbss_00201F04[0x4];
u32 gScreenFxDrawSbss_00201F00;
u8 gScreenFxBeginSbss_00201EFC[0x4];
u8 gScreenFxBeginSbss_00201EF8[0x4];
u32 gScreenFxDrawSbss_00201EF4;
u32 gScreenFxBeginSbss_00201EF0;
u8 gScreenFxBeginSbss_00201EEC[0x4];
s32 gSoundEmitterSbss_00201EE8;
u8 gSoundEmitterSbss_00201EE4[0x4];
u8 gSoundEmitterSbss_00201EE0[0x4]; /* also D_00201EE2 */
u8 gSoundEmitterSbss_00201ED8[0x8];
u8 gSoundSbss_00201ED4[0x4]; /* also D_00201ED5, D_00201ED6, D_00201ED7 */
u8 gSoundEmitterSbss_00201ED0[0x4];
u8 gSoundBankLoadSbss_00201EC0[0x10]; /* also D_00201EC4 */
u8 gSoundStartSbss_00201EBC[0x4];
u8 gGameMainSbss_00201EB8[0x4];
f32 gGameMainSbss_00201EB4;
s32 gPlayerSbss_00201EB0;
s32 gGameMainSbss_00201EAC;
s32 gGameRequestSbss_00201EA8;
s32 gGameMainSbss_00201EA4;
s32 gGameRequestSbss_00201EA0;
s32 gGameRequestSbss_00201E9C;
s32 gGameMainSbss_00201E98;
u8 gGameMainSbss_00201E94[0x4];
f32 gGameMainSbss_00201E90;
u8 gMapSbss_00201E8C[0x4];
u8 gMapSbss_00201E88[0x4];
u8 gMapSbss_00201E80[0x8] __attribute__((aligned(16)));
#endif
