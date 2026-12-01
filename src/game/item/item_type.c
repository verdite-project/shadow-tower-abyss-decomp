#include "game/item.h"

ItemDefinition *Item_GetTable(s16 i);

u16 Item_GetType(s16 i) {
    ItemDefinition *e = Item_GetTable(i);

    if (i == -1) {
        return 0;
    }
    return e[i].x20;
}
