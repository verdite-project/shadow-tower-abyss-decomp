#include "game/effect.h"
#include "game/enemy.h"
#include "game/entity.h"
#include "game/gfx.h"
#include "game/input.h"
#include "game/item.h"
#include "game/map.h"
#include "game/player.h"
#include "game/sound.h"
#include "sdk/string.h"
#include "sdk/eeregs.h"
#include "sdk/math.h"
#include "game/map_object.h"
#include "sdk/stdlib.h"
#include "sdk/libdev.h"
#include "sdk/libsdr.h"
#include "sdk/libdma.h"

static void Frame_FlushN(s32 count);
static void Frame_RenderLoading(void);

MemRegions mem_regions;
MemPool menu_pool;
MemPool game_pool;
MdlPool game_mdl_pool;
DispRegs disp_regs;
GameSettings game_settings;
Mtx proj_view_screen;
Mtx proj_view_clip;
Mtx proj_clip_screen;
Mtx proj_vu1_view_screen;
Mtx proj_vu1_view_clip;
Mtx proj_vu1_clip_screen;
Mtx view_matrix;
Mtx camera_screen_matrix;
Mtx camera_clip_matrix;
MdlMaterial mdl_override_material;
Mtx display_projection;
FrameTimes frame_times;
MemPool resident_pool;
u8 skip_world_draw;
f32 fixed_camera_yaw;
s32 status_menu_blocked;
s32 sfx_system_ready;

/* Game_Shutdown's cleanup: what the next game starts from. */
typedef enum GameShutdownMode {
    GAME_SHUTDOWN_SAVE_OPTIONS = 0, /* Save_InitOptions: a new game or an exit */
    GAME_SHUTDOWN_LOADED = 1, /* a loaded game keeps its options */
    GAME_SHUTDOWN_TITLE = 2 /* Game_RequestTitle: Save_InitNewGamePlus */
} GameShutdownMode;

s32 game_shutdown_mode;
s32 game_from_save;
s32 game_busy;
s32 game_skip_menu;
s32 game_loop_done;
u32 frame_counter;
f32 letterbox_height;
MapObjArea **map_areas[2];

static void Mem_Init(void) {
    mem_heap_size = mem_free_size - 0x40000;
    if (mem_heap_size > 0x06000000) {
        mem_heap_size = 0x06000000;
    }

    /* PORTING: mem_free_size is Iop_Reboot's measure of EE memory (the heap is capped at
       0x6000000). DMA tags hold heap addresses in 32 bits (DmaTag), so a 64-bit host must place
       this heap below 4 GB. */
    mem_heap = memalign(0x80, mem_heap_size);
    Dma_SprInit();
    Dma_SprClear(mem_heap, (u32)mem_heap_size);
    mem_regions.size[2] = 0x400000;
    mem_regions.size[6] = 0x180000;
    mem_regions.size[1] = 0x140000;
    mem_regions.size[4] = 0x40000;
    mem_regions.size[5] = 0x2C0000;
    mem_regions.size[3] = 0xF00000;
    mem_regions.size[0] = 0x100000;
    Mem_LayoutRegions(mem_regions.size);
    Pool_Init(&resident_pool, mem_regions.base[0], mem_regions.size[0], 0x80);
    Item_LoadTableB(&resident_pool);
    Item_LoadTables(&resident_pool);
    Databook_LoadRes(&resident_pool);
    EnemyType_LoadTable(&resident_pool);
}

static void Snd_InitWrap(void) {
    Snd_Init();
}

static void Gfx_InitDisplay(void) {
    sceGsResetGraph(0, 1, 2, 0);
    sceGsSetDefDBuff(&gs_dbuff, 0, 640, 448, 3, 0x3A, 1);
    gs_dbuff.disp[0].dispfb.FBP = 0;
    gs_dbuff.disp[1].dispfb.FBP = 0x8C;
    gs_dbuff.draw0.frame1.FBP = 0x8C;
    gs_dbuff.draw0.frame1.FBW = 10;
    gs_dbuff.draw1.frame1.FBP = 0;
    gs_dbuff.draw1.frame1.FBW = 10;
    gs_dbuff.draw0.zbuf1.ZBP = 0x118;
    gs_dbuff.draw1.zbuf1.ZBP = 0x118;
    sceVu0CopyMatrix(&view_matrix, &mtx_identity);
    Display_BuildProjection(&display_projection, 640.0f, 1.0f, 65536.0f);
    gs_dbuff.clear1.rgbaq = gs_dbuff.clear0.rgbaq =
            (u64)1 | ((u64)0xFF << 8) | ((u64)0xFF << 16) | ((u64)0 << 24) | ((u64)1 << 32);
    gs_dbuff_index = 0;
    sceGsSetDefDBuff(&gs_dbuff_ctxt2, 0, 640, 448, 3, 0x3A, 1);
    gs_dbuff_ctxt2.disp[0].dispfb.FBP = 0;
    gs_dbuff_ctxt2.disp[1].dispfb.FBP = 0x8C;
    gs_dbuff_ctxt2.draw0.frame1.FBP = 0x8C;
    gs_dbuff_ctxt2.draw0.frame1.FBW = 10;
    gs_dbuff_ctxt2.draw1.frame1.FBP = 0;
    gs_dbuff_ctxt2.draw1.frame1.FBW = 10;
    gs_dbuff_ctxt2.draw0.zbuf1.ZBP = 0x118;
    gs_dbuff_ctxt2.draw1.zbuf1.ZBP = 0x118;
    gs_dbuff_ctxt2.draw1.frame1addr = gs_dbuff_ctxt2.draw0.frame1addr = 0x4D;
    gs_dbuff_ctxt2.draw1.zbuf1addr = gs_dbuff_ctxt2.draw0.zbuf1addr = 0x4F;
    gs_dbuff_ctxt2.draw1.xyoffset1addr = gs_dbuff_ctxt2.draw0.xyoffset1addr = 0x19;
    gs_dbuff_ctxt2.draw1.scissor1addr = gs_dbuff_ctxt2.draw0.scissor1addr = 0x41;
    gs_dbuff_ctxt2.clear0.testbaddr = gs_dbuff_ctxt2.clear0.testaaddr =
            gs_dbuff_ctxt2.draw0.test1addr = 0x48;
    gs_dbuff_ctxt2.clear1.testbaddr = gs_dbuff_ctxt2.clear1.testaaddr =
            gs_dbuff_ctxt2.draw1.test1addr = 0x48;
    gs_dbuff.draw0.xyoffset1.OFX = gs_dbuff.draw1.xyoffset1.OFX =
            gs_dbuff_ctxt2.draw0.xyoffset1.OFX = gs_dbuff_ctxt2.draw1.xyoffset1.OFX = 0x6C00;
    gs_dbuff.draw0.xyoffset1.OFY = gs_dbuff.draw1.xyoffset1.OFY =
            gs_dbuff_ctxt2.draw0.xyoffset1.OFY = gs_dbuff_ctxt2.draw1.xyoffset1.OFY = 0x7200;
    *(u32 *)&gs_dbuff_ctxt2.clear0.prim |= 0x200;
    *(u32 *)&gs_dbuff_ctxt2.clear1.prim |= 0x200;
    disp_regs.dispfb[0] = *(u64 *)&gs_dbuff.disp[0].dispfb;
    disp_regs.dispfb[1] = *(u64 *)&gs_dbuff.disp[1].dispfb;
    disp_regs.display[0] = gs_dbuff.disp[0].display;
    disp_regs.display[1] = gs_dbuff.disp[1].display;
    Vram_Clear(0, 0x4000);
}

