#include "game/core.h"
#include "game/mdl.h"
#include "game/ui_types.h"
#include "game/ui.h"
#include "game/gfx.h"
#include "game/math.h"
#include "sdk/string.h"
#include "sdk/stdio.h"
#include "sdk/math.h"
#include "game/item.h"
#include "game/player.h"

#ifdef __clang__
/* Retail passes arguments its format strings do not use. */
#pragma clang diagnostic ignored "-Wformat-extra-args"
#endif

#define PACK_CHANNEL(channel, index)                            \
    do {                                                        \
        if ((channel) < 0)                                      \
            (channel) = 0;                                      \
        if ((channel) > 255)                                    \
            (channel) = 255;                                    \
        color.b[index] = ((channel) >> 1) | ((channel) >= 128); \
    } while (0)

UiSprite item_image_small_sprites[10];
UiColor ui_elem_colors[12];
ImageSlot *item_image_small_slots[12];
UiSprite ui_image_sprite;
UiElem menu_image_elem;
UiElem menu_item_image_elem;
f32 menu_status_alpha[8];
s32 menu_stat_diff_alpha[16];
s32 menu_stat_value_alpha[16];
s32 menu_stat_diff[16];
s32 menu_stat_value[16];
char menu_text_buf[256];
f32 menu_cursor_target_x;
f32 menu_cursor_target_y;
f32 menu_cursor2_target_x;
f32 menu_cursor2_target_y;
ImageSlot *ui_image_slot;
UiColor ui_image_color;
f32 ui_side_arrow_phase;
f32 ui_scroll_bar_pos_b;
f32 menu_cursor2_y;
f32 menu_cursor2_x;
f32 menu_cursor_y;
f32 menu_cursor_x;
f32 menu_cursor_spin_speed;
f32 menu_cursor_spin;
f32 slot_cursor_phase;
s32 menu_mp_diff;
s32 menu_hp_diff;
s32 menu_status_shown;
s32 menu_status_fading;

void Ui_DrawElem(UiElem *elem, UiSpriteGroup *group) {
    UiColor color;
    f32 pos[4];
    Mtx2 identity;
    Mtx2 rotation;
    Mtx2 transform;
    u32 i;
    s16 red, green, blue, alpha;

    for (i = 0; i < group->count; i++) {
        red = elem->color.c.r;
        green = elem->color.c.g;
        blue = elem->color.c.b;
        alpha = elem->color.c.a;
        PACK_CHANNEL(red, 0);
        PACK_CHANNEL(green, 1);
        PACK_CHANNEL(blue, 2);
        PACK_CHANNEL(alpha, 3);
        {
            UiSprite *sprite = &group->sprites[i];
            f32 scaled_left, scaled_top, scaled_right, scaled_bottom;
            f32 stretch_x = elem->scale_x;
            f32 stretch_y = elem->scale_y;
            f32 zoom_y = elem->zoom_y;
            f32 zoom_x = elem->zoom_x;
            f32 left = sprite->rect[0];
            f32 top = sprite->rect[1];
            f32 right = sprite->rect[2];
            f32 bottom = sprite->rect[3];

            scaled_left = stretch_x * (left * zoom_x);
            scaled_top = stretch_y * (top * zoom_y);
            scaled_right = stretch_x * (right * zoom_x);
            scaled_bottom = stretch_y * (bottom * zoom_y);
            pos[0] = scaled_left + elem->ofs_x;
            pos[1] = scaled_top + elem->ofs_y;
            pos[2] = scaled_right + elem->ofs_x;
            pos[3] = scaled_bottom + elem->ofs_y;
        }
        identity = ui_elem_identity;
        Mtx2_Rotate(&rotation, elem->angle);
        Mtx2_Mul(&transform, &identity, &rotation);
        transform.x = elem->x;
        transform.y = elem->y;
        Ui_DrawSprite(group->sprites[i].tex, pos, group->sprites[i].uv.v, &color, &transform,
                group->sprites[i].mode);
    }
}

static void MenuProc_DrawItemImage(UiSpriteDraw *s, s32 id, u32 mode);
static void MenuProc_DrawSlotCursor(UiSpriteDraw *s, s32 elem_id, u32 mode, u32 slot);
static void MenuProc_DrawHpMp(UiSpriteDraw *s, s32 elem_id, u32 mode, s16 *hp_mp);
static void MenuProc_DrawItemStats(UiSpriteDraw *s, s32 elem_id, u32 mode, s32 id);
static void MenuProc_DrawWeight(UiSpriteDraw *s, s32 elem_id, u32 mode, ActorCtl *ctl);

Mtx2 stat_value_mtx_a = { { 1.0f, 0.0f, 0.0f, 1.0f }, 0.0f, 0.0f };
Mtx2 stat_value_mtx_b = { { 1.0f, 0.0f, 0.0f, 1.0f }, 0.0f, 0.0f };
Mtx2 stat_value_mtx_c = { { 1.0f, 0.0f, 0.0f, 1.0f }, 0.0f, 0.0f };
const char *status_names[] = { "Poison", "Paralyze", "Darkness", "Gravity", "Curse", "Seal", 0, 0 };
Mtx2 weight_mtx = { { 1.0f, 0.0f, 0.0f, 1.0f }, 0.0f, 0.0f };
Mtx2 hp_mp_mtx = { { 1.0f, 0.0f, 0.0f, 1.0f }, 0.0f, 0.0f };
Qword menu_frame_track[] = { { .f = { 615.0f, 275.0f, 619.0f, 399.0f } } };
Mtx2 slot_cursor_mtx = { { 1.0f, 0.0f, 0.0f, 1.0f }, 0.0f, 0.0f };
Mtx2 item_stats_mtx = { { 1.0f, 0.0f, 0.0f, 1.0f }, 0.0f, 0.0f };
s32 item_image_small_ids[12] = { -0x1 };

void Ui_DrawSideArrows(s32 x0, s32 y0, s32 x1, s32 y1, f32 u0, f32 u1, f32 alpha) {
    Mtx2 m = { { 1.0f, 0.0f, 0.0f, 1.0f }, 0.0f, 0.0f };
    UiColor col;
    UiSprite *sprite;

    sprite = MenuLayout_GetGroups(LAYOUT_RES)[16].sprites;
    col.c.r = 0x80;
    col.c.g = 0x80;
    col.c.b = 0x80;
    ui_side_arrow_phase += 0.1f;
    col.c.a = alpha / 2.0f;
    m.x = (f32)x0 + 6.0f * sinf(ui_side_arrow_phase);
    m.y = (f32)y0;
    Ui_DrawSprite(sprite->tex, sprite->rect, sprite->uv.v, &col, &m, 0);
    m.x = (f32)x1 - 6.0f * sinf(ui_side_arrow_phase);
    m.y = (f32)y1;
    Ui_DrawSprite(sprite->tex, sprite->rect, sprite->uv.v, &col, &m, 1);
}

