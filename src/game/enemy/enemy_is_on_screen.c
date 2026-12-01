#include "game/enemy.h"
#include "sdk/libvu0.h"
#include "sdk/math.h"

typedef struct {
    MapObjArea *table;
} ScreenSizeHeader;

typedef struct {
    u8 pad00[0x198];
    Vec *position;
} PositionState;

static inline MapSpawn *getScreenSizeEntry(ScreenSizeHeader *header, u16 index) {
    return header ? &header->table->spawns[index] : NULL;
}

static inline void getScreenSize(Actor *actor, f32 *outWidth, f32 *outHeight) {
    f32 width = 4000.0f;
    f32 height = 4000.0f;

    if (!actor->flags5A1.f.b3) {
        MapSpawn *entry = getScreenSizeEntry((ScreenSizeHeader *)actor->unk4A8, actor->unk4AC);

        if (entry) {
            width = u2f(entry->width);
            height = u2f(entry->height);
        }
    }
    if (outWidth) {
        *outWidth = width;
    }
    if (outHeight) {
        *outHeight = height;
    }
}

u8 Enemy_IsOnScreen(Actor *actor, f32 *out) {
    u8 visible = 0;
    Vec offset;
    f32 width = 0.0f;
    f32 height = 0.0f;
    f32 horizontal, vertical;
    f32 heightRatio, widthRatio;

    getScreenSize(actor, &width, &height);
    sceVu0CopyVector(&offset, &actor->x660);
    sceVu0SubVector(&offset, ((PositionState *)actor->unk518)->position, &offset);
    vertical = offset.y;
    if (vertical < 0.0f) {
        vertical = -vertical;
    }
    offset.y = 0.0f;
    horizontal = sqrtf(sceVu0InnerProduct(&offset, &offset));
    if (out) {
        out[0] = horizontal;
        out[1] = vertical;
        out[2] = width;
        out[3] = height;
    }
    if (vertical < height && horizontal < width) {
        visible = 1;
    }
    heightRatio = vertical / height;
    widthRatio = horizontal / width;
    if (widthRatio < heightRatio) {
        widthRatio = heightRatio;
    }
    actor->unk6BC = widthRatio;
    return visible;
}

void Enemy_GetScreenSize(Actor *actor, f32 *outWidth, f32 *outHeight) {
    getScreenSize(actor, outWidth, outHeight);
}