static void Sys_InitHardware(const char *path, s32 mode, s32 entry_count) {
    s32 ctrl;

    sceDevVif0Reset();
    sceDevVu0Pause();
    sceGsResetPath();
    sceDmaReset(1);
    ctrl = *D_CTRL | 0x303;
    *D_CTRL = ctrl;
    *D_CTRL = ctrl;
    Iop_Reboot();
    Arc_Mount(path, mode, entry_count);
    Iop_LoadModulesFromArc(-0x14CD88B5);
    sceMcInit();
    sceSdRemoteInit();
}

static void Mtx_BuildProjection(Mtx *view_screen, Mtx *view_clip, Mtx *clip_screen, f32 focal,
        f32 scale_x, f32 scale_y, f32 center_x, f32 center_y, f32 clip_w, f32 clip_h, f32 z_min,
        f32 z_max, f32 z_near, f32 z_far) {
    Mtx scale;
    f32 near_w = z_near * clip_w / focal;
    f32 near_h = z_near * clip_h / focal;
    f32 near_far;

    sceVu0UnitMatrix(view_screen);
    view_screen->m[0].x = focal;
    view_screen->m[1].y = focal;
    view_screen->m[2].z = 0.0f;
    view_screen->m[3].w = 0.0f;
    view_screen->m[3].z = 1.0f;
    view_screen->m[2].w = 1.0f;
    sceVu0UnitMatrix(&scale);
    near_far = z_far * z_near;
    scale.m[2].z = near_far * (-z_min + z_max) / (-z_near + z_far);
    scale.m[3].z = (-z_max * z_near + z_min * z_far) / (-z_near + z_far);
    scale.m[0].x = scale_x;
    scale.m[1].y = scale_y;
    scale.m[3].x = center_x;
    scale.m[3].y = center_y;
    sceVu0MulMatrix(view_screen, &scale, view_screen);
    sceVu0UnitMatrix(view_clip);
    view_clip->m[0].x = 2.0f * z_near / (near_w + near_w);
    view_clip->m[1].y = 2.0f * z_near / (near_h + near_h);
    view_clip->m[2].z = (z_far + z_near) / (z_far - z_near);
    view_clip->m[3].z = -2.0f * near_far / (z_far - z_near);
    view_clip->m[2].w = 1.0f;
    view_clip->m[3].w = 0.0f;
    sceVu0UnitMatrix(clip_screen);
    clip_screen->m[0].x = near_w * (focal * scale_x) / z_near;
    clip_screen->m[1].y = near_h * (focal * scale_y) / z_near;
    clip_screen->m[2].z = (-z_max + z_min) / 2.0f;
    clip_screen->m[3].z = (z_max + z_min) / 2.0f;
    clip_screen->m[3].x = center_x;
    clip_screen->m[3].y = center_y;
    clip_screen->m[3].w = 1.0f;
}

