#include "m2c.h"
#include "common.h"
#include "actor.h"
#include "game/core.h"
#include "game/data.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/entity.h"
#include "game/gfx.h"
#include "game/input.h"
#include "game/item.h"
#include "game/map.h"
#include "game/model.h"
#include "game/player.h"
#include "game/save.h"
#include "game/sound.h"
#include "game/ui.h"
#include "game/map_object_records.h"
#include "sdk/libvu0.h"
#include "sdk/string.h"
#include "sdk/math.h"
#include "sdk/libgraph.h"
#include "sdk/libmc.h"
#include "game/map_object.h"

typedef struct {
    u64 FBP : 9;
    u64 p0 : 7;
    u64 FBW : 6;
    u64 p1 : 2;
    u64 PSM : 6;
    u64 p2 : 2;
    u64 FBMSK : 32;
} GsFrame;

typedef struct {
    u64 ZBP : 9;
    u64 p0 : 15;
    u64 PSM : 4;
    u64 p1 : 4;
    u64 ZMSK : 1;
    u64 p2 : 31;
} GsZbuf;

typedef struct {
    u64 FBP : 9;
    u64 FBW : 6;
    u64 PSM : 5;
    u64 p0 : 12;
    u64 DBX : 11;
    u64 DBY : 11;
    u64 p1 : 10;
} GsDispfb;

typedef struct {
    u64 OFX : 16;
    u64 p0 : 16;
    u64 OFY : 16;
    u64 p1 : 16;
} GsXy;

typedef struct {
    u64 PRIM : 3;
    u64 IIP : 1;
    u64 TME : 1;
    u64 FGE : 1;
    u64 ABE : 1;
    u64 AA1 : 1;
    u64 FST : 1;
    u64 CTXT : 1;
    u64 FIX : 1;
    u64 p0 : 53;
} GsPrim;

typedef struct {
    u64 pmode;
    u64 smode2;
    GsDispfb dispfb;
    u64 display;
    u64 bgcolor;
} DispEnv;

typedef struct {
    GsFrame frame1;
    u64 frame1addr;
    GsZbuf zbuf1;
    u64 zbuf1addr;
    GsXy xyoffset1;
    u64 xyoffset1addr;
    u64 scissor1;
    u64 scissor1addr;
    u64 prmodecont;
    u64 prmodecontaddr;
    u64 colclamp;
    u64 colclampaddr;
    u64 dthe;
    u64 dtheaddr;
    u64 test1;
    u64 test1addr;
} DrawEnv1;

typedef struct {
    u64 testa;
    u64 testaaddr;
    GsPrim prim;
    u64 primaddr;
    u64 rgbaq;
    u64 rgbaqaddr;
    u64 xyz2a;
    u64 xyz2aaddr;
    u64 xyz2b;
    u64 xyz2baddr;
    u64 testb;
    u64 testbaddr;
} Clear;

typedef struct {
    DispEnv disp[2];
    u64 giftag0[2];
    DrawEnv1 draw0;
    Clear clear0;
    u64 giftag1[2];
    DrawEnv1 draw1;
    Clear clear1;
} DBuff;

typedef f32 Mtx_Mtx_BuildProjection[4][4];

typedef struct {
    s16 m[16];
    f32 f20;
    union {
        u32 w;
        struct {
            u32 a : 1;
            u32 b : 1;
            u32 c : 1;
            u32 d : 1;
            u32 e : 2;
            u32 f : 2;
            u32 g : 2;
            u32 h : 2;
            u32 i : 8;
            u32 rest : 12;
        } bf;
    } u24;
    u64 x28;
    u64 x30;
    u8 pad[8];
} S;

typedef struct {
    s32 x0, x4, x8, xC, x10, x14, x18, x1C;
    s32 pad20[9];
    s32 x44;
    s32 x48;
    struct {
        u8 b0 : 1;
        u8 b1 : 1;
        u8 b2 : 1;
        u8 b3 : 5;
    } f4C;
    u8 pad4D[3];
} Buf;

typedef struct {
    s32 pad[4];
    s32 x10;
    u8 x14;
    u8 pad15[3];
    s32 *x18;
    s32 pad1C;
} Info;

typedef struct {
    u8 a : 3;
    u8 b : 3;
    u8 c : 2;
} BF;

extern s32 game_main_sdata_00201C00;

typedef union {
    s32 a;
    MapObjArea **b[2];
} U_gMapSbss_00201E80;

extern U_gMapSbss_00201E80 map_sbss_00201E80;
extern s8 game_main_bss_00222700[0x30];
extern s8 *sound_bank_load_bss_00222B50[];
extern s32 sound_bank_load_bss_00222B70[0x4];
extern s32 sound_bank_load_bss_00222B74[];
extern s32 sound_bank_load_bss_00222B78[];
extern s32 sound_bank_load_bss_00222B7C[];
extern s32 sound_bank_load_bss_00222B80[0x10];
extern s32 D_00222B88[];
extern DBuff gs_packet_bss_002F1390;
extern DBuff gs_packet_bss_002F1160;
extern f32 matrix_from_data_001F2170[0x10];
extern u64 D_00222A68[];
extern u64 D_00222A70[];
extern u64 D_00222A78[];
extern f32 game_main_sdata_00201C2C;
extern f32 game_main_sbss_00201EB4;
extern f32 game_main_sdata_00201C14;
extern u32 game_main_sdata_00201C20;
extern u32 game_main_sdata_00201C24;
extern f32 D_00222A44[];
extern Rec10C game_main_data_001F1BD0;
extern Rec10C game_main_data_001F1BE0;
extern s8 game_main_data_001F1BB0[0x10];
extern f32 game_main_bss_002F1690[];
extern f32 game_main_bss_002F1694[];
extern f32 D_002F1698[];
extern Mtx sound_emitter_bss_002F16C0;
extern Mtx game_main_bss_002F1700;
extern Mtx game_main_bss_002F1780;
extern Mtx game_main_bss_002F17C0;
extern Mtx game_main_bss_002F1800;
extern u8 game_main_bss_002F1840[];
extern Mtx game_main_bss_002F1880;
extern Mtx game_main_bss_002F18C0;
extern f32 game_main_data_001F1BC0[4];
extern f32 game_main_data_001F1BC4[];
extern f32 game_main_data_001F1BC8[];
extern f32 game_main_data_001F1BCC[];
extern s32 gs_packet_sdata_00201C5C;
extern u8 game_main_sbss_00201EB8;
extern s32 D_00222A28[];
extern s32 D_00222A24[];
extern s32 D_00222A1C[];
extern s32 D_00222A20[];
extern s16 D_00222A12[];
extern s32 game_main_bss_00222748[];
extern Rec10C game_main_data_001F1BF0;
extern Rec10C game_main_data_001F1C00;
extern s32 game_main_bss_00222738[];
extern s32 game_main_bss_0022273C[];
extern s32 game_main_bss_00222740[0x4];
extern s32 game_main_bss_00222744[];
extern s8 sound_bank_load_bss_00222B20[0x30];
extern s32 game_main_sbss_00201E94;
extern s32 game_main_sdata_00201C10;
extern s32 game_main_sdata_00201C34;
extern s32 game_main_sbss_00201EAC;
extern s32 D_00222A30[];
extern s32 D_00222A34[];
extern s32 D_00222A38[];
extern s32 D_00222A3C[];
extern s32 sound_bank_load_bss_00222B5C[];
extern s32 sound_bank_load_bss_00222B60[0x4];
extern BF D_00222A54[];
extern s32 D_00222A2C[];
extern s32 game_main_bss_00222734[];
extern s32 game_main_bss_00222730[0x4];
extern s32 sound_bank_load_bss_00222B58[];
extern s32 game_main_sdata_00201C30;
extern void *sound_bank_load_bss_00222B68[];