static void Ui_DrawScrollBarB(f32 *track, s32 first, s32 last, s32 row) {
    UiColor col;
    f32 body[4];
    f32 top[4];
    f32 bottom[4];
    f32 thumb_h, row_step, track_h;
    UiSpriteGroup *groups;
    Texture *tex;

    groups = MenuLayout_GetGroups(LAYOUT_RES);
    col.w = 0x80404040;
    if (last != 0) {
        track_h = track[3] - track[1];
        thumb_h = 1.0f / (f32)(last - (first - 1));
        thumb_h *= track_h;
        if (first == last) {
            ui_scroll_bar_pos_b = 0.0f;
        } else {
            row_step = thumb_h;
            if (thumb_h < 10.0f) {
                thumb_h = 10.0f;
                row_step = (track_h - 10.0f) / (f32)(last - first);
            }

            if (last < row + first) {
                ui_scroll_bar_pos_b = row_step * (f32)(last - first);
            } else {
                if (row < 0) {
                    row = 0;
                }

                ui_scroll_bar_pos_b = (f32)row * row_step;
            }
        }

        top[0] = track[0];
        top[1] = ui_scroll_bar_pos_b + track[1];
        top[2] = track[2];
        top[3] = 4.0f + (ui_scroll_bar_pos_b + track[1]);
        body[0] = track[0];
        body[1] = 4.0f + (ui_scroll_bar_pos_b + track[1]);
        body[2] = track[2];
        body[3] = thumb_h + (ui_scroll_bar_pos_b + track[1]);
        bottom[0] = track[0];
        bottom[1] = thumb_h + (ui_scroll_bar_pos_b + track[1]);
        bottom[2] = track[2];
        bottom[3] = thumb_h + (4.0f + (ui_scroll_bar_pos_b + track[1]));
        Text_DrawGlyphs(TEXT_GLYPHS_PLAIN);
        tex = groups[13].sprites[0].tex;
        Ui_DrawSpriteRotated(tex, top, groups[13].sprites[0].uv.v, &col, 0.0f, 0);
        Ui_DrawSpriteRotated(tex, body, groups[13].sprites[1].uv.v, &col, 0.0f, 0);
        Ui_DrawSpriteRotated(tex, bottom, groups[13].sprites[2].uv.v, &col, 0.0f, 0);
    }
}

static void Ui_DrawItemImageSmall(UiElem *elem, s32 slot, s32 mode) {
    /* Retail puts this local in a 16-byte aligned stack slot. */
    UiSpriteGroup group __attribute__((aligned(16))) = { 0 };
    UiSprite *sprite;
    UiColor *col;

    sprite = &item_image_small_sprites[slot];
    sprite->mode = mode;
    group.count = 1;
    col = &ui_elem_colors[slot];
    group.sprites = sprite;
    elem->zoom_x = 1.0f;
    elem->zoom_y = 1.0f;
    col->c.r = 0xFF;
    ui_elem_colors[slot].c.g = 0xFF;
    ui_elem_colors[slot].c.b = 0xFF;
    if (ui_elem_colors[slot].c.a > 208) {
        ui_elem_colors[slot].c.a = 0xFF;
    } else {
        ui_elem_colors[slot].c.a += 0x20;
    }

    elem->color = ui_elem_colors[slot];
    if (sprite->tex != 0) {
        Ui_DrawElem(elem, &group);
    } else {
        ui_elem_colors[slot].w = 0;
    }
}

static inline ImageSlot **Ui_ItemImageSmallSlot(s32 i) {
    return &item_image_small_slots[i];
}

void Ui_LoadItemImageSmall(s32 id, s32 slot) {
    UiSprite *sprite;
    ImageSlot *loader;
    MemPoolBlock *image;
    s32 *cur_id;
    ImageSlot **loader_p;

    sprite = &item_image_small_sprites[slot];
    if (id <= 0) {
        loader_p = Ui_ItemImageSmallSlot(slot);
        if (*loader_p != NULL && (*loader_p)->used) {
            if (sprite->tex != 0) {
                Tex_Release(sprite->tex);
                sprite->tex = 0;
                item_image_small_ids[slot] = -1;
                *loader_p = NULL;
            }
        }

        return;
    }

    cur_id = &item_image_small_ids[slot];
    if (id != *cur_id) {
        loader_p = Ui_ItemImageSmallSlot(slot);
        loader = *loader_p;
        if (loader != NULL && loader->loading) {
            return;
        }

        *cur_id = id;
        if (loader != NULL && loader->used) {
            if (sprite->tex != 0) {
                Tex_Release(sprite->tex);
                sprite->tex = 0;
            }
        }

        {
            char path[256] = { 0 };

            sprintf(path, "item/imgs%04d.tdc", *cur_id);
            *loader_p = ImageLoader_Request(path, slot);
        }
        sprite->rect[0] = 4.0f;
        sprite->rect[1] = 4.0f;
        sprite->rect[2] = 50.0f;
        sprite->rect[3] = 50.0f;
        sprite->uv.v[0] = 0.0f;
        sprite->uv.v[1] = 0.0f;
        sprite->uv.v[2] = 64.0f;
        sprite->uv.v[3] = 64.0f;
    }

    loader_p = Ui_ItemImageSmallSlot(slot);
    loader = *loader_p;
    if (loader != NULL && !loader->loading && !loader->used && loader->ready) {
        char name[16];

        sprintf(name, ("imgs%04d"), *cur_id);
        if ((image = (*loader_p)->image) != 0) {
            sprite->tex = Tex_Find(Tex_HashName(name), image);
            (*(ImageSlot **)((s8 *)item_image_small_slots + slot * 4))->used = 1;
        }
    }
}

void Ui_DrawImage(UiElem *elem) {
    /* Retail puts this local in a 16-byte aligned stack slot. */
    UiSpriteGroup group __attribute__((aligned(16))) = { 0 };

    if (ui_image_sprite.tex != 0) {
        if (ui_image_color.c.a > 0xD0) {
            ui_image_color.c.a = 0xFF;
        } else {
            ui_image_color.c.a += 0x20;
        }

        group.count = 1;
        group.sprites = &ui_image_sprite;
        elem->zoom_x = 1.0f;
        elem->zoom_y = 1.0f;
        ui_image_color.c.r = 0xFF;
        ui_image_color.c.g = 0xFF;
        ui_image_color.c.b = 0xFF;
        elem->color.c.r = ui_image_color.c.r;
        elem->color.c.g = ui_image_color.c.g;
        elem->color.c.b = ui_image_color.c.b;
        elem->color.c.a = (ui_image_color.c.a * elem->color.c.a) / 128;
        Ui_DrawElem(elem, &group);

        return;
    }

    ui_image_color.w = 0;
}