static void Camera_UpdateView(void) {
    Qword fwd;
    Qword up;
    Mtx rot;
    f32 fov;
    f32 aspect;
    s32 clip_h;
    f32 scale_y;

    fov = game_settings.fov;
    switch (game_settings.camera_mode) {
    case CAMERA_MODE_FIXED:
        fwd = fixed_camera_fwd;
        up = fixed_camera_up;
        sceVu0RotMatrixX(&rot, &mtx_identity, WRAP(fixed_camera_pitch));
        sceVu0RotMatrixY(&rot, &rot, WRAP(fixed_camera_yaw));
        sceVu0CameraMatrix(&view_matrix, &fixed_camera_eye, &fwd.v, &up.v);
        sceVu0MulMatrix(&view_matrix, &view_matrix, &rot);
        break;
    case CAMERA_MODE_UPDATE:
        if (Player_Exists()) {
            Camera_Update(&view_matrix);
        }

        break;
    }

    aspect = (game_settings.screen_ratio == 1) ? 0.622222245f : 1.0f;
    fov = PI * fov / 360.0f;
    proj_focal = aspect * (128.0f * (1.0f / tanf(fov)));
    if (game_settings.screen_ratio == 1) {
        Mtx_BuildProjection(&proj_vu1_view_screen, &proj_vu1_view_clip, &proj_vu1_clip_screen,
                proj_focal, 1.42857146f, 2.22996521f, 2048.0f, 2048.0f, 650.0f, 564.0f,
                (f32)proj_z_min, (f32)proj_z_max, proj_near, proj_far);
    } else {
        if (game_settings.screen_ratio == 2) {
            scale_y = 1.56097567f;
            clip_h = 616;
        } else {
            scale_y = 1.42857146f;
            clip_h = 616;
        }

        Mtx_BuildProjection(&proj_vu1_view_screen, &proj_vu1_view_clip, &proj_vu1_clip_screen,
                proj_focal, 1.0f, scale_y, 2048.0f, 2048.0f, 929.0f, (f32)clip_h, (f32)proj_z_min,
                (f32)proj_z_max, proj_near, proj_far);
    }

    letterbox_height = 0.0f;
    aspect = (game_settings.screen_ratio == 1) ? 1.24444449f : 1.0f;
    proj_focal = aspect * (320.0f * (1.0f / tanf(fov)));
    game_settings.unk_34 = 0.933300018f;
    if (game_settings.screen_ratio == 1) {
        Mtx_BuildProjection(&proj_view_screen, &proj_view_clip, &proj_clip_screen, proj_focal,
                0.803571403f, 1.0f, 2048.0f, 2048.0f, 1355.0f, 993.0f, (f32)proj_z_min,
                (f32)proj_z_max, proj_near, proj_far);
        game_settings.unk_34 = 1.01980102f;
    } else {
        Mtx_BuildProjection(&proj_view_screen, &proj_view_clip, &proj_clip_screen, proj_focal, 1.0f,
                1.0f, 2048.0f, 2048.0f, 1089.0f, 993.0f, (f32)proj_z_min, (f32)proj_z_max,
                proj_near, proj_far);
    }

    fov = letterbox_height;
    gs_dbuff.draw1.scissor1 = gs_dbuff.draw0.scissor1 =
            0x27F0000 | ((u64)(fov) << 32) | ((u64)(448.0f - fov - 1.0f) << 48);
    sceVu0CopyMatrix(&frame_mtx.clip_screen, &proj_clip_screen);
    sceVu0CopyMatrix(&frame_mtx.view_screen, &proj_view_screen);
    sceVu0CopyMatrix(&frame_view_clip, &proj_view_clip);
    sceVu0CopyMatrix(&frame_view, &view_matrix);
    sceVu0MulMatrix((Mtx *)&frame_mtx.world_screen, &frame_mtx.view_screen, &frame_view);
    sceVu0MulMatrix(&frame_mtx.world_clip, &frame_view_clip, &frame_view);
    sceVu0CopyMatrix(&vu1_clip_screen, &proj_vu1_clip_screen);
    sceVu0CopyMatrix(&vu1_proj_view_screen, &proj_vu1_view_screen);
    sceVu0CopyMatrix(&frame_view_flip, &frame_view);
    frame_view_flip.m[1].x *= -1.0f;
    frame_view_flip.m[1].y *= -1.0f;
    frame_view_flip.m[1].z *= -1.0f;
    sceVu0MulMatrix(&frame_mtx.vu1_world_screen, &proj_vu1_view_screen, &frame_view_flip);
    sceVu0MulMatrix(&vu1_world_clip, &proj_vu1_view_clip, &frame_view_flip);
    vu1_depth_params[3] = 0.0f;
    vu1_depth_params[0] = 15000.0f;
    vu1_depth_params[1] = 32000.0f;
    vu1_depth_params[2] = 0.499999493f;
}

static void Mdl_InitMaterial(MdlMaterial *mat) {
    s32 zero;

    memset(mat, 0, sizeof(*mat));
    mat->unk_0[0] = 0x1000;
    mat->unk_0[1] = 0x1000;
    mat->unk_0[2] = 0x1000;
    mat->unk_0[3] = 0x1000;
    mat->unk_0[4] = 0x1000;
    mat->unk_0[5] = 0x1000;
    mat->unk_0[6] = 0x1000;
    mat->unk_0[7] = 0x1000;
    mat->unk_0[8] = 0x1000;
    mat->unk_0[9] = 0x1000;
    mat->unk_0[10] = 0x1000;
    mat->unk_0[11] = 0x1000;
    mat->light_tex_r = 0x1000;
    mat->light_tex_g = 0x1000;
    mat->light_tex_b = 0x1000;
    mat->unk_1E = 0x1000;
    mat->unk_20 = 1.0f;
    mat->flags = 0;
    zero = 0;
    mat->unk_24_0 = 1;
    mat->gouraud = 1;
    mat->blend = zero;
    mat->pabe = zero;
    mat->alpha_a = zero;
    mat->alpha_b = 1;
    mat->alpha_c = 2;
    mat->alpha_d = 1;
    mat->alpha_fix = 0x80;
    mat->texture_hash = -1;
    mat->light_tex_name = -1;
}

