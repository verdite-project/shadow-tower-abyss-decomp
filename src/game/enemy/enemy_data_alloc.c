#include "game/enemy.h"
#include "sdk/string.h"

extern s32 enemy_list_sbss_00202278;
extern Actor **enemy_list_bss_004A4570[0xc4];

void *Pool_Alloc(void *, s32);

static inline s32 registerEnemyData(Actor ***handle) {
    Actor *data;
    u16 slot;

    if (!handle) {
        return 0;
    }
    data = **handle;
    memset(data, 0, sizeof(Actor));
    slot = D_004A4776[--enemy_list_bss_004A4774[0]];
    data->slot = slot;
    enemy_list_bss_004A4570[slot] = *handle;
    return 1;
}

Actor **EnemyData_Alloc(u16 id) {
    Actor **handle = (Actor **)Pool_Alloc((void *)(enemy_list_sbss_00202278), sizeof(Actor));

    if (!registerEnemyData(&handle)) {
        return NULL;
    }
    (*handle)->ids = id;
    EnemyMgr_ReleaseData(handle);
    return handle;
}
