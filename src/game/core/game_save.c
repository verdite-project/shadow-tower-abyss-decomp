#include "sdk/libvu0.h"
#include "sdk/string.h"
#include "game/core.h"

typedef struct {
    s32 a;
    s32 b;
    s32 c;
} V3;

F_Arc_FindByHash *Arc_FindByHash(s32);
void File_Close(F_File_Close *);
void Arc_LoadFileTo(s32, s8 *, s32);
void SaveSys_Init(s32, s32, void *, s8 *, s32);

/* .bss, from the top down (CodeWarrior writes it in reverse) */
s8 D_00209700[0x470];
s32 D_001F1AF0[0x10] = { 0, 0, 0, 0, 8, 0x40, 0x20, 0 };
f32 D_001F1B30[0xC] = { 0.5f, 0.0f, 0.2f };
f32 D_001F1B60[0xC] = { 0.2509804f, 0.5019608f, 0.39215687f };
f32 D_001F1B90[4] = { 0.0627451f, 0.0627451f, 0.0627451f, 0.0f };
V3 D_001F1BA0 = { (s32) "sta_abyss.ico", (s32) "sta_abyss.ico", (s32) "sta_abyss.ico" };

void Game_InitSaveIcon(void) {
    V3 v;
    u8 buf[0x3C4];
    s32 a;
    s32 h;
    s32 b;

    h = (s32)Arc_FindByHash(0x943CDF5F);
    a = File_GetSectorOrSize((void *)(h));
    b = File_GetOffset(h);
    File_Close((F_File_Close *)(h));
    Arc_LoadFileTo(0x943CDF5F, D_00209700, a);
    v = D_001F1BA0;
    sceVu0Normalize(D_001F1B30, D_001F1B30);
    memset(buf, 0, 0x3C4);
    strcpy(buf, "PS2D");
    strcpy(buf + 0xC0,
            "\203V\203\203\203h\203E\203^\203\217\201[\203A\203r\203X"); /* シャドウタワーアビス */
    *(s16 *)(buf + 6) = 0xE;
    *(s32 *)(buf + 0xC) = 0x60;
    memcpy(buf + 0x10, D_001F1AF0, 0x40);
    memcpy(buf + 0x50, D_001F1B30, 0x30);
    memcpy(buf + 0x80, D_001F1B60, 0x30);
    memcpy(buf + 0xB0, D_001F1B90, 0x10);
    strcpy(buf + 0x104, (s8 *)v.a);
    strcpy(buf + 0x144, (s8 *)v.b);
    strcpy(buf + 0x184, (s8 *)v.c);
    SaveSys_Init(0, 0, buf, D_00209700, b);
}

/* .rodata */