static void Frame_RenderGame(void) {
    SpriteRect rect;
    s32 zero;
    f32 half_h;
    s32 start;

    start = Timer_GetTicks();
    Gfx_BeginFramePacket();
    Gfx_EndScene();
    Tex_BeginFrame();
    TexAnim_DrawAll();
    LightTex_BeginFrame();
    GsPkt_SetLayerRange(0, 0);
    GsPkt_UploadMatrices(&frame_mtx.vu1_world_screen);
    GsPkt_BeginAD();
    GsPkt_SetReg(0x49, 0);
    GsPkt_SetReg(0x4C, 0x5015E);
    GsPkt_SetReg(0x40, 0x13F0000 | (s64)0xDF0000 << 32);
    GsPkt_SetReg(0x3B, 0x80 | (s64)0x80 << 32);
    GsPkt_SetReg(0x18, 0x7600 | (s64)0x7900 << 32);
    GsPkt_SetReg(0x4E, 0x3A000118);
    GsPkt_SetReg(0x47, 0x51000);
    GsPkt_EndAD();
    Fog_ApplyDefault();
    GsPkt_CloseChain();
    GsPkt_EndLayer();
    GsPkt_SetLayerRange(3, 0);
    GsPkt_UploadMatrices(frame_mtx.world_screen);
    GsPkt_BeginFrame();
    memset(&rect, 0, sizeof(rect));
    zero = 0;
    rect.gouraud = zero;
    rect.textured = zero;
    rect.blend = zero;
    GsPkt_BeginAD();
    GsPkt_SetReg(0x47, 0x30000);
    GsPkt_Flush();
    rect.x0 = 0x6C00;
    rect.z0 = 0;
    rect.z1 = 0;
    half_h = 224.0f - letterbox_height;
    rect.y0 = (s32)(2048.0f - half_h) << 4;
    rect.x1 = 0x9400;
    rect.color = gs_clear_color;
    rect.y1 = (s32)(2048.0f + half_h) << 4;
    Draw_Sprite(&rect);
    GsPkt_EndLayer();
    if (!skip_world_draw) {
        GsPkt_SetLayerTop(0);
        GsPkt_BeginAD();
        GsPkt_SetReg(0x47, 0x50000);
        GsPkt_SetReg(0x4E, 0x3A000118);
        GsPkt_SetReg(8, 0);
        GsPkt_SetReg(0x49, 0);
        GsPkt_Flush();
        game_settings.unk_18 = 0;
        game_settings.unk_14 = 0;
        game_settings.unk_C = 0;
        game_settings.unk_10 = 0;
        if (game_settings.draw_map) {
            if (map_areas[0]) {
                Map_Draw(*map_areas[0]);
            }

            if (map_areas[1]) {
                Map_Draw(*map_areas[1]);
            }
        }

        Enemies_DrawAll();
        Player_DrawArms(player_actor);
        ItemObj_Draw();
        Gfx_SetCullFar(20000.0f);
        GsPkt_SetLayerTop(4);
        GsPkt_BeginAD();
        GsPkt_SetReg(0x47, 0x71011);
        GsPkt_SetReg(0x4E, 0x3A000118);
        GsPkt_SetReg(8, 0);
        GsPkt_Flush();
        Sfx_DrawAll();
        GsPkt_EndLayer();
        GsPkt_EndLayer();
    }

    ScreenFx_DrawAll();
    if ((!Hud_IsWorldActive()) != 0) {
        skip_world_draw = 1;
    } else {
        skip_world_draw = 0;
    }

    GsPkt_SetLayer(5, 0);
    Hud_DrawOverlay();
    GsPkt_BeginAD();
    GsPkt_SetReg(0x40, 0x27F0000 | (s64)0x1BF0000 << 32);
    GsPkt_SetReg(0x41, 0x27F0000 | (s64)0x1BF0000 << 32);
    GsPkt_Flush();
    GsPkt_EndLayer();
    GsPkt_SetLayer(5, -2);
    GsPkt_BeginAD();
    GsPkt_SetReg(0x40, 0x27F0000 | (s64)0x1BF0000 << 32);
    GsPkt_SetReg(0x41, 0x27F0000 | (s64)0x1BF0000 << 32);
    GsPkt_SetReg(0x49, 0);
    GsPkt_Flush();
    if (!game_settings.no_menus) {
        Menu_DrawWrap();
    }

    Text_DrawGlyphs(0);
    GsPkt_EndLayer();
    Mdl_Nop();
    GsPkt_ResetLayer();
    Tex_UploadQueuedWrap();
    LightTex_ReleaseVram();
    TexAnim_FreeAll();
    frame_times.render = Timer_GetTicks() - start;
}

static inline s32 Game_IsAreaActiveInline(MapObjArea **area_ref) {
    if (area_ref != NULL) {
        return ((*area_ref)->flags.f.active) != 0;
    } else {
        return 0;
    }
}

static void Frame_UpdateGame(f32 dt) {
    Mtx camera;
    Qword fwd;
    Qword up;
    Mtx rot;
    s32 start;

    if (map_areas[0]) {
        Map_ResetArea(*map_areas[0]);
    }

    if (map_areas[1]) {
        Map_ResetArea(*map_areas[1]);
    }

    ItemObj_BindCaps();
    Enemies_RebindData();
    Snd_Update();
    Snd_UpdateBankLoad();
    Map_RecenterWorld();
    if (!(Hud_IsWorldActive() != 0) == 0) {
        start = Timer_GetTicks();
        if (Game_IsAreaActiveInline(map_areas[0])) {
            Map_UpdateArea(*map_areas[0], dt);
        }

        if (Game_IsAreaActiveInline(map_areas[1])) {
            Map_UpdateArea(*map_areas[1], dt);
        }

        frame_times.map = Timer_GetTicks() - start;
        Glow_Reset();
        if (player_actor) {
            Light_SetAmbient(&player_actor->fog_range, &player_actor->fog_color,
                    player_actor->fog_intensity);
        }

        Light_UpdateFog(&frame_view, 1 << Player_GetAreaSlot());
        Map_SetupAmbient();
        PointLight_Update(&frame_view);
        start = Timer_GetTicks();
        Actors_UpdateAll(dt);
        frame_times.actors = Timer_GetTicks() - start;
        Hud_UpdateSplatter();
        switch (game_settings.camera_mode) {
        case CAMERA_MODE_FIXED:
            fwd = fixed_camera_fwd2;
            up = fixed_camera_up2;
            sceVu0RotMatrixX(&rot, &mtx_identity, WRAP(fixed_camera_pitch));
            sceVu0RotMatrixY(&rot, &rot, WRAP(fixed_camera_yaw));
            sceVu0CameraMatrix(&camera, &fixed_camera_eye, &fwd.v, &up.v);
            sceVu0MulMatrix(&camera, &camera, &rot);
            break;
        case CAMERA_MODE_UPDATE:
            if (Player_Exists()) {
                Camera_Update(&camera);
            }

            break;
        }

        sceVu0MulMatrix(&camera_screen_matrix, &frame_mtx.view_screen, &camera);
        sceVu0MulMatrix(&camera_clip_matrix, &frame_view_clip, &camera);
        start = Timer_GetTicks();
        ItemObj_UpdateAll(dt);
        frame_times.items = Timer_GetTicks() - start;
        Light_UpdateDefaultLights();
        start = Timer_GetTicks();
        Sfx_UpdateAll(dt);
        frame_times.sfx = Timer_GetTicks() - start;
        ScreenFx_Update(dt);
        TexAnim_Tick(dt);
        ScreenFx_SetEnabled(0);
        Vibe_Enable(0);
        Vibe_Update(Option_GetVibration(), dt);
        game_settings.screen_ratio = Option_GetScreenRatio();
    } else {
        start = Timer_GetTicks();
        if (Game_IsAreaActiveInline(map_areas[0])) {
            Map_UpdateBones(*map_areas[0]);
        }

        if (Game_IsAreaActiveInline(map_areas[1])) {
            Map_UpdateBones(*map_areas[1]);
        }

        frame_times.map = Timer_GetTicks() - start;
        Actor_UpdateAllVisibility();
        start = Timer_GetTicks();
        ItemObj_ResetAll();
        frame_times.items = Timer_GetTicks() - start;
        start = Timer_GetTicks();
        Fx_CopyLastFramePrims();
        frame_times.sfx = Timer_GetTicks() - start;
        ScreenFx_SetEnabled(1);
        Vibe_Enable(1);
    }

    if (!game_settings.no_menus) {
        Menu_Update();
    }
}

