#include "game/item.h"

ItemDefinition *Item_GetTable(void);

s32 Item_GetMotionId(s16 i) {
    ItemDefinition *e = Item_GetTable();

    if (i >= 0 && i <= 0x3FF) {
        return e[i].x4;
    }
    return 0;
}
