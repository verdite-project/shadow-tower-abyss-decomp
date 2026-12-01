#include "common.h"
#include "game/core.h"

typedef struct {
    char pad[0x1C];
    void *p;
} Obj_Res_Free;

typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
    char pc[0x10];
    s32 x1c;
    char x20[0x14];
    s32 x34;
} Obj_Res_Open;

extern s32 game_main_sbss_00201E94;

void File_Close(F_File_Close *);
F_Arc_FindByHash *Arc_FindByHash(s32);

void Res_ReleaseHandle(void *arg0) {
    File_WaitRead(M2C_FIELD(arg0, void **, 0x1C), 0);
}

s32 Res_Free(Obj_Res_Free *o) {
    if (o->p) {
        File_Close(o->p);
    }
    o->p = NULL;
    return 1;
}

void Res_Read(void *arg0) {
    File_Read(M2C_FIELD(arg0, void **, 0x1C), (s8 *)M2C_FIELD(arg0, s32 **, 0x14), 0x80000, 0);
}

s32 Res_Open(Obj_Res_Open *o, s32 a) {
    s32 h = (s32)Arc_FindByHash((s32)File_HashName((s8 *)(a)));

    o->x1c = h;
    o->x4 = File_GetOffset(h);
    o->x8 = o->x4;
    o->x34 = game_main_sbss_00201E94;
    File_GetSize(o->x1c, o->x20);
    return 1;
}
