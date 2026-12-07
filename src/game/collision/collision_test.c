#include "game/collision_mesh.h"
#include "game/gfx.h"
#include "sdk/string.h"
#include "sdk/math.h"

/* What Coll_CapsuleVsRay found for a triangle's three edges: 2 is no hit. */
typedef struct {
    f32 v[3];
} EdgeDists;

static s32 Coll_TestCellTriangles(CollHit *hit, MdlInst *inst, CollSegment *ray, s32 mode,
        s32 *count, s32 max, CollHit **list, Vec *contact, Vec *normal, Vec *tri,
        CollMeshGroups *groups, CollMeshStrip *strip, CollMeshVertex *vertex, Mtx *m, f32 *best,
        s32 tri_index, s32 two_sided, s32 part);

static inline s32 Coll_InRadius(Vec *delta, f32 radius) {
    radius *= radius;

    return sceVu0InnerProduct(delta, delta) <= radius;
}

void Coll_QueryMapCells(CollHit *hit, MdlInst *inst, CollSegment *ray, u8 mask, s32 mode,
        s32 *count, s32 max, CollHit *list, MapObjArea *area, s32 skip) {
    Vec contact;
    Vec normal;
    Mtx mtx;
    Vec tri[3];
    Vec group_center;
    Vec strip_center;
    f32 best;
    MdlRes *model;
    u8 *file;
    u32 layer;
    MdlHitGroup *groups;
    CollMeshGroups *group_data;
    u8 *verts;
    s32 part;
    MdlFrame *frame;
    MapPartState *part_state;
    u32 mesh;
    MdlHitGroup *group;
    s32 i;
    CollStripVertices *strip_data;
    s32 two_sided;
    s32 tri_index;
    CollMeshStrip *strip;
    CollMeshVertex *vertex;
    Vec *corner;
    f32 unused;
    s32 inside;
    f32 limit;

    model = *inst->res;
    if (count) {
        *count = 0;
    }

    best = limit = 1.0f + ray->p.w / ray->d.w;
    memset(hit, 0, sizeof(CollHit));
    file = model->file->addr;
    /* Retail adds the counts to the model's address plus 0x40, not to its meshes pointer. */
    groups = (MdlHitGroup *)((u8 *)((sptr)model + 0x40) + model->mesh_count * 16 +
                             model->motion_count * 8 + model->track_count * 4);
    for (layer = 0; layer < 8; layer++) {
        if (!((1 << layer) & mask)) {
            continue;
        }

        for (part = skip != 0; part < inst->bone_count; part++) {
            frame = MDL_FRAME(inst, gs_dbuff_index);
            if (area) {
                part_state = &area->part_states[part];
                if (!part_state->flags.f.collidable) {
                    continue;
                }

                if (part_state->flags.f.no_collision) {
                    continue;
                }
            }

            mesh = (frame->bones + 1)[part].coll_mesh;
            if (mesh == 0xFF) {
                continue;
            }

            if (mesh >= model->hitg_count) {
                continue;
            }

            sceVu0CopyMatrix(&mtx, &frame->bones[part + 1].m);
            group = &groups[mesh];
            if (!group->hitg_offset) {
                continue;
            }

            if (!group->hitg_offsets[layer]) {
                continue;
            }

            group_data = (CollMeshGroups *)(file + group->hitg_offset);
            strip = (CollMeshStrip *)(file + group->hitg_offsets[layer]);
            verts = file + group->verts_offset;
            /* The cast keeps retail's second computation of the sphere's address below. */
            sceVu0CopyVector(&group_center, &((CollMeshGroups *)group_data)->spheres[layer]);
            group_center.w = 1.0f;
            sceVu0ApplyMatrix(&group_center, &mtx, &group_center);
            sceVu0SubVector(&group_center, &ray->p, &group_center);
            if ((inside = Coll_InRadius(&group_center,
                         group_data->spheres[layer].w + (ray->d.w + ray->p.w))) == 0) {
                continue;
            }

            for (i = 0; i < group_data->strip_counts[layer]; i++, strip++) {
                two_sided = 0;
                sceVu0CopyVector(&strip_center, &strip->sphere);
                strip_center.w = 1.0f;
                sceVu0ApplyMatrix(&strip_center, &mtx, &strip_center);
                sceVu0SubVector(&strip_center, &ray->p, &strip_center);
                if ((inside = Coll_InRadius(
                             &strip_center, strip->sphere.w + (ray->d.w + ray->p.w))) == 0) {
                    continue;
                }

                if (game_settings.only_strip != -1 && i != game_settings.only_strip) {
                    continue;
                }

                strip_data = (CollStripVertices *)(verts + strip->vertex_offset);
                if (strip_data->corners[0].two_sided) {
                    two_sided = 1;
                }

                vertex = strip_data->vertices;
                sceVu0CopyVector(&tri[0], (Vec *)&strip_data->corners[0].x);
                tri[0].w = 1.0f;
                sceVu0CopyVector(&tri[1], (Vec *)&strip_data->corners[1].x);
                tri[1].w = 1.0f;
                sceVu0ApplyMatrix(&tri[0], &mtx, &tri[0]);
                sceVu0ApplyMatrix(&tri[1], &mtx, &tri[1]);
                for (tri_index = 0; tri_index < strip->vertex_count - 2; tri_index++, vertex++) {
                    corner = &tri[(tri_index + 2) % 3];
                    sceVu0CopyVector(corner, (Vec *)&vertex->x);
                    corner->w = 1.0f;
                    sceVu0ApplyMatrix(corner, &mtx, corner);
                    if (game_settings.only_triangle != -1 &&
                            tri_index != game_settings.only_triangle) {
                        continue;
                    }

                    if (Coll_TestCellTriangles(hit, inst, ray, mode, count, max, &list, &contact,
                                &normal, tri, group_data, strip, vertex, &mtx, &best, tri_index,
                                two_sided, part) == 1) {
                        goto out;
                    }
                }
            }
        }

        if (mode == 1 && best < 1.0f) {
            goto out;
        }
    }

out:
    if (best < limit) {
        sceVu0CopyVector(&hit->contact[0], &contact);
        sceVu0CopyVector(&hit->contact[1], &normal);
    }
}

