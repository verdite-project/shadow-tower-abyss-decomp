#include "game/core.h"
#include "game/data.h"
#include "actor.h"

typedef struct {
    volatile s32 v;
    s8 pad[0x24];
} E;

void Pool_Free(void *, void *);

extern u8 enemy_data_tbl_004A43B0[0x10];
extern u8 enemy_manager_bss_004A43B4[];
extern u8 enemy_manager_bss_004A43B8[];
extern u8 enemy_manager_bss_004A43BC[];
extern u8 enemy_manager_bss_004A43C8[];
extern u8 enemy_manager_bss_004A43CC[];
extern u8 enemy_manager_bss_004A43D0[0x170];

void EnemyMgr_FreeSlot(Actor **arg0) {
    s16 idx;
    E *p;

    idx = ((Actor *)*arg0)->data_slot - 1;
    ((E *)enemy_manager_bss_004A43BC)[idx].v--;
    if (((E *)enemy_manager_bss_004A43BC)[idx].v <= 0) {
        if (enemy_mgr_update_sdata_00201DA8 == idx &&
                ((E *)enemy_manager_bss_004A43B4)[idx].v == 0) {
            p = &((E *)enemy_manager_bss_004A43C8)[idx];
            if (p->v != 0) {
                Pool_Free((void *)(enemy_list_sbss_00202278), (void *)(p->v));
                p->v = 0;
            }
            if (enemy_mgr_update_sdata_00201DA8 != -1 &&
                    ((E *)enemy_manager_bss_004A43B8)[enemy_mgr_update_sdata_00201DA8].v != 0) {
                Task_RunWrap(((E *)enemy_manager_bss_004A43B8)[enemy_mgr_update_sdata_00201DA8].v);
                ((E *)enemy_manager_bss_004A43B8)[enemy_mgr_update_sdata_00201DA8].v = 0;
            }
            enemy_mgr_update_sdata_00201DA8 = -1;
        }
        ((E *)enemy_manager_bss_004A43B4)[idx].v = 0;
        ((E *)enemy_data_tbl_004A43B0)[idx].v = -1;
        ((E *)enemy_manager_bss_004A43CC)[idx].v = 0;
        ((E *)enemy_manager_bss_004A43D0)[idx].v = 0;
    }
}

/* .bss */
u8 enemy_manager_bss_004A4540[0x30];
u8 enemy_manager_bss_004A43D0[0x170];
u8 enemy_manager_bss_004A43C0[0x10];
u8 enemy_data_tbl_004A43B0[0x10];
