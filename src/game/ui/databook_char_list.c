#include "m2c.h"
#include "game/data.h"
#include "game/ui.h"
#include "game/math.h"
#include "game/save.h"
#include "sdk/string.h"

extern s32 *databook_item_draw_sdata_00201D3C;

void Text_Draw(s32, s32, u32, f32, f32, f32);

char *DbChar_GetListName(s32 i) {
    if (i < 0) {
        return "\201H\201H\201H\201H"; /* ？？？？ */
    }
    if (Bestiary_IsSeen(i)) {
        return DbChar_GetName(i);
    }
    return "\201H\201H\201H\201H"; /* ？？？？ */
}

void DbCharProc_Pos(s32 arg0, void *arg1, void *arg2) {
    void *sp4C;

    UiAnim_Get(0, &sp4C);
    M2C_FIELD(arg1, f32 *, 0x14) = (f32)(M2C_FIELD(arg2, f32 *, 8) - (f32)arg0);
}

void DbChar_CalcStatBars(void *arg0, void *arg1, void *arg2, Float4 *arg3, void *arg4) {
    memset(arg1, 0, 0x10);
    memset(arg0, 0, 0x10);
    memset(arg3, 0, 0x10);
    memset(arg2, 0, 0x10);
    if (arg4 != NULL) {
        M2C_FIELD(arg0, u16 *, 0) = (u16)M2C_FIELD(arg4, u16 *, 8);
        M2C_FIELD(arg0, u16 *, 2) = (u16)M2C_FIELD(arg4, u16 *, 0xA);
        M2C_FIELD(arg0, u16 *, 4) = (u16)M2C_FIELD(arg4, u16 *, 0xC);
        M2C_FIELD(arg0, u16 *, 6) = (u16)M2C_FIELD(arg4, u16 *, 0xE);
        M2C_FIELD(arg0, u16 *, 8) = (u16)M2C_FIELD(arg4, u16 *, 0x10);
        M2C_FIELD(arg0, u16 *, 0xA) = (u16)M2C_FIELD(arg4, u16 *, 0x12);
        M2C_FIELD(arg0, u16 *, 0xC) = (u16)M2C_FIELD(arg4, u16 *, 0x14);
        M2C_FIELD(arg0, u16 *, 0xE) = (u16)M2C_FIELD(arg4, u16 *, 0x16);
        M2C_FIELD(arg1, u16 *, 0) = (u16)M2C_FIELD(arg4, u16 *, 0x18);
        M2C_FIELD(arg1, u16 *, 2) = (u16)M2C_FIELD(arg4, u16 *, 0x1A);
        M2C_FIELD(arg1, u16 *, 4) = (u16)M2C_FIELD(arg4, u16 *, 0x1C);
        M2C_FIELD(arg1, u16 *, 6) = (u16)M2C_FIELD(arg4, u16 *, 0x1E);
        M2C_FIELD(arg1, u16 *, 8) = (u16)M2C_FIELD(arg4, u16 *, 0x20);
        M2C_FIELD(arg1, u16 *, 0xA) = (u16)M2C_FIELD(arg4, u16 *, 0x22);
    }
}

void DbItem_Draw(u8 *arg0) {
    ColorWord c;
    s32 h;

    Menu_SetFlags(0xE);
    if (arg0[8] == 0x1B) {
        databook_char_list_sdata_00201D40 =
                Approachf(databook_char_list_sdata_00201D40, -0.02f, 3.5f);
    } else {
        databook_char_list_sdata_00201D40 =
                Approachf(databook_char_list_sdata_00201D40, -2.99f, 3.5f);
    }
    h = (s32)DbItem_FindA(databook_item_draw_sdata_00201D3C[databook_item_draw_bss_004A1430[0]]);
    c.w = 0x80FFFFFF;
    c.b[3] = databook_item_draw_bss_004A1440[0];
    Text_Draw(h, 2, c.w, 622.0f, 17.0f, 1.0f);
    UiAnim_UpdateAll();
    if (!(databook_char_list_sdata_00201D40 <= -2.99f)) {
        DbItem_DrawRing(databook_item_draw_sdata_00201D3C[databook_item_draw_bss_004A1430[0]],
                databook_char_list_sdata_00201D40);
        DbItem_DrawStats(databook_char_list_sdata_00201D40);
    }
}

/* .rodata */
