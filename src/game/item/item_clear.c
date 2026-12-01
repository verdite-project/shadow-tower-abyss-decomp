#include "common.h"
#include "game/save.h"

static inline StockEntry *get(s16 i) {
    if (0 > i || i >= 0x400) {
        return NULL;
    }
    return &save_data_00201DC0->stock[i];
}

void Item_ClearNewFlag(s16 i) {
    StockEntry *e = get(i);

    if (e != NULL && e->stock != 0) {
        if (e->state == 1 || e->state == 3) {
            e->stock = 0;
            e->durability = 0;
            e->wear = 0;
            e->rounds = 0;
            e->deposit = 0;
            e->state = 0;
        }
    }
}
