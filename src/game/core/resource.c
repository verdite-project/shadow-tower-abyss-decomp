#include "common.h"
#include "game/core.h"

extern s32 game_main_sbss_00201E94;

void Res_ReleaseHandle(ResTask *o) {
    File_WaitRead(o->file, 0);
}

s32 Res_Free(ResTask *o) {
    if (o->file) {
        File_Close(o->file);
    }
    o->file = NULL;
    return 1;
}

void Res_Read(ResTask *o) {
    File_Read(o->file, o->buf, 0x80000, 0);
}

s32 Res_Open(ResTask *o, s8 *name) {
    FileHandle *h = Arc_FindByHash(File_HashName(name));

    o->file = h;
    o->size = File_GetOffset(h);
    o->unk_08 = o->size;
    o->unk_34 = game_main_sbss_00201E94;
    File_GetSize(o->file, &o->entry);
    return 1;
}