void Ui_LoadMapSheet(s32 sheet) {
    MemPoolBlock *image;

    if (sheet <= 0) {
        if ((ui_image_slot != NULL) && ui_image_slot->used && (ui_image_sprite.tex != 0)) {
            Tex_Release(ui_image_sprite.tex);
            ui_image_sprite.tex = 0;
            ui_map_sheet_id = -1;
        }

        return;
    }

    if (ui_map_sheet_id != sheet) {
        if (ui_image_slot != NULL && ui_image_slot->loading) {
            return;
        }

        if ((ui_image_slot != NULL) && ui_image_slot->used && (ui_image_sprite.tex != 0)) {
            Tex_Release(ui_image_sprite.tex);
            ui_image_sprite.tex = 0;
        }

        ui_map_sheet_id = sheet;
        ui_char_image_id = -1;
        ui_item_image_id = -1;
        ui_area_image_id = -1;
        {
            char path[256] = { 0 };

            sprintf(path, "mapsheet/ms%04d.tdc", ui_map_sheet_id);
            ui_image_slot = ImageLoader_Request(path, 10);
            ui_image_sprite.rect[0] = 0.0f;
            ui_image_sprite.rect[1] = 0.0f;
            ui_image_color.w = 0;
            ui_image_sprite.rect[2] = 256.0f;
            ui_image_sprite.rect[3] = 256.0f;
            ui_image_sprite.uv.v[0] = 0.0f;
            ui_image_sprite.uv.v[1] = 0.0f;
            ui_image_sprite.uv.v[2] = 256.0f;
            ui_image_sprite.uv.v[3] = 256.0f;
        }
    }

    {
        char name[16];

        if (ui_image_slot != NULL) {
            if (!ui_image_slot->loading && !ui_image_slot->used && ui_image_slot->ready) {
                sprintf(name, "ms%04d", ui_map_sheet_id);
                image = ui_image_slot->image;
                if (image != 0) {
                    ui_image_sprite.tex = Tex_Find(Tex_HashName(name), image);
                    ui_image_slot->used = 1;
                }
            }
        }
    }
}

void Ui_LoadAreaImage(s32 area) {
    MemPoolBlock *image;

    if (area <= 0) {
        if ((ui_image_slot != NULL) && ui_image_slot->used && (ui_image_sprite.tex != 0)) {
            Tex_Release(ui_image_sprite.tex);
            ui_image_sprite.tex = 0;
            ui_area_image_id = -1;
        }

        return;
    }

    if (ui_area_image_id != area) {
        if (ui_image_slot != NULL && ui_image_slot->loading) {
            return;
        }

        if ((ui_image_slot != NULL) && ui_image_slot->used && (ui_image_sprite.tex != 0)) {
            Tex_Release(ui_image_sprite.tex);
            ui_image_sprite.tex = 0;
        }

        ui_area_image_id = area;
        ui_char_image_id = -1;
        ui_item_image_id = -1;
        ui_map_sheet_id = -1;
        {
            char path[256] = { 0 };

            sprintf(path, "area/m%04d.tdc", ui_area_image_id);
            ui_image_slot = ImageLoader_Request(path, 10);
            ui_image_sprite.rect[0] = 0.0f;
            ui_image_sprite.rect[1] = 0.0f;
            ui_image_color.w = 0;
            ui_image_sprite.rect[2] = 128.0f;
            ui_image_sprite.rect[3] = 128.0f;
            ui_image_sprite.uv.v[0] = 0.0f;
            ui_image_sprite.uv.v[1] = 0.0f;
            ui_image_sprite.uv.v[2] = 128.0f;
            ui_image_sprite.uv.v[3] = 128.0f;
        }
    }

    {
        char name[16];

        if (ui_image_slot != NULL) {
            if (!ui_image_slot->loading && !ui_image_slot->used && ui_image_slot->ready) {
                sprintf(name, "m%04d", ui_area_image_id);
                image = ui_image_slot->image;
                if (image != 0) {
                    ui_image_sprite.tex = Tex_Find(Tex_HashName(name), image);
                    ui_image_slot->used = 1;
                }
            }
        }
    }
}

void Ui_LoadCharImage(s32 id) {
    MemPoolBlock *image;

    if (id == -1 || id == 0) {
        if (ui_image_slot && ui_image_slot->used && ui_image_sprite.tex) {
            Tex_Release(ui_image_sprite.tex);
            ui_image_sprite.tex = 0;
            ui_char_image_id = -1;
        }

        return;
    }

    if (ui_char_image_id != id) {
        if (ui_image_slot && ui_image_slot->loading) {
            return;
        }

        if (ui_image_slot && ui_image_slot->used && ui_image_sprite.tex) {
            Tex_Release(ui_image_sprite.tex);
            ui_image_sprite.tex = 0;
        }

        ui_char_image_id = id;
        ui_area_image_id = -1;
        ui_item_image_id = -1;
        ui_map_sheet_id = -1;
        {
            char path[256] = { 0 };

            sprintf(path, ("chrimg/cimg%04d.tdc"), ui_char_image_id);
            ui_image_slot = ImageLoader_Request((char *)path, 10);
            ui_image_sprite.rect[0] = 0.0f;
            ui_image_sprite.rect[1] = 0.0f;
            ui_image_color.w = 0;
            ui_image_sprite.rect[2] = 128.0f;
            ui_image_sprite.rect[3] = 128.0f;
            ui_image_sprite.uv.v[0] = 0.0f;
            ui_image_sprite.uv.v[1] = 0.0f;
            ui_image_sprite.uv.v[2] = 128.0f;
            ui_image_sprite.uv.v[3] = 128.0f;
        }
    }

    if (ui_image_slot && !ui_image_slot->loading && !ui_image_slot->used && ui_image_slot->ready) {
        char name[16];

        sprintf(name, ("cimg%04d"), ui_char_image_id);
        image = ui_image_slot->image;
        if (image) {
            ui_image_sprite.tex = Tex_Find(Tex_HashName(name), image);
            ui_image_slot->used = 1;
        }
    }
}

void Ui_LoadItemImage(s32 id) {
    MemPoolBlock *image;

    if (id == -1 || id == 0) {
        if ((ui_image_slot != NULL) && ui_image_slot->used && (ui_image_sprite.tex != 0)) {
            Tex_Release(ui_image_sprite.tex);
            ui_image_sprite.tex = 0;
            ui_item_image_id = -1;
        }

        return;
    }

    if (ui_item_image_id != id) {
        if (ui_image_slot != NULL && ui_image_slot->loading) {
            return;
        }

        if ((ui_image_slot != NULL) && ui_image_slot->used && (ui_image_sprite.tex != 0)) {
            Tex_Release(ui_image_sprite.tex);
            ui_image_sprite.tex = 0;
        }

        ui_item_image_id = id;
        ui_area_image_id = -1;
        ui_char_image_id = -1;
        ui_map_sheet_id = -1;
        {
            char path[256] = { 0 };

            sprintf(path, "item/img%04d.tdc", ui_item_image_id);
            ui_image_slot = ImageLoader_Request(path, 10);
            ui_image_sprite.rect[0] = 0.0f;
            ui_image_sprite.rect[1] = 0.0f;
            ui_image_color.w = 0;
            ui_image_sprite.rect[2] = 128.0f;
            ui_image_sprite.rect[3] = 128.0f;
            ui_image_sprite.uv.v[0] = 0.0f;
            ui_image_sprite.uv.v[1] = 0.0f;
            ui_image_sprite.uv.v[2] = 128.0f;
            ui_image_sprite.uv.v[3] = 128.0f;
        }
    }

    {
        char name[16];

        if (ui_image_slot != NULL) {
            if (!ui_image_slot->loading && !ui_image_slot->used && ui_image_slot->ready) {
                sprintf(name, "img%04d", ui_item_image_id);
                image = ui_image_slot->image;
                if (image != 0) {
                    ui_image_sprite.tex = Tex_Find(Tex_HashName(name), image);
                    ui_image_slot->used = 1;
                }
            }
        }
    }
}

