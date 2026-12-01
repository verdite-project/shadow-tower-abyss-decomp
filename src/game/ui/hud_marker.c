#include "m2c.h"
#include "actor.h"
#include "game/ui.h"
#include "sdk/libvu0.h"
#include "sdk/math.h"
#include "game/core.h"
#include "sdk/stdlib.h"

extern u8 hud_marker_bss_004B4BE0[0x60];

s32 Rand_Next(void);

void Hud_ResetMarkers(void) {
    s32 i;
    HudMarkerSlot *e = ((HudMarkerSlot *)hud_marker_bss_004B4BE0);

    for (i = 0; i < 2; i++, e++) {
        if (e->x4 > 0) {
            e->x4--;
        } else if (e->x0 > 0) {
            if (e->x0 < e->x8) {
                e->x10 += (f32)e->x0 / (f32)e->x8;
            }
            e->x0--;
        }
    }
}

void Hud_RandomizeMarker(u8 *col) {
    s32 i;
    HudMarkerSlot *p;

    for (i = 0, p = ((HudMarkerSlot *)hud_marker_bss_004B4BE0); i < 2; i++, p++) {
        p->x0 = 60;
        p->x4 = i * 2;
        p->x8 = 55 - (1 - i) * 2;
        p->xC = rand() % 100 - 50;
        p->x10 = rand() % 60 - 30;
        p->x14 = p->x18 = 1.5f + (u16)Rand_Next() * 1.5259022e-05f;
        p->x1C = rand() % 2 ? 1 : -1;
        p->x20 = rand() % 2 ? 1 : -1;
        p->x24 = i;
        p->x28[0] = col[0];
        p->x28[1] = col[1];
        p->x28[2] = col[2];
        p->x28[3] = col[3];
    }
}

s32 D_001F38C0[0xc] = { -0x7fffdfc0, -0x7fffcdce, -0x7fffbfce, -0x7fffd800, -0x7fcdf000,
    -0x7fd5fff0, -0x80000000, -0x7fbfbfc0, -0x80000000 };

void Hud_AddMarker(f32 *a0, s32 a1) {
    ActorCtl *p;
    f32 y;
    f32 t;
    Vec v;

    p = Player_GetCtl();
    if (p == 0) {
        return;
    }
    if (p->unk_3A1.f.b7) {
        return;
    }
    if (!Game_GetFlag54b6()) {
        return;
    }
    if (a1 < 0 || a1 == 6 || a1 == 8) {
        return;
    }
    sceVu0SubVector(&v, a0, ((s8 *)p->body));
    if (!(sqrtf(sceVu0InnerProduct(&v, &v)) <= 400.0f)) {
        return;
    }
    sceVu0SubVector(&v, a0, ((s8 *)p->body));
    t = atan2f(-v.x, -v.z) - WRAP(*(f32 *)(((s8 *)p->body) + 0x24));
    if (fabsf(WRAP(t)) <= 0.69813174f) {
        y = v.y;
        v.y = 0.0f;
        t = atan2f(-y, sqrtf(sceVu0InnerProduct(&v, &v))) - *(f32 *)(((s8 *)p->body) + 0x20);
        if (fabsf(WRAP(t)) <= 0.69813174f) {
            Hud_RandomizeMarker(&D_001F38C0[a1]);
        }
    }
}

/* .bss */
u8 hud_marker_bss_004B4BE0[0x60];