EdgeDists coll_test_triangle_dists_init = { 2.0f, 2.0f, 2.0f };
EdgeDists coll_test_cell_dists_init = { 2.0f, 2.0f, 2.0f };

static s32 Coll_TestCellTriangles(CollHit *hit, MdlInst *inst, CollSegment *ray, s32 mode,
        s32 *count, s32 max, CollHit **list, Vec *contact, Vec *normal, Vec *tri,
        CollMeshGroups *groups, CollMeshStrip *strip, CollMeshVertex *vertex, Mtx *m, f32 *best,
        s32 tri_index, s32 two_sided, s32 part) {
    Vec plane_point;
    Vec plane_normal;
    Vec touch;
    Vec edges[3];
    Vec to_corner[3];
    Vec edge_point[3];
    Vec edge_sep[3];
    EdgeDists edge_t;
    f32 t;
    f32 depth;
    f32 angle_sum;
    f32 pen;
    s32 edge;
    Vec *b;
    Vec *c;
    Vec *a;

    angle_sum = 0.0f;
    t = 0.0f;
    a = &tri[tri_index % 3];
    b = &tri[(tri_index + 1) % 3];
    sceVu0SubVector(&edges[0], b, a);
    c = &tri[(tri_index + 2) % 3];
    sceVu0SubVector(&edges[1], c, b);
    sceVu0SubVector(&edges[2], a, c);
    sceVu0CopyVector(&plane_point, &vertex->plane_point);
    plane_point.w = 1.0f;
    sceVu0ApplyMatrix(&plane_point, m, &plane_point);
    plane_point.w = vertex->plane_point.w;
    sceVu0CopyVector(&plane_normal, &vertex->normal);
    plane_normal.w = 0.0f;
    sceVu0ApplyMatrix(&plane_normal, m, &plane_normal);
    if (two_sided && !(sceVu0InnerProduct(&plane_normal, &ray->d) <= angle_sum)) {
        sceVu0ScaleVector(&plane_normal, &plane_normal, -1.0f);
    }

    plane_normal.w = vertex->normal.w;
    if (!Coll_SphereVsPlane(ray, &plane_point, &plane_normal, &touch, &t, &depth)) {
        return 0;
    }

    sceVu0SubVector(&to_corner[0], &tri[0], &touch);
    sceVu0SubVector(&to_corner[2], &tri[1], &touch);
    sceVu0SubVector(&to_corner[1], &tri[2], &touch);
    to_corner[0].w = 0.0f;
    to_corner[1].w = 0.0f;
    to_corner[2].w = 0.0f;
    sceVu0Normalize(&to_corner[0], &to_corner[0]);
    sceVu0Normalize(&to_corner[1], &to_corner[1]);
    sceVu0Normalize(&to_corner[2], &to_corner[2]);
    angle_sum += sceVu0InnerProduct(&to_corner[0], &to_corner[1]);
    angle_sum += sceVu0InnerProduct(&to_corner[1], &to_corner[2]);
    angle_sum += sceVu0InnerProduct(&to_corner[2], &to_corner[0]);
    if (angle_sum < -1.0f) {
        if (t < *best) {
            *best = t;
        }

        sceVu0CopyVector(contact, &touch);
        sceVu0CopyVector(normal, &plane_normal);
        contact->w = t;
        normal->w = depth;
        hit->model = *inst->res;
        hit->group_counts = groups->strip_counts;
        hit->strip = strip;
        hit->vertex = vertex;
        hit->part = part;
        vertex->hit_frame = frame_counter - 1;
        if (mode < -1 && *list && *count < max) {
            (*count)++;
            (*list)->model = *inst->res;
            sceVu0CopyVector(&(*list)->contact[0], contact);
            sceVu0CopyVector(&(*list)->contact[1], normal);
            (*list)->group_counts = groups->strip_counts;
            (*list)->strip = strip;
            (*list)->vertex = vertex;
            (*list)->part = part;
            (*list)++;
        }

        if (mode == 0 && *best < 1.0f) {
            return 1;
        }
    } else {
        edge_t = coll_test_cell_dists_init;
        angle_sum = 2.0f;
        edge = -1;
        Coll_CapsuleVsRay(ray, a, &edges[0], &edge_point[0], &edge_sep[0], &edge_t.v[0]);
        Coll_CapsuleVsRay(ray, b, &edges[1], &edge_point[1], &edge_sep[1], &edge_t.v[1]);
        Coll_CapsuleVsRay(ray, c, &edges[2], &edge_point[2], &edge_sep[2], &edge_t.v[2]);
        if (edge_t.v[0] < 2.0f) {
            angle_sum = edge_t.v[0];
            edge = 0;
        }

        if (edge_t.v[1] < angle_sum) {
            angle_sum = edge_t.v[1];
            edge = 1;
        }

        if (edge_t.v[2] < angle_sum) {
            angle_sum = edge_t.v[2];
            edge = 2;
        }

        if (edge != -1) {
            if (!(mode < -1) && !(angle_sum <= *best)) {
                return 0;
            }

            *best = angle_sum;
            sceVu0CopyVector(contact, &edge_point[edge]);
            sceVu0CopyVector(normal, &edge_sep[edge]);
            pen = ray->p.w - sqrtf(sceVu0InnerProduct(normal, normal));
            if (pen < 0.0f) {
                pen = 0.0f;
            }

            sceVu0Normalize(normal, normal);
            contact->w = angle_sum;
            normal->w = pen;
            hit->model = *inst->res;
            hit->group_counts = groups->strip_counts;
            hit->strip = strip;
            hit->vertex = vertex;
            hit->part = part;
            vertex->hit_frame = frame_counter - 1;
            if (mode < -1 && *list && *count < max) {
                (*count)++;
                sceVu0CopyVector(&(*list)->contact[0], contact);
                sceVu0CopyVector(&(*list)->contact[1], normal);
                (*list)->model = *inst->res;
                (*list)->group_counts = groups->strip_counts;
                (*list)->strip = strip;
                (*list)->vertex = vertex;
                (*list)->part = part;
                (*list)++;
            }

            if (mode == 0 && *best < 1.0f) {
                return 1;
            }
        }
    }

    return 0;
}