s32 Ui_IsImageLoading(void) {
    if (ui_image_slot == NULL) {
        return 0;
    }

    goto test;
one:

    return 1;
test:
    if (ui_image_slot->loading) {
        goto one;
    }

    ui_item_image_id = -1;
    ui_char_image_id = -1;
    ui_area_image_id = -1;
    ui_map_sheet_id = -1;

    return 0;
}

void Menu_DrawItemStatsRing(s32 item_id, f32 angle) {
    u32 i;
    UiList *list;
    UiSpriteGroup *groups;
    UiElem elem;

    list = MenuLayout_Get(LAYOUT_MAIN)->lists[5];
    groups = MenuLayout_GetGroups(LAYOUT_MAIN);
    Text_DrawGlyphs(TEXT_GLYPHS_PLAIN);
    for (i = 0; i < list->count; i++) {
        elem = list->elems[i];
        {
            VecXZ center = { 0 };
            f32 dist, dx, dz, elem_ang, turned;
            f32 ox, oz;
            f32 fx, fz;

            center.x = 735.0f;
            center.z = 129.0f;
            fx = elem.x;
            fz = elem.y;
            ox = fx - 735.0f;
            oz = fz - 129.0f;
            dist = sqrtf(ox * ox + oz * oz);
            dx = fx - center.x;
            dz = fz - center.z;
            if (dx == 0.0f) {
                elem_ang = 0.0f;
            } else {
                elem_ang = atanf(dx / dz);
            }

            if (dz < 0.0f) {
                elem_ang += 3.141592f;
            }

            turned = elem_ang + angle;
            elem.x = 735.0f + dist * sinf(turned);
            elem.y = 129.0f + dist * cosf(turned);
        }
        Ui_DrawList(&elem, &groups[list->elems[i].group], MenuProc_DrawItemStats, item_id);
    }
}

static inline void MenuProc_DrawStatText(
        const char *str, f32 x, f32 y, UiColor *col, TextParam *param) {
    if (str == 0) {
        return;
    }

    TextParam_Init(param, str, strlen(str));
    param->width_scale = 1.0f;
    param->align = TEXT_ALIGN_LEFT;
    param->scale = 0.9f;
    param->fade_time = 4096.0f;
    param->x = x;
    param->y = y;
    Text_Render(param, *col);
}

static void MenuProc_DrawItemStats(UiSpriteDraw *s, s32 elem_id, u32 mode, s32 id) {
    Mtx2 m;
    TextParam dur_param;
    TextParam max_param;
    TextParam weight_param;
    UiColor dur_col;
    UiColor weight_col;
    UiColor max_col;
    UiSprite *sprite;
    ItemDefinition *item;
    s32 k;

    m = item_stats_mtx;
    if (mode < 600) {
        m.x = s->x;
        m.y = s->y;
        if (mode == 0) {
            s->color.b[0] = 0x40;
            s->color.b[1] = 0x40;
            s->color.b[2] = 0x40;
        }

        Ui_DrawSprite(s->tex, s->rect.f, s->uv.v, &s->color, &m, mode);

        return;
    }

    switch (mode) {
    case 0x259:
        break;
    case 0x25A:
        break;
    case 0x25B:
        sprite = &MenuLayout_GetGroups(LAYOUT_RES)[10].sprites[16];
        m.x = s->left;
        m.y = s->top;
        Ui_DrawSprite(sprite->tex, sprite->rect, sprite->uv.v, &s->color, &m, 0);
        break;
    case 0x25C:
        sprite = &MenuLayout_GetGroups(LAYOUT_RES)[11].sprites[16];
        m.x = s->left;
        m.y = s->top;
        Ui_DrawSprite(sprite->tex, sprite->rect, sprite->uv.v, &s->color, &m, 0);
        break;
    case 0x25D:
        if (id > 0) {
            Item_GetMaxDurability(id);
            Inventory_GetEntry(id);
            if (Item_IsDurabilityLow(id, 0)) {
                dur_col.w = 0x80404080;
            } else {
                dur_col.w = 0x80808080;
            }

            sprintf(menu_text_buf, ("%3d"), Inventory_GetEntry(id)->durability);
            k = (s16)id;
            if (Item_GetCategory(k) == ITEM_CATEGORY_CONSUMABLE) {
                strcpy(menu_text_buf, ("---"));
            } else if (Item_GetCategory(k) == ITEM_CATEGORY_ARMOUR) {
                switch (Item_GetTable()[id].type) {
                case ARMOUR_BRACELET:
                case ARMOUR_AMULET:
                    strcpy(menu_text_buf, ("---"));
                }
            }

            MenuProc_DrawStatText(menu_text_buf, s->left, s->top, &dur_col, &dur_param);
        }

        break;
    case 0x25E:
        if (id > 0) {
            k = Item_GetMaxDurability(id);
            max_col.w = 0x80808080;
            if (k == 0) {
                strcpy(menu_text_buf, ("/---"));
            } else {
                sprintf(menu_text_buf, ("/%3d"), k);
            }

            MenuProc_DrawStatText(menu_text_buf, s->left, s->top, &max_col, &max_param);
        }

        break;
    case 0x25F:
        sprite = &MenuLayout_GetGroups(LAYOUT_RES)[10].sprites[17];
        m.x = s->left;
        m.y = s->top;
        Ui_DrawSprite(sprite->tex, sprite->rect, sprite->uv.v, &s->color, &m, 0);
        break;
    case 0x260:
        sprite = &MenuLayout_GetGroups(LAYOUT_RES)[11].sprites[17];
        m.x = s->left;
        m.y = s->top;
        Ui_DrawSprite(sprite->tex, sprite->rect, sprite->uv.v, &s->color, &m, 0);
        break;
    case 0x261:
        if (id > 0) {
            item = &Item_GetTable()[id];
            weight_col.w = 0x80808080;
            /* The float to double conversion needs the fptodp state of config/game_cflags.txt. */
            sprintf(menu_text_buf, ("%3.1f"), item->weight / 10.0f);
            MenuProc_DrawStatText(menu_text_buf, s->left, s->top, &weight_col, &weight_param);
        }

        break;
    case 0x2711:
        menu_image_elem.x = s->left;
        menu_image_elem.y = s->top;
        menu_image_elem.scale_x = 1.0f;
        menu_image_elem.scale_y = 1.0f;
        menu_image_elem.color.w = 0x80FFFFFF;
        Ui_DrawImage(&menu_image_elem);
        break;
    }
}

