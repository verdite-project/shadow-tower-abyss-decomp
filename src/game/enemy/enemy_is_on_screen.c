#include "game/enemy.h"

typedef struct {
    u8 pad00[0x22];
    u16 width;
    u16 height;
    u8 pad26[0x54 - 0x26];
} ScreenSizeEntry;

typedef struct {
    u8 pad00[0x13C];
    ScreenSizeEntry *entries;
} ScreenSizeTable;

typedef struct {
    ScreenSizeTable *table;
} ScreenSizeHeader;

typedef struct {
    u8 pad00[0x198];
    Vec *position;
} PositionState;

void sceVu0CopyVector(Vec *, void *);
void sceVu0SubVector(Vec *, Vec *, Vec *);
f32 sceVu0InnerProduct(Vec *, Vec *);
f32 sqrtf(f32);

static inline f32 unsignedToFloat(u32 value) {
    return value;
}

static inline ScreenSizeEntry *getScreenSizeEntry(ScreenSizeHeader *header, u16 index) {
    return header ? &header->table->entries[index] : NULL;
}

static inline void getScreenSize(Actor *actor, f32 *outWidth, f32 *outHeight) {
    f32 width = 4000.0f;
    f32 height = 4000.0f;

    if (!actor->flags5A1.f.b3) {
        ScreenSizeEntry *entry = getScreenSizeEntry((ScreenSizeHeader *)actor->unk4A8, actor->unk4AC);
        if (entry) {
            width = unsignedToFloat(entry->width);
            height = unsignedToFloat(entry->height);
        }
    }
    if (outWidth) {
        *outWidth = width;
    }
    if (outHeight) {
        *outHeight = height;
    }
}

u8 Enemy_IsOnScreen_0_0013FCC0(Actor *actor, f32 *out) {
    u8 visible = 0;
    Vec offset;
    f32 width = 0.0f;
    f32 height = 0.0f;
    f32 horizontal, vertical;
    f32 heightRatio, widthRatio;

    getScreenSize(actor, &width, &height);
    sceVu0CopyVector(&offset, &actor->pad60C[0x54]);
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

void Enemy_GetScreenSize_0_0013FEB0(Actor *actor, f32 *outWidth, f32 *outHeight) {
    getScreenSize(actor, outWidth, outHeight);
}
