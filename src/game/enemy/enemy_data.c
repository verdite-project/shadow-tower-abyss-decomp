#include "sdk/string.h"
#include "sdk/stdio.h"
#include "game/core.h"

const char D_001FD970[0x11] = "chr/c%4.04dm.stm\000";

void *Arc_FindByHash(s32);
void File_Close(void *);

void EnemyData_GetFile(s32 n, char *name, s32 *size) {
    char buf[0x100];
    s32 h;

    sprintf(buf, D_001FD970, n);
    if (name) {
        strcpy(name, buf);
    }
    if (size) {
        h = (s32)Arc_FindByHash((s32)File_HashName((s8 *)(buf)));
        *size = File_GetSectorOrSize((void *)(h));
        File_Close((void *)(h));
    }
}