void Frame_FlushN(s32 arg0);
void Frame_RenderLoading(void);
s32 memalign(s32, s32);
void Pool_Init(void *, void *, void *, u32);
void sceGsSetDefDBuff(DBuff *, s32, s32, s32, s32, s32, s32);
void sceDevVif0Reset();
void sceSdRemoteInit();
void sceDevVu0Pause();
void sceDmaReset(s32);
void sceGsResetPath();
u64 __fixunssfdi(f32);
void Tex_UploadQueuedWrap(void);
void Fx_FreeSpriteBuffer(void);
s32 Map_StreamGetResult(Out *);
void Map_SetupLights(void *, s32);
void Map_SetupPointLights(O *, s32);
u8 Save_GetByte2E(void);
void ScreenFx_SetFadeTarget(f32, void *);
void Sfx_InitSystem(s32, s32, s32);
s32 sceCdSync(s32);

s32 sound_bank_load_bss_00222B80[0x10];
s32 sound_bank_load_bss_00222B70[0x4];
s32 sound_bank_load_bss_00222B60[0x4];
s8 *sound_bank_load_bss_00222B50[0x10 / sizeof(s8 *)];
/* .bss from 0x00222750, defined from the top down (CodeWarrior writes
   uninitialised objects in reverse order) */
/* .bss */
/* .bss */
s8 sound_bank_load_bss_00222B20[0x30];
s8 game_main_bss_00222AF0[0x30];
s8 D_00222A80[0x70];
u64 D_00222A60[0x4]; /* also D_00222A68, D_00222A70, D_00222A78 */
U_GameFlags D_00222A10;
Mtx D_002229D0;
Mtx D_00222990;
Mtx D_00222950;
Mtx D_00222910;
Mtx D_002228D0;
Mtx D_00222890;
f32 D_00222850[0x10];
s8 D_00222810[0x40];
s8 D_002227D0[0x40];
s8 D_00222790[0x40];
char D_00222750[0x40];
/* .rodata */

/* .bss */
s32 game_main_bss_00222740[0x4];
s32 game_main_bss_00222730[0x4];
s8 game_main_bss_00222700[0x30];
unsigned char game_main_bss_00209B70[0x18b90];
u8 game_main_sbss_00201EB8;
f32 game_main_sbss_00201EB4;
s32 player_sbss_00201EB0;
s32 game_main_sbss_00201EAC;
s32 game_request_sbss_00201EA8;
s32 game_main_sbss_00201EA4;
s32 game_request_sbss_00201EA0;
s32 game_request_sbss_00201E9C;
s32 game_main_sbss_00201E98;
s32 game_main_sbss_00201E94;
f32 game_main_sbss_00201E90;

void Mem_Init(void) {
    game_main_sdata_00201C00 = game_main_sbss_00201F90 - 0x40000;
    if (game_main_sdata_00201C00 > 0x06000000) {
        game_main_sdata_00201C00 = 0x06000000;
    }
    map_sbss_00201E80.a = memalign(0x80, game_main_sdata_00201C00);
    Dma_SprInit();
    Dma_SprClear(map_sbss_00201E80.a, (u32)game_main_sdata_00201C00);
    sound_bank_load_bss_00222B78[0] = 0x400000;
    D_00222B88[0] = 0x180000;
    sound_bank_load_bss_00222B74[0] = 0x140000;
    sound_bank_load_bss_00222B80[0] = 0x40000;
    sound_bank_load_bss_00222B84[0] = 0x2C0000;
    sound_bank_load_bss_00222B7C[0] = 0xF00000;
    sound_bank_load_bss_00222B70[0] = 0x100000;
    Mem_LayoutRegions(sound_bank_load_bss_00222B70);
    Pool_Init((void *)(game_main_bss_00222700), (void *)(sound_bank_load_bss_00222B50[0]),
            (void *)(sound_bank_load_bss_00222B70[0]), 0x80);
    Item_LoadTableB(game_main_bss_00222700);
    Item_LoadTables(game_main_bss_00222700);
    Databook_LoadRes(game_main_bss_00222700);
    EnemyType_LoadTable(game_main_bss_00222700);
}

void Snd_InitWrap(void) {
    Snd_Init();
}

/* .bss, from the top down (CodeWarrior writes it in reverse) */

