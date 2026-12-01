#include "common.h"
#include "m2c.h"
#include "game/ui.h"
#include "game/player.h"
#include "game/data.h"
#include "sdk/string.h"

extern f32 message_bss_004A0F58[];
extern Rec1c message_bss_004A0F5C[];
extern s8 message_bss_004A0F60[0x20];
extern f32 D_004A0F74[];
extern s32 message_bss_004A0F54[];
extern u8 message_bss_004A0B50[0x410];
extern s32 message_bss_004A0F64[];
extern Rec1g message_bss_004A0F68[];
extern s16 D_004A0F6C[];
extern s32 message_bss_004A0F80[0x4];
extern s32 D_004A0F84[];

s32 Msg_Show(s32 arg0, s32 arg1);
s32 Text_Render(void *, Color);
void TextParam_Init(void *, void *, u64);

void Msg_ShowWrap(s32 arg0, s32 arg1) {
    Msg_Show(arg0, arg1);
}

void Msg_Draw(void) {
    Color c3;
    Color c2;
    Color c5;

    switch (message_bss_004A0F54[0]) {
    case 3:
        if (message_bss_004A0F58[0] > 0.0f) {
            *(u32 *)&c3 = 0x80808080;
            if (message_bss_004A0F58[0] < 8.0f) {
                c3.a = (s32)(16.0f * message_bss_004A0F58[0]);
            }
            Text_Render(message_bss_004A0F60, c3);
            D_004A0F74[0] += 1.0f;
        }
        if (message_bss_004A0F58[0] < 0.0f) {
            message_bss_004A0F54[0] = 0;
        }
        message_bss_004A0F58[0] -= 1.0f;
        break;
    case 2:
        *(u32 *)&c2 = 0x80808080;
        message_bss_004A0F5C[0].b0 = Text_Render(message_bss_004A0F60, c2);
        message_bss_004A0F58[0] -= 1.0f;
        D_004A0F74[0] += 1.0f;
        break;
    case 5:
        *(u32 *)&c5 = 0x80808080;
        message_bss_004A0F5C[0].b0 = Text_Render(message_bss_004A0F60, c5);
        message_bss_004A0F58[0] -= 1.0f;
        D_004A0F74[0] += 1.0f;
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
        TextParam_Init(
                (s32 *)message_bss_004A0F60, message_bss_004A0B50, strlen(message_bss_004A0B50));
        D_004A0F84[0] = 0x3F800000;
        ((s32 *)message_bss_004A0F60)[0] = 0x43A00000;
        message_bss_004A0F64[0] = 0x43A00000;
        message_bss_004A0F80[0] = 0x3FA66666;
        D_004A0F6C[0] = 2;
        message_bss_004A0F68[0].a = 1;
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
s32 message_bss_004A0F80[0x4];
s8 message_bss_004A0F60[0x20];
u8 message_bss_004A0B50[0x410];
s32 message_sbss_00202118;