s32 Item_GetMaxDurability(s32 id) {
    s32 max = 0;
    ItemDefinition *item = Item_GetTable() + id;

    if (item == NULL || id == -1) {
        return -1;
    }

    if (item->category == ITEM_CATEGORY_ARMOUR) {
        switch (item->type) {
        case ARMOUR_BRACELET:
        case ARMOUR_AMULET:
            max = 0;
            break;
        default:
            max = item->max_durability;
            break;
        }
    } else if (item->category == ITEM_CATEGORY_WEAPON) {
        max = item->max_durability;
    }

    return max;
}

void Menu_DrawItemImageRing(s8 *arg_in, f32 angle) {
    s32 arg = (sptr)arg_in;
    u32 i;
    UiList *list;
    UiSpriteGroup *groups;
    UiElem elem;
    f32 speed;

    list = MenuLayout_Get(LAYOUT_MAIN)->lists[4];
    groups = MenuLayout_GetGroups(LAYOUT_MAIN);
    Text_DrawGlyphs(TEXT_GLYPHS_PLAIN);
    for (i = 0; i < list->count; i++) {
        elem = list->elems[i];
        {
            VecXZ center = { 0 };
            f32 dist, dx, dz, elem_ang, turned;
            f32 ox, oz;
            f32 fx, fz;

            center.x = 108.0f;
            center.z = 72.0f;
            fx = elem.x;
            fz = elem.y;
            ox = fx - 108.0f;
            oz = fz - 72.0f;
            dist = sqrtf(ox * ox + oz * oz);
            dx = fx - center.x;
            dz = fz - center.z;
            if (dx == 0.0f) {
                elem_ang = 0.0f;
            } else {
                elem_ang = atanf(dx / dz);
            }

            if (dz < 0.0f) {
                elem_ang += 3.141592f;
            }

            turned = elem_ang + angle;
            elem.x = 108.0f + dist * sinf(turned);
            elem.y = 72.0f + dist * cosf(turned);
        }
        Ui_DrawList(
                &elem, &groups[list->elems[i].group], (UiDrawProc *)MenuProc_DrawItemImage, arg);
    }

    Ui_FlushSprites();
    GsPkt_BeginAD();
    GsPkt_SetReg(0x42, 0x48);
    GsPkt_Flush();
    MenuLayout_GetGroups(LAYOUT_RES);
    speed = menu_cursor_spin_speed;
    menu_cursor_spin += speed;
    menu_cursor_spin_speed = speed - (speed - (speed - 1.0f) / 10.0f);
    menu_cursor_x = Approachf(menu_cursor_x, menu_cursor_target_x, 10.0f);
    menu_cursor_y = Approachf(menu_cursor_y, menu_cursor_target_y, 10.0f);
    if (!(fabsf(menu_cursor_target_x - menu_cursor_x) <= 5.0f)) {
        menu_cursor_spin_speed = 0.0f;
    }

    cosf(menu_cursor_spin);
    sinf(menu_cursor_spin);
    menu_cursor2_x = Approachf(menu_cursor2_x, menu_cursor2_target_x, 10.0f);
    menu_cursor2_y = Approachf(menu_cursor2_y, menu_cursor2_target_y, 10.0f);
    cosf(3.14f + menu_cursor_spin);
    sinf(3.14f + menu_cursor_spin);
    Ui_FlushSprites();
    GsPkt_BeginAD();
    GsPkt_SetReg(0x42, 0x44);
    GsPkt_Flush();
}

static void MenuProc_DrawItemImage(UiSpriteDraw *s, s32 id, u32 mode) {
    if (mode >= 500) {
        menu_item_image_elem.x = s->left;
        menu_item_image_elem.y = s->top;
        menu_item_image_elem.scale_x = 1.0f;
        menu_item_image_elem.scale_y = 1.0f;
        menu_item_image_elem.color.w = 0x80FFFFFF;
        switch (mode - 500) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            break;
        case 6:
        case 7:
        case 8:
        case 9:
            menu_item_image_elem.x = 3.0f + s->left;
            menu_item_image_elem.y = 3.0f + s->top;
            break;
        }

        if (mode > 1000) {
            Ui_DrawItemImageSmall(&menu_item_image_elem, mode - 1500, 1);
        } else {
            Ui_DrawItemImageSmall(&menu_item_image_elem, mode - 500, 0);
        }
    }
}

void Menu_DrawSlotCursorRing(s32 slot, f32 angle) {
    u32 i;
    UiList *list;
    UiSpriteGroup *groups;
    UiElem elem;

    list = MenuLayout_Get(LAYOUT_MAIN)->lists[4];
    groups = MenuLayout_GetGroups(LAYOUT_MAIN);
    Text_DrawGlyphs(TEXT_GLYPHS_PLAIN);
    for (i = 0; i < list->count; i++) {
        elem = list->elems[i];
        {
            VecXZ center = { 0 };
            f32 dist, dx, dz, elem_ang, turned;
            f32 ox, oz;
            f32 fx, fz;

            center.x = 108.0f;
            center.z = 72.0f;
            fx = elem.x;
            fz = elem.y;
            ox = fx - 108.0f;
            oz = fz - 72.0f;
            dist = sqrtf(ox * ox + oz * oz);
            dx = fx - center.x;
            dz = fz - center.z;
            if (dx == 0.0f) {
                elem_ang = 0.0f;
            } else {
                elem_ang = atanf(dx / dz);
            }

            if (dz < 0.0f) {
                elem_ang += 3.141592f;
            }

            turned = elem_ang + angle;
            elem.x = 108.0f + dist * sinf(turned);
            elem.y = 72.0f + dist * cosf(turned);
        }
        Ui_DrawList(
                &elem, &groups[list->elems[i].group], (UiDrawProc *)MenuProc_DrawSlotCursor, slot);
    }
}

static inline void MenuProc_DrawPulse(UiSpriteDraw *s, UiSprite *sprite, Mtx2 *m, u32 mode) {
    s32 level;

    m->x = s->left;
    m->y = s->top;
    m->m[3] = 1.0f;
    m->m[0] = 1.0f;
    level = 96.0f + fabsf(128.0f * sinf(0.05f * ui_clock));
    s->color.b[0] = s->color.b[0] * level / 128;
    s->color.b[1] = s->color.b[1] * level / 128;
    s->color.b[2] = s->color.b[2] * level / 128;
    Ui_DrawSprite(sprite->tex, sprite->rect, sprite->uv.v, &s->color, m, mode);
}