void Gfx_InitDisplay(void) {
    sceGsResetGraph(0, 1, 2, 0);
    sceGsSetDefDBuff(&gs_packet_bss_002F1390, 0, 640, 448, 3, 0x3A, 1);
    gs_packet_bss_002F1390.disp[0].dispfb.FBP = 0;
    gs_packet_bss_002F1390.disp[1].dispfb.FBP = 0x8C;
    gs_packet_bss_002F1390.draw0.frame1.FBP = 0x8C;
    gs_packet_bss_002F1390.draw0.frame1.FBW = 10;
    gs_packet_bss_002F1390.draw1.frame1.FBP = 0;
    gs_packet_bss_002F1390.draw1.frame1.FBW = 10;
    gs_packet_bss_002F1390.draw0.zbuf1.ZBP = 0x118;
    gs_packet_bss_002F1390.draw1.zbuf1.ZBP = 0x118;
    sceVu0CopyMatrix(D_00222850, matrix_from_data_001F2170);
    Display_BuildProjection(D_00222750, 640.0f, 1.0f, 65536.0f);
    gs_packet_bss_002F1390.clear1.rgbaq = gs_packet_bss_002F1390.clear0.rgbaq =
            (u64)1 | ((u64)0xFF << 8) | ((u64)0xFF << 16) | ((u64)0 << 24) | ((u64)1 << 32);
    sfx_all_sbss_00201F2C = 0;
    sceGsSetDefDBuff(&gs_packet_bss_002F1160, 0, 640, 448, 3, 0x3A, 1);
    gs_packet_bss_002F1160.disp[0].dispfb.FBP = 0;
    gs_packet_bss_002F1160.disp[1].dispfb.FBP = 0x8C;
    gs_packet_bss_002F1160.draw0.frame1.FBP = 0x8C;
    gs_packet_bss_002F1160.draw0.frame1.FBW = 10;
    gs_packet_bss_002F1160.draw1.frame1.FBP = 0;
    gs_packet_bss_002F1160.draw1.frame1.FBW = 10;
    gs_packet_bss_002F1160.draw0.zbuf1.ZBP = 0x118;
    gs_packet_bss_002F1160.draw1.zbuf1.ZBP = 0x118;
    gs_packet_bss_002F1160.draw1.frame1addr = gs_packet_bss_002F1160.draw0.frame1addr = 0x4D;
    gs_packet_bss_002F1160.draw1.zbuf1addr = gs_packet_bss_002F1160.draw0.zbuf1addr = 0x4F;
    gs_packet_bss_002F1160.draw1.xyoffset1addr = gs_packet_bss_002F1160.draw0.xyoffset1addr = 0x19;
    gs_packet_bss_002F1160.draw1.scissor1addr = gs_packet_bss_002F1160.draw0.scissor1addr = 0x41;
    gs_packet_bss_002F1160.clear0.testbaddr = gs_packet_bss_002F1160.clear0.testaaddr =
            gs_packet_bss_002F1160.draw0.test1addr = 0x48;
    gs_packet_bss_002F1160.clear1.testbaddr = gs_packet_bss_002F1160.clear1.testaaddr =
            gs_packet_bss_002F1160.draw1.test1addr = 0x48;
    gs_packet_bss_002F1390.draw0.xyoffset1.OFX = gs_packet_bss_002F1390.draw1.xyoffset1.OFX =
            gs_packet_bss_002F1160.draw0.xyoffset1.OFX =
                    gs_packet_bss_002F1160.draw1.xyoffset1.OFX = 0x6C00;
    gs_packet_bss_002F1390.draw0.xyoffset1.OFY = gs_packet_bss_002F1390.draw1.xyoffset1.OFY =
            gs_packet_bss_002F1160.draw0.xyoffset1.OFY =
                    gs_packet_bss_002F1160.draw1.xyoffset1.OFY = 0x7200;
    *(u32 *)&gs_packet_bss_002F1160.clear0.prim |= 0x200;
    *(u32 *)&gs_packet_bss_002F1160.clear1.prim |= 0x200;
    D_00222A70[0] = *(u64 *)&gs_packet_bss_002F1390.disp[0].dispfb;
    D_00222A78[0] = *(u64 *)&gs_packet_bss_002F1390.disp[1].dispfb;
    D_00222A60[0] = gs_packet_bss_002F1390.disp[0].display;
    D_00222A68[0] = gs_packet_bss_002F1390.disp[1].display;
    Vram_Clear(0, 0x4000);
}

void Sys_InitHardware(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_2;

    sceDevVif0Reset();
    sceDevVu0Pause();
    sceGsResetPath();
    sceDmaReset(1);
    temp_2 = *(s32 *)0x1000E000 | 0x303;
    *(s32 *)0x1000E000 = temp_2;
    *(s32 *)0x1000E000 = temp_2;
    Iop_Reboot();
    Arc_Mount((s32 *)arg0, arg1, arg2);
    Iop_LoadModulesFromArc(-0x14CD88B5);
    sceMcInit();
    sceSdRemoteInit();
}

void Mtx_BuildProjection(Mtx_Mtx_BuildProjection m0, Mtx_Mtx_BuildProjection m1,
        Mtx_Mtx_BuildProjection m2, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f, f32 g, f32 h, f32 i,
        f32 j, f32 k) {
    Mtx_Mtx_BuildProjection t;
    f32 sx = j * f / a;
    f32 sy = j * g / a;
    f32 jk;

    sceVu0UnitMatrix(m0);
    m0[0][0] = a;
    m0[1][1] = a;
    m0[2][2] = 0.0f;
    m0[3][3] = 0.0f;
    m0[3][2] = 1.0f;
    m0[2][3] = 1.0f;
    sceVu0UnitMatrix(t);
    jk = k * j;
    t[2][2] = jk * (-h + i) / (-j + k);
    t[3][2] = (-i * j + h * k) / (-j + k);
    t[0][0] = b;
    t[1][1] = c;
    t[3][0] = d;
    t[3][1] = e;
    sceVu0MulMatrix(m0, t, m0);
    sceVu0UnitMatrix(m1);
    m1[0][0] = 2.0f * j / (sx + sx);
    m1[1][1] = 2.0f * j / (sy + sy);
    m1[2][2] = (k + j) / (k - j);
    m1[3][2] = -2.0f * jk / (k - j);
    m1[2][3] = 1.0f;
    m1[3][3] = 0.0f;
    sceVu0UnitMatrix(m2);
    m2[0][0] = sx * (a * b) / j;
    m2[1][1] = sy * (a * c) / j;
    m2[2][2] = (-i + h) / 2.0f;
    m2[3][2] = (i + h) / 2.0f;
    m2[3][0] = d;
    m2[3][1] = e;
    m2[3][3] = 1.0f;
}