static void Game_Shutdown(void) {
    Vibe_StopAll();
    Frame_FlushN(4);
    Res_Free(0);
    Gfx_FlipBuffers();
    Pool_Compact(&game_pool);
    Pool_Compact(&menu_pool);
    Sfx_CompactPool();
    Gfx_SendPacket();
    Map_FreeAll();
    ItemObj_FreeAll();
    Player_Destroy();
    Sfx_ClearAll();
    Menu_FreeTitleRes();
    Pool_PlanCompact(&game_pool, -1);
    Pool_PlanCompact(&menu_pool, -1);
    Sfx_PlanCompactPool();
    Pool_Compact(&game_pool);
    Pool_Compact(&menu_pool);
    Sfx_CompactPool();
    Snd_Shutdown();
    switch (game_shutdown_mode) {
    case GAME_SHUTDOWN_SAVE_OPTIONS:
        Save_InitOptions();
        break;
    case GAME_SHUTDOWN_TITLE:
        Save_InitNewGamePlus();
        break;
    }
}

static void Frame_FlushN(s32 count) {
    s32 i;

    for (i = 0; i < count; i++) {
        Gfx_FlipBuffers();
        Pool_Compact(&game_pool);
        Pool_Compact(&menu_pool);
        Sfx_CompactPool();
        Gfx_SendPacket();
        Pool_PlanCompact(&game_pool, -1);
        Pool_PlanCompact(&menu_pool, -1);
        Sfx_PlanCompactPool();
        Gfx_BeginFramePacket();
        GsPkt_DrawFadeRect(0x80000000);
        GsPkt_ResetLayer();
    }
}

/* Loading_Loop's steps. */
typedef enum GameLoadStep {
    GAME_LOAD_IDLE = 0,
    GAME_LOAD_ENEMY_DATA = 1, /* EnemyData_Alloc */
    GAME_LOAD_PLAYER = 2, /* wait for the player's respawn and apply the save */
    GAME_LOAD_REQUEST_AREA = 3, /* Map_RequestArea */
    GAME_LOAD_WAIT_AREA = 4, /* Map_StreamGetResult, then Map_StreamStart */
    GAME_LOAD_REQUEST_SE = 5, /* MapSe_Request */
    GAME_LOAD_WAIT_SE = 6, /* MapSe_IsReady */
    GAME_LOAD_WAIT_BANK = 7 /* Snd_UpdateBankLoad, then the area's banks and emitters */
} GameLoadStep;