static void MenuProc_DrawSlotCursor(UiSpriteDraw *s, s32 elem_id, u32 mode, u32 slot) {
    Mtx2 m;
    UiSprite *sprite;
    s32 frame;

    m = slot_cursor_mtx;
    slot_cursor_phase += 0.01f;
    if (mode < 2000) {
        m.x = s->x;
        m.y = s->y;
        if (mode == 0) {
            s->color.b[0] = 0x40;
            s->color.b[1] = 0x40;
            s->color.b[2] = 0x40;
        }

        Ui_DrawSprite(s->tex, s->rect.f, s->uv.v, &s->color, &m, mode);
    }

    if (slot == mode - 1500) {
        menu_cursor2_target_x = s->left;
        menu_cursor2_target_y = s->top;
        sprite = MenuLayout_GetGroups(LAYOUT_RES)[15].sprites;
        MenuProc_DrawPulse(s, sprite, &m, mode);
    }

    if (slot == mode - 500) {
        menu_cursor_target_x = s->left;
        menu_cursor_target_y = s->top;
        if (slot != 4) {
            menu_cursor2_target_x = s->left;
            menu_cursor2_target_y = s->top;
        }

        frame = 0;
        switch (slot) {
        case EQUIP_WEAPON_R:
        case EQUIP_WEAPON_L:
        case EQUIP_HEAD:
        case EQUIP_BODY:
        case EQUIP_ARMS:
        case EQUIP_LEGS:
            menu_cursor_target_x -= 4.0f;
            menu_cursor_target_y -= 4.0f;
            menu_cursor2_target_x -= 4.0f;
            menu_cursor2_target_y -= 4.0f;
            break;
        case EQUIP_RING:
        case EQUIP_BRACELET:
        case EQUIP_AMULET:
        case EQUIP_SHORTCUT:
            frame = 1;
            break;
        }

        sprite = MenuLayout_GetGroups(LAYOUT_RES)[15].sprites + frame;
        MenuProc_DrawPulse(s, sprite, &m, mode);
    }
}

void Menu_DrawFrame(f32 slide, s32 first, s32 last, s32 row) {
    UiElem elem;
    Qword track;
    u32 i;
    UiList *list;
    UiSpriteGroup *groups;

    list = MenuLayout_Get(LAYOUT_RES)->lists[7];
    groups = MenuLayout_GetGroups(LAYOUT_RES);
    Text_DrawGlyphs(TEXT_GLYPHS_PLAIN);
    for (i = 0; i < list->count; i++) {
        elem = list->elems[i];
        elem.x -= 40.0f * slide;
        Ui_DrawElem(&elem, &groups[list->elems[i].group]);
    }

    track = menu_frame_track[0];
    track.f[0] -= 40.0f * slide;
    track.f[2] -= 40.0f * slide;
    Ui_DrawScrollBarB((f32 *)&track, first, last, row);
}

static inline f32 Menu_Distance(f32 x, f32 y, f32 cx, f32 cy) {
    f32 dx = x - cx;
    f32 dy = y - cy;

    return sqrtf(dx * dx + dy * dy);
}

void Menu_DrawHpMpRing(f32 angle, s16 *hp_mp) {
    UiElem elem;
    u32 i;
    UiList *list;
    UiSpriteGroup *groups;
    f32 dist;
    f32 dx;
    f32 dy;
    f32 elem_ang;
    f32 px;
    f32 py;

    list = MenuLayout_Get(LAYOUT_RES)->lists[6];
    groups = MenuLayout_GetGroups(LAYOUT_RES);
    for (i = 0; i < list->count; i++) {
        elem = list->elems[i];
        {
            Vec2 center = { 0 };

            center.x = -70.0f;
            center.y = 276.0f;
            px = elem.x;
            py = elem.y;
            dist = Menu_Distance(px, py, -70.0f, 276.0f);
            dx = px - center.x;
            dy = py - center.y;
            if (dx == 0.0f) {
                elem_ang = 0.0f;
            } else {
                elem_ang = atanf(dx / dy);
            }

            if (dy < 0.0f) {
                elem_ang += 3.141592f;
            }

            dy = elem_ang + angle;
            elem.x = -70.0f + dist * sinf(dy);
            elem.y = 276.0f + dist * cosf(dy);
        }
        Ui_DrawList(
                &elem, &groups[list->elems[i].group], (UiDrawProc *)MenuProc_DrawHpMp, (sptr)hp_mp);
    }
}

static inline void MenuProc_DrawSmallText(char *str, f32 x, f32 y, UiColor *col) {
    TextParam t;

    if (str) {
        TextParam_Init(&t, str, strlen(str));
        t.align = TEXT_ALIGN_LEFT;
        t.width_scale = 1.0f;
        t.scale = 0.9f;
        t.fade_time = 4096.0f;
        t.x = x;
        t.y = y;
        Text_Render(&t, *col);
    }
}

static void MenuProc_DrawHpMp(UiSpriteDraw *s, s32 elem_id, u32 mode, s16 *hp_mp) {
    UiColor hp_col;
    UiColor mp_diff_col;
    UiColor hp_diff_col;
    UiColor mp_col;
    f32 x;
    f32 y;
    s32 diff;

    if (mode < 200) {
        Mtx2 buf;

        buf = hp_mp_mtx;
        buf.x = s->x;
        buf.y = s->y;
        Ui_DrawSprite(s->tex, s->rect.f, s->uv.v, &s->color, &buf, mode);

        return;
    }

    switch (mode) {
    case 200:
        hp_col.w = 0x80808080;
        sprintf(menu_text_buf, "HP %4d/%4d", hp_mp[2], hp_mp[0]);
        s->left += 4.0f;
        MenuProc_DrawSmallText(menu_text_buf, s->left, s->top, &hp_col);
        break;
    case 201:
        mp_col.w = 0x80808080;
        sprintf(menu_text_buf, "MP %4d/%4d", hp_mp[3], hp_mp[1]);
        MenuProc_DrawSmallText(menu_text_buf, s->left, s->top, &mp_col);
        break;
    case 202:
        diff = menu_hp_diff;
        if (diff == 0) {
            break;
        }

        if (diff < 0) {
            hp_diff_col.w = 0x80404080;
            sprintf(menu_text_buf, " %d", diff);
        } else {
            hp_diff_col.w = 0x80804040;
            sprintf(menu_text_buf, " +%d", diff);
        }

        x = s->left + 10.0f;
        y = s->top;
        MenuProc_DrawSmallText(menu_text_buf, x, y, &hp_diff_col);
        break;
    case 203:
        diff = menu_mp_diff;
        if (diff == 0) {
            break;
        }

        if (diff < 0) {
            mp_diff_col.w = 0x80404080;
            sprintf(menu_text_buf, " %d", diff);
        } else {
            mp_diff_col.w = 0x80804040;
            sprintf(menu_text_buf, " +%d", diff);
        }

        x = s->left + 10.0f;
        y = s->top;
        MenuProc_DrawSmallText(menu_text_buf, x, y, &mp_diff_col);
        break;
    }
}

