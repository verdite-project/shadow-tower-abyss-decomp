#include "game/enemy.h"
#include "sdk/string.h"
#include "sdk/eekernel.h"
#include "game/core.h"

enum {
    LOAD_BUFFER_SIZE = 0x80000
};

typedef struct {
    u8 pad00[0x14];
    s32 unk14;
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 padBits : 6;
} EnemyPool;

typedef struct {
    u8 pad0 : 3;
    u8 state : 3;
    u8 pad6 : 2;
} EnemyLoadFlags;

extern EnemyPool *enemy_list_sbss_00202278;
extern s32 enemy_mgr_update_sdata_00201DA8;
extern volatile EnemyDataTable enemy_data_tbl_004A43B0;
/* Alias of the task field in entry zero. */
extern u8 enemy_manager_bss_004A43B8[];
extern EnemyLoadFlags D_00222A54[];
extern u8 load_buf_00270F40[LOAD_BUFFER_SIZE];

#define CURRENT_ENTRY (enemy_data_tbl_004A43B0.entries[enemy_mgr_update_sdata_00201DA8])

void EnemyData_ParseWrap(Actor **, s32);
void *Pool_Alloc(void *, s32);
s32 Task_SetPriorityWrap(char *, s32, u8 *);
u8 Task_KillWrap(s32);
void Dma_SprCopy(void *, const void *, s32);
s32 Obj_SetTimerEx(s32, void *, void *, s32);

static inline void bindActors(u32 index) {
    Actor **actorHandle;
    Actor *actor;
    u32 slotNumber;

    actorHandle = ActorList_FindFree();
    while (actorHandle != NULL) {
        actor = *actorHandle;
        slotNumber = actor->data_slot;
        if (!actor->h1) {
            actorHandle = ActorList_AllocSlot();
            continue;
        }
        if (slotNumber - 1 == index) {
            actor->data_handle = enemy_data_tbl_004A43B0.entries[index].dataHandle;
            enemy_data_tbl_004A43B0.entries[index].refCount++;
            EnemyData_ParseWrap(actorHandle, enemy_data_tbl_004A43B0.entries[index].textures);
            Enemy_Spawn(actorHandle);
        }
        actorHandle = ActorList_AllocSlot();
    }
}

