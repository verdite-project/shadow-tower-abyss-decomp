#include "game/player.h"
#include "game/ui.h"
#include "game/gfx.h"
#include "game/data.h"
#include "sdk/math.h"

typedef struct {
    u8 c[2];
} B2;

extern B2 hud_warning_sdata_00201E28;
extern Flags8 D_00222A54[];

static inline ActorCtl *getp(void) {
    if (player_sbss_002022E4 == 0) {
        return 0;
    }
    if (player_sbss_002022E4->body == 0) {
        return 0;
    }
    return &player_sbss_002022E4->body->ctl;
}

void Hud_DrawWarning(u32 a0, s32 a1, s32 a2) {
    u8 lo;
    s32 amp;
    ActorCtl *p;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    u8 hi;
    s32 per;

    if (player_sbss_002022E4 == 0) {
        p = 0;
    } else if (player_sbss_002022E4->body == 0) {
        p = 0;
    } else {
        p = &player_sbss_002022E4->body->ctl;
    }
    if (p == 0) {
        return;
    }
    if (a1 <= 0 || a1 > 2) {
        return;
    }
    switch (a0) {
    case 1:
        per = (u8)((a1 == 1) ? 60 : 20);
        lo = 0x40;
        hi = 0x80;
        r = 100;
        g = 100;
        b = 100;
        a = 0x30;
        break;
    case 0:
        per = (u8)((a1 == 1) ? 60 : 20);
        lo = 0;
        hi = 0x80;
        r = 0x32;
        g = 0x20;
        b = 0x50;
        a = 0x30;
        break;
    case 4:
        per = (u8)((a1 == 1) ? 60 : 20);
        lo = 0x40;
        hi = 0x80;
        r = 0;
        g = 0x10;
        b = 0x40;
        a = 0x30;
        break;
    case 5:
        per = (u8)((a1 == 1) ? 60 : 20);
        lo = 0;
        hi = 0x80;
        r = 0x30;
        g = 0x30;
        b = 0x12;
        a = 0x30;
        break;
    case 3:
    case 7:
        per = (u8)((a1 == 1) ? 60 : 20);
        lo = 0x40;
        hi = 0x80;
        r = 0x48;
        g = 0x2A;
        b = 0x20;
        a = 0x2B;
        break;
    default:
        return;
    }
    amp = (u8)((hi - lo) / 2);
    amp = (u8)((f32)(lo + (u8)amp) + u2f(amp) * sinf(TWO_PI * (f32)(a2 % (u8)per) / u2f(per)));
    GsPkt_BeginAD();
    GsPkt_SetReg(0x42, 0x44);
    GsPkt_Flush();
    Hud_DrawQuad(-320, -224.0f + hud_warning_sbss_002022E0, 320, 224.0f - hud_warning_sbss_002022E0,
            a << 24 | b << 16 | g << 8 | r, 1, 0);
    Hud_DrawQuad(-320, -224.0f + hud_warning_sbss_002022E0, 320, 224.0f - hud_warning_sbss_002022E0,
            (u8)amp << 24 | b << 16 | g << 8 | r, 1, p->unk_3B4);
}

void Hud_DrawOverlay(void) {
    ActorCtl *p;
    ActorCtl *q;
    u32 c;
    u8 n;
    u8 k;
    s32 i;
    B2 t;

    p = Player_GetCtl();
    if (p == 0) {
        return;
    }
    GsPkt_BeginAD();
    GsPkt_SetReg(0x40, gs_packet_bss_002F1420[0]);
    GsPkt_SetReg(0x41, gs_packet_bss_002F1420[0]);
    GsPkt_Flush();
    hud_warning_sbss_002022E0 = (Option_GetByte2() == 2) ? 0x2C : 0;
    Hud_DrawCompass();
    if (p->i5 == 1) {
        q = Player_GetCtl();
        if (q != 0 && (q->unk_3D5 == 3 || q->unk_3D5 == 4) && D_00222A54[0].f.b2) {
            GsPkt_BeginAD();
            GsPkt_SetReg(0x42, 0x48);
            GsPkt_Flush();
            Hud_DrawQuad(-8, -8, 8, 8, -0x8000, 1, q->unk_450);
        }
    } else if (p->i5 == 2) {
        q = Player_GetCtl();
        if (q != 0) {
            c = (u32)(128.0f * (-1.0f * (q->unk_3D0 / -0.17453293f))) << 24;
            GsPkt_BeginAD();
            GsPkt_SetReg(0x42, 0x44);
            GsPkt_Flush();
            Hud_DrawQuad(-0x140, -0xE0, 0x140, 0xE0, c, 1, q->unk_3B0);
        }
    }
    i = p->unk_3BE;
    if (i != 0) {
        n = i;
        if (n > 12) {
            k = (f32)(func_00120570(n - 15) * 96) / 3.0f;
        } else {
            k = (f32)(n * 96) / 12.0f;
        }
        GsPkt_BeginAD();
        GsPkt_SetReg(0x42, 0x48);
        GsPkt_Flush();
        Hud_DrawQuad(-0x140, -224.0f + (f32)hud_warning_sbss_002022E0, 0x140,
                224.0f - (f32)hud_warning_sbss_002022E0, (k << 24) | 0x80, 1, 0);
    }
    i = PlayerData_GetStatusLevel(2);
    if (i != 0) {
        t = hud_warning_sdata_00201E28;
        c = t.c[i - 1] << 24;
        GsPkt_BeginAD();
        GsPkt_SetReg(0x42, 0x44);
        GsPkt_Flush();
        Hud_DrawQuad(-0x140, -224.0f + (f32)hud_warning_sbss_002022E0, 0x140,
                224.0f - (f32)hud_warning_sbss_002022E0, c, 1, 0);
    }
    Hud_DrawWarning(p->worst_status, p->worst_status_level, p->unk_422);
}
