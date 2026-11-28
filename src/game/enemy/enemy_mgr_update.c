#include "common.h"

enum { ENEMY_DATA_CAPACITY = 11, LOAD_BUFFER_SIZE = 0x80000 };

typedef struct {
    u8 pad00[0x14];
    s32 unk14;
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 padBits : 6;
} EnemyPool;

typedef struct {
    s32 key;
    s32 loaded;
    s32 task;
    s32 refCount;
    s32 fileSize;
    s32 fileOffset;
    u8 **dataHandle;
    s32 textures;
    s32 transferPending;
    s32 pad24;
} EnemyDataEntry;

typedef struct {
    EnemyDataEntry entries[ENEMY_DATA_CAPACITY];
} EnemyDataTable;

typedef struct {
    u8 pad00[0xC];
    u8 **dataHandle;
    u8 pad10[0x590];
    u16 bit0 : 1;
    u16 registered : 1;
    u16 bit2 : 1;
    u16 slotNumber : 8;
} EnemyData;

typedef struct {
    u8 pad0 : 3;
    u8 state : 3;
    u8 pad6 : 2;
} EnemyLoadFlags;

extern EnemyPool *gEnemyListSbss_00202278;
extern s32 gEnemyMgrUpdateSdata_00201DA8;
extern volatile EnemyDataTable gEnemyDataTbl_004A43B0;
/* Alias of the task field in entry zero. */
extern u8 gEnemyManagerBss_004A43B8[];
extern EnemyLoadFlags D_00222A54[];
extern u8 gLoadBuf_00270F40[LOAD_BUFFER_SIZE];

#define CURRENT_ENTRY (gEnemyDataTbl_004A43B0.entries[gEnemyMgrUpdateSdata_00201DA8])

EnemyData **ActorList_FindFree_0_001A55E0(void);
EnemyData **ActorList_AllocSlot_0_001A5530(void);
void EnemyData_ParseWrap_0_001A7C60(EnemyData **, s32);
void Enemy_Spawn_0_001A7420(EnemyData **);
void EnemyData_GetFile_2_001A7D00(s32, char *, s32 *);
u8 **Pool_Alloc_3_001288C0(EnemyPool *, s32);
s32 Task_SetPriorityWrap_0_0014DB00(char *, s32, u8 *);
s32 Obj_FreeTimer_0_0014DA70(s32);
void Task_FlushWrap_0_0014DAC0(s32, s32);
u8 Task_KillWrap_0_0014DAF0(s32);
void FlushCache(s32);
void Dma_SprCopy_1_001789E0(void *, const void *, s32);
void *memcpy(void *, const void *, u32);
void Task_RemoveWrap_0_0014DAE0(s32);
s32 Obj_SetTimerEx_0_0014DA90(s32, void *, void *, s32);
s32 Obj_SetTimer_0_0014DA80(s32, s32);
s32 EnemyData_LoadTextures_0_001A7C70(u8 **);
void Task_RunWrap_0_0014DAB0(s32);

static inline void bindActors(u32 index) {
    EnemyData **actorHandle;
    EnemyData *actor;
    u32 slotNumber;

    actorHandle = ActorList_FindFree_0_001A55E0();
    while (actorHandle != NULL) {
        actor = *actorHandle;
        slotNumber = actor->slotNumber;
        if (!actor->registered) {
            actorHandle = ActorList_AllocSlot_0_001A5530();
            continue;
        }
        if (slotNumber - 1 == index) {
            actor->dataHandle = gEnemyDataTbl_004A43B0.entries[index].dataHandle;
            gEnemyDataTbl_004A43B0.entries[index].refCount++;
            EnemyData_ParseWrap_0_001A7C60(actorHandle, gEnemyDataTbl_004A43B0.entries[index].textures);
            Enemy_Spawn_0_001A7420(actorHandle);
        }
        actorHandle = ActorList_AllocSlot_0_001A5530();
    }
}

