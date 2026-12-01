#include "game/player.h"
#include "game/ui.h"
#include "game/math.h"
#include "game/data.h"

void Status_DrawStats(f32 f, void *unused);
void *Msg_GetText(int);
void Text_Draw(s8 *, s32, Word1b, f32, f32, f32);
void *PlayerData_Get(void);
void Player_CalcStats(Half8 *, Half8 *, s32 *, s32 *, s32 *, s32, s32, s32);
void Menu_DrawStatRing(f32, Half8 *, Half8 *, Half8 *, Half8 *);
void Menu_DrawRingD(f32, Half8 *);
void Menu_DrawRingE(f32, s8 *);
void Menu_DrawFrame(f32, s32, s32, s32);

void Status_Draw(Byte9 *e) {
    Word1b c;

    Menu_SetFlags(0xC);
    if (!(status_sdata_00201D78 <= -2.49f)) {
        Status_DrawStats(status_sdata_00201D78, e);
    }
    if (e->x8 == 0x14) {
        status_sdata_00201D78 = Approachf(status_sdata_00201D78, -0.02f, 3.5f);
        c.w = 0x80FFFFFF;
        if (pause_menu_entry_bss_004A32C8[0] >= 0) {
            Text_Draw((s8 *)Msg_GetText(pause_menu_entry_bss_004A32C8[0] + 0xA), 2, c, 622.0f,
                    17.0f, 1.0f);
        }
    } else {
        status_sdata_00201D78 = Approachf(status_sdata_00201D78, -2.99f, 3.5f);
    }
}

void Status_DrawStats(f32 f, void *unused) {
    s32 r8C;
    s32 r88;
    s32 r84;
    Half8 t70;
    Half8 a60;
    Half8 a50;
    Half8 a40;
    Half8 a30;
    s8 *s;
    s32 i;

    (Half8 *)PlayerData_Get();
    s = (s8 *)Player_GetBodyState();
    t70 = *(Half8 *)PlayerData_Get();
    if (Player_Exists()) {
        a40 = *(Half8 *)(s + 0x460);
        *(Float4 *)&a30 = *(Float4 *)(s + 0x470);
        Player_CalcStats(&a60, &a50, &r8C, &r88, &r84, -1, 0, 0);
    } else {
        return;
    }
    for (i = 0; i < 8; i++) {
        a40.v[7 - i] -= a60.v[7 - i];
        a30.v[7 - i] -= a50.v[7 - i];
    }
    Menu_DrawStatRing(f, &a60, &a50, &a40, &a30);
    Menu_SetOffset(0, 0);
    Menu_DrawRingD(f, &t70);
    Menu_DrawRingE(f, s);
    UiAnim_UpdateAll();
    Menu_DrawFrame(f, 1, 5, pause_menu_entry_bss_004A32C8[0]);
}

f32 status_sdata_00201D78 = -2.99f;