static void Loading_Loop(s32 area_id) {
    MapStreamResult info;
    Mtx camera;
    Qword fwd;
    Qword up;
    Mtx rot;
    s32 step;
    s32 slot;
    s32 **unused;

    Menu_LoadTitleRes();
    Menu_Open(MENU_LOADING);
    step = GAME_LOAD_ENEMY_DATA;
    do {
        Gfx_FlipBuffers();
        Pool_Compact(&game_pool);
        Pool_Compact(&menu_pool);
        Timer_Update();
        Vram_Reset();
        Input_Poll();
        Snd_Update();
        Camera_UpdateView();
        Gfx_SendPacket();
        switch (step) {
        case GAME_LOAD_IDLE:
            break;
        case GAME_LOAD_ENEMY_DATA:
            EnemyData_Alloc(0);
            step++;
            break;
        case GAME_LOAD_PLAYER:
            if (player_actor != NULL && player_actor->spawned &&
                    !(player_actor->spawned && player_actor->active)) {
                Player_Respawn();
                if (game_from_save == 1) {
                    Save_ApplyLoaded();
                }

                step++;
            }

            break;
        case GAME_LOAD_REQUEST_AREA:
            map_slot = 0;
            Map_RequestArea(area_id, &vec_zero, 0);
            step++;
            break;
        case GAME_LOAD_WAIT_AREA:
            Map_StreamGetResult(&info);
            if (info.area_id == area_id && info.state == RES_TASK_CLOSED) {
                Map_StreamStart();
                slot = map_slot;
                map_areas[slot] = info.area;
                Map_SetupLights(*map_areas[slot], slot);
                Map_SetupPointLights(*map_areas[map_slot], map_slot);
                if (game_from_save == 1) {
                    if ((u8)Save_GetNewGamePlus() == 1) {
                        Player_LoadStartPos(*map_areas[map_slot]);
                        Player_SetNewGamePlus(2);
                    }
                } else {
                    Player_LoadStartPos(*map_areas[map_slot]);
                }

                step++;
            }

            break;
        case GAME_LOAD_REQUEST_SE:
            MapSe_Flush();
            MapSe_Request(area_id, 0);
            step++;
            break;
        case GAME_LOAD_WAIT_SE:
            if (MapSe_IsReady()) {
                step++;
            }

            break;
        case GAME_LOAD_WAIT_BANK:
            if (Snd_UpdateBankLoad()) {
                map_slot = !(map_slot != 0);
                Snd_LoadBankWrap(*map_areas[!(map_slot != 0)]);
                SndEmit_SpawnFromMap(*info.area);
                SndEmit_SetEnabled(1);
                if (game_from_save == 1) {
                    Snd_SetBgmBankRequested();
                }

                step = 0;
            }

            break;
        }

        switch (game_settings.camera_mode) {
        case CAMERA_MODE_FIXED:
            fwd = fixed_camera_fwd2;
            up = fixed_camera_up2;
            sceVu0RotMatrixX(&rot, &mtx_identity, WRAP(fixed_camera_pitch));
            sceVu0RotMatrixY(&rot, &rot, WRAP(fixed_camera_yaw));
            sceVu0CameraMatrix(&camera, &fixed_camera_eye, &fwd.v, &up.v);
            sceVu0MulMatrix(&camera, &camera, &rot);
            break;
        case CAMERA_MODE_UPDATE:
            if (Player_Exists()) {
                Camera_Update(&camera);
            }

            break;
        }

        sceVu0MulMatrix(&camera_screen_matrix, &frame_mtx.view_screen, &camera);
        sceVu0MulMatrix(&camera_clip_matrix, &frame_view_clip, &camera);
        Menu_Update();
        Pool_PlanCompact(&game_pool, -1);
        Pool_PlanCompact(&menu_pool, -1);
        Frame_RenderLoading();
        frame_counter++;
    } while (step != 0);

    Menu_Open(MENU_HUD);
    Hud_ClearPipFades();
}

static void Game_StartSession(s32 area_id) {
    s32 volume;

    TexAnim_Init();
    LightTex_InitAll();
    Glow_Init();
    Light_Init();
    PointLight_Init();
    ScreenFx_Init();
    ScreenFx_SetFilterTarget(&vec_zero, 3.0f);
    game_settings.echo[0] = ScreenFx_EnableMotionBlur(1);
    game_settings.echo[1] = ScreenFx_EnableMotionBlur2(0);
    game_settings.blur[0] = ScreenFx_EnableRadialBlur(1);
    game_settings.blur[1] = ScreenFx_EnableRadialBlur2(0);
    ScreenFx_EnableShift(1);
    Mdl_InitMaterial(&mdl_override_material);
    Font_UploadTexture();
    Vibe_StopAll();
    gs_clear_color = 0x80000000;
    Pool_Init(&game_pool, mem_regions.base[3], mem_regions.size[3], 0x400);
    Mdl_InitPool(&game_mdl_pool, &game_pool);
    if (sfx_system_ready == 0) {
        Sfx_InitSystem(mem_regions.base[4], mem_regions.size[4], 0x52BC6CE4);
        sfx_system_ready = 1;
    }

    Sfx_ClearAll();
    Pool_PlanCompact(&game_pool, -1);
    Pool_PlanCompact(&menu_pool, -1);
    Sfx_PlanCompactPool();
    Map_SetPools(&game_pool, (MdlPool *)game_mdl_pool_ptr);
    ActorList_Init(&game_pool, (MdlPool *)game_mdl_pool_ptr);
    ItemObj_SetPools(&game_pool, (MdlPool *)game_mdl_pool_ptr);
    if (game_from_save == 0) {
        Save_StartNewGame(new_game_arg);
    } else {
        area_id = Save_GetLocation();
    }

    Loading_Loop(area_id);
    volume = Option_GetSeLevel() * 2;
    if (volume > 0x7F) {
        volume = 0x7F;
    }

    Snd_SetAllPortVolume(volume);
    volume = Option_GetBgmLevel() * 2;
    if (volume > 0x7F) {
        volume = 0x7F;
    }

    Snd_SetBgmVolume(volume);
    Snd_SetOutputMode(Option_GetOutputMode());
}

static s32 Game_MainLoop(s32 area_id) {
    s32 start;

    start = 0;
    Game_StartSession(area_id);
    while ((!game_loop_done) != 0) {
        game_settings.packet_used_qw = GsPkt_GetUsedQw();
        SaveSys_Update();
        frame_times.work = Timer_GetTicks() - start;
        game_settings.loading = 0;
        Gfx_FlipBuffers();
        Pool_Compact(&game_pool);
        Pool_Compact(&menu_pool);
        Sfx_CompactPool();
        frame_times.frame = Timer_GetTicks() - start;
        Timer_Update();
        start = Timer_GetTicks();
        Vram_Reset();
        Input_Poll();
        Camera_UpdateView();
        Gfx_SendPacket();
        Frame_UpdateGame(0.033333335f);
        Player_StorePosition();
        if (Game_IsAreaActiveInline(map_areas[0])) {
            Map_BuildLights(*map_areas[0]);
        }

        if (Game_IsAreaActiveInline(map_areas[1])) {
            Map_BuildLights(*map_areas[1]);
        }

        Pool_PlanCompact(&game_pool, -1);
        Pool_PlanCompact(&menu_pool, -1);
        Sfx_PlanCompactPool();
        Frame_RenderGame();
        if (frame_counter % 15 == 0 && sceCdSync(1) == 0) {
            PlayTime_Tick();
        }

        frame_counter++;
    }

    Game_Shutdown();

    return 0;
}