void Camera_UpdateView(void) {
    Rec10C a;
    Rec10C b;
    Mtx m;
    f32 fov;
    f32 s;
    s32 w;
    f32 k;

    fov = D_00222A40[0];
    switch (D_00222A11[0]) {
    case 0:
        a = game_main_data_001F1BD0;
        b = game_main_data_001F1BE0;
        sceVu0RotMatrixX(&m, &matrix_from_data_001F2170, WRAP(game_main_sdata_00201C2C));
        sceVu0RotMatrixY(&m, &m, WRAP(game_main_sbss_00201EB4));
        sceVu0CameraMatrix(&D_00222850, game_main_data_001F1BB0, &a.v, &b.v);
        sceVu0MulMatrix(&D_00222850, &D_00222850, &m);
        break;
    case 1:
        if (Player_Exists()) {
            Camera_Update(&D_00222850);
        }
        break;
    }
    s = (D_00222A10.raw[0] == 1) ? 0.622222245f : 1.0f;
    fov = PI * fov / 360.0f;
    game_main_sdata_00201C14 = s * (128.0f * (1.0f / tanf(fov)));
    if (D_00222A10.raw[0] == 1) {
        Mtx_BuildProjection(&D_00222910, &D_002228D0, &D_00222890, game_main_sdata_00201C14,
                1.42857146f, 2.22996521f, 2048.0f, 2048.0f, 650.0f, 564.0f,
                (f32)game_main_sdata_00201C20, (f32)game_main_sdata_00201C24,
                game_main_sdata_00201C18, game_main_sdata_00201C1C);
    } else {
        if (D_00222A10.raw[0] == 2) {
            k = 1.56097567f;
            w = 616;
        } else {
            k = 1.42857146f;
            w = 616;
        }
        Mtx_BuildProjection(&D_00222910, &D_002228D0, &D_00222890, game_main_sdata_00201C14, 1.0f,
                k, 2048.0f, 2048.0f, 929.0f, (f32)w, (f32)game_main_sdata_00201C20,
                (f32)game_main_sdata_00201C24, game_main_sdata_00201C18, game_main_sdata_00201C1C);
    }
    game_main_sbss_00201E90 = 0.0f;
    s = (D_00222A10.raw[0] == 1) ? 1.24444449f : 1.0f;
    game_main_sdata_00201C14 = s * (320.0f * (1.0f / tanf(fov)));
    D_00222A44[0] = 0.933300018f;
    if (D_00222A10.raw[0] == 1) {
        Mtx_BuildProjection(&D_002229D0, &D_00222990, &D_00222950, game_main_sdata_00201C14,
                0.803571403f, 1.0f, 2048.0f, 2048.0f, 1355.0f, 993.0f,
                (f32)game_main_sdata_00201C20, (f32)game_main_sdata_00201C24,
                game_main_sdata_00201C18, game_main_sdata_00201C1C);
        D_00222A44[0] = 1.01980102f;
    } else {
        Mtx_BuildProjection(&D_002229D0, &D_00222990, &D_00222950, game_main_sdata_00201C14, 1.0f,
                1.0f, 2048.0f, 2048.0f, 1089.0f, 993.0f, (f32)game_main_sdata_00201C20,
                (f32)game_main_sdata_00201C24, game_main_sdata_00201C18, game_main_sdata_00201C1C);
    }
    fov = game_main_sbss_00201E90;
    gs_packet_bss_002F1510[0] = gs_packet_bss_002F1420[0] =
            0x27F0000 | ((u64)__fixunssfdi(fov) << 32) |
            ((u64)__fixunssfdi(448.0f - fov - 1.0f) << 48);
    sceVu0CopyMatrix(&game_main_bss_002F18C0, &D_00222950);
    sceVu0CopyMatrix(&game_main_bss_002F1900, &D_002229D0);
    sceVu0CopyMatrix(&game_main_bss_002F1700, &D_00222990);
    sceVu0CopyMatrix(&sound_emitter_bss_002F16C0, &D_00222850);
    sceVu0MulMatrix(&game_main_bss_002F1840, &game_main_bss_002F1900, &sound_emitter_bss_002F16C0);
    sceVu0MulMatrix(&game_main_bss_002F1880, &game_main_bss_002F1700, &sound_emitter_bss_002F16C0);
    sceVu0CopyMatrix(&game_main_bss_002F1780, &D_00222890);
    sceVu0CopyMatrix(&game_main_bss_002F1740, &D_00222910);
    sceVu0CopyMatrix(&game_main_bss_002F1680, &sound_emitter_bss_002F16C0);
    game_main_bss_002F1690[0] *= -1.0f;
    game_main_bss_002F1694[0] *= -1.0f;
    D_002F1698[0] *= -1.0f;
    sceVu0MulMatrix(&game_main_bss_002F1800, &D_00222910, &game_main_bss_002F1680);
    sceVu0MulMatrix(&game_main_bss_002F17C0, &D_002228D0, &game_main_bss_002F1680);
    game_main_data_001F1BCC[0] = 0.0f;
    game_main_data_001F1BC0[0] = 15000.0f;
    game_main_data_001F1BC4[0] = 32000.0f;
    game_main_data_001F1BC8[0] = 0.499999493f;
}

void RenderState_Init(S *p) {
    s32 z;

    memset(p, 0, 0x40);
    p->m[0] = 0x1000;
    p->m[1] = 0x1000;
    p->m[2] = 0x1000;
    p->m[3] = 0x1000;
    p->m[4] = 0x1000;
    p->m[5] = 0x1000;
    p->m[6] = 0x1000;
    p->m[7] = 0x1000;
    p->m[8] = 0x1000;
    p->m[9] = 0x1000;
    p->m[10] = 0x1000;
    p->m[11] = 0x1000;
    p->m[12] = 0x1000;
    p->m[13] = 0x1000;
    p->m[14] = 0x1000;
    p->m[15] = 0x1000;
    p->f20 = 1.0f;
    p->u24.w = 0;
    z = 0;
    p->u24.bf.a = 1;
    p->u24.bf.b = 1;
    p->u24.bf.c = z;
    p->u24.bf.d = z;
    p->u24.bf.e = z;
    p->u24.bf.f = 1;
    p->u24.bf.g = 2;
    p->u24.bf.h = 1;
    p->u24.bf.i = 0x80;
    p->x28 = -1;
    p->x30 = -1;
}