void Menu_SetHpMpDiff(s32 hp_diff, s32 mp_diff) {
    menu_hp_diff = hp_diff;
    menu_mp_diff = mp_diff;
}

void Menu_DrawWeightRing(f32 angle, ActorCtl *ctl) {
    UiElem elem;
    u32 i;
    UiList *list;
    UiSpriteGroup *groups;
    f32 dist;
    f32 dx;
    f32 dy;
    f32 elem_ang;
    f32 px;
    f32 py;

    list = MenuLayout_Get(LAYOUT_RES)->lists[8];
    groups = MenuLayout_GetGroups(LAYOUT_RES);
    for (i = 0; i < list->count; i++) {
        elem = list->elems[i];
        {
            Vec2 center = { 0 };

            center.x = -70.0f;
            center.y = 276.0f;
            px = elem.x;
            py = elem.y;
            dist = Menu_Distance(px, py, -70.0f, 276.0f);
            dx = px - center.x;
            dy = py - center.y;
            if (dx == 0.0f) {
                elem_ang = 0.0f;
            } else {
                elem_ang = atanf(dx / dy);
            }

            if (dy < 0.0f) {
                elem_ang += 3.141592f;
            }

            dy = elem_ang + angle;
            elem.x = -70.0f + dist * sinf(dy);
            elem.y = 276.0f + dist * cosf(dy);
        }
        Ui_DrawList(
                &elem, &groups[list->elems[i].group], (UiDrawProc *)MenuProc_DrawWeight, (sptr)ctl);
    }
}

static inline void MenuProc_DrawTextAt(
        const char *str, UiColor col, UiSpriteDraw *sprite, s32 align, f32 scale) {
    TextParam t;
    f32 x;
    f32 y;

    y = sprite->top;
    x = sprite->left;
    if (str) {
        TextParam_Init(&t, str, strlen(str));
        t.x = x;
        t.y = y;
        t.align = align;
        t.width_scale = 1.0f;
        t.scale = scale;
        t.fade_time = 4096.0f;
        Text_Render(&t, col);
    }
}

static void MenuProc_DrawWeight(UiSpriteDraw *s, s32 elem_id, u32 mode, ActorCtl *ctl) {
    Mtx2 m;
    UiColor col;
    s32 i;
    s32 level;
    UiSprite *sprite;

    m = weight_mtx;
    if (mode < 300) {
        m.x = s->x;
        m.y = s->y;
        Ui_DrawSprite(s->tex, s->rect.f, s->uv.v, &s->color, &m, mode);

        return;
    }

    switch (mode) {
    case 300:
        if (ctl == NULL) {
            break;
        }

        menu_text_buf[0] = 0;
        for (i = 0; i < 6; i++) {
            level = PlayerData_GetStatusLevel(i);
            if (level == 0) {
                menu_status_alpha[i] = 0.0f;
                if (menu_status_shown == i) {
                    menu_status_shown = (menu_status_shown + 1) % 6;
                }
            } else if (menu_status_shown == i) {
                strcpy(menu_text_buf, status_names[i]);
                if (level == 1) {
                    col.w = 0x80808080;
                } else if (level == 2) {
                    col.w = 0x80404080;
                }

                if (menu_status_fading) {
                    menu_status_alpha[i] -= 16.0f;
                    if (menu_status_alpha[i] < 0.0f) {
                        menu_status_alpha[i] = 0.0f;
                        menu_status_fading = 0;
                        menu_status_shown = (menu_status_shown + 1) % 6;
                    }
                } else {
                    menu_status_alpha[i] += 12.0f;
                    if (!(menu_status_alpha[i] <= 250.0f)) {
                        menu_status_fading = 1;
                    }
                }

                col.c.a = (menu_status_alpha[i] > 192.0f) ? 0xC0 : (s32)menu_status_alpha[i];
                MenuProc_DrawTextAt(menu_text_buf, col, s, 1, 0.9f);
            }
        }

        break;
    case 301:
        sprite = &MenuLayout_GetGroups(LAYOUT_RES)[10].sprites[18];
        col.w = 0x30808080;
        m.x = s->left;
        m.y = s->top;
        Ui_DrawSprite(sprite->tex, sprite->rect, sprite->uv.v, &col, &m, 0);
        break;
    case 302:
        if ((s16)ctl->weight < 0) {
            ctl->weight = 0;
        }

        if ((s16)ctl->weight > STAT_MAX) {
            ctl->weight = STAT_MAX;
        }

        if ((s16)ctl->weight_limit < 0) {
            ctl->weight_limit = 0;
        }

        if ((s16)ctl->weight_limit > STAT_MAX) {
            ctl->weight_limit = STAT_MAX;
        }

        if (ctl->weight > ctl->weight_limit) {
            col.w = 0x80404080;
        } else {
            col.w = 0x80808080;
        }

        /* The float to double conversion needs the fptodp state of config/game_cflags.txt. */
        sprintf(menu_text_buf, ("%3.1f"), ctl->weight / 10.0f);
        MenuProc_DrawTextAt(menu_text_buf, col, s, 2, 0.8f);
        break;
    case 303:
        if ((s16)ctl->weight < 0) {
            ctl->weight = 0;
        }

        if ((s16)ctl->weight > STAT_MAX) {
            ctl->weight = STAT_MAX;
        }

        if ((s16)ctl->weight_limit < 0) {
            ctl->weight_limit = 0;
        }

        if ((s16)ctl->weight_limit > STAT_MAX) {
            ctl->weight_limit = STAT_MAX;
        }

        col.w = 0x80808080;
        sprintf(menu_text_buf, "/%3.1f", ctl->weight_limit / 10.0f);
        MenuProc_DrawTextAt(menu_text_buf, col, s, 0, 0.8f);
        break;
    case 304:
        sprite = &MenuLayout_GetGroups(LAYOUT_RES)[11].sprites[18];
        col.w = 0x30808080;
        m.m[0] = 1.1f;
        m.m[3] = 1.0f;
        m.x = 30.0f + s->left;
        m.y = s->top;
        Ui_DrawSprite(sprite->tex, sprite->rect, sprite->uv.v, &col, &m, 0);
        break;
    }
}

void Menu_DrawStatRing(f32 angle, u16 *stats, u16 *damage, u16 *stats_diff, u16 *damage_diff) {
    UiElem elem;
    u32 i;
    UiList *list;
    UiSpriteGroup *groups;
    f32 dist;
    f32 dx;
    f32 dy;
    f32 elem_ang;
    f32 px;
    f32 py;

    list = MenuLayout_Get(LAYOUT_RES)->lists[4];
    groups = MenuLayout_GetGroups(LAYOUT_RES);
    for (i = 0; i < list->count; i++) {
        elem = list->elems[i];
        {
            Vec2 center = { 0 };

            center.x = -70.0f;
            center.y = 276.0f;
            px = elem.x;
            py = elem.y;
            dist = Menu_Distance(px, py, -70.0f, 276.0f);
            dx = px - center.x;
            dy = py - center.y;
            if (dx == 0.0f) {
                elem_ang = 0.0f;
            } else {
                elem_ang = atanf(dx / dy);
            }

            if (dy < 0.0f) {
                elem_ang += 3.141592f;
            }

            dy = elem_ang + angle;
            elem.x = -70.0f + dist * sinf(dy);
            elem.y = 276.0f + dist * cosf(dy);
        }
        Ui_DrawList(&elem, &groups[list->elems[i].group], (UiDrawProc *)MenuProc_DrawStatValue,
                Menu_PackStatValue(elem.id, stats, damage, stats_diff, damage_diff));
    }
}

