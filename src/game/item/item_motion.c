#include "game/item.h"

s32 Item_GetMotionId(s16 i) {
    ItemDefinition *e = Item_GetTable();

    if (i >= 0 && i <= 0x3FF) {
        return e[i].weight;
    }
    return 0;
}
