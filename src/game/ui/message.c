#include "common.h"
#include "m2c.h"
#include "game/ui.h"
#include "game/player.h"
#include "game/data.h"
#include "sdk/string.h"

extern f32 message_bss_004A0F58[];
extern Rec1c message_bss_004A0F5C[];
extern TextParam message_bss_004A0F60;
extern s32 message_bss_004A0F54[];
extern u8 message_bss_004A0B50[0x410];

s32 Msg_Show(s32 arg0, s32 arg1);

void Msg_ShowWrap(s32 arg0, s32 arg1) {
    Msg_Show(arg0, arg1);
}

void Msg_Draw(void) {
    UiColor c3;
    UiColor c2;
    UiColor c5;

    switch (message_bss_004A0F54[0]) {
    case 3:
        if (message_bss_004A0F58[0] > 0.0f) {
            c3.w = 0x80808080;
            if (message_bss_004A0F58[0] < 8.0f) {
                c3.c.a = (s32)(16.0f * message_bss_004A0F58[0]);
            }
            Text_Render(&message_bss_004A0F60, c3);
            message_bss_004A0F60.fade_time += 1.0f;
        }
        if (message_bss_004A0F58[0] < 0.0f) {
            message_bss_004A0F54[0] = 0;
        }
        message_bss_004A0F58[0] -= 1.0f;
        break;
    case 2:
        c2.w = 0x80808080;
        message_bss_004A0F5C[0].b0 = Text_Render(&message_bss_004A0F60, c2);
        message_bss_004A0F58[0] -= 1.0f;
        message_bss_004A0F60.fade_time += 1.0f;
        break;
    case 5:
        c5.w = 0x80808080;
        message_bss_004A0F5C[0].b0 = Text_Render(&message_bss_004A0F60, c5);
        message_bss_004A0F58[0] -= 1.0f;
        message_bss_004A0F60.fade_time += 1.0f;
        break;
    }
    Menu_DrawBackground(1);
}

void Msg_SetParam(s32 *arg0_in) {
    s32 arg0 = (s32)arg0_in;

    message_sbss_00202118 = arg0;
}

s32 Msg_Show(s32 arg0, s32 arg1) {
    switch (message_bss_004A0F54[0]) {
    case 0:
        strcpy(message_bss_004A0B50, (void *)arg0);
        TextParam_Init(&message_bss_004A0F60, message_bss_004A0B50, strlen(message_bss_004A0B50));
        message_bss_004A0F60.width_scale = 1.0f;
        message_bss_004A0F60.x = 320.0f;
        message_bss_004A0F60.y = 320.0f;
        message_bss_004A0F60.scale = 1.3f;
        message_bss_004A0F60.spacing = 2;
        message_bss_004A0F60.align = 1;
        if (arg1 > 0) {
            message_bss_004A0F54[0] = 3;
            message_bss_004A0F58[0] = (f32)arg1;
        } else if (arg1 == -1) {
            message_bss_004A0F54[0] = 5;
            message_bss_004A0F58[0] = 60.0f;
        } else {
            message_bss_004A0F54[0] = 2;
            message_bss_004A0F58[0] = 60.0f;
        }
        return 0;
    case 3:
        if (message_bss_004A0F58[0] < 0.0f) {
            message_bss_004A0F54[0] = 0;
            return 3;
        }
        break;
    case 5:
        if ((map_command_bss_00317238[0] & 0x2000) && (((u8 *)message_bss_004A0F5C)[0] & 1)) {
            return 3;
        }
        break;
    case 2:
        if ((map_command_bss_00317238[0] & 0x2000) && (((u8 *)message_bss_004A0F5C)[0] & 1)) {
            message_bss_004A0F54[0] = 3;
            message_bss_004A0F58[0] = 8.0f;
        }
        break;
    case 4:
        message_bss_004A0F54[0] = 0;
        return 0;
    }
    return 1;
}

s32 Msg_Close(void) {
    (*message_bss_004A0F54) = 0;
    (*message_bss_004A0F58) = 0;
    return 0;
}

void Msg_ShowById(s32 arg0) {
    Msg_Show(Msg_GetText(arg0), 0x3C);
}

f32 Msg_GetAlpha(void) {
    if ((*D_004A0FAC) < 0x40) {
        return 0.0f;
    }
    return (f32)(*D_004A0FAC);
}

/* .bss */
TextParam message_bss_004A0F60;
u8 message_bss_004A0B50[0x410];
s32 message_sbss_00202118;
