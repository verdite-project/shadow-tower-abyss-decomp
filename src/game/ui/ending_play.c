#include "common.h"
#include "m2c.h"
#include "game/data.h"
#include "game/gfx.h"
#include "game/sound.h"
#include "game/ee.h"
#include "sdk/eekernel.h"
#include "sdk/libgraph.h"
#include "game/ui.h"
#include "game/core.h"

typedef struct {
    char pad[0x14];
    unsigned char : 3;
    unsigned char f : 1;
} BF_14_3_1;

typedef struct {
    u64 pmode;
    u64 smode2;
    u64 dispfb;
    u64 display;
    u64 bgcolor;
} DispEnv;

typedef struct {
    u64 r[16];
} DrawEnv1;

typedef struct {
    u64 testa;
    u64 testaaddr;
    u64 prim;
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

void Ending_StaffRoll(void);
void Arc_LoadFile(s32, s8 *, s8 ***, u32 *);
void *Pool_Alloc(void *, s32);
void sceGsSetDefDBuff(DBuff *, s32, s32, s32, s32, s32, s32);
s32 Strm_PlayFile(const s8 *, s32, s32);
void sceGsSwapDBuff(DBuff *, s32);
void sceGsSetHalfOffset(DrawEnv1 *, s32, s32, s16);
void Pool_Free(void *, void *);

void Ending_PlayMovie(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0) == 0) {
        GsPkt_EndLayer();
        Movie_Play((s32) "cdrom0:\\TARGET\\ENDING.PSS;1");
        GsPkt_SetLayer(5, 0);
        GsPkt_EndLayer();
        Ending_StaffRoll();
        GsPkt_SetLayer(5, 0);
        ((BF_14_3_1 *)arg0)->f = 1;
    }
}

void Ending_OpenLoadMenu(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0) == 0x16) {
        M2C_FIELD(arg0, s8 *, 8) = 0xA;
        MenuStack_Push(5);
        LoadMenu_SetFromTitle(1);
        M2C_FIELD(arg0, s32 *, 4) = 0;
        M2C_FIELD(arg0, s32 *, 0) = 0x1A;
    }
}

void Ending_StaffRoll(void) {
    DBuff db;
    s32 x;
    s32 fr;
    s32 i;

    GsPkt_EndLayer();
    GsPkt_ResetLayer();
    Gfx_FlipBuffers();
    Gfx_WaitDraw();
    Gfx_KickFrame();
    GsPkt_DrawClearRect();
    GsPkt_ResetLayer();
    Gfx_FlipBuffers();
    Gfx_WaitDraw();
    sceGsSyncV(0);
    sceGsResetGraph(0, 1, 2, 1);
    x = 0;
    Arc_LoadFile(0xC6EE908E, game_main_bss_00222AF0, &ending_play_sbss_00202150, &x);
    ending_play_sbss_00202148 = *ending_play_sbss_00202150;
    ending_play_sbss_0020214C = (s32 *)Pool_Alloc(
            (void *)(game_main_bss_00222AF0), Credits_InitText(ending_play_sbss_00202148));
    ending_play_sbss_00202144 = *ending_play_sbss_0020214C;
    Credits_Load(ending_play_sbss_00202148, ending_play_sbss_00202144);
    Credits_SetSpeed(2);
    sceGsSetDefDBuff(&db, 0, 0x280, 0xE0, 3, 0x3A, 1);
    db.clear1.rgbaq = db.clear0.rgbaq = ((u64)0x80 << 24) | ((u64)0x3F800000 << 32);
    FlushCache(0);
    Strm_PlayFile("\\TARGET\\STA_SR.ADX", 0, 0);
    fr = sceGsSyncV(0);
loop:
    FlushCache(0);
    sceGsSwapDBuff(&db, fr);
    sceGsSyncPath(0, 0);
    if (Credits_Step() == 0) {
        goto flip;
    }
    i = 0;
    Strm_SetFadeStep(-0x100);
    for (; i < 0x80; i++) {
        sceGsSetHalfOffset(fr ? &db.draw0 : &db.draw1, 0x800, 0x800, fr);
        fr = !(fr != 0);
        Strm_Update();
        sceGsSyncV(0);
        FlushCache(0);
        sceGsSwapDBuff(&db, fr);
        sceGsSyncPath(0, 0);
    }
    goto done;
flip:
    sceGsSetHalfOffset(fr ? &db.draw0 : &db.draw1, 0x800, 0x800, fr);
    fr = !(fr != 0);
    Strm_Update();
    sceGsSyncV(0);
    goto loop;
done:
    Strm_Stop();
    Pool_Free((void *)(game_main_bss_00222AF0), (void *)(ending_play_sbss_0020214C));
    Pool_Free((void *)(game_main_bss_00222AF0), (void *)(ending_play_sbss_00202150));
    Gfx_Nop();
    Gfx_KickFrame();
    GsPkt_SetLayer(5, -2);
    GsPkt_BeginAD();
    GsPkt_SetReg(0x40, 0x27F0000 | ((u64)0x1BF0000 << 32));
    GsPkt_SetReg(0x41, 0x27F0000 | ((u64)0x1BF0000 << 32));
    GsPkt_SetReg(0x49, 0);
    GsPkt_Flush();
}

/* .rodata */