void EnemyMgr_Update_0_001A4990(void) {
    char path[0x100];
    s32 i;
    EnemyData **actorHandle;
    volatile EnemyDataEntry *entry;
    EnemyData *actor;
    u32 slotNumber;
    s32 *task;
    u8 *destination;

    if (gEnemyListSbss_00202278 == NULL) {
        return;
    }
    if (gEnemyListSbss_00202278->bit1 && gEnemyListSbss_00202278->unk14 != 0) {
        return;
    }
    if (gEnemyMgrUpdateSdata_00201DA8 == -1) {
        for (i = 0; i < ENEMY_DATA_CAPACITY; i++) {
            entry = &gEnemyDataTbl_004A43B0.entries[i];
            if (entry->key != -1 && entry->loaded != 0) {
                actorHandle = ActorList_FindFree_0_001A55E0();
                while (actorHandle != NULL) {
                    actor = *actorHandle;
                    slotNumber = actor->slotNumber;
                    if (!actor->registered) {
                        actorHandle = ActorList_AllocSlot_0_001A5530();
                        continue;
                    }
                    if (slotNumber - 1 == i) {
                        actor->dataHandle = entry->dataHandle;
                        entry->refCount++;
                        EnemyData_ParseWrap_0_001A7C60(actorHandle, entry->textures);
                        Enemy_Spawn_0_001A7420(actorHandle);
                    }
                    actorHandle = ActorList_AllocSlot_0_001A5530();
                }
            }
        }
    }
    if (gEnemyMgrUpdateSdata_00201DA8 == -1) {
        for (i = 0; i < ENEMY_DATA_CAPACITY; i++) {
            entry = &gEnemyDataTbl_004A43B0.entries[i];
            if (entry->key != -1 && entry->loaded == 0) {
                gEnemyMgrUpdateSdata_00201DA8 = i;
                break;
            }
        }
        if (gEnemyMgrUpdateSdata_00201DA8 == -1) {
            return;
        }
        EnemyData_GetFile_2_001A7D00(CURRENT_ENTRY.key, path, (s32 *)&CURRENT_ENTRY.fileSize);
        CURRENT_ENTRY.dataHandle =
            Pool_Alloc_3_001288C0(gEnemyListSbss_00202278, CURRENT_ENTRY.fileSize);
        CURRENT_ENTRY.textures = 0;
        CURRENT_ENTRY.fileOffset = 0;
        task = (s32 *)(gEnemyManagerBss_004A43B8 + *(volatile s32 *)&gEnemyMgrUpdateSdata_00201DA8 * sizeof(EnemyDataEntry));
        *task = Task_SetPriorityWrap_0_0014DB00(path, 0x101, gLoadBuf_00270F40);
        CURRENT_ENTRY.fileOffset = Obj_FreeTimer_0_0014DA70(*task);
        Task_FlushWrap_0_0014DAC0(CURRENT_ENTRY.task, 0);
        return;
    }

    switch (Task_KillWrap_0_0014DAF0(CURRENT_ENTRY.task)) {
    case 0:
        break;
    case 5: {
        s32 chunkBytes;
        s32 quadwords;
        s32 alignedBytes;
        s32 tailBytes;

        quadwords = ((u32)(CURRENT_ENTRY.fileSize - CURRENT_ENTRY.fileOffset) > LOAD_BUFFER_SIZE
            ? (chunkBytes = LOAD_BUFFER_SIZE)
            : (chunkBytes = CURRENT_ENTRY.fileSize - CURRENT_ENTRY.fileOffset)) >> 4;
        alignedBytes = quadwords << 4;
        tailBytes = chunkBytes - alignedBytes;

        FlushCache(0);
        Dma_SprCopy_1_001789E0(*CURRENT_ENTRY.dataHandle + CURRENT_ENTRY.fileOffset,
                               gLoadBuf_00270F40, quadwords);
        if (tailBytes > 0) {
            memcpy(*CURRENT_ENTRY.dataHandle + CURRENT_ENTRY.fileOffset + alignedBytes,
                   gLoadBuf_00270F40 + alignedBytes, tailBytes);
        }
        CURRENT_ENTRY.fileOffset += chunkBytes;
        Task_RemoveWrap_0_0014DAE0(CURRENT_ENTRY.task);
        break;
    }
    case 3:
    case 6:
        if (CURRENT_ENTRY.loaded != 0) {
            break;
        }
        destination = *CURRENT_ENTRY.dataHandle;
        if (CURRENT_ENTRY.transferPending == 0 &&
            Obj_SetTimerEx_0_0014DA90(CURRENT_ENTRY.task, destination, destination, CURRENT_ENTRY.fileSize)) {
            CURRENT_ENTRY.transferPending = 1;
        }
        if (CURRENT_ENTRY.transferPending != 0 &&
            Obj_SetTimer_0_0014DA80(CURRENT_ENTRY.task, 4)) {
            break;
        }
        {
            u32 currentIndex = gEnemyMgrUpdateSdata_00201DA8;
            gEnemyDataTbl_004A43B0.entries[currentIndex].transferPending = 0;
            gEnemyDataTbl_004A43B0.entries[currentIndex].textures =
                EnemyData_LoadTextures_0_001A7C70(gEnemyDataTbl_004A43B0.entries[currentIndex].dataHandle);
            bindActors(currentIndex);
        }
        CURRENT_ENTRY.loaded = 1;
        if (CURRENT_ENTRY.refCount <= 0) {
            CURRENT_ENTRY.key = -1;
        }
        if (gEnemyMgrUpdateSdata_00201DA8 != -1 && CURRENT_ENTRY.task != 0) {
            Task_RunWrap_0_0014DAB0(CURRENT_ENTRY.task);
            CURRENT_ENTRY.task = 0;
        }
        gEnemyMgrUpdateSdata_00201DA8 = -1;
        break;
    case 1:
    case 2:
    case 4:
        D_00222A54[0].state = 2;
        break;
    }
}

#ifdef NONMATCHING
#pragma explicit_zero_data on
/* data twins (src/game/data/sdata.c): gEnemyMgrUpdateSdata_00201DA8 */
s32 gEnemyMgrUpdateSdata_00201DA8 = -1;
/* data twins (src/game/data/angle_b_bss.c): gLoadBuf_00270F40 */
u8 gLoadBuf_00270F40[LOAD_BUFFER_SIZE];
#endif
