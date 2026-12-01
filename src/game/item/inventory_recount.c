#include "game/item.h"

typedef struct {
    u8 pad[0xA2];
    u8 a;
    u8 b;
    u8 c[2];
} St;

ItemDefinition *Item_GetTable(void);
void *PlayerData_Get(void);

void Inventory_Recount(void) {
    ItemDefinition *it;
    u8 *s;
    s32 i;
    s32 t;

    it = Item_GetTable();
    s = PlayerData_Get();
    for (i = 0; i < 10; i++) {
        t = ((s16 *)s)[i + 0x40];
        if ((u32)(t + 1) > 1) {
            if (i == 9 && it[t].xA == 0 && it[t].x29 == 5) {
                if ((s32)((St *)(s + t * 4))->a <= 0 && (s32)((St *)(s + t * 4))->b <= 0) {
                    ((s16 *)s)[i + 0x40] = -1;
                }
            } else if ((s32)((St *)(s + t * 4))->a <= 0) {
                ((s16 *)s)[i + 0x40] = -1;
            }
        }
    }
}
