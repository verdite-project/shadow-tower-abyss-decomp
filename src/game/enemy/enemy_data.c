#include "sdk/string.h"
#include "sdk/stdio.h"
#include "game/core.h"

const char D_001FD970[0x11] = "chr/c%4.04dm.stm\000";

void EnemyData_GetFile(s32 n, char *name, s32 *size) {
    char buf[0x100];
    FileHandle *h;

    sprintf(buf, D_001FD970, n);
    if (name) {
        strcpy(name, buf);
    }
    if (size) {
        h = Arc_FindByHash((s32)File_HashName((s8 *)(buf)));
        *size = File_GetSectorOrSize(h);
        File_Close(h);
    }
}