static void Frame_Flush(void) {
    s32 i;

    Gfx_FlipBuffers();
    Pool_Compact(&game_pool);
    Pool_Compact(&menu_pool);
    Gfx_SendPacket();
    i = 0;
    do {
        Gfx_BeginFramePacket();
        GsPkt_DrawFadeRect(0x80000000);
        GsPkt_ResetLayer();
        Gfx_FlipBuffers();
        Gfx_SendPacket();
        i += 1;
    } while (i < 4);

    Menu_FreeSystemRes();
    Pool_PlanCompact(&menu_pool, -1U);
    Pool_Compact(&menu_pool);
}

static void Frame_RenderLoading(void) {
    SpriteRect rect;
    s32 zero;
    f32 half_h;

    Gfx_BeginFramePacket();
    Tex_BeginFrame();
    GsPkt_SetLayerRange(0, 0);
    GsPkt_UploadMatrices(&frame_mtx.vu1_world_screen);
    GsPkt_BeginAD();
    GsPkt_SetReg(0x49, 0);
    GsPkt_SetReg(0x4C, 0x5015E);
    GsPkt_SetReg(0x40, 0x13F0000 | (s64)0xDF0000 << 32);
    GsPkt_SetReg(0x3B, 0x80 | (s64)0x80 << 32);
    GsPkt_SetReg(0x18, 0x7600 | (s64)0x7900 << 32);
    GsPkt_SetReg(0x4E, 0x3A000118);
    GsPkt_SetReg(0x47, 0x51000);
    GsPkt_EndAD();
    Fog_ApplyDefault();
    GsPkt_CloseChain();
    GsPkt_EndLayer();
    GsPkt_SetLayerRange(3, 0);
    GsPkt_UploadMatrices(frame_mtx.world_screen);
    GsPkt_BeginFrame();
    memset(&rect, 0, sizeof(rect));
    zero = 0;
    rect.gouraud = zero;
    rect.textured = zero;
    rect.blend = zero;
    GsPkt_BeginAD();
    GsPkt_SetReg(0x47, 0x30000);
    GsPkt_Flush();
    rect.x0 = 0x6C00;
    rect.z0 = 0;
    rect.z1 = 0;
    half_h = 224.0f - letterbox_height;
    rect.y0 = (s32)(2048.0f - half_h) << 4;
    rect.x1 = 0x9400;
    rect.color = 0x80000000;
    rect.y1 = (s32)(2048.0f + half_h) << 4;
    Draw_Sprite(&rect);
    GsPkt_EndLayer();
    GsPkt_SetLayer(5, -2);
    GsPkt_BeginAD();
    GsPkt_SetReg(0x40, 0x27F0000 | (s64)0x1BF0000 << 32);
    GsPkt_SetReg(0x41, 0x27F0000 | (s64)0x1BF0000 << 32);
    GsPkt_SetReg(0x49, 0);
    GsPkt_Flush();
    Menu_DrawWrap();
    Text_DrawGlyphs(0);
    GsPkt_EndLayer();
    GsPkt_SetLayer(5, 0);
    GsPkt_BeginAD();
    GsPkt_SetReg(0x40, 0x27F0000 | (s64)0x1BF0000 << 32);
    GsPkt_SetReg(0x41, 0x27F0000 | (s64)0x1BF0000 << 32);
    GsPkt_SetReg(0x42, 0x88);
    GsPkt_Flush();
    Font_DrawDebugText();
    GsPkt_EndLayer();
    GsPkt_ResetLayer();
    Tex_UploadQueuedWrap();
}

static s32 Game_MenuLoop(s32 menu) {
    Mtx camera;
    Qword fwd;
    Qword up;
    Mtx rot;
    s32 volume;

    Font_UploadTexture();
    Pool_Init(&game_pool, mem_regions.base[3], mem_regions.size[3], 0x200);
    Pool_PlanCompact(&game_pool, -1);
    Pool_PlanCompact(&menu_pool, -1);
    Menu_LoadSystemRes();
    Menu_Open(menu);
    volume = Option_GetSeLevel() * 2;
    volume = (volume > 0x7F) ? 0x7F : volume;
    Snd_SetAllPortVolume(volume);
    volume = Option_GetBgmLevel() * 2;
    volume = (volume > 0x7F) ? 0x7F : volume;
    Snd_SetBgmVolume(volume);
    Snd_SetOutputMode(Option_GetOutputMode());
    while ((!game_loop_done) != 0) {
        SaveSys_Update();
        game_settings.loading = 0;
        Gfx_FlipBuffers();
        Pool_Compact(&game_pool);
        Pool_Compact(&menu_pool);
        Timer_Update();
        Vram_Reset();
        Input_Poll();
        Snd_Update();
        Camera_UpdateView();
        Gfx_SendPacket();
        switch (game_settings.camera_mode) {
        case CAMERA_MODE_FIXED:
            fwd = fixed_camera_fwd2;
            up = fixed_camera_up2;
            sceVu0RotMatrixX(&rot, &mtx_identity, WRAP(fixed_camera_pitch));
            sceVu0RotMatrixY(&rot, &rot, WRAP(fixed_camera_yaw));
            sceVu0CameraMatrix(&camera, &fixed_camera_eye, &fwd.v, &up.v);
            sceVu0MulMatrix(&camera, &camera, &rot);
            break;
        case CAMERA_MODE_UPDATE:
            if (Player_Exists()) {
                Camera_Update(&camera);
            }

            break;
        }

        sceVu0MulMatrix(&camera_screen_matrix, &frame_mtx.view_screen, &camera);
        sceVu0MulMatrix(&camera_clip_matrix, &frame_view_clip, &camera);
        Menu_Update();
        Pool_PlanCompact(&game_pool, -1);
        Pool_PlanCompact(&menu_pool, -1);
        game_settings.screen_ratio = Option_GetScreenRatio();
        Frame_RenderLoading();
        frame_counter++;
    }

    Frame_Flush();

    return 0;
}

