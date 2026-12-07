#include "game/save.h"
#include "game/item_id.h"

void Item_ClearNewFlag(s16 item_id) {
    StockEntry *slot = Inventory_GetSlotInline(item_id);

    if (slot != NULL && slot->stock != 0) {
        if (slot->state == STOCK_STATE_LISTED || slot->state == STOCK_STATE_NEW) {
            slot->stock = 0;
            slot->durability = 0;
            slot->wear = 0;
            slot->rounds = 0;
            slot->deposit = 0;
            slot->state = STOCK_STATE_UNLISTED;
        }
    }
}
