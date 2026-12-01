#include "game/enemy.h"

extern volatile EnemyDataTable enemy_data_tbl_004A43B0;

/* Retail also writes these three words when the search exhausts all eleven
 * entries. The first two land in the table's trailing storage and the third
 * lands at byte 0x18 of the following enemy list. */
static inline volatile s32 *slotWord(volatile s32 *firstWord, u32 index) {
    return (volatile s32 *)((u32)firstWord + index * sizeof(EnemyDataEntry));
}

void EnemyMgr_ReleaseData(Actor **handle) {
    Actor *data = *handle;
    s16 key = data->id;
    s32 i;

    for (i = 0; i < ENEMY_DATA_CAPACITY; i++) {
        if (key == enemy_data_tbl_004A43B0.entries[i].key) {
            break;
        }
    }
    if (i != ENEMY_DATA_CAPACITY) {
        data->data_handle = enemy_data_tbl_004A43B0.entries[i].dataHandle;
        data->h1 = 1;
        data->data_slot = i + 1;
        return;
    }
    for (i = 0; i < ENEMY_DATA_CAPACITY; i++) {
        if (enemy_data_tbl_004A43B0.entries[i].key == -1) {
            break;
        }
    }
    *slotWord(&enemy_data_tbl_004A43B0.entries[0].key, i) = key;
    *slotWord(&enemy_data_tbl_004A43B0.entries[0].loaded, i) = 0;
    *slotWord(&enemy_data_tbl_004A43B0.entries[0].transferPending, i) = 0;
    data->data_handle = 0;
    data->h1 = 1;
    data->data_slot = i + 1;
}