static void Game_Boot(void) {
    Sys_InitHardware("\\TARGET\\STAZ.STZ", 0x100, 0);
    Gfx_InitDisplay();
    Snd_InitWrap();
    Input_Init();
    Vibe_Clear();
    Timer_Init();
    Dma_ClearBuffer();
    Mem_Init();
    Game_InitSaveIcon();
    memset(&game_settings, 0, 0x48);
    game_settings.screen_ratio = 0;
    game_settings.fov = 75.0f;
    game_settings.camera_mode = CAMERA_MODE_UPDATE;
    game_settings.draw_map = 1;
    game_settings.unk_4 = -1;
    game_settings.fog_blend = 0.3f;
    game_settings.only_triangle = -1;
    game_settings.only_strip = -1;
    game_settings.tex_lod_k = -1;
    game_settings.no_overlay = 0;
    game_settings.debug_lines = 0;
    game_settings.unk_41_2 = 0;
    game_settings.no_menus = 0;
    game_settings.no_frustum_cull = 0;
    game_settings.unk_42_1 = 0;
    game_settings.unk_43_2 = 1;
    game_settings.enemy_visibility = 1;
    game_settings.death_enabled = 1;
    game_settings.no_overweight = 0;
    game_settings.unk_44_1 = 0;
    game_settings.draw_crosshair = 0;
    game_settings.splatter_enabled = 1;
    Gfx_UploadVu1Program((sptr)mem_regions.base[2], mem_regions.size[2]);
    Res_Init();
    Map_StreamInit();
    EnemyMgr_Init();
    ItemObj_Init();
    ImageLoader_Init();
    MapSe_Init();
    Vram_Init(0x3040, 0xFC0);
    Font_Load(&resident_pool);
}

s32 main(void) {
    frame_counter = 0;
    Game_Boot();
    Save_InitOptions();
    Pool_Init(&menu_pool, mem_regions.base[6], mem_regions.size[6], 0x100);
    Pool_PlanCompact(&menu_pool, -1U);
    Menu_LoadGameRes(&menu_pool);
    Pool_Compact(&menu_pool);
    Pool_Init(&game_pool, mem_regions.base[3], mem_regions.size[3], 0x200);
    Pool_PlanCompact(&game_pool, -1U);
    Snd_LoadSystemBank(&game_pool);
    Pool_Compact(&game_pool);
loop_1:
    if (game_skip_menu == 0) {
        Game_MenuLoop(game_menu);
    }

    game_loop_done = 0;
    game_skip_menu = 0;
    Game_MainLoop(start_area_id);
    game_loop_done = 0;
    goto loop_1;
}

Vec fixed_camera_eye = { 0.0f, -100.0f, -1350.0f, 1.0f };
f32 vu1_depth_params[] = { 15000.0f, 32000.0f, 0.4999995f, 0.0f };
Qword fixed_camera_fwd = { .v = { 0.0f, 0.0f, 1.0f, 1.0f } };
Qword fixed_camera_up = { .v = { 0.0f, 1.0f, 0.0f, 1.0f } };
Qword fixed_camera_fwd2 = { .v = { 0.0f, 0.0f, 1.0f, 1.0f } };
Qword fixed_camera_up2 = { .v = { 0.0f, 1.0f, 0.0f, 1.0f } };

s32 Game_GetBusy(void) {
    return game_busy;
}

s32 Game_SetBusy(s32 busy) {
    s32 prev;

    prev = game_busy;
    game_busy = busy;

    return prev;
}

void Game_RequestTitle(void) {
    game_from_save = 0;
    game_menu = 0x29;
    game_skip_menu = 0;
    game_shutdown_mode = GAME_SHUTDOWN_TITLE;
    game_loop_done = 1;
    Vibe_StopAll();
}

void Game_RequestExit(s32 out) {
    if (out) {
        game_menu = 3;
    } else {
        game_menu = 6;
    }

    game_from_save = 0;
    game_shutdown_mode = GAME_SHUTDOWN_SAVE_OPTIONS;
    game_loop_done = 1;
    game_skip_menu = 0;
}

void Game_RequestLoadedGame(void) {
    game_menu = 0x12;
    game_from_save = 1;
    game_shutdown_mode = GAME_SHUTDOWN_LOADED;
    game_loop_done = 1;
    game_skip_menu = 1;
}

void Game_RequestNewGame(void) {
    game_menu = 0x12;
    game_from_save = 0;
    game_shutdown_mode = GAME_SHUTDOWN_SAVE_OPTIONS;
    game_loop_done = 1;
    game_skip_menu = 0;
}

s32 Game_IsPaused(void) {
    return !Hud_IsWorldActive();
}

s32 Game_TryRequestEvent(s32 mode) {
    if (game_settings.death_enabled && (Player_GetHp() <= 0) && (mode != MENU_GAME_OVER)) {
        return 0;
    }

    if (game_busy != 0) {
        return 0;
    }

    Menu_Request(mode & 0xFF);

    return 1;
}

/* Text and credits constants that retail keeps at the head of this unit's .sdata. */
f32 gs_text_ruby_scale_default = 0.3333333f;
f32 gs_text_subpixel_bias = 0.062499996f;
f32 credits_step_60fps = 16.666666f;
f32 credits_step_30fps = 33.333332f;
/* Retail keeps it in .sdata, above the small-data threshold: credits_node.c reads it gp-relative. */
f32 credits_trail_spacing[28] __attribute__((section(".sdata"))) = { 0.79999995f };
s32 mem_heap_size = 0x1900000;
/* Retail places this word on a 16-byte boundary; CodeWarrior ignores the alignment of a
   pointer variable, so it is held as an integer. */
sptr game_mdl_pool_ptr __attribute__((aligned(16))) = (sptr)&game_mdl_pool;
f32 proj_focal = 450.0f;
f32 proj_near = 1.0f;
f32 proj_far = 655500.0f;
u32 proj_z_min = 1;
u32 proj_z_max = 0xffff0;
s32 game_menu = 1;
f32 fixed_camera_pitch = HALF_PI;
s32 start_area_id = 0xa;
s32 new_game_arg = 0x270f;