void EnemyMgr_Update(void) {
    char path[0x100];
    s32 i;
    Actor **actorHandle;
    volatile EnemyDataEntry *entry;
    Actor *actor;
    u32 slotNumber;
    s32 *task;
    u8 *destination;

    if (enemy_list_sbss_00202278 == NULL) {
        return;
    }
    if (enemy_list_sbss_00202278->bit1 && enemy_list_sbss_00202278->unk14 != 0) {
        return;
    }
    if (enemy_mgr_update_sdata_00201DA8 == -1) {
        for (i = 0; i < ENEMY_DATA_CAPACITY; i++) {
            entry = &enemy_data_tbl_004A43B0.entries[i];
            if (entry->key != -1 && entry->loaded != 0) {
                actorHandle = ActorList_FindFree();
                while (actorHandle != NULL) {
                    actor = *actorHandle;
                    slotNumber = actor->data_slot;
                    if (!actor->h1) {
                        actorHandle = ActorList_AllocSlot();
                        continue;
                    }
                    if (slotNumber - 1 == i) {
                        actor->data_handle = entry->dataHandle;
                        entry->refCount++;
                        EnemyData_ParseWrap(actorHandle, entry->textures);
                        Enemy_Spawn(actorHandle);
                    }
                    actorHandle = ActorList_AllocSlot();
                }
            }
        }
    }
    if (enemy_mgr_update_sdata_00201DA8 == -1) {
        for (i = 0; i < ENEMY_DATA_CAPACITY; i++) {
            entry = &enemy_data_tbl_004A43B0.entries[i];
            if (entry->key != -1 && entry->loaded == 0) {
                enemy_mgr_update_sdata_00201DA8 = i;
                break;
            }
        }
        if (enemy_mgr_update_sdata_00201DA8 == -1) {
            return;
        }
        EnemyData_GetFile(CURRENT_ENTRY.key, path, (s32 *)&CURRENT_ENTRY.fileSize);
        CURRENT_ENTRY.dataHandle =
                (u8 **)Pool_Alloc((void *)(enemy_list_sbss_00202278), CURRENT_ENTRY.fileSize);
        CURRENT_ENTRY.textures = 0;
        CURRENT_ENTRY.fileOffset = 0;
        task = (s32 *)(enemy_manager_bss_004A43B8 +
                       *(volatile s32 *)&enemy_mgr_update_sdata_00201DA8 * sizeof(EnemyDataEntry));
        *task = Task_SetPriorityWrap(path, 0x101, load_buf_00270F40);
        CURRENT_ENTRY.fileOffset = Obj_FreeTimer(*task);
        Task_FlushWrap(CURRENT_ENTRY.task, 0);
        return;
    }
    switch (Task_KillWrap(CURRENT_ENTRY.task)) {
    case 0:
        break;
    case 5: {
        s32 chunkBytes;
        s32 quadwords;
        s32 alignedBytes;
        s32 tailBytes;

        quadwords = ((u32)(CURRENT_ENTRY.fileSize - CURRENT_ENTRY.fileOffset) > LOAD_BUFFER_SIZE
                                    ? (chunkBytes = LOAD_BUFFER_SIZE)
                                    : (chunkBytes = CURRENT_ENTRY.fileSize -
                                                    CURRENT_ENTRY.fileOffset)) >>
                    4;
        alignedBytes = quadwords << 4;
        tailBytes = chunkBytes - alignedBytes;
        FlushCache(0);
        Dma_SprCopy(
                *CURRENT_ENTRY.dataHandle + CURRENT_ENTRY.fileOffset, load_buf_00270F40, quadwords);
        if (tailBytes > 0) {
            memcpy(*CURRENT_ENTRY.dataHandle + CURRENT_ENTRY.fileOffset + alignedBytes,
                    load_buf_00270F40 + alignedBytes, tailBytes);
        }
        CURRENT_ENTRY.fileOffset += chunkBytes;
        Task_RemoveWrap(CURRENT_ENTRY.task);
        break;
    }
    case 3:
    case 6:
        if (CURRENT_ENTRY.loaded != 0) {
            break;
        }
        destination = *CURRENT_ENTRY.dataHandle;
        if (CURRENT_ENTRY.transferPending == 0 && Obj_SetTimerEx(CURRENT_ENTRY.task, destination,
                                                          destination, CURRENT_ENTRY.fileSize)) {
            CURRENT_ENTRY.transferPending = 1;
        }
        if (CURRENT_ENTRY.transferPending != 0 && Obj_SetTimer(CURRENT_ENTRY.task, 4)) {
            break;
        }
        {
            u32 currentIndex = enemy_mgr_update_sdata_00201DA8;

            enemy_data_tbl_004A43B0.entries[currentIndex].transferPending = 0;
            enemy_data_tbl_004A43B0.entries[currentIndex].textures = (s32)EnemyData_LoadTextures(
                    enemy_data_tbl_004A43B0.entries[currentIndex].dataHandle);
            bindActors(currentIndex);
        }
        CURRENT_ENTRY.loaded = 1;
        if (CURRENT_ENTRY.refCount <= 0) {
            CURRENT_ENTRY.key = -1;
        }
        if (enemy_mgr_update_sdata_00201DA8 != -1 && CURRENT_ENTRY.task != 0) {
            Task_RunWrap(CURRENT_ENTRY.task);
            CURRENT_ENTRY.task = 0;
        }
        enemy_mgr_update_sdata_00201DA8 = -1;
        break;
    case 1:
    case 2:
    case 4:
        D_00222A54[0].state = 2;
        break;
    }
}