void Frame_RenderGame(void) {
    Buf b;
    s32 z;
    f32 d;
    s32 t;

    t = Timer_GetTicks();
    Gfx_KickFrame();
    Gfx_EndScene();
    Tex_BeginFrame();
    TexAnim_DrawAll();
    Fx_BeginFrame();
    GsPkt_SetLayerRange(0, 0);
    GsPkt_SetBaseTex((u8 *)&game_main_bss_002F1800);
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
    GsPkt_SetBaseTex((u8 *)&game_main_bss_002F1840);
    GsPkt_BeginFrame();
    memset(&b, 0, 0x50);
    z = 0;
    b.f4C.b0 = z;
    b.f4C.b1 = z;
    b.f4C.b2 = z;
    GsPkt_BeginAD();
    GsPkt_SetReg(0x47, 0x30000);
    GsPkt_Flush();
    b.x0 = 0x6C00;
    b.x8 = 0;
    b.x18 = 0;
    d = 224.0f - game_main_sbss_00201E90;
    b.x4 = (s32)(2048.0f - d) << 4;
    b.x10 = 0x9400;
    b.x44 = gs_packet_sdata_00201C5C;
    b.x14 = (s32)(2048.0f + d) << 4;
    Draw_Sprite(&b);
    GsPkt_EndLayer();
    if (!game_main_sbss_00201EB8) {
        GsPkt_SetLayerTop(0);
        GsPkt_BeginAD();
        GsPkt_SetReg(0x47, 0x50000);
        GsPkt_SetReg(0x4E, 0x3A000118);
        GsPkt_SetReg(8, 0);
        GsPkt_SetReg(0x49, 0);
        GsPkt_Flush();
        D_00222A28[0] = 0;
        D_00222A24[0] = 0;
        D_00222A1C[0] = 0;
        D_00222A20[0] = 0;
        if (D_00222A12[0]) {
            if ((&map_sbss_00201E80.a)[2]) {
                Map_Draw(*((s32 **)&map_sbss_00201E80.a)[2]);
            }
            if ((&map_sbss_00201E80.a)[3]) {
                Map_Draw(*((s32 **)&map_sbss_00201E80.a)[3]);
            }
        }
        Enemies_DrawAll();
        Player_DrawWeapon(player_sbss_002022E4);
        ItemObj_Draw();
        Gfx_SetFogScale(20000.0f);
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
    if (!Hud_IsHidden() != 0) {
        game_main_sbss_00201EB8 = 1;
    } else {
        game_main_sbss_00201EB8 = 0;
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
    if (!D_00222A52[0].f.b3) {
        Menu_DrawWrap();
    }
    Menu_DrawBackground(0);
    GsPkt_EndLayer();
    Mdl_Nop();
    GsPkt_ResetLayer();
    Tex_UploadQueuedWrap();
    Fx_FreeSpriteBuffer();
    TexAnim_FreeAll();
    game_main_bss_00222748[0] = Timer_GetTicks() - t;
}

#define C (map_sbss_00201E80.b[2])
#define D (map_sbss_00201E80.b[3])

static inline s32 IS_Frame_UpdateGame(MapObjArea **p) {
    if (p != NULL) {
        return ((*p)->x1D8b & 1) != 0;
    } else {
        return 0;
    }
}

void Frame_UpdateGame(f32 dt) {
    Mtx v;
    Rec10C a;
    Rec10C b;
    Mtx m;
    s32 t;

    if (C) {
        Map_ResetArea(*C);
    }
    if (D) {
        Map_ResetArea(*D);
    }
    ItemObj_BindCaps();
    Enemies_ResetFlags();
    Snd_Update();
    Snd_UpdateBgm();
    Map_RecenterWorld();
    if (!(Hud_IsHidden() != 0) == 0) {
        t = Timer_GetTicks();
        if (IS_Frame_UpdateGame(C)) {
            Map_UpdateArea(*C, dt);
        }
        if (IS_Frame_UpdateGame(D)) {
            Map_UpdateArea(*D, dt);
        }
        game_main_bss_00222738[0] = Timer_GetTicks() - t;
        Glow_Reset();
        if (((s8 *)player_sbss_002022E4)) {
            Light_SetAmbient(((s8 *)player_sbss_002022E4) + 0x560,
                    ((s8 *)player_sbss_002022E4) + 0x550,
                    *(f32 *)(((s8 *)player_sbss_002022E4) + 0x570));
        }
        Light_UpdateModel((f32 *)&sound_emitter_bss_002F16C0, 1 << Player_GetCameraMode());
        Map_SetupAmbient();
        PointLight_Update((f32 *)&sound_emitter_bss_002F16C0);
        t = Timer_GetTicks();
        Actors_UpdateAll(dt);
        game_main_bss_0022273C[0] = Timer_GetTicks() - t;
        Hud_ResetMarkers();
        switch (D_00222A11[0]) {
        case 0:
            a = game_main_data_001F1BF0;
            b = game_main_data_001F1C00;
            sceVu0RotMatrixX(&m, &matrix_from_data_001F2170, WRAP(game_main_sdata_00201C2C));
            sceVu0RotMatrixY(&m, &m, WRAP(game_main_sbss_00201EB4));
            sceVu0CameraMatrix(&v, game_main_data_001F1BB0, &a.v, &b.v);
            sceVu0MulMatrix(&v, &v, &m);
            break;
        case 1:
            if (Player_Exists()) {
                Camera_Update(&v);
            }
            break;
        }
        sceVu0MulMatrix(D_00222810, (s8 *)&game_main_bss_002F1900, &v);
        sceVu0MulMatrix(D_002227D0, (s8 *)&game_main_bss_002F1700, &v);
        t = Timer_GetTicks();
        ItemObj_UpdateAll(dt);
        game_main_bss_00222740[0] = Timer_GetTicks() - t;
        Fog_UpdatePlanes();
        t = Timer_GetTicks();
        Sfx_UpdateAll(dt);
        game_main_bss_00222744[0] = Timer_GetTicks() - t;
        ScreenFx_Update(dt);
        TexAnim_Tick(dt);
        ScreenFx_SetEnabled(0);
        Vibe_Enable(0);
        Vibe_Update(Option_GetByte3(), dt);
        D_00222A10.raw[0] = Option_GetByte2();
    } else {
        t = Timer_GetTicks();
        if (IS_Frame_UpdateGame(C)) {
            Map_UpdateBones(*C);
        }
        if (IS_Frame_UpdateGame(D)) {
            Map_UpdateBones(*D);
        }
        game_main_bss_00222738[0] = Timer_GetTicks() - t;
        Actor_UpdateAllVisibility();
        t = Timer_GetTicks();
        ItemObj_ResetAll();
        game_main_bss_00222740[0] = Timer_GetTicks() - t;
        t = Timer_GetTicks();
        Sfx_CullFinished();
        game_main_bss_00222744[0] = Timer_GetTicks() - t;
        ScreenFx_SetEnabled(1);
        Vibe_Enable(1);
    }
    if (!D_00222A52[0].f.b3) {
        Menu_ResetTimers();
    }
}

#undef C
#undef D

void Game_Shutdown(void) {
    Vibe_StopAll();
    Frame_FlushN(4);
    Task_RunWrap(0);
    Gfx_FlipBuffers();
    Pool_Compact(game_main_bss_00222AF0);
    Pool_Compact(sound_bank_load_bss_00222B20);
    Sfx_CompactPool();
    Gfx_WaitDraw();
    Map_FreeAll();
    ItemObj_FreeAll();
    Player_Destroy();
    Sfx_ClearAll();
    Menu_FreeRes();
    Pool_PlanCompact(game_main_bss_00222AF0, -1);
    Pool_PlanCompact(sound_bank_load_bss_00222B20, -1);
    Sfx_PlanCompactPool();
    Pool_Compact(game_main_bss_00222AF0);
    Pool_Compact(sound_bank_load_bss_00222B20);
    Sfx_CompactPool();
    Snd_Shutdown();
    switch (game_request_sbss_00201EA8) {
    case 0:
        Save_InitOptions();
        break;
    case 2:
        Save_InitNewGame();
        break;
    }
}

void Frame_FlushN(s32 arg0) {
    s32 i;

    for (i = 0; i < arg0; i++) {
        Gfx_FlipBuffers();
        Pool_Compact(game_main_bss_00222AF0);
        Pool_Compact(sound_bank_load_bss_00222B20);
        Sfx_CompactPool();
        Gfx_WaitDraw();
        Pool_PlanCompact(game_main_bss_00222AF0, -1);
        Pool_PlanCompact(sound_bank_load_bss_00222B20, -1);
        Sfx_PlanCompactPool();
        Gfx_KickFrame();
        GsPkt_DrawFadeRect(0x80000000);
        GsPkt_ResetLayer();
    }
}

#define IDX ((&map_sbss_00201E80.a)[1])
#define ARR ((s32 **)(&map_sbss_00201E80.a + 2))

void Loading_Loop(s32 arg0) {
    Info info;
    Mtx v;
    Rec10C a;
    Rec10C b;
    Mtx m;
    s32 st;
    u64 f;
    s32 i;
    s32 **p;

    Menu_LoadTitleRes();
    Menu_Open(0x27);
    st = 1;
    do {
        Gfx_FlipBuffers();
        Pool_Compact(game_main_bss_00222AF0);
        Pool_Compact(sound_bank_load_bss_00222B20);
        Timer_Update();
        Vram_Reset();
        Input_Poll();
        Snd_Update();
        Camera_UpdateView();
        Gfx_WaitDraw();
        switch (st) {
        case 0:
            break;
        case 1:
            EnemyData_Alloc(0);
            st++;
            break;
        case 2:
            if (player_sbss_002022E4 != NULL && ((f = player_sbss_002022E4->x5A0.b) & 1) &&
                    !((f & 1) && ((f << 61) >> 63))) {
                Player_Respawn();
                if (game_main_sbss_00201EA4 == 1) {
                    Save_ApplyLoaded();
                }
                st++;
            }
            break;
        case 3:
            IDX = 0;
            Map_RequestArea(arg0, &zero_vec_003139A0, 0);
            st++;
            break;
        case 4:
            Map_StreamGetResult(&info);
            if (info.x10 == arg0 && info.x14 == 3) {
                Map_StreamStart();
                i = IDX;
                ARR[i] = info.x18;
                Map_SetupLights((void *)(*ARR[i]), i);
                Map_SetupPointLights((O *)(*ARR[IDX]), IDX);
                if (game_main_sbss_00201EA4 == 1) {
                    if (Save_GetByte2E() == 1) {
                        Player_LoadStartPos(*ARR[IDX]);
                        Player_SetStatByte(2);
                    }
                } else {
                    Player_LoadStartPos(*ARR[IDX]);
                }
                st++;
            }
            break;
        case 5:
            MapSe_Flush();
            MapSe_Request(arg0, 0);
            st++;
            break;
        case 6:
            if (MapSe_GetState()) {
                st++;
            }
            break;
        case 7:
            if (Snd_UpdateBgm()) {
                IDX = !(IDX != 0);
                Snd_LoadBankWrap(*ARR[!(IDX != 0)]);
                SndEmit_SpawnFromMap(*info.x18);
                SndEmit_SetEnabled(1);
                if (game_main_sbss_00201EA4 == 1) {
                    Snd_SetMuteFlag();
                }
                st = 0;
            }
            break;
        }
        switch (D_00222A11[0]) {
        case 0:
            a = game_main_data_001F1BF0;
            b = game_main_data_001F1C00;
            sceVu0RotMatrixX(&m, &matrix_from_data_001F2170, WRAP(game_main_sdata_00201C2C));
            sceVu0RotMatrixY(&m, &m, WRAP(game_main_sbss_00201EB4));
            sceVu0CameraMatrix(&v, game_main_data_001F1BB0, &a.v, &b.v);
            sceVu0MulMatrix(&v, &v, &m);
            break;
        case 1:
            if (Player_Exists()) {
                Camera_Update(&v);
            }
            break;
        }
        sceVu0MulMatrix(D_00222810, (s8 *)&game_main_bss_002F1900, &v);
        sceVu0MulMatrix(D_002227D0, (s8 *)&game_main_bss_002F1700, &v);
        Menu_ResetTimers();
        Pool_PlanCompact(game_main_bss_00222AF0, -1);
        Pool_PlanCompact(sound_bank_load_bss_00222B20, -1);
        Frame_RenderLoading();
        game_main_sbss_00201E94++;
    } while (st != 0);
    Menu_Open(0x12);
    Hud_ClearTimers();
}

#undef IDX
#undef ARR

/* .bss, from the top down (CodeWarrior writes it in reverse) */

void Game_StartSession(s32 arg0) {
    s32 v;

    TexAnim_Init();
    Lightning_InitAll();
    Glow_Init();
    Light_Init();
    PointLight_Init();
    ScreenFx_Init();
    ScreenFx_SetFadeTarget(3.0f, &zero_vec_003139A0);
    D_00222A30[0] = (s32)ScreenFx_GetParamsD(1);
    D_00222A34[0] = (s32)ScreenFx_GetParamsC(0);
    D_00222A38[0] = (s32)ScreenFx_GetParamsB(1);
    D_00222A3C[0] = (s32)ScreenFx_GetParamsA(0);
    ScreenFx_SetEnabledB(1);
    RenderState_Init(D_00222790);
    Font_UploadTexture();
    Vibe_StopAll();
    gs_packet_sdata_00201C5C = 0x80000000;
    Pool_Init((void *)(game_main_bss_00222AF0), (void *)((void *)sound_bank_load_bss_00222B5C[0]),
            (void *)(sound_bank_load_bss_00222B7C[0]), 0x400);
    Mdl_InitPool(D_00222A80, game_main_bss_00222AF0);
    if (game_main_sbss_00201EAC == 0) {
        Sfx_InitSystem(
                sound_bank_load_bss_00222B60[0], sound_bank_load_bss_00222B80[0], 0x52BC6CE4);
        game_main_sbss_00201EAC = 1;
    }
    Sfx_ClearAll();
    Pool_PlanCompact(game_main_bss_00222AF0, -1);
    Pool_PlanCompact(sound_bank_load_bss_00222B20, -1);
    Sfx_PlanCompactPool();
    Map_SetPools(game_main_bss_00222AF0, game_main_sdata_00201C10);
    ActorList_Init(game_main_bss_00222AF0, game_main_sdata_00201C10);
    ItemObj_SetPools(game_main_bss_00222AF0, game_main_sdata_00201C10);
    if (game_main_sbss_00201EA4 == 0) {
        Save_StartNewGame(game_main_sdata_00201C34);
    } else {
        arg0 = Save_GetByte2F();
    }
    Loading_Loop(arg0);
    v = Option_GetBgmVolume() * 2;
    if (v > 0x7F) {
        v = 0x7F;
    }
    Snd_SetAllPortVolume(v);
    v = Option_GetSeVolume() * 2;
    if (v > 0x7F) {
        v = 0x7F;
    }
    Snd_SetBgmVolume(v);
    Snd_SetOutputMode(Option_GetOutputMode());
}

#define C (map_sbss_00201E80.b[2])
#define D (map_sbss_00201E80.b[3])

static inline s32 IS_Game_MainLoop(MapObjArea **p) {
    if (p != NULL) {
        return ((*p)->x1D8b & 1) != 0;
    } else {
        return 0;
    }
}

s32 Game_MainLoop(s32 arg0) {
    s32 t;

    t = 0;
    Game_StartSession(arg0);
    while (!game_main_sbss_00201E98 != 0) {
        D_00222A2C[0] = GsPkt_GetUsedQw();
        SaveSys_Update();
        game_main_bss_00222734[0] = Timer_GetTicks() - t;
        D_00222A54[0].b = 0;
        Gfx_FlipBuffers();
        Pool_Compact(game_main_bss_00222AF0);
        Pool_Compact(sound_bank_load_bss_00222B20);
        Sfx_CompactPool();
        game_main_bss_00222730[0] = Timer_GetTicks() - t;
        Timer_Update();
        t = Timer_GetTicks();
        Vram_Reset();
        Input_Poll();
        Camera_UpdateView();
        Gfx_WaitDraw();
        Frame_UpdateGame(0.033333335f);
        Player_UpdateFrame();
        if (IS_Game_MainLoop(C)) {
            Map_UpdateFog(*C);
        }
        if (IS_Game_MainLoop(D)) {
            Map_UpdateFog(*D);
        }
        Pool_PlanCompact(game_main_bss_00222AF0, -1);
        Pool_PlanCompact(sound_bank_load_bss_00222B20, -1);
        Sfx_PlanCompactPool();
        Frame_RenderGame();
        if ((*(u32 *)&game_main_sbss_00201E94) % 15 == 0 && sceCdSync(1) == 0) {
            PlayTime_Tick();
        }
        (*(u32 *)&game_main_sbss_00201E94)++;
    }
    Game_Shutdown();
    return 0;
}

#undef C
#undef D

void Frame_Flush(void) {
    s32 var_16;

    Gfx_FlipBuffers();
    Pool_Compact(game_main_bss_00222AF0);
    Pool_Compact(sound_bank_load_bss_00222B20);
    Gfx_WaitDraw();
    var_16 = 0;
    do {
        Gfx_KickFrame();
        GsPkt_DrawFadeRect(0x80000000);
        GsPkt_ResetLayer();
        Gfx_FlipBuffers();
        Gfx_WaitDraw();
        var_16 += 1;
    } while (var_16 < 4);
    Menu_FreeSystemRes();
    Pool_PlanCompact(sound_bank_load_bss_00222B20, -1U);
    Pool_Compact(sound_bank_load_bss_00222B20);
}

void Frame_RenderLoading(void) {
    Buf b;
    s32 z;
    f32 d;

    Gfx_KickFrame();
    Tex_BeginFrame();
    GsPkt_SetLayerRange(0, 0);
    GsPkt_SetBaseTex((u8 *)&game_main_bss_002F1800);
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
    GsPkt_SetBaseTex((u8 *)&game_main_bss_002F1840);
    GsPkt_BeginFrame();
    memset(&b, 0, 0x50);
    z = 0;
    b.f4C.b0 = z;
    b.f4C.b1 = z;
    b.f4C.b2 = z;
    GsPkt_BeginAD();
    GsPkt_SetReg(0x47, 0x30000);
    GsPkt_Flush();
    b.x0 = 0x6C00;
    b.x8 = 0;
    b.x18 = 0;
    d = 224.0f - game_main_sbss_00201E90;
    b.x4 = (s32)(2048.0f - d) << 4;
    b.x10 = 0x9400;
    b.x44 = 0x80000000;
    b.x14 = (s32)(2048.0f + d) << 4;
    Draw_Sprite(&b);
    GsPkt_EndLayer();
    GsPkt_SetLayer(5, -2);
    GsPkt_BeginAD();
    GsPkt_SetReg(0x40, 0x27F0000 | (s64)0x1BF0000 << 32);
    GsPkt_SetReg(0x41, 0x27F0000 | (s64)0x1BF0000 << 32);
    GsPkt_SetReg(0x49, 0);
    GsPkt_Flush();
    Menu_DrawWrap();
    Menu_DrawBackground(0);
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

s32 Game_RunSubLoop(s32 arg0) {
    Mtx v;
    Rec10C a;
    Rec10C b;
    Mtx m;
    s32 t;

    Font_UploadTexture();
    Pool_Init((void *)(game_main_bss_00222AF0), (void *)((void *)sound_bank_load_bss_00222B5C[0]),
            (void *)(sound_bank_load_bss_00222B7C[0]), 0x200);
    Pool_PlanCompact(game_main_bss_00222AF0, -1);
    Pool_PlanCompact(sound_bank_load_bss_00222B20, -1);
    Menu_LoadSystemRes();
    Menu_Open(arg0);
    t = Option_GetBgmVolume() * 2;
    t = (t > 0x7F) ? 0x7F : t;
    Snd_SetAllPortVolume(t);
    t = Option_GetSeVolume() * 2;
    t = (t > 0x7F) ? 0x7F : t;
    Snd_SetBgmVolume(t);
    Snd_SetOutputMode(Option_GetOutputMode());
    while (!game_main_sbss_00201E98 != 0) {
        SaveSys_Update();
        D_00222A54[0].b = 0;
        Gfx_FlipBuffers();
        Pool_Compact(game_main_bss_00222AF0);
        Pool_Compact(sound_bank_load_bss_00222B20);
        Timer_Update();
        Vram_Reset();
        Input_Poll();
        Snd_Update();
        Camera_UpdateView();
        Gfx_WaitDraw();
        switch (D_00222A11[0]) {
        case 0:
            a = game_main_data_001F1BF0;
            b = game_main_data_001F1C00;
            sceVu0RotMatrixX(&m, &matrix_from_data_001F2170, WRAP(game_main_sdata_00201C2C));
            sceVu0RotMatrixY(&m, &m, WRAP(game_main_sbss_00201EB4));
            sceVu0CameraMatrix(&v, game_main_data_001F1BB0, &a.v, &b.v);
            sceVu0MulMatrix(&v, &v, &m);
            break;
        case 1:
            if (Player_Exists()) {
                Camera_Update(&v);
            }
            break;
        }
        sceVu0MulMatrix(D_00222810, (s8 *)&game_main_bss_002F1900, &v);
        sceVu0MulMatrix(D_002227D0, (s8 *)&game_main_bss_002F1700, &v);
        Menu_ResetTimers();
        Pool_PlanCompact(game_main_bss_00222AF0, -1);
        Pool_PlanCompact(sound_bank_load_bss_00222B20, -1);
        D_00222A10.raw[0] = Option_GetByte2();
        Frame_RenderLoading();
        game_main_sbss_00201E94++;
    }
    Frame_Flush();
    return 0;
}

void Game_Boot(void) {
    Sys_InitHardware((s32) "\\TARGET\\STAZ.STZ", 0x100, 0);
    Gfx_InitDisplay();
    Snd_InitWrap();
    Input_Init();
    Vibe_Clear();
    Timer_Init();
    Dma_ClearBuffer();
    Mem_Init();
    Game_InitSaveIcon();
    memset(&D_00222A10.g, 0, 0x48);
    D_00222A10.g.x0 = 0;
    D_00222A10.g.x30 = 75.0f;
    D_00222A10.g.x1 = 1;
    D_00222A10.g.x2 = 1;
    D_00222A10.g.x4 = -1;
    D_00222A10.g.x38 = 0.3f;
    D_00222A10.g.x6 = -1;
    D_00222A10.g.x8 = -1;
    D_00222A10.g.xA = -1;
    D_00222A10.g.f40.f.b6 = 0;
    D_00222A10.g.f41.f.b7 = 0;
    D_00222A10.g.f41.f.b2 = 0;
    D_00222A10.g.f42.f.b3 = 0;
    D_00222A10.g.f40.f.b3 = 0;
    D_00222A10.g.f42.f.b1 = 0;
    D_00222A10.g.f43.f.b2 = 1;
    D_00222A10.g.f43.f.b3 = 1;
    D_00222A10.g.f43.f.b4 = 1;
    D_00222A10.g.f44.f.b0 = 0;
    D_00222A10.g.f44.f.b1 = 0;
    D_00222A10.g.f44.f.b2 = 0;
    D_00222A10.g.f44.f.b6 = 1;
    Gfx_UploadVu1Program(sound_bank_load_bss_00222B58[0], sound_bank_load_bss_00222B78[0]);
    Task_InitAll();
    Map_StreamInit();
    EnemyMgr_Init();
    ItemObj_Init();
    ImageLoader_Init();
    MapSe_Init();
    Vram_Init(0x3040, 0xFC0);
    Font_Load(game_main_bss_00222700);
}

void main(void) {
    game_main_sbss_00201E94 = 0;
    Game_Boot();
    Save_InitOptions();
    Pool_Init((void *)(sound_bank_load_bss_00222B20), (void *)(((*sound_bank_load_bss_00222B68))),
            (void *)((*D_00222B88)), 0x100);
    Pool_PlanCompact(sound_bank_load_bss_00222B20, -1U);
    Menu_LoadGameRes((s32)sound_bank_load_bss_00222B20);
    Pool_Compact(sound_bank_load_bss_00222B20);
    Pool_Init((void *)(game_main_bss_00222AF0),
            (void *)(((*((void **)sound_bank_load_bss_00222B5C)))),
            (void *)((*sound_bank_load_bss_00222B7C)), 0x200);
    Pool_PlanCompact(game_main_bss_00222AF0, -1U);
    Snd_LoadSystemBank((s32)game_main_bss_00222AF0);
    Pool_Compact(game_main_bss_00222AF0);
loop_1:
    if (game_request_sbss_00201E9C == 0) {
        Game_RunSubLoop(game_request_sdata_00201C28);
    }
    game_main_sbss_00201E98 = 0;
    game_request_sbss_00201E9C = 0;
    Game_MainLoop(game_main_sdata_00201C30);
    game_main_sbss_00201E98 = 0;
    goto loop_1;
}

/* .data */
s8 game_main_data_001F1BB0[0x10] = { 0, 0, 0, 0, 0, 0, -0x38, -0x3e, 0, -0x40, -0x58, -0x3c, 0, 0,
    -0x80, 0x3f };

f32 game_main_data_001F1BC0[4] = { 15000.0f, 32000.0f, 0.4999995f, 0.0f };
Rec10C game_main_data_001F1BD0 = { .v = { 0.0f, 0.0f, 1.0f, 1.0f } };
Rec10C game_main_data_001F1BE0 = { .v = { 0.0f, 1.0f, 0.0f, 1.0f } };
Rec10C game_main_data_001F1BF0 = { .v = { 0.0f, 0.0f, 1.0f, 1.0f } };
Rec10C game_main_data_001F1C00 = { .v = { 0.0f, 1.0f, 0.0f, 1.0f } };

extern u8 D_00222A53[];

s32 Game_GetBusy(void) {
    return game_request_sbss_00201EA0;
}

s32 Game_SetBusy(s32 arg0) {
    s32 temp_2;

    temp_2 = game_request_sbss_00201EA0;
    game_request_sbss_00201EA0 = arg0;
    return temp_2;
}

void Game_RequestTitle(void) {
    game_main_sbss_00201EA4 = 0;
    game_request_sdata_00201C28 = 0x29;
    game_request_sbss_00201E9C = 0;
    game_request_sbss_00201EA8 = 2;
    game_main_sbss_00201E98 = 1;
    Vibe_StopAll();
}

/* Start a fade: mode 3 when `out`, else 6, and reset the fade flags.
 * cf. KFIV's Game_StartFadeOut (kfiv-decomp src/game/core/game.c). */

void Game_RequestExit(int out) {
    if (out) {
        game_request_sdata_00201C28 = 3;
    } else {
        game_request_sdata_00201C28 = 6;
    }
    game_main_sbss_00201EA4 = 0;
    game_request_sbss_00201EA8 = 0;
    game_main_sbss_00201E98 = 1;
    game_request_sbss_00201E9C = 0;
}

/* Enter mode 0x12 with every fade flag set. cf. Game_RequestExit. */

void Game_RequestMode12A(void) {
    game_request_sdata_00201C28 = 0x12;
    game_main_sbss_00201EA4 = 1;
    game_request_sbss_00201EA8 = 1;
    game_main_sbss_00201E98 = 1;
    game_request_sbss_00201E9C = 1;
}

/* Enter mode 0x12 with only the third fade flag set. cf. Game_RequestExit. */

void Game_RequestMode12B(void) {
    game_request_sdata_00201C28 = 0x12;
    game_main_sbss_00201EA4 = 0;
    game_request_sbss_00201EA8 = 0;
    game_main_sbss_00201E98 = 1;
    game_request_sbss_00201E9C = 0;
}

s32 Game_IsNotFlag19A790(void) {
    return !Hud_IsHidden();
}

s32 Game_TryRequestEvent(s32 arg0) {
    if ((((u64)((s64)(*D_00222A53) << 0x3B) >> 0x3F) != 0) &&
            (((s64)(Player_GetHpS16() << 0x30) >> 0x30) <= 0) && (arg0 != 0x28)) {
        return 0;
    }
    if (game_request_sbss_00201EA0 != 0) {
        return 0;
    }
    Menu_SetSubMode(arg0 & 0xFF);
    return 1;
}

s32 game_main_sdata_00201C00 = 0x1900000;
s32 game_main_sdata_00201C10 __attribute__((aligned(16))) = (s32)D_00222A80;
f32 game_main_sdata_00201C14 = 450.0f;
f32 game_main_sdata_00201C18 = 1.0f;
f32 game_main_sdata_00201C1C = 655500.0f;
u32 game_main_sdata_00201C20 = 1;
u32 game_main_sdata_00201C24 = 0xffff0;
s32 game_request_sdata_00201C28 = 1;
f32 game_main_sdata_00201C2C = 1.5707964f;
s32 game_main_sdata_00201C30 = 0xa;
s32 game_main_sdata_00201C34 = 0x270f;