s32 Coll_TestTriangle(CollHit *hit, CollSegment *ray, Vec *tri, CollMeshVertex *vertex, Mtx *m,
        s32 tri_index, s32 two_sided) {
    Vec plane_point;
    Vec plane_normal;
    Vec touch;
    Vec edges[3];
    Vec edge_point[3];
    Vec edge_sep[3];
    EdgeDists edge_t;
    f32 t;
    f32 depth;
    f32 best;
    s32 edge;
    Vec *b;
    Vec *a;
    Vec *c;

    t = 0.0f;
    sceVu0CopyVector(&plane_point, &vertex->plane_point);
    plane_point.w = 1.0f;
    sceVu0ApplyMatrix(&plane_point, m, &plane_point);
    plane_point.w = vertex->plane_point.w;
    sceVu0CopyVector(&plane_normal, &vertex->normal);
    plane_normal.w = 0.0f;
    sceVu0ApplyMatrix(&plane_normal, m, &plane_normal);
    if (two_sided && !(sceVu0InnerProduct(&plane_normal, &ray->d) <= 0.0f)) {
        sceVu0ScaleVector(&plane_normal, &plane_normal, -1.0f);
    }

    plane_normal.w = vertex->normal.w;
    if (!Coll_SphereVsPlane(ray, &plane_point, &plane_normal, &touch, &t, &depth)) {
        return 0;
    }

    sceVu0SubVector(&edges[0], &tri[0], &touch);
    sceVu0SubVector(&edges[2], &tri[1], &touch);
    sceVu0SubVector(&edges[1], &tri[2], &touch);
    edges[0].w = 0.0f;
    edges[1].w = 0.0f;
    edges[2].w = 0.0f;
    sceVu0Normalize(&edges[0], &edges[0]);
    sceVu0Normalize(&edges[1], &edges[1]);
    sceVu0Normalize(&edges[2], &edges[2]);
    best = sceVu0InnerProduct(&edges[0], &edges[1]);
    best += sceVu0InnerProduct(&edges[1], &edges[2]);
    best += sceVu0InnerProduct(&edges[2], &edges[0]);
    if (best < -1.0f) {
        sceVu0CopyVector(&hit->contact[0], &touch);
        hit->contact[0].w = t;
        sceVu0CopyVector(&hit->contact[1], &plane_normal);
        hit->contact[1].w = depth;
        vertex->hit_frame = frame_counter - 1;

        return 1;
    }

    edge_t = coll_test_triangle_dists_init;
    edge = -1;
    best = 2.0f;
    a = &tri[tri_index % 3];
    b = &tri[(tri_index + 1) % 3];
    sceVu0SubVector(&edges[0], b, a);
    c = &tri[(tri_index + 2) % 3];
    sceVu0SubVector(&edges[1], c, b);
    sceVu0SubVector(&edges[2], a, c);
    Coll_CapsuleVsRay(ray, a, &edges[0], &edge_point[0], &edge_sep[0], &edge_t.v[0]);
    Coll_CapsuleVsRay(ray, b, &edges[1], &edge_point[1], &edge_sep[1], &edge_t.v[1]);
    Coll_CapsuleVsRay(ray, c, &edges[2], &edge_point[2], &edge_sep[2], &edge_t.v[2]);
    if (edge_t.v[0] < 2.0f) {
        best = edge_t.v[0];
        edge = 0;
    }

    if (edge_t.v[1] < best) {
        best = edge_t.v[1];
        edge = 1;
    }

    if (edge_t.v[2] < best) {
        best = edge_t.v[2];
        edge = 2;
    }

    if (edge == -1) {
        return 0;
    }

    sceVu0CopyVector(&hit->contact[0], &edge_point[edge]);
    hit->contact[0].w = best;
    sceVu0CopyVector(&hit->contact[1], &edge_sep[edge]);
    best = ray->p.w - sqrtf(sceVu0InnerProduct(&hit->contact[1], &hit->contact[1]));
    if (best < 0.0f) {
        best = 0.0f;
    }

    sceVu0Normalize(&hit->contact[1], &hit->contact[1]);
    hit->contact[1].w = best;
    vertex->hit_frame = frame_counter - 1;

    return 1;
}