/* Needs mwcps2-3.0b38 (config/game_cflags.txt): b52 emits addiu at the switch range check. */
static inline u32 Menu_StatAt(u16 *values, s32 i) {
    return values ? values[i] : 0;
}

static inline u32 Menu_PackPair(u32 lo, u32 hi) {
    return (u16)lo | ((u16)hi << 16);
}

u32 Menu_PackStatValue(s32 id, u16 *stats, u16 *damage, u16 *stats_diff, u16 *damage_diff) {
    switch (id) {
    case 3001:
        return Menu_PackPair(Menu_StatAt(stats, 0), Menu_StatAt(stats_diff, 0));
    case 3002:
        return Menu_PackPair(Menu_StatAt(stats, 1), Menu_StatAt(stats_diff, 1));
    case 3003:
        return Menu_PackPair(Menu_StatAt(stats, 2), Menu_StatAt(stats_diff, 2));
    case 3004:
        return Menu_PackPair(Menu_StatAt(stats, 3), Menu_StatAt(stats_diff, 3));
    case 3005:
        return Menu_PackPair(Menu_StatAt(stats, 4), Menu_StatAt(stats_diff, 4));
    case 3006:
        return Menu_PackPair(Menu_StatAt(stats, 5), Menu_StatAt(stats_diff, 5));
    case 3007:
        return Menu_PackPair(Menu_StatAt(stats, 6), Menu_StatAt(stats_diff, 6));
    case 3008:
        return Menu_PackPair(Menu_StatAt(stats, 7), Menu_StatAt(stats_diff, 7));
    case 3011:
        return Menu_PackPair(Menu_StatAt(damage, 0), Menu_StatAt(damage_diff, 0));
    case 3012:
        return Menu_PackPair(Menu_StatAt(damage, 1), Menu_StatAt(damage_diff, 1));
    case 3013:
        return Menu_PackPair(Menu_StatAt(damage, 2), Menu_StatAt(damage_diff, 2));
    case 3014:
        return Menu_PackPair(Menu_StatAt(damage, 3), Menu_StatAt(damage_diff, 3));
    case 3015:
        return Menu_PackPair(Menu_StatAt(damage, 4), Menu_StatAt(damage_diff, 4));
    case 3016:
        return Menu_PackPair(Menu_StatAt(damage, 5), Menu_StatAt(damage_diff, 5));
    case 3009:
    case 3010:
    default:
        return 0;
    }
}

static inline void MenuProc_DrawStatValueText(
        f32 x, f32 y, const char *str, UiColor col, f32 scale) {
    TextParam t;

    if (str == 0) {
        return;
    }

    TextParam_Init(&t, str, strlen(str));
    t.align = TEXT_ALIGN_LEFT;
    t.width_scale = 1.0f;
    t.scale = scale;
    t.fade_time = 4096.0f;
    t.x = x;
    t.y = y;
    Text_Render(&t, col);
}

void MenuProc_DrawStatValue(UiSpriteDraw *s, s32 id, u32 mode, u32 pair) {
    Mtx2 m;
    UiColor col;
    s32 lo;
    s32 hi;
    s32 row;
    s32 *alpha;

    m = stat_value_mtx_a;
    lo = (s16)(pair & 0xFFFF);
    hi = (s16)((pair >> 16) & 0xFFFF);
    row = id - 0xBB9;
    if (mode < 100) {
        Mtx2 m2;

        m2 = stat_value_mtx_b;
        m2.x = s->x;
        m2.y = s->y;
        Ui_DrawSprite(s->tex, s->rect.f, s->uv.v, &s->color, &m2, mode);

        return;
    }

    switch (mode) {
    case 100: {
        Mtx2 m3;
        UiSprite *sprite;

        m3 = stat_value_mtx_c;
        sprite = &MenuLayout_GetGroups(LAYOUT_RES)[10].sprites[id - 0xBB9];
        col.w = (0x30808080);
        m3.x = s->left;
        m3.y = s->top;
        Ui_DrawSprite(sprite->tex, sprite->rect, sprite->uv.v, &col, &m3, mode);
        break;
    }
    case 101: {
        UiSprite *sprite;

        sprite = &MenuLayout_GetGroups(LAYOUT_RES)[11].sprites[id - 0xBB9];
        col.w = 0x30808080;
        m.m[0] = 1.1f;
        m.m[3] = 1.0f;
        m.x = s->left - 5.0f;
        m.y = s->top - 4.0f;
        Ui_DrawSprite(sprite->tex, sprite->rect, sprite->uv.v, &col, &m, mode);
        break;
    }
    case 102: {
        s32 v = (s16)lo;

        if (v != menu_stat_value[row]) {
            menu_stat_value_alpha[row] = 0;
            menu_stat_value[row] = v;
        }

        if (menu_stat_value_alpha[row] < 0x80) {
            menu_stat_value_alpha[row] += 0x10;
        }

        col.w = 0x80808080;
        col.c.a = menu_stat_value_alpha[row];
        if (v >= 0) {
            sprintf(menu_text_buf, ("%3d"), v);
        } else {
            sprintf(menu_text_buf, ("---"), v);
        }

        MenuProc_DrawStatValueText(s->left, s->top, menu_text_buf, col, 0.9f);
        break;
    }
    case 103: {
        s32 v = (s16)hi;

        if (v != menu_stat_diff[row]) {
            menu_stat_diff_alpha[row] = 0;
            menu_stat_diff[row] = v;
        }

        alpha = &menu_stat_diff_alpha[row];
        if (*alpha < 0x80) {
            *alpha += 0x10;
        }

        if (v < 0) {
            col.w = 0x80404080;
            sprintf(menu_text_buf, ("%d"), v);
        } else if (v > 0) {
            col.w = 0x80804040;
            sprintf(menu_text_buf, ("+%d"), v);
        } else {
            col.w = 0x80808080;
            sprintf(menu_text_buf, (" "), v);
        }

        col.c.a = *alpha;
        MenuProc_DrawStatValueText(s->left, s->top, menu_text_buf, col, 0.8f);
        break;
    }
    }
}

Mtx2 ui_elem_identity = { { 1.0f, 0.0f, 0.0f, 1.0f }, 0.0f, 0.0f };
s32 ui_item_image_id = -1;
s32 ui_char_image_id = -1;
s32 ui_area_image_id = -1;
s32 ui_map_sheet_id = -1;
