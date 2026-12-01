#include "game/data.h"
#include "game/ui.h"
#include "game/core.h"
#include "game/sound.h"

typedef UiArg Arg;

s32 UiAnim_SetTarget(s32, s32, f32);

extern f32 D_004A32CC[];

/* .bss, from the top down (CodeWarrior writes it in reverse) */
/* .bss */
/* .rodata */

f32 D_004A32B0[0xc];
s32 pause_menu_entry_sbss_00202208;
s32 pause_menu_entry_sbss_00202204;

void PauseMenu_Open(Word1 *arg0) {
    Qword2 q;
    Arg a;

    switch (arg0->x0) {
    case 0x19:
        pause_menu_entry_bss_004A32C8[0] = 0;
        pause_menu_entry_sbss_00202208 = 0;
        q = pause_menu_open_data_001F31C0;
        a.p = (s32)pause_menu_open_data_001F3160;
        a.n = 5;
        a.fn = PauseMenu_GetEntry;
        a.f = -3.0f;
        a.a = 0;
        a.b = 0;
        a.cb = 0;
        UiAnim_SetColor(0, &q, &a);
        UiAnim_SetVisible(0, 1, 1);
        UiAnim_SetTarget(0, 1, pause_menu_entry_bss_004A32C8[0]);
        break;
    case 0x16:
        if (!(D_004A32CC[0] <= 0.0f)) {
            D_004A32CC[0] -= 1.0f;
        } else {
            PauseMenu_Update(arg0);
        }
        break;
    }
}

typedef struct {
    s32 state;
    s32 buttons;
    u8 next;
    u8 pad[5];
    u8 pad_e;
} Menu;

typedef struct {
    s32 x0;
    u32 x4;
    u8 b8;
    char p9[5];
    u8 bE;
} Obj;

void Snd_PlaySe(s32, u8);
void Text_Draw(const void *p, s32 n, Color c, f32 x, f32 y, f32 s);

void PauseMenu_Update(Word1 *m_in) {
    Menu *m = (Menu *)m_in;
    UiAnim *info;
    s32 i;
    s32 n;
    s32 sel = pause_menu_entry_bss_004A32C8[0];

    if (m->buttons & 0x2000) {
        Snd_PlaySe(0x69, m->pad_e);
        switch (pause_menu_entry_bss_004A32C8[0]) {
        case 0:
            m->next = 0x15;
            break;
        case 1:
            m->next = 0x16;
            break;
        case 2:
            m->next = 0x18;
            break;
        case 3:
            m->next = 9;
            MenuStack_Push(0x14);
            Loading_SetVisible(0);
            break;
        case 4:
            m->next = 0xD;
            MenuStack_Push(0x14);
            Loading_SetVisible(0);
            break;
        }
        D_004A32CC[0] = 0.0f;
        if (pause_menu_entry_sbss_00202208 == 0) {
            UiAnim_Get(0, &info);
            n = info->x10;
            for (i = 0; i < n; i++) {
                D_004A32B0[i] = info->x28 - (f32)i;
            }
        }
        pause_menu_entry_sbss_00202208 = 1;
        m->buttons = 0;
        m->state = 0x1A;
        UiAnim_SetVisible(0, 0, 0);
        pause_menu_entry_sbss_00202204 = 0;
        return;
    }
    if (m->buttons & 0x4000) {
        m->next = 0x12;
        m->buttons = 0;
        m->state = 0x1A;
        UiAnim_SetVisible(0, 0, 0);
        pause_menu_entry_sbss_00202204 = 0;
        pause_menu_entry_sbss_00202208 = 3;
        Snd_PlaySe(0x65, m->pad_e);
        SndEmit_SetEnabled(1);
        SndCh_ResumePaused();
        return;
    }
    if (m->buttons & 0x10) {
        sel = pause_menu_entry_bss_004A32C8[0] - 1;
    } else if (m->buttons & 0x40) {
        sel = pause_menu_entry_bss_004A32C8[0] + 1;
    }
    if (UiAnim_SetTarget(0, 0, pause_menu_entry_bss_004A32C8[0]) != 0) {
        if (pause_menu_entry_bss_004A32C8[0] != sel) {
            Snd_PlaySe(0x66, m->pad_e);
        }
        pause_menu_entry_sbss_00202208 = 0;
        pause_menu_entry_bss_004A32C8[0] = (sel + 5) % 5;
    }
}

s32 D_001F3140[0x8] = { (s32) "ITEM", (s32) "EQUIPMENT", (s32) "DATABOOK", (s32) "LOAD GAME",
    (s32) "OPTION" };

s32 PauseMenu_GetEntry(s32 i) {
    if (i < 0 || i > 5) {
        return 0;
    }
    return D_001F3140[i];
}

void Pause_DrawText(void) {
    Color c;

    *(u32 *)&c = 0x80808080;
    Text_Draw("\202o\202`\202t\202r\202d", 1, c, 320.0f, 200.0f, 1.0f); /* ＰＡＵＳＥ */
}

void Pause_HandleEvent(Obj *o) {
    if (o->x0 == 25) {
        PlayTime_Pause();
    }
    if (o->x0 == 22 && ((o->x4 & 1) || (o->x4 & 0x4000))) {
        Snd_PlaySe(0x65, o->bE);
        o->b8 = 18;
        o->x4 = 0;
        o->x0 = 31;
        PlayTime_Resume();
    }
}

s32 pause_menu_open_data_001F3160[0x8] = { 0, 1, 2, 3, 4, 0, 0, 0 };

s32 pause_menu_open_data_001F3180[0x10] = { -0x3fc00000, 0xfa6, -0x40000000, 0xfa5, -0x40800000,
    0xfa4, 0, 0xfa3, 0x3f800000, 0xfa2, 0x40000000, 0xfa1, 0x40400000, 0xfa0, 0, 0 };
