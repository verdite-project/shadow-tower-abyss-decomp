#include "game/enemy.h"
#include "sdk/string.h"
#include "sdk/eekernel.h"

enum {
    LOAD_BUFFER_SIZE = 0x80000
};

#define CURRENT_ENTRY (enemy_data_table.entries[enemy_data_loading])

static inline void EnemyMgr_SpawnLoadedInline(u32 entry_idx) {
    Actor **handle;
    Actor *actor;
    u32 data_slot;

    handle = ActorList_FirstAllocated();
    while (handle != NULL) {
        actor = *handle;
        data_slot = actor->data_slot;
        if (!actor->awaiting_data) {
            handle = ActorList_NextAllocated();
            continue;
        }

        if (data_slot - 1 == entry_idx) {
            actor->data_handle = enemy_data_table.entries[entry_idx].data_handle;
            enemy_data_table.entries[entry_idx].ref_count++;
            EnemyData_ParseWrap(handle, enemy_data_table.entries[entry_idx].textures);
            Enemy_Spawn(handle);
        }

        handle = ActorList_NextAllocated();
    }
}

void EnemyMgr_Update(void) {
    char path[256];
    s32 i;
    Actor **handle;
    /* volatile: retail reloads every member read through this pointer. */
    volatile EnemyDataEntry *entry;
    Actor *actor;
    u32 data_slot;
    u8 *dst;

    if (enemy_pool == NULL) {
        return;
    }

    if (enemy_pool->planned && enemy_pool->dead_count != 0) {
        return;
    }

    if (enemy_data_loading == -1) {
        for (i = 0; i < ENEMY_DATA_CAPACITY; i++) {
            entry = &enemy_data_table.entries[i];
            if (entry->key != -1 && entry->loaded != 0) {
                handle = ActorList_FirstAllocated();
                while (handle != NULL) {
                    actor = *handle;
                    data_slot = actor->data_slot;
                    if (!actor->awaiting_data) {
                        handle = ActorList_NextAllocated();
                        continue;
                    }

                    if (data_slot - 1 == i) {
                        actor->data_handle = entry->data_handle;
                        entry->ref_count++;
                        EnemyData_ParseWrap(handle, entry->textures);
                        Enemy_Spawn(handle);
                    }

                    handle = ActorList_NextAllocated();
                }
            }
        }
    }

    if (enemy_data_loading == -1) {
        for (i = 0; i < ENEMY_DATA_CAPACITY; i++) {
            entry = &enemy_data_table.entries[i];
            if (entry->key != -1 && entry->loaded == 0) {
                enemy_data_loading = i;
                break;
            }
        }

        if (enemy_data_loading == -1) {
            return;
        }

        EnemyData_GetFile(CURRENT_ENTRY.key, path, (s32 *)&CURRENT_ENTRY.file_size);
        CURRENT_ENTRY.data_handle = Pool_Alloc(enemy_pool, CURRENT_ENTRY.file_size);
        CURRENT_ENTRY.textures = NULL;
        CURRENT_ENTRY.file_offset = 0;
        CURRENT_ENTRY.task = Res_StartRead(path, 0x101, load_buf);
        CURRENT_ENTRY.file_offset = Res_GetPackedOffset(CURRENT_ENTRY.task);
        Res_SetContinuous(CURRENT_ENTRY.task, 0);

        return;
    }

    switch ((u8)Res_GetState(CURRENT_ENTRY.task)) {
    case RES_TASK_FREE:
        break;
    case RES_TASK_CHUNK_READY: {
        s32 chunk_bytes;
        s32 qwc;
        s32 aligned_bytes;
        s32 tail_bytes;

        qwc = ((u32)(CURRENT_ENTRY.file_size - CURRENT_ENTRY.file_offset) > LOAD_BUFFER_SIZE
                              ? (chunk_bytes = LOAD_BUFFER_SIZE)
                              : (chunk_bytes = CURRENT_ENTRY.file_size -
                                               CURRENT_ENTRY.file_offset)) >>
              4;
        aligned_bytes = qwc << 4;
        tail_bytes = chunk_bytes - aligned_bytes;
        FlushCache(0);
        Dma_SprCopy(CURRENT_ENTRY.data_handle->addr + CURRENT_ENTRY.file_offset, load_buf, qwc);
        if (tail_bytes > 0) {
            memcpy(CURRENT_ENTRY.data_handle->addr + CURRENT_ENTRY.file_offset + aligned_bytes,
                    load_buf + aligned_bytes, tail_bytes);
        }

        CURRENT_ENTRY.file_offset += chunk_bytes;
        Res_Resume(CURRENT_ENTRY.task);
        break;
    }
    case RES_TASK_CLOSED:
    case RES_TASK_READ_DONE:
        if (CURRENT_ENTRY.loaded != 0) {
            break;
        }

        dst = CURRENT_ENTRY.data_handle->addr;
        if (CURRENT_ENTRY.lz_pending == 0 &&
                Res_LzInit(CURRENT_ENTRY.task, dst, dst, CURRENT_ENTRY.file_size)) {
            CURRENT_ENTRY.lz_pending = 1;
        }

        if (CURRENT_ENTRY.lz_pending != 0 && Res_LzStep(CURRENT_ENTRY.task, 4)) {
            break;
        }

        {
            u32 cur = enemy_data_loading;

            enemy_data_table.entries[cur].lz_pending = 0;
            enemy_data_table.entries[cur].textures =
                    EnemyData_LoadTextures(enemy_data_table.entries[cur].data_handle);
            EnemyMgr_SpawnLoadedInline(cur);
        }
        CURRENT_ENTRY.loaded = 1;
        if (CURRENT_ENTRY.ref_count <= 0) {
            CURRENT_ENTRY.key = -1;
        }

        if (enemy_data_loading != -1 && CURRENT_ENTRY.task != 0) {
            Res_Free(CURRENT_ENTRY.task);
            CURRENT_ENTRY.task = 0;
        }

        enemy_data_loading = -1;
        break;
    case RES_TASK_READING:
    case RES_TASK_WAITING:
    case RES_TASK_READING_B:
        game_settings.loading = 2;
        break;
    }
}

void EnemyMgr_ReleaseData(Actor **handle) {
    s16 idx;

    idx = (*handle)->data_slot - 1;
    enemy_data_table.entries[idx].ref_count--;
    if (enemy_data_table.entries[idx].ref_count <= 0) {
        if (enemy_data_loading == idx && enemy_data_table.entries[idx].loaded == 0) {
            if (enemy_data_table.entries[idx].data_handle != NULL) {
                Pool_Free(enemy_pool, enemy_data_table.entries[idx].data_handle);
                enemy_data_table.entries[idx].data_handle = NULL;
            }

            if (enemy_data_loading != -1 &&
                    enemy_data_table.entries[enemy_data_loading].task != 0) {
                Res_Free(enemy_data_table.entries[enemy_data_loading].task);
                enemy_data_table.entries[enemy_data_loading].task = 0;
            }

            enemy_data_loading = -1;
        }

        enemy_data_table.entries[idx].loaded = 0;
        enemy_data_table.entries[idx].key = -1;
        enemy_data_table.entries[idx].textures = NULL;
        enemy_data_table.entries[idx].lz_pending = 0;
    }
}

/* volatile: retail reads it from memory each time it is named, in source order. */
volatile EnemyDataTable enemy_data_table;

void EnemyMgr_RequestData(Actor **handle) {
    Actor *actor = *handle;
    s16 key = actor->id;
    s32 i;

    for (i = 0; i < ENEMY_DATA_CAPACITY; i++) {
        if (key == enemy_data_table.entries[i].key) {
            break;
        }
    }

    if (i != ENEMY_DATA_CAPACITY) {
        actor->data_handle = enemy_data_table.entries[i].data_handle;
        actor->awaiting_data = 1;
        actor->data_slot = i + 1;

        return;
    }

    for (i = 0; i < ENEMY_DATA_CAPACITY; i++) {
        if (enemy_data_table.entries[i].key == -1) {
            break;
        }
    }

    /* also when no entry is free (i == ENEMY_DATA_CAPACITY): past the table */
    enemy_data_table.entries[i].key = key;
    enemy_data_table.entries[i].loaded = 0;
    enemy_data_table.entries[i].lz_pending = 0;
    actor->data_handle = 0;
    actor->awaiting_data = 1;
    actor->data_slot = i + 1;
}
