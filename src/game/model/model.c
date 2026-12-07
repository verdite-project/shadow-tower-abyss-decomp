#include "game/gfx.h"
#include "sdk/ee_builtins.h"
#include "game/model.h"
#include "sdk/math.h"
#include "sdk/string.h"
#include "game/vu0.h"
#include "game/ui.h"
#include "game/effect.h"
#include "game/mdl.h"

typedef struct {
    f32 x, y, z;
} V3;

typedef struct {
    s16 x, y, z;
} S3;

/* Motion data (Mdl_Animate): a key of a bone track is seven vectors, position, its two
 * tangents, rotation, its two tangents and scale, stored as floats (format 0), shorts (1) or
 * packed behind an 8-byte header (2, 3); a morph key is three floats per target (weight, in and
 * out tangent). */
typedef struct {
    V3 v[7];
} MotKeyF;

typedef struct {
    S3 v[7];
} MotKeyS;

typedef struct {
    s32 time;
    u16 index_offset;
    u16 kinds;
} MotKeyH;

typedef struct {
    Vec v[7];
} MotKey;

typedef struct {
    u16 key_count;
    u16 morph_key_count;
    u16 event_count;
    u16 key_size; /* of the keys */
    u16 morph_size;
    u8 pad_A[2];
    u8 morph_count : 3;
    u8 format : 4; /* MotKeyFormat */
    u8 unk_C_7 : 1;
    u8 padD[3];
} MotTrack;

/* MotTrack.format: how the track's keys and their value table are stored. */
typedef enum MotKeyFormat {
    MOT_KEY_FLOAT = 0, /* keys are floats */
    MOT_KEY_SHORT = 1, /* keys are 4.12 shorts */
    MOT_KEY_PACKED_FLOAT = 2, /* an 8-byte key header, float values */
    MOT_KEY_PACKED_FIXED = 3 /* an 8-byte key header, 4.12 short values */
} MotKeyFormat;

/* The 2-bit kind of one vector in a packed key. */
typedef enum MotKeyKind {
    MOT_KEY_ZERO = 0,
    MOT_KEY_ONE = 1,
    MOT_KEY_PREVIOUS = 2, /* Mdl_DecodeBoneKey: copies the previous vector */
    MOT_KEY_VALUE = 3 /* an index into the track's value table */
} MotKeyKind;

/* Mdl_SetTestMode's two depth bits. */
typedef enum MdlTestMode {
    MDL_TEST_DEPTH = 0, /* depth test and write */
    MDL_TEST_NO_WRITE = 1, /* no_depth_write */
    MDL_TEST_NO_TEST = 2, /* no_depth_test */
    MDL_TEST_NO_DEPTH = 3 /* both */
} MdlTestMode;

/* A model chunk's header: how many of each record follow (MdlRes takes them over) and the kind. */
#define MDL_RES_HEADER_SIZE (sizeof(MdlRes) - sizeof(MdlMesh))

typedef struct {
    u16 mesh_count; /* 0x0 */
    u16 motion_count; /* 0x2 */
    u16 unk_4;
    u16 track_count; /* 0x6 */
    u16 material_count; /* 0x8 */
    u8 hitg_count; /* 0xA */
    u8 tex_anim_count; /* 0xB */
    u8 unk_C_0 : 3;
    u8 kind : 3; /* 0xC MdlRes.kind */
    u8 unk_C_6 : 2;
    u8 unk_D_0 : 2;
    u8 unk_D_2 : 1;
    u8 unk_D_3 : 5;
    u8 kagg_count; /* 0xE */
    u8 pad_F;
    Vec center; /* 0x10 MdlRes.center */
} MdlFileHeader;

/* Mdl_Relocate's place in the chunk tree: how many of each record it has relocated, where each
 * record table starts, the file's base address and whether it is inside a MODL chunk. */
typedef struct {
    s32 mesh; /* 0x00 GEOM */
    s32 motion; /* 0x04 ASEQ */
    s32 track; /* 0x08 TRK_ */
    s32 hitg; /* 0x0C HITG */
    s32 hbbx; /* 0x10 HBBX */
    s32 kagg; /* 0x14 KAGG */
    s32 tex_anim; /* 0x18 MXTa */
    MdlMesh *meshes; /* 0x1C */
    MdlMotion *motions; /* 0x20 */
    s32 *tracks; /* 0x24 */
    MdlHitGroup *hitgs; /* 0x28 */
    s32 *kaggs; /* 0x2C */
    MdlTexAnim *tex_anims; /* 0x30 */
    u8 *base; /* 0x34 */
    s32 in_model; /* 0x38 */
    s32 pad_3C;
} MdlRelocState;

static void Mdl_Animate(void *out, MdlInst *inst, u8 start, u8 count, u16 motion, f32 t);
static void Mdl_DecodeMorphKey(
        V3 *out, u32 count, s32 format, MotKeyH *key, u16 *indices, void *values);
static void Mdl_UploadBone(
        MdlMeshHeader *geom, MdlInst *inst, MdlFrame *frame, s32 bone, MdlDrawMode mode);
static void Mdl_UploadMeshBones(
        MdlMeshHeader *geom, MdlInst *inst, MdlFrame *frame, MdlDrawMode mode);
static void Mdl_EmitBatchesPerMaterial(MdlMeshHeader *geom, MdlBoundedBatch *batches, u8 *verts,
        u32 count, MdlBone *bone, s32 vis, s32 dma_offset, MdlMaterial *materials, MdlRes *res,
        MdlInst *inst, MdlDrawFlags flags);
static void Mdl_EmitBatchesCulled(MdlMeshHeader *geom, MdlBoundedBatch *batches, u8 *verts,
        u32 count, MdlBone *bone, s32 vis, s32 dma_offset, MdlDrawFlags flags);
static void Mdl_EmitBatches(MdlMeshHeader *geom, MdlBatch *batches, u8 *verts, u32 count,
        s32 dma_offset, MdlDrawFlags flags);
static void Mdl_SetTestMode(MdlDrawMode mode);
static void Mdl_BindMaterial(
        MdlRes *res, MdlInst *inst, MdlMaterial *mat, s32 dma_offset, MdlDrawFlags *flags);
static s32 Mdl_Relocate(StamChunk *chunk, MdlRes *res);

Qword mdl_giftags[0xa000 / sizeof(Qword[2])][2];
Qword mdl_light_tex_giftags[0x500 / sizeof(Qword[2])][2];
MdlRelocState mdl_reloc;
s32 vu1_mesh_inside_addr;
s32 mdl_layer_slot;
s32 mdl_layer_sorted;
s32 mdl_layer;
s32 mdl_layer_open;
s32 mdl_last_key_kinds;
MdlLights *mdl_cur_lights;
s32 tex_anim_tables_ready;

void Mdl_FlushLayer(void) {
    if (mdl_layer_open != 0) {
        GsPkt_CloseChain();
        GsPkt_EndLayer();
        GsPkt_SetLayerTop(0);
        mdl_layer_open = 0;
    }

    mdl_layer = 0;
    mdl_layer_sorted = 0;
}

void Mdl_SetLayerSlot(MdlInst **handle, MdlDrawMode mode, s32 base, s32 slot) {
    s32 layer = mode.layer + base;

    if (mdl_layer != layer || mdl_layer_slot != slot + 8 || mdl_layer_sorted != 0) {
        mdl_layer = layer;
        GsPkt_CloseChain();
        GsPkt_EndLayer();
        GsPkt_SetLayer(mdl_layer, slot);
        mdl_layer_open = 1;
    }

    mdl_layer_slot = slot + 8;
    mdl_layer_sorted = 0;
}

s32 Mdl_SetLayer(MdlInst **handle, MdlDrawMode mode, s32 base) {
    Vec center;
    MdlDrawMode mode_copy;
    s32 layer;
    s32 changed;
    s32 sel;
    MdlInst *inst;
    MdlFrame *frame;

    if (mode.depth_sort) {
        sel = gs_dbuff_index;
        if (handle == NULL || (inst = *handle) == NULL) {
            frame = NULL;
        } else {
            frame = MDL_FRAME(inst, sel);
            frame->dma_offset = ((MemPoolBlock *)handle)->dest - (u8 *)inst;
        }

        sceVu0AddVector(&center, &(*(*handle)->res)->center, &frame->bones[0].m.m[3]);

        return Mdl_SetLayerByDepth(&center, mode, base);
    }

    mode_copy = mode;
    layer = mode_copy.layer + base;
    changed = 0;
    if (mdl_layer != layer || mdl_layer_slot != 0 || mdl_layer_sorted != 0) {
        mdl_layer = layer;
        GsPkt_CloseChain();
        GsPkt_EndLayer();
        GsPkt_SetLayerTop(mdl_layer);
        changed = 1;
        mdl_layer_open = 1;
    }

    mdl_layer_sorted = 0;
    mdl_layer_slot = 0;

    return changed;
}

s32 Mdl_SetLayerFixed(MdlDrawMode mode, s32 base) {
    s32 layer = mode.layer + base;
    s32 changed = 0;

    if (mdl_layer != layer || mdl_layer_slot != 0 || mdl_layer_sorted != 0) {
        mdl_layer = layer;
        GsPkt_CloseChain();
        GsPkt_EndLayer();
        GsPkt_SetLayerTop(mdl_layer);
        changed = 1;
        mdl_layer_open = changed;
    }

    mdl_layer_sorted = 0;
    mdl_layer_slot = 0;

    return changed;
}

s32 Mdl_SetLayerByDepth(void *pos, MdlDrawMode mode, s32 base) {
    f32 *depth;
    s32 layer;
    s32 slot;
    Vec v;

    layer = mode.layer + base;
    sceVu0CopyVector(&v, pos);
    depth = &v.w;
    *depth = 1.0f;
    sceVu0ApplyMatrix(&v, (Mtx *)frame_mtx.world_screen, &v);
    if (*depth < 0.0f) {
        *depth = 0.0f;
    }

    if (!(*depth <= 32000.0f)) {
        *depth = 32000.0f;
    }

    slot = 511.0f - 512.0f * *depth / 32000.0f;
    mdl_layer = layer;
    GsPkt_CloseChain();
    GsPkt_EndLayer();
    GsPkt_SetLayerB(mdl_layer, slot);
    mdl_layer_open = 1;
    mdl_layer_sorted = 1;

    return 1;
}

/* Static: CodeWarrior then knows which registers it leaves alone, and v0 stays live across
 * Mdl_Animate's calls as in retail. */
static void Mdl_DecodeMorphKey(
        V3 *out, u32 count, s32 format, MotKeyH *key, u16 *indices, void *values) {
    u32 i;
    u16 kinds = key->kinds;
    s32 value_idx;
    V3 *vf;
    u32 cur;
    S3 *vs;

    for (i = 0; i < count; i++) {
        cur = kinds;
        switch (cur & 3) {
        case MOT_KEY_ZERO:
            out->x = 0.0f;
            out->y = 0.0f;
            out->z = 0.0f;
            break;
        case MOT_KEY_ONE:
            out->x = 1.0f;
            out->y = 1.0f;
            out->z = 1.0f;
            break;
        case MOT_KEY_VALUE:
            value_idx = *indices++;
            if (format == MOT_KEY_PACKED_FLOAT) {
                vf = &((V3 *)values)[value_idx];
                out->x = vf->x;
                out->y = vf->y;
                out->z = vf->z;
            } else if (format == MOT_KEY_PACKED_FIXED) {
                vs = &((S3 *)values)[value_idx];
                out->x = FIX12_SCALE * vs->x;
                out->y = FIX12_SCALE * vs->y;
                out->z = FIX12_SCALE * vs->z;
            }

            break;
        }

        kinds = (s32)cur >> 2;
        out++;
    }
}

void Mdl_DecodeBoneKey(Vec *out, s32 format, MotKeyH *key, u16 *indices, void *values, f32 scale) {
    u32 i;
    Vec *dst;
    s32 cur;
    u16 kinds = key->kinds;

    if (mdl_last_key_kinds != kinds) {
        mdl_last_key_kinds = kinds;
    }

    for (i = 0, dst = out; i < 7; i++, dst++) {
        cur = kinds;
        switch (cur & 3) {
        case MOT_KEY_ZERO:
            dst->x = 0.0f;
            dst->y = 0.0f;
            dst->z = 0.0f;
            dst->w = 1.0f;
            break;
        case MOT_KEY_ONE:
            dst->x = 1.0f;
            dst->y = 1.0f;
            dst->z = 1.0f;
            dst->w = 1.0f;
            break;
        case MOT_KEY_PREVIOUS:
            sceVu0CopyVector(dst, &out[i - 1]);
            break;
        case MOT_KEY_VALUE: {
            s32 value_idx = *indices++;

            if (format == MOT_KEY_PACKED_FLOAT) {
                Vec *src = (Vec *)((u8 *)values + value_idx * 12);

                dst->x = src->x;
                dst->y = src->y;
                dst->z = src->z;
            } else if (i < 3) {
                S3 *src = (S3 *)values + value_idx;

                dst->x = scale * src->x;
                dst->y = scale * src->y;
                dst->z = scale * src->z;
            } else {
                S3 *src = (S3 *)values + value_idx;

                dst->x = FIX12_SCALE * src->x;
                dst->y = FIX12_SCALE * src->y;
                dst->z = FIX12_SCALE * src->z;
            }

            break;
        }
        }

        kinds = cur >> 2;
    }
}

void Mdl_UploadLightsCopy(MdlFrame *frame, MdlLights *lights, Vec *center, Mtx *mtx,
        s32 point_lights, s32 glow_lights) {
    Mdl_UploadLights(frame, lights, center, mtx, point_lights, glow_lights, 1);
}

void Mdl_UploadLights(MdlFrame *frame, MdlLights *lights, Vec *center, Mtx *mtx, s32 point_lights,
        s32 glow_lights, s32 flags) {
    s32 glow_ids[12];
    Vec pos;
    Vec dir;
    Qword tag;
    Qword ref_tag;
    MdlLights *dst;
    s32 n;
    u32 count;
    s32 i;
    s32 *unused;
    s32 slot;
    Glow *glow;
    f32 dist_sq;
    f32 pos_w;
    f32 radius;
    f32 intensity;
    s32 copy;
    Qword *pkt;

    if (point_lights != 0 || glow_lights != 0) {
        sceVu0CopyVector(&pos, &mtx->m[3]);
        pos.w = 0.0f;
        sceVu0AddVector(&pos, &pos, center);
        if (point_lights) {
            count = frame->glow_count = Glow_FindNear(0xFFFF, (u8)point_lights, glow_ids, &pos, 0);
        } else {
            count = frame->glow_count = Glow_FindNear(0xFFFF, (u8)glow_lights, glow_ids, &pos, 0);
        }

        if (count != 0) {
            if (point_lights) {
                Glow_UploadList(count, glow_ids);
            } else {
                dst = lights ? lights : &frame->lights;
                if ((u8)glow_lights < count) {
                    count = (u8)glow_lights;
                }

                frame->glow_count = 0;
                for (i = 0; i < (n = count); i++) {
                    glow = Glow_Get(glow_ids[i]);
                    radius = glow->radius;
                    pos_w = -glow->regs[gs_dbuff_index].pos.w;
                    sceVu0SubVector(&dir, &glow->regs[gs_dbuff_index].pos, &pos);
                    dir.w = 0.0f;
                    dist_sq = sceVu0InnerProduct(&dir, &dir);
                    sceVu0Normalize(&dir, &dir);
                    slot = 4 - (u8)glow_lights + i;
                    sceVu0CopyVector(&dst->dir[slot], &dir);
                    intensity = pos_w * (radius * radius - dist_sq);
                    if (intensity < 0.0f) {
                        intensity = 0.0f;
                    }

                    intensity = intensity * intensity;
                    intensity = intensity * intensity;
                    sceVu0ScaleVector(
                            &dst->col[slot], &glow->regs[gs_dbuff_index].color, intensity);
                    dst->dir[slot].w = glow->height;
                }
            }
        }
    }

    if (lights != NULL) {
        copy = flags & 1;
        pkt = GsPkt_Alloc(copy ? 0xD : 3);
        tag.w[0] = 0x10000001;
        tag.w[1] = 0;
        tag.w[2] = 0x10000000;
        tag.w[3] = 0x6C01002A;
        pkt[0].q = tag.q;
        pkt[1].q = *(u128 *)frame;
        if (copy) {
            tag.q = 0;
            tag.w[0] = 0x1000000A;
            tag.w[3] = 0x6C0A002B;
            pkt[2].q = tag.q;
            pkt[3].q = ((Qword *)lights)[0].q;
            pkt[4].q = ((Qword *)lights)[1].q;
            pkt[5].q = ((Qword *)lights)[2].q;
            pkt[6].q = ((Qword *)lights)[3].q;
            pkt[7].q = ((Qword *)lights)[4].q;
            pkt[8].q = ((Qword *)lights)[5].q;
            pkt[9].q = ((Qword *)lights)[6].q;
            pkt[10].q = ((Qword *)lights)[7].q;
            pkt[11].q = ((Qword *)lights)[8].q;
            pkt[12].q = ((Qword *)lights)[9].q;
        } else {
            tag.w[0] = 0x3000000A;
            tag.w[1] = (uptr)lights;
            tag.w[2] = 0;
            tag.w[3] = 0x6C0A002B;
            pkt[2].q = tag.q;
        }

        mdl_cur_lights = lights;
    } else {
        pkt = GsPkt_Alloc(1);
        ref_tag.w[0] = 0x3000000B;
        ref_tag.w[1] = (uptr)((s8 *)frame + frame->dma_offset);
        ref_tag.w[2] = 0x10000000;
        ref_tag.w[3] = 0x6C0B002A;
        pkt[0].q = ref_tag.q;
        mdl_cur_lights = (MdlLights *)(uptr)(ref_tag.w[1] + 0x10);
    }
}

/* Clips the segment from a sphere's centre (radius sphere->w) along -dir (length dir->w),
 * taken to view space, against the near and far planes and the four side planes. Writes the
 * kept part to clip->t0, t1; returns -1 when the segment is outside, 2 when it was clipped,
 * 0 when untouched. */

s32 Mdl_ClipFrustum(Mtx *mtx, Vec *sphere, Vec *dir, MdlClipPlanes *planes, MdlClip *clip) {
    Vec p;
    Vec q;
    u8 clipped;
    f32 len;
    f32 radius;
    f32 t0;
    f32 t1;
    f32 far;
    f32 pz;
    f32 qz;
    f32 limit;
    f32 sp;
    f32 dt;
    f32 dp;
    f32 dq;
    f32 sq;
    f32 ep;
    f32 eq;
    f32 side_x;
    f32 side_z;
    f32 top_y;
    f32 top_z;

    t1 = 1.0f;
    len = dir->w;
    radius = sphere->w;
    t0 = 0.0f;
    clipped = 0;
    if (game_settings.no_frustum_cull) {
        return MDL_CLIP_PARTIAL;
    }

    sceVu0CopyVector(&p, sphere);
    p.w = 1.0f;
    sceVu0ApplyMatrix(&p, mtx, &p);
    sceVu0ApplyMatrix(&p, &view_mtx, &p);
    q.x = p.x + -dir->x * len;
    q.y = p.y + -dir->y * len;
    q.z = p.z + -dir->z * len;
    p.z = -p.z;
    q.z = -q.z;
    far = clip->far;
    limit = clip->near - radius;
    pz = -p.z;
    qz = -q.z;
    if (pz <= limit) {
        if (qz <= limit) {
            return MDL_CLIP_OUTSIDE;
        }

        clipped = 1;
        sp = (limit + p.z) / (q.z - p.z);
        p.x = p.x - sp * (q.x - p.x);
        p.y = p.y - sp * (q.y - p.y);
        p.z = -limit;
        dt = -t1 * sp;
        t0 += dt;
        t1 -= dt;
    } else if (qz <= limit) {
        clipped = 1;
        sq = (limit + p.z) / (q.z - p.z);
        q.x = p.x - sq * (q.x - p.x);
        q.y = p.y - sq * (q.y - p.y);
        q.z = -limit;
        t1 = -t1 * sq;
    }

    limit = far + radius;
    if (!(pz < limit)) {
        if (!(qz < limit)) {
            return MDL_CLIP_OUTSIDE;
        }

        clipped = 1;
        sp = (limit + p.z) / (q.z - p.z);
        p.x = p.x - sp * (q.x - p.x);
        p.y = p.y - sp * (q.y - p.y);
        p.z = -limit;
        dt = -t1 * sp;
        t0 += dt;
        t1 -= dt;
    } else if (!(qz < limit)) {
        clipped = 1;
        sq = (limit + p.z) / (q.z - p.z);
        t1 = -t1 * sq;
        q.x = p.x - sq * (q.x - p.x);
        q.y = p.y - sq * (q.y - p.y);
        q.z = -limit;
    }

    limit = -radius;
    side_x = planes->side_x;
    side_z = planes->side_z;
    dp = side_x * p.x - side_z * p.z;
    dq = side_x * q.x - side_z * q.z;
    if (dp <= limit) {
        if (dq <= limit) {
            return MDL_CLIP_OUTSIDE;
        }

        clipped = 1;
        sp = (limit - dp) / (dq - dp);
        p.x = p.x + sp * (q.x - p.x);
        dt = t1 * sp;
        t0 += dt;
        t1 -= dt;
        p.y = p.y + sp * (q.y - p.y);
        p.z = p.z + sp * (q.z - p.z);
    } else if (dq <= limit) {
        clipped = 1;
        sq = (limit - dp) / (dq - dp);
        q.x = p.x + sq * (q.x - p.x);
        q.y = p.y + sq * (q.y - p.y);
        q.z = p.z + sq * (q.z - p.z);
        t1 = t1 * sq;
    }

    dp = -side_x * p.x - side_z * p.z;
    dq = -side_x * q.x - side_z * q.z;
    if (dp <= limit) {
        if (dq <= limit) {
            return MDL_CLIP_OUTSIDE;
        }

        clipped = 1;
        sp = (limit - dp) / (dq - dp);
        p.x = p.x + sp * (q.x - p.x);
        dt = t1 * sp;
        t0 += dt;
        t1 -= dt;
        p.y = p.y + sp * (q.y - p.y);
        p.z = p.z + sp * (q.z - p.z);
    } else if (dq <= limit) {
        clipped = 1;
        sq = (limit - dp) / (dq - dp);
        q.x = p.x + sq * (q.x - p.x);
        q.y = p.y + sq * (q.y - p.y);
        q.z = p.z + sq * (q.z - p.z);
        t1 = t1 * sq;
    }

    top_y = planes->top_y;
    top_z = planes->top_z;
    ep = -top_y * p.y - top_z * p.z;
    eq = -top_y * q.y - top_z * q.z;
    if (ep <= limit) {
        if (eq <= limit) {
            return MDL_CLIP_OUTSIDE;
        }

        clipped = 1;
        sp = (limit - ep) / (eq - ep);
        p.x = p.x + sp * (q.x - p.x);
        dt = t1 * sp;
        t0 += dt;
        t1 -= dt;
        p.y = p.y + sp * (q.y - p.y);
        p.z = p.z + sp * (q.z - p.z);
    } else if (eq <= limit) {
        clipped = 1;
        sq = (limit - ep) / (eq - ep);
        q.x = p.x + sq * (q.x - p.x);
        q.y = p.y + sq * (q.y - p.y);
        q.z = p.z + sq * (q.z - p.z);
        t1 = t1 * sq;
    }

    ep = top_y * p.y - top_z * p.z;
    eq = top_y * q.y - top_z * q.z;
    if (ep <= limit) {
        if (eq <= limit) {
            return MDL_CLIP_OUTSIDE;
        }

        clipped = 1;
        sp = (limit - ep) / (eq - ep);
        p.x = p.x + sp * (q.x - p.x);
        dt = t1 * sp;
        t0 += dt;
        p.y = p.y + sp * (q.y - p.y);
        t1 -= dt;
        p.z = p.z + sp * (q.z - p.z);
    } else if (eq <= limit) {
        clipped = 1;
        sq = (limit - ep) / (eq - ep);
        q.x = p.x + sq * (q.x - p.x);
        q.y = p.y + sq * (q.y - p.y);
        q.z = p.z + sq * (q.z - p.z);
        t1 = t1 * sq;
    }

    clip->t0 = t0;
    clip->t1 = t1;

    return clipped == 0 ? MDL_CLIP_INSIDE : MDL_CLIP_PARTIAL;
}

void Mdl_DrawWithOverlay(MdlRes *res, MdlInst *inst, MdlFrame *frame, Vec *light) {
    u32 count;
    s32 unused;
    u8 *base;
    u32 i;
    s8 vis;
    MdlMeshHeader *geom;
    MdlMesh *mesh;
    s32 *kagg;
    s8 mesh_vis;
    f32 near;
    f32 far;
    f32 cot;
    f32 cot_sq;
    f32 norm_x;
    f32 norm_y;
    MdlDrawMode mode;
    Vec view_dir;
    MdlClipPlanes planes;
    MdlClip clip;
    Vec dir;
    MdlOverlay overlay;

    if (game_settings.no_overlay) {
        return;
    }

    if (!inst->visible) {
        return;
    }

    if (!res->kagg_count) {
        return;
    }

    dir.x = light->x;
    dir.y = light->y;
    dir.z = light->z;
    dir.w = 0.0f;
    sceVu0Normalize(&dir, &dir);
    view_dir.x = view_mtx.m[0].x * dir.x + view_mtx.m[1].x * dir.y + view_mtx.m[2].x * dir.z;
    view_dir.y = view_mtx.m[0].y * dir.x + view_mtx.m[1].y * dir.y + view_mtx.m[2].y * dir.z;
    view_dir.z = view_mtx.m[0].z * dir.x + view_mtx.m[1].z * dir.y + view_mtx.m[2].z * dir.z;
    sceVu0Normalize(&view_dir, &view_dir);
    view_dir.w = 2.0f * (game_settings.no_frustum_cull ? 500.0f : res->center.w);
    norm_x = tanf(1.5f * (3.1415927f * game_settings.fov) / 360.0f);
    cot = 1.0f / norm_x;
    cot_sq = cot * cot;
    norm_y = 0.48999998f;
    norm_y = __rsqrt(1.0f, cot_sq + norm_y);
    norm_x = __rsqrt(1.0f, 1.0f + cot_sq);
    planes.side_x = cot * norm_x;
    planes.top_y = cot * norm_y;
    clip.near = proj_near;
    planes.side_z = norm_x;
    planes.top_z = 0.7f * norm_y;
    clip.far = proj_far;
    if (game_settings.no_frustum_cull) {
        vis = 2;
    } else {
        vis = Mdl_ClipFrustum(&frame->bones[1].m, &res->center, &view_dir, &planes, &clip);
        if (vis < MDL_CLIP_INSIDE) {
            return;
        }

        view_dir.w = view_dir.w * (clip.t0 + clip.t1);
    }

    ScreenFx_TargetOffscreen();
    base = res->file->addr;
    mesh = res->meshes;
    count = res->mesh_count;
    i = 0;
    kagg = (s32 *)((MdlHitGroup *)((s32 *)((MdlMotion *)&mesh[count] + res->motion_count) +
                                   res->track_count) +
                   res->hitg_count);
    for (; i < count; i++, mesh++, kagg++) {
        far = view_dir.w;
        near = 0.0f;
        if (frame->bones[i + 1].flags.hidden) {
            continue;
        }

        if (frame->bones[i + 1].flags.tree_hidden) {
            continue;
        }

        {
            geom = (MdlMeshHeader *)(base + mesh->geom);
            if (geom->has_bounds && vis == MDL_CLIP_PARTIAL) {
                mesh_vis = Mdl_ClipFrustum(
                        &frame->bones[i + 1].m, &geom->bounds, &view_dir, &planes, &clip);
                if (mesh_vis < MDL_CLIP_INSIDE) {
                    continue;
                }

                near = view_dir.w * clip.t0;
                far = view_dir.w * clip.t1;
            }

            mode.w = 0;
            Mdl_UploadMeshBones(geom, inst, frame, mode);
            Tex_FlushAll();
            overlay.model = res;
            overlay.inst = inst;
            overlay.mesh = i;
            overlay.kagg = base + *kagg;
            dir.w = view_dir.w;
            sceVu0CopyVector(&overlay.dir, &dir);
            overlay.near = near;
            overlay.far = far;
            overlay.reloc = res->file->dest - res->file->addr;
            ScreenFx_DrawModelOverlay(&overlay);
        }
    }

    ScreenFx_TargetFrame();
}

void Mdl_DrawMeshes(MdlRes *res, MdlInst *inst, MdlFrame *frame, MdlDrawMode mode) {
    Vec center;
    Vec bounds;
    MdlDrawFlags flags;
    MdlDrawMode saved_mode;
    MdlDrawMode mode_copy;
    MdlDrawFlags flags_copy;
    u8 *base;
    MdlMesh *meshes;
    MdlMaterial *materials;
    MdlBone *bones;
    s32 vis;
    u8 *verts;
    u32 batch_count;
    s32 dma_offset;
    u32 i;
    u8 mesh;
    s32 mesh_vis;
    MdlMeshHeader *geom;
    u8 *ptr;

    base = res->file->addr;
    dma_offset = res->file->dest - base;
    materials = (MdlMaterial *)(base + res->materials);
    meshes = res->meshes;
    bones = frame->bones;
    vis = 2;
    saved_mode = mode;
    flags.w = 0;
    flags.gouraud = 1;
    flags.textured = 0;
    flags.blend = 0;
    flags.pabe = 0;
    flags.fog = 1;
    flags.light_tex_pass = 0;
    flags.antialias = 0;
    flags.translucent = 0;
    flags.no_light_tex = mode.blend.no_light_tex;
    if (inst->hide_frames) {
        return;
    }

    mode_copy = mode;
    vu1_mesh_inside_addr = vu1_mesh_clip_addr;
    if (!game_settings.force_clip && !(mode_copy.unk_0_7 | mode_copy.unk_1_3 | mode_copy.unk_1_4) &&
            res->allow_noclip) {
        vu1_mesh_inside_addr = vu1_mesh_noclip_addr;
    }

    if (!inst->visible) {
        return;
    }

    if (res->motion_count == 0) {
        if (game_settings.no_frustum_cull) {
            vis = 2;
        } else {
            sceVu0CopyVector(&center, &res->center);
            center.w = 1.0f;
            sceVu0ApplyMatrix(&center, &bones->m, &center);
            center.w = res->center.w * bones->scale;
            vis = Gfx_SphereInFrustum(&center);
        }

        if (vis < MDL_CLIP_INSIDE) {
            return;
        }
    }

    i = 0;
    if (i < res->mesh_count) {
        do {
            if (i == 1) {
                mode.no_depth_write = 1;
                Mdl_SetTestMode(mode);
            } else {
                mode = saved_mode;
                Mdl_SetTestMode(saved_mode);
            }

            mesh_vis = vis;
            mesh = i;
            ptr = base + meshes[mesh].geom;
            verts = base + meshes[mesh].verts;
            geom = (MdlMeshHeader *)ptr;
            batch_count = geom->batch_count;
            if (frame->bones[mesh + 1].flags.hidden) {
                continue;
            }

            if (frame->bones[mesh + 1].flags.tree_hidden) {
                continue;
            }

            ptr += 0x10;
            if (geom->has_bounds) {
                if (mesh_vis == MDL_CLIP_PARTIAL) {
                    if (game_settings.no_frustum_cull) {
                        mesh_vis = 2;
                    } else {
                        sceVu0CopyVector(&bounds, &geom->bounds);
                        bounds.w = 1.0f;
                        sceVu0ApplyMatrix(&bounds, &frame->bones[mesh + 1].m, &bounds);
                        bounds.w = geom->bounds.w * frame->bones[mesh + 1].scale;
                        mesh_vis = Gfx_SphereInFrustum(&bounds);
                    }

                    if (mesh_vis < MDL_CLIP_INSIDE) {
                        continue;
                    }
                }

                ptr += 0x10;
            }

            Mdl_UploadMeshBones(geom, inst, frame, mode);
            if (geom->material != 0xFFFF || !inst->batch_materials) {
                Mdl_BindMaterial(res, inst, &materials[geom->material], dma_offset, &flags);
                flags_copy = flags;
                if (mesh_vis < MDL_CLIP_PARTIAL && !flags_copy.light_tex_pass) {
                    Mdl_EmitBatches(geom, (void *)ptr, verts, batch_count, dma_offset, flags_copy);
                } else {
                    Mdl_EmitBatchesCulled(geom, (void *)ptr, verts, batch_count, &bones[mesh] + 1,
                            mesh_vis, dma_offset, flags_copy);
                }
            } else {
                Mdl_EmitBatchesPerMaterial(geom, (void *)ptr, verts, batch_count, &bones[mesh] + 1,
                        mesh_vis, dma_offset, materials, res, inst, flags);
            }
        } while (++i < res->mesh_count);
    }
}

void Mdl_DrawMeshesB(MdlRes *res, MdlInst *inst, MdlFrame *frame, MdlDrawMode mode) {
    Vec center;
    Vec bounds;
    MdlDrawFlags flags;
    MdlDrawMode mode_copy;
    MdlDrawFlags flags_copy;
    u8 *base;
    MdlMesh *meshes;
    MdlMaterial *materials;
    MdlBone *bones;
    s32 vis;
    u8 *verts;
    u32 batch_count;
    u8 skip_first;
    s32 dma_offset;
    u32 i;
    u8 mesh;
    s32 mesh_vis;
    MdlMeshHeader *geom;
    u8 *ptr;

    base = res->file->addr;
    dma_offset = res->file->dest - base;
    materials = (MdlMaterial *)(base + res->materials);
    meshes = res->meshes;
    bones = frame->bones;
    vis = 2;
    flags.w = 0;
    flags.gouraud = 1;
    flags.textured = 0;
    flags.blend = 0;
    flags.pabe = 0;
    flags.fog = 1;
    flags.light_tex_pass = 0;
    flags.antialias = game_settings.antialias;
    flags.translucent = 0;
    flags.no_light_tex = mode.blend.no_light_tex;
    if (inst->hide_frames == 0) {
        mode_copy = mode;
        vu1_mesh_inside_addr = vu1_mesh_clip_addr;
        if (!game_settings.force_clip &&
                !(mode_copy.unk_0_7 | mode_copy.unk_1_3 | mode_copy.unk_1_4) && res->allow_noclip) {
            vu1_mesh_inside_addr = vu1_mesh_noclip_addr;
        }

        if (!inst->visible) {
            return;
        }

        if (res->motion_count == 0 && !inst->no_cull) {
            if (game_settings.no_frustum_cull) {
                vis = 2;
            } else {
                sceVu0CopyVector(&center, &res->center);
                center.w = 1.0f;
                sceVu0ApplyMatrix(&center, &bones->m, &center);
                center.w = res->center.w * bones->scale;
                vis = Gfx_SphereInFrustum(&center);
            }

            if (vis < MDL_CLIP_INSIDE) {
                return;
            }
        }

        if (mode.blend.translucent) {
            mode.blend.alpha_ref = 0;
            mode.no_depth_write = 1;
            flags.translucent = 1;
        }

        Mdl_SetTestMode(mode);
        i = 0;
        if (i < res->mesh_count) {
            skip_first = mode.blend.skip_mesh_0;
            do {
                if (i == 0 && skip_first) {
                    continue;
                }

                mesh_vis = vis;
                mesh = i;
                ptr = base + meshes[mesh].geom;
                verts = base + meshes[mesh].verts;
                geom = (MdlMeshHeader *)ptr;
                batch_count = geom->batch_count;
                if (frame->bones[mesh + 1].flags.hidden) {
                    continue;
                }

                if (frame->bones[mesh + 1].flags.tree_hidden) {
                    continue;
                }

                ptr += 0x10;
                if (geom->has_bounds) {
                    if (mesh_vis == MDL_CLIP_PARTIAL) {
                        if (game_settings.no_frustum_cull) {
                            mesh_vis = 2;
                        } else {
                            sceVu0CopyVector(&bounds, &geom->bounds);
                            bounds.w = 1.0f;
                            sceVu0ApplyMatrix(&bounds, &frame->bones[mesh + 1].m, &bounds);
                            bounds.w = geom->bounds.w * frame->bones[mesh + 1].scale;
                            mesh_vis = Gfx_SphereInFrustum(&bounds);
                        }

                        if (mesh_vis < MDL_CLIP_INSIDE) {
                            continue;
                        }
                    }

                    ptr += 0x10;
                }

                Mdl_UploadMeshBones(geom, inst, frame, mode);
                if (geom->material != 0xFFFF || !inst->batch_materials) {
                    Mdl_BindMaterial(res, inst, &materials[geom->material], dma_offset, &flags);
                    flags_copy = flags;
                    if (mesh_vis < MDL_CLIP_PARTIAL && !flags_copy.light_tex_pass) {
                        Mdl_EmitBatches(
                                geom, (void *)ptr, verts, batch_count, dma_offset, flags_copy);
                    } else {
                        Mdl_EmitBatchesCulled(geom, (void *)ptr, verts, batch_count,
                                &bones[mesh] + 1, mesh_vis, dma_offset, flags_copy);
                    }
                } else {
                    Mdl_EmitBatchesPerMaterial(geom, (void *)ptr, verts, batch_count,
                            &bones[mesh] + 1, mesh_vis, dma_offset, materials, res, inst, flags);
                }
            } while (++i < res->mesh_count);
        }
    }
}

void Mdl_DrawMesh(
        MdlRes *res, MdlInst *inst, MdlFrame *frame, s32 mesh, MdlDrawMode mode, u8 translucent) {
    u8 *base;
    MdlMesh *ent;
    MdlMesh *meshes;
    MdlMaterial *materials;
    MdlBone *bones;
    u8 *verts;
    u32 batch_count;
    u8 idx;
    s32 dma_offset;
    s32 vis;
    u8 *ptr;
    MdlMeshHeader *geom;
    s32 material;
    MdlDrawFlags flags;
    MdlDrawMode saved_mode;
    MdlDrawMode mode_copy;
    MdlDrawFlags flags_copy;
    Vec bounds;

    base = res->file->addr;
    meshes = res->meshes;
    materials = (MdlMaterial *)(base + res->materials);
    dma_offset = res->file->dest - base;
    bones = frame->bones;
    vis = 2;
    flags.w = 0;
    flags.gouraud = 1;
    flags.textured = 0;
    flags.blend = 0;
    flags.pabe = 0;
    flags.fog = 1;
    flags.light_tex_pass = 0;
    flags.antialias = game_settings.antialias;
    idx = translucent;
    flags.translucent = idx;
    if (inst->hide_frames) {
        return;
    }

    mode_copy = mode;
    vu1_mesh_inside_addr = vu1_mesh_clip_addr;
    if (!game_settings.force_clip && !(mode_copy.unk_0_7 | mode_copy.unk_1_3 | mode_copy.unk_1_4) &&
            res->allow_noclip) {
        vu1_mesh_inside_addr = vu1_mesh_noclip_addr;
    }

    if (!inst->visible) {
        return;
    }

    if (translucent) {
        saved_mode = mode;
        mode.blend.alpha_ref = 0;
        Mdl_SetTestMode(mode);
        mode = saved_mode;
    } else {
        Mdl_SetTestMode(mode);
    }

    idx = mesh;
    ent = meshes + idx;
    ptr = base + ent->geom;
    verts = base + ent->verts;
    geom = (MdlMeshHeader *)ptr;
    batch_count = geom->batch_count;
    if (frame->bones[idx + 1].flags.hidden) {
        return;
    }

    if (frame->bones[idx + 1].flags.tree_hidden) {
        return;
    }

    ptr += 0x10;
    if (geom->has_bounds) {
        if (game_settings.no_frustum_cull) {
            vis = 2;
        } else {
            sceVu0CopyVector(&bounds, &geom->bounds);
            bounds.w = 1.0f;
            sceVu0ApplyMatrix(&bounds, &frame->bones[idx + 1].m, &bounds);
            bounds.w = geom->bounds.w * frame->bones[idx + 1].scale;
            vis = Gfx_SphereInFrustum(&bounds);
        }

        if (vis < MDL_CLIP_INSIDE) {
            return;
        }

        ptr += 0x10;
    }

    Mdl_UploadMeshBones(geom, inst, frame, mode);
    material = geom->material;
    if (material != 0xFFFF || !inst->batch_materials) {
        Mdl_BindMaterial(res, inst, &materials[(u16)material], dma_offset, &flags);
        flags_copy = flags;
        if (vis < MDL_CLIP_PARTIAL && !flags_copy.light_tex_pass) {
            Mdl_EmitBatches(geom, (void *)ptr, verts, batch_count, dma_offset, flags_copy);
        } else {
            Mdl_EmitBatchesCulled(geom, (void *)ptr, verts, batch_count, bones + idx + 1, vis,
                    dma_offset, flags_copy);
        }
    } else {
        Mdl_EmitBatchesPerMaterial(geom, (void *)ptr, verts, batch_count, bones + idx + 1, vis,
                dma_offset, materials, res, inst, flags);
    }
}

void Mdl_DrawBoneMesh(MdlRes *res, MdlInst *inst, MdlFrame *frame, s32 bone, MdlDrawMode mode) {
    s32 dma_offset;
    u8 *base;
    MdlBone *bones;
    s32 mesh;
    u16 material;
    s32 unused;
    MdlMesh *meshes;
    s32 vis;
    MdlMeshHeader *geom;
    u8 *ptr;
    u8 *verts;
    MemPoolBlock *file;
    MdlMaterial *materials;
    s32 batch_count;
    Vec bounds;
    MdlDrawFlags flags;
    MdlDrawMode mode_copy;
    MdlDrawFlags flags_copy;

    meshes = res->meshes;
    file = res->file;
    bones = frame->bones;
    base = file->addr;
    dma_offset = file->dest - base;
    materials = (MdlMaterial *)(base + res->materials);
    flags.w = 0;
    flags.gouraud = 1;
    flags.textured = 0;
    flags.blend = 0;
    flags.pabe = 0;
    flags.fog = 1;
    flags.light_tex_pass = 0;
    flags.antialias = game_settings.antialias;
    flags.translucent = 0;
    vis = 2;
    if (inst->hide_frames != 0) {
        return;
    }

    mode_copy = mode;
    vu1_mesh_inside_addr = vu1_mesh_clip_addr;
    if (!game_settings.force_clip) {
        if ((mode_copy.unk_0_7 | mode_copy.unk_1_3 | mode_copy.unk_1_4) == 0 && res->allow_noclip) {
            vu1_mesh_inside_addr = vu1_mesh_noclip_addr;
        }
    }

    if (!inst->visible) {
        return;
    }

    mesh = bones[bone].index;
    ptr = base + meshes[mesh].geom;
    geom = (MdlMeshHeader *)ptr;
    verts = base + meshes[mesh].verts;
    batch_count = geom->batch_count;
    if (mesh == 0xFF) {
        return;
    }

    if (frame->bones[bone].flags.hidden) {
        return;
    }

    if (frame->bones[bone].flags.tree_hidden) {
        return;
    }

    Mdl_SetTestMode(mode);
    ptr += 0x10;
    if (geom->has_bounds) {
        if (game_settings.no_frustum_cull) {
            vis = 2;
        } else {
            sceVu0CopyVector(&bounds, &geom->bounds);
            bounds.w = 1.0f;
            sceVu0ApplyMatrix(&bounds, &bones[bone].m, &bounds);
            bounds.w = geom->bounds.w * bones[bone].scale;
            vis = Gfx_SphereInFrustum(&bounds);
        }

        if (vis < MDL_CLIP_INSIDE) {
            return;
        }

        ptr += 0x10;
    }

    Mdl_UploadBone(geom, inst, frame, bone, mode);
    if ((material = geom->material) != 0xFFFF || !inst->batch_materials) {
        Mdl_BindMaterial(res, inst, &materials[material], dma_offset, &flags);
        flags_copy = flags;
        if (vis < MDL_CLIP_PARTIAL && !flags_copy.light_tex_pass) {
            Mdl_EmitBatches(geom, (void *)ptr, verts, batch_count, dma_offset, flags_copy);
        } else {
            Mdl_EmitBatchesCulled(geom, (void *)ptr, verts, batch_count, &bones[bone], vis,
                    dma_offset, flags_copy);
        }
    } else {
        Mdl_EmitBatchesPerMaterial(geom, (void *)ptr, verts, batch_count, &bones[bone], vis,
                dma_offset, materials, res, inst, flags);
    }
}

/* tag.w[1] and tag.w[3] are written through pointers taken at their first use: that gives
 * retail's saved-register order (pkt, addr_word, vif_word). */
static void Mdl_UploadBone(
        MdlMeshHeader *geom, MdlInst *inst, MdlFrame *frame, s32 bone, MdlDrawMode mode) {
    Qword *pkt;
    u32 *addr_word;
    u32 *vif_word;
    Vec *vec;
    MdlDrawMode mode_copy;
    Qword tag;
    Qword mode_qw;
    u8 morphs;
    u32 mode_bits;
    s32 mode_field;

    pkt = GsPkt_Alloc((geom->morph_count != 0) + 5);
    tag.q = 0;
    tag.w[0] = 0x30000004;
    addr_word = &tag.w[1];
    *addr_word = (sptr)&frame->bones[bone] + frame->dma_offset;
    vif_word = &tag.w[3];
    *vif_word = 0x6C040018;
    pkt[0].q = tag.q;
    pkt++;
    if (geom->morph_count) {
        morphs = geom->morph_count;
        tag.w[0] = ((morphs >> 2) + 1) | 0x30000000;
        *addr_word = (sptr)(frame->bones + 1)[geom->bone].morph_weights + frame->dma_offset;
        *vif_word = (((morphs >> 2) + 1) << 16) | 0x6C000038;
        pkt[0].q = tag.q;
        pkt++;
    }

    tag.q = 0;
    tag.w[0] = 0x10000001;
    *vif_word = 0x6C010028;
    mode_copy = mode;
    mode_field = mode_copy.unk_0_7;
    mode_bits = mode_field & 3;
    if (mode_bits == 0) {
        mode_bits = mode_copy.unk_1_3 ? 0x100 : (mode_copy.unk_1_4 ? 0x200 : 0);
    }

    mode_bits |= ((mode_field >> 2) & 3) << 4;
    mode_qw.w[0] = mode_bits;
    mode_qw.w[1] = 0;
    mode_qw.w[2] = 0;
    mode_qw.w[3] = (game_settings.unk_41_3 ? 0 : 4) | (game_settings.force_clip ? 8 : 0);
    pkt[0].q = tag.q;
    pkt[1].q = mode_qw.q;
    vec = &frame->bones[bone].default_light;
    sceVu0CopyVector(vec, &default_light_bone);
    tag.q = 0;
    tag.w[0] = 0x30000001;
    *addr_word = (sptr)vec + frame->dma_offset;
    *vif_word = 0x6C010029;
    pkt[2].q = tag.q;
    tag.q = 0;
    tag.w[0] = 0x10000000;
    *vif_word = vu1_mesh_setup_addr | 0x15000000;
    pkt[3].q = tag.q;
    GsPkt_Commit();
}

static void Mdl_UploadMeshBones(
        MdlMeshHeader *geom, MdlInst *inst, MdlFrame *frame, MdlDrawMode mode) {
    Qword tag;
    Qword mode_qw;
    MdlDrawMode mode_copy;
    u32 bone_count;
    uptr pkt;
    u32 i;
    u32 mode_bits;
    u8 morphs;

    bone_count = geom->bone_count;
    if (!inst->skinned) {
        bone_count = 0;
    }

    pkt = (uptr)GsPkt_Alloc(bone_count + 5 + (geom->morph_count != 0));
    tag.q = 0;
    tag.w[0] = 0x30000004;
    tag.w[1] = (uptr) & (frame->bones + 1)[geom->bone] + frame->dma_offset;
    tag.w[3] = (0 * 4 + 0x18) | 0x6C040000;
    *(u128 *)pkt = tag.q;
    pkt += 16;
    if ((frame->bones + 1)[geom->bone].flags.detached) {
        for (i = 0; i < bone_count; i++) {
            tag.w[0] = 0x30000004;
            tag.w[1] = (uptr) & (frame->bones + 1)[geom->bone] + frame->dma_offset;
            tag.w[3] = ((i + 1) * 4 + 0x18) | 0x6C040000;
            *(u128 *)pkt = tag.q;
            pkt += 16;
        }
    } else {
        for (i = 0; i < bone_count; i++) {
            tag.w[0] = 0x30000004;
            tag.w[1] = (uptr) & (frame->bones + 1)[geom->bones[i]] + frame->dma_offset;
            tag.w[3] = ((i + 1) * 4 + 0x18) | 0x6C040000;
            *(u128 *)pkt = tag.q;
            pkt += 16;
        }
    }

    if ((morphs = geom->morph_count) != 0) {
        tag.w[0] = ((morphs >> 2) + 1) | 0x30000000;
        tag.w[1] = (uptr)(frame->bones + 1)[geom->bone].morph_weights + frame->dma_offset;
        tag.w[3] = (((geom->morph_count >> 2) + 1) << 16) | 0x6C000038;
        *(u128 *)pkt = tag.q;
        pkt += 16;
    }

    tag.q = 0;
    tag.w[0] = 0x10000001;
    tag.w[3] = 0x6C010028;
    mode_copy = mode;
    mode_bits = mode_copy.unk_0_7 & 3;
    if (mode_bits == 0) {
        mode_bits = mode_copy.unk_1_3 ? 0x100 : (mode_copy.unk_1_4 ? 0x200 : 0);
    }

    mode_bits |= ((mode_copy.unk_0_7 >> 2) & 3) << 4;
    mode_qw.w[0] = mode_bits;
    mode_qw.w[1] = geom->morph_count;
    mode_qw.w[2] = geom->unk_E_3;
    mode_qw.w[3] =
            bone_count | (game_settings.unk_41_3 ? 0 : 4) | (game_settings.force_clip ? 8 : 0);
    ((u128 *)pkt)[0] = tag.q;
    ((u128 *)pkt)[1] = mode_qw.q;
    sceVu0CopyVector(&(frame->bones + 1)[geom->bone].default_light, &default_light_bone);
    tag.q = 0;
    tag.w[0] = 0x30000001;
    tag.w[1] = (uptr) & (frame->bones + 1)[geom->bone].default_light + frame->dma_offset;
    tag.w[3] = 0x6C010029;
    ((u128 *)pkt)[2] = tag.q;
    tag.q = 0;
    tag.w[0] = 0x10000000;
    tag.w[3] = vu1_mesh_setup_addr | 0x15000000;
    ((u128 *)pkt)[3] = tag.q;
    GsPkt_Commit();
}

static void Mdl_EmitBatchesPerMaterial(MdlMeshHeader *geom, MdlBoundedBatch *batches, u8 *verts,
        u32 count, MdlBone *bone, s32 vis, s32 dma_offset, MdlMaterial *materials, MdlRes *res,
        MdlInst *inst, MdlDrawFlags flags) {
    MdlBatch *batch;
    s32 cur_vis;
    u32 i;
    u8 *vtx;
    Qword *pkt;
    Qword tag;
    Vec bounds;

    cur_vis = vis;
    for (i = 0; i < count; i++) {
        if (game_settings.only_strip != -1 && game_settings.only_strip != i) {
            continue;
        }

        if (geom->batch_bounds) {
            cur_vis = vis;
            batch = &batches[i].batch;
            if (cur_vis == MDL_CLIP_PARTIAL) {
                if (game_settings.no_frustum_cull) {
                    cur_vis = 2;
                } else {
                    sceVu0CopyVector(&bounds, &batches[i].bounds);
                    bounds.w = 1.0f;
                    sceVu0ApplyMatrix(&bounds, (Mtx *)bone, &bounds);
                    bounds.w = ((MdlBoundedBatch *)batch)->bounds.w * bone->scale;
                    cur_vis = Gfx_SphereInFrustum(&bounds);
                }

                if (cur_vis < MDL_CLIP_INSIDE) {
                    continue;
                }
            }
        } else {
            batch = &((MdlBatch *)batches)[i];
        }

        vtx = verts + batch->vertex_offset * 16;
        if (batch->material != 0xFFFF) {
            Mdl_BindMaterial(res, inst, &materials[batch->material], dma_offset, &flags);
        }

        if (flags.light_tex_pass) {
            pkt = GsPkt_Alloc(4);
            tag.q = 0;
            tag.w[0] = 0x30000002;
            tag.w[1] = (uptr)&mdl_giftags[(batch->nloop << 5) | (flags.gouraud << 4) |
                                          (flags.textured << 3) | (flags.fog << 2) |
                                          (flags.blend << 1) | flags.antialias];
            tag.w[3] = 0x6C028000;
            pkt[0].q = tag.q;
            tag.q = 0;
            tag.w[0] = 0x30000002;
            tag.w[1] = (uptr)&mdl_light_tex_giftags[batch->nloop];
            tag.w[3] = 0x6C0200A6;
            pkt[1].q = tag.q;
            tag.q = 0;
            tag.w[0] = batch->vertex_qwc | 0x30000000;
            tag.w[1] = (uptr)(vtx + dma_offset);
            pkt[2].q = tag.q;
            tag.q = 0;
            tag.w[0] = 0x10000000;
            tag.w[3] = 0x10000000;
            tag.w[2] = vu1_mesh_light_tex_addr | 0x15000000;
            pkt[3].q = tag.q;
            GsPkt_Commit();
        } else {
            pkt = GsPkt_Alloc(3);
            tag.q = 0;
            tag.w[0] = 0x30000002;
            tag.w[1] = (uptr)&mdl_giftags[(batch->nloop << 5) | (flags.gouraud << 4) |
                                          (flags.textured << 3) | (flags.fog << 2) |
                                          (flags.blend << 1) | flags.antialias];
            tag.w[3] = 0x6C028000;
            pkt[0].q = tag.q;
            tag.q = 0;
            tag.w[0] = batch->vertex_qwc | 0x30000000;
            tag.w[1] = (uptr)(vtx + dma_offset);
            pkt[1].q = tag.q;
            tag.q = 0;
            tag.w[0] = 0x10000000;
            if (cur_vis < MDL_CLIP_PARTIAL) {
                tag.w[3] = 0x10000000;
                tag.w[2] = vu1_mesh_inside_addr | 0x15000000;
            } else {
                tag.w[3] = 0x10000000;
                tag.w[2] = vu1_mesh_clip_addr | 0x15000000;
            }

            pkt[2].q = tag.q;
            GsPkt_Commit();
        }
    }
}

static void Mdl_EmitBatchesCulled(MdlMeshHeader *geom, MdlBoundedBatch *batches, u8 *verts,
        u32 count, MdlBone *bone, s32 vis, s32 dma_offset, MdlDrawFlags flags) {
    Qword tag;
    Vec bounds;
    f32 radius;
    MdlBatch *batch;
    s32 cur_vis;
    u32 i;
    Qword *pkt;

    cur_vis = vis;
    for (i = 0; i < count; i++) {
        if (game_settings.only_strip != -1 && game_settings.only_strip != i) {
            continue;
        }

        if (geom->batch_bounds) {
            batch = &batches[i].batch;
            cur_vis = vis;
            if (vis == MDL_CLIP_PARTIAL) {
                if (game_settings.no_frustum_cull) {
                    cur_vis = 2;
                } else {
                    sceVu0CopyVector(&bounds, &batches[i].bounds);
                    bounds.w = 1.0f;
                    sceVu0ApplyMatrix(&bounds, (Mtx *)bone, &bounds);
                    radius = batches[i].bounds.w;
                    bounds.w = radius * bone->scale;
                    cur_vis = Gfx_SphereInFrustum(&bounds);
                }

                if (cur_vis < MDL_CLIP_INSIDE) {
                    continue;
                }
            }
        } else {
            batch = &((MdlBatch *)batches)[i];
        }

        if (flags.light_tex_pass) {
            u8 *vtx = verts + batch->vertex_offset * 16;

            pkt = GsPkt_Alloc(4);
            tag.q = 0;
            tag.w[0] = 0x30000002;
            tag.w[1] = (uptr)
                    mdl_giftags[(batch->nloop << 5) | (flags.gouraud << 4) | (flags.textured << 3) |
                                (flags.fog << 2) | (flags.blend << 1) | flags.antialias];
            tag.w[3] = 0x6C028000;
            pkt[0].q = tag.q;
            tag.q = 0;
            tag.w[0] = 0x30000002;
            tag.w[1] = (uptr)mdl_light_tex_giftags[batch->nloop];
            tag.w[3] = 0x6C0200A6;
            pkt[1].q = tag.q;
            tag.q = 0;
            tag.w[0] = batch->vertex_qwc | 0x30000000;
            tag.w[1] = (uptr)(vtx + dma_offset);
            pkt[2].q = tag.q;
            tag.q = 0;
            tag.w[0] = 0x10000000;
            tag.w[3] = 0x10000000;
            tag.w[2] = vu1_mesh_light_tex_addr | 0x15000000;
            pkt[3].q = tag.q;
            GsPkt_Commit();
        } else {
            u8 *vtx = verts + batch->vertex_offset * 16;

            pkt = GsPkt_Alloc(3);
            tag.q = 0;
            tag.w[0] = 0x30000002;
            tag.w[1] = (uptr)
                    mdl_giftags[(batch->nloop << 5) | (flags.gouraud << 4) | (flags.textured << 3) |
                                (flags.fog << 2) | (flags.blend << 1) | flags.antialias];
            tag.w[3] = 0x6C028000;
            pkt[0].q = tag.q;
            tag.q = 0;
            tag.w[0] = batch->vertex_qwc | 0x30000000;
            tag.w[1] = (uptr)(vtx + dma_offset);
            pkt[1].q = tag.q;
            tag.q = 0;
            tag.w[0] = 0x10000000;
            if (cur_vis < MDL_CLIP_PARTIAL) {
                tag.w[3] = 0x10000000;
                tag.w[2] = vu1_mesh_inside_addr | 0x15000000;
            } else {
                tag.w[3] = 0x10000000;
                tag.w[2] = vu1_mesh_clip_addr | 0x15000000;
            }

            pkt[2].q = tag.q;
            GsPkt_Commit();
        }
    }
}

static void Mdl_EmitBatches(MdlMeshHeader *geom, MdlBatch *batches, u8 *verts, u32 count,
        s32 dma_offset, MdlDrawFlags flags) {
    MdlBatch *batch;
    u32 i;
    u8 *vtx;
    Qword *pkt;
    Qword tag;
    s32 only = game_settings.only_strip;

    if (only == -1) {
        pkt = GsPkt_Alloc(count * 2 + 1);
        for (i = 0; i < count; i++) {
            if (geom->batch_bounds) {
                batch = (MdlBatch *)&((MdlBoundedBatch *)batches)[i];
            } else {
                batch = &batches[i];
            }

            vtx = verts + batch->vertex_offset * 16;
            tag.q = 0;
            tag.w[0] = 0x30000002;
            tag.w[1] = (uptr)&mdl_giftags[batch->nloop << 5 | flags.gouraud << 4 |
                                          flags.textured << 3 | flags.fog << 2 | flags.blend << 1 |
                                          flags.antialias];
            if (i != 0) {
                tag.w[2] = vu1_mesh_inside_addr | 0x15000000;
            }

            tag.w[3] = 0x6C028000;
            pkt[0].q = tag.q;
            tag.q = 0;
            tag.w[0] = batch->vertex_qwc | 0x30000000;
            tag.w[1] = (uptr)(vtx + dma_offset);
            pkt[1].q = tag.q;
            pkt += 2;
            if (i == count - 1) {
                tag.q = 0;
                tag.w[0] = 0x10000000;
                tag.w[3] = 0x10000000;
                tag.w[2] = vu1_mesh_inside_addr | 0x15000000;
                pkt[0].q = tag.q;
                pkt++;
            }
        }

        GsPkt_Commit();
    } else if (only < (s32)count) {
        batch = geom->batch_bounds ? (MdlBatch *)&((MdlBoundedBatch *)batches)[only]
                                   : &batches[only];
        pkt = GsPkt_Alloc(3);
        vtx = verts + batch->vertex_offset * 16;
        tag.q = 0;
        tag.w[0] = 0x30000002;
        tag.w[1] = (uptr)&mdl_giftags[batch->nloop << 5 | flags.gouraud << 4 | flags.textured << 3 |
                                      flags.fog << 2 | flags.blend << 1 | flags.antialias];
        tag.w[3] = 0x6C028000;
        pkt[0].q = tag.q;
        tag.q = 0;
        tag.w[0] = batch->vertex_qwc | 0x30000000;
        tag.w[1] = (uptr)(vtx + dma_offset);
        pkt[1].q = tag.q;
        tag.q = 0;
        tag.w[0] = 0x10000000;
        tag.w[3] = 0x10000000;
        tag.w[2] = vu1_mesh_inside_addr | 0x15000000;
        pkt[2].q = tag.q;
        GsPkt_Commit();
    }
}

static void Mdl_SetTestMode(MdlDrawMode mode) {
    switch ((mode.no_depth_test ? 2 : 0) | (mode.no_depth_write ? 1 : 0)) {
    case MDL_TEST_DEPTH:
        GsPkt_BeginAD();
        GsPkt_SetReg(0x47, ((u64)alpha_test_refs[mode.blend.alpha_ref] << 4) | 0x5000D);
        GsPkt_SetReg(0x49, 0);
        GsPkt_EndAD();
        break;
    case MDL_TEST_NO_WRITE:
        GsPkt_BeginAD();
        GsPkt_SetReg(0x47, 0x51001);
        GsPkt_SetReg(0x49, 0);
        GsPkt_EndAD();
        break;
    case MDL_TEST_NO_TEST:
        GsPkt_BeginAD();
        GsPkt_SetReg(0x47, ((u64)alpha_test_refs[mode.blend.alpha_ref] << 4) | 0x3000D);
        GsPkt_SetReg(0x49, 0);
        GsPkt_EndAD();
        break;
    case MDL_TEST_NO_DEPTH:
        GsPkt_BeginAD();
        GsPkt_SetReg(0x47, 0x31001);
        GsPkt_SetReg(0x49, 0);
        GsPkt_EndAD();
        break;
    }
}

void Mdl_SetTextures(MdlRes *res, MemPoolBlock *textures, s32 owned) {
    res->textures = textures;
    res->owns_textures = owned;
}

static void Mdl_BindMaterial(
        MdlRes *res, MdlInst *inst, MdlMaterial *mat, s32 dma_offset, MdlDrawFlags *flags) {
    Qword tag;
    Vec light_tex_color;
    Qword fx_tag;
    union {
        u64 d;
        u32 w[2];
        u8 b[8];
    } name;
    union {
        u32 w;
        u8 b[4];
    } light_tex_params;
    Qword *pkt;

    if (game_settings.use_override_material) {
        mat = &mdl_override_material;
    }

    if (flags->translucent) {
        flags->blend = 1;
        flags->pabe = 0;
        flags->antialias = 0;
    }

    if (!game_settings.drawing_effects) {
        pkt = GsPkt_Alloc(1);
        tag.q = 0;
        tag.w[1] = (uptr)((s8 *)mat + dma_offset);
        tag.w[0] = 0x30000002;
        tag.w[3] = 0x6D040054;
        pkt->q = tag.q;
        GsPkt_Commit();
    } else {
        pkt = GsPkt_Alloc(1);
        fx_tag.q = 0;
        fx_tag.w[1] = (uptr)((s8 *)mat + dma_offset);
        fx_tag.w[0] = 0x30000001;
        fx_tag.w[3] = 0x6D020054;
        pkt->q = fx_tag.q;
        GsPkt_Commit();
    }

    flags->textured = 0;
    flags->gouraud = mat->gouraud;
    if (flags->translucent) {
        GsPkt_BeginAD();
        GsPkt_SetReg(0x42, 0x44);
        GsPkt_EndAD();
    } else {
        flags->blend = mat->blend;
        if (flags->blend) {
            GsPkt_BeginAD();
            GsPkt_SetReg(0x42, (u64)mat->alpha_a | ((u64)mat->alpha_b << 2) |
                                       ((u64)mat->alpha_c << 4) | ((u64)mat->alpha_d << 6) |
                                       ((u64)mat->alpha_fix << 32));
            GsPkt_EndAD();
        }
    }

    if (flags->antialias) {
        GsPkt_BeginAD();
        GsPkt_SetReg(0x42, 0x44);
        GsPkt_EndAD();
    }

    if (inst->textured) {
        flags->light_tex_pass = 0;
        if (mat->texture_hash != (u64)-1) {
            if (mat->texture == 0) {
                if (res->textures) {
                    mat->texture = (uptr)Tex_Find(mat->texture_hash, res->textures);
                }

                if (mat->texture == 0 && res->has_tex_dict) {
                    mat->texture = (uptr)Tex_Find(mat->texture_hash, res->file);
                }

                if (mat->texture == 0) {
                    mat->texture = (uptr)Tex_FindByHash(mat->texture_hash);
                }
            }

            if (mat->texture) {
                Tex_Bind(MDL_TEXTURE(mat->texture));
                if (MDL_TEXTURE(mat->texture)->kind == TEX_KIND_RESIDENT) {
                    mat->texture = 0;
                }

                flags->textured = 1;
            }
        }

        if (!flags->no_light_tex) {
            if (mat->light_tex_name != (u64)-1) {
                name.d = mat->light_tex_name;
                if (name.w[0] == (tex_prefix_txfn[0] | (tex_prefix_txfn[1] << 8) |
                                         (tex_prefix_txfn[2] << 16) | (tex_prefix_txfn[3] << 24))) {
                    light_tex_color.x = FIX12_SCALE * mat->light_tex_r;
                    light_tex_color.y = FIX12_SCALE * mat->light_tex_g;
                    light_tex_color.z = FIX12_SCALE * mat->light_tex_b;
                    light_tex_color.w = 0.0f;
                    light_tex_params.b[3] = name.b[4] - '0';
                    light_tex_params.b[2] = name.b[5] - '0';
                    light_tex_params.b[1] = name.b[6] - '0';
                    light_tex_params.b[0] = name.b[7] - '0';
                    if (LightTex_Bind(light_tex_params.w, mdl_cur_lights, &light_tex_color)) {
                        flags->light_tex_pass = 1;
                    }
                }
            }
        }
    }

    if (flags->pabe != mat->pabe) {
        flags->pabe = mat->pabe;
        GsPkt_BeginAD();
        GsPkt_SetReg(0x49, flags->pabe);
        GsPkt_EndAD();
    }
}

MdlRes **Mdl_Load(MdlPool *mp, MemPoolBlock *file) {
    s32 size;
    MdlRes **handle;
    MdlFileHeader *hdr;

    hdr = (MdlFileHeader *)Stam_GetChunkData((StamChunk *)file->addr);
    size = hdr->mesh_count * sizeof(MdlMesh) + MDL_RES_HEADER_SIZE +
           hdr->motion_count * sizeof(MdlMotion) + hdr->track_count * sizeof(s32) +
           hdr->hitg_count * sizeof(MdlHitGroup) + hdr->kagg_count * sizeof(s32) +
           hdr->tex_anim_count * sizeof(MdlTexAnim);
    handle = Pool_Alloc(mp->pool, size);
    if (handle == 0) {
        return 0;
    }

    Pool_ListAppend(&mp->models, handle);
    memset(*handle, 0, size);
    (*handle)->file = file;
    (*handle)->mesh_count = hdr->mesh_count;
    (*handle)->motion_count = hdr->motion_count;
    (*handle)->track_count = hdr->track_count;
    (*handle)->hitg_count = hdr->hitg_count;
    (*handle)->kagg_count = hdr->kagg_count;
    (*handle)->tex_anim_count = hdr->tex_anim_count;
    (*handle)->material_count = hdr->material_count;
    (*handle)->ref_count = 0;
    (*handle)->textures = 0;
    (*handle)->flags = 0;
    (*handle)->kind = hdr->kind;
    (*handle)->allow_noclip = 0;
    if (hdr->kind == MDL_KIND_SCALE_1 && !hdr->unk_D_0 && !hdr->unk_D_2) {
        (*handle)->allow_noclip = 1;
    }

    (*handle)->owns_textures = 0;
    Mdl_Relocate((StamChunk *)file->addr, *handle);

    return handle;
}

void Mdl_LoadAnimModels(MdlPoolArg pool, MemPoolBlock *file, MdlRes ****out_models,
        u32 **out_counts, s32 **out_offsets) {
    u32 i;
    u32 j;
    StamChunk *chunk;
    StamChunk *child;
    MdlRes **handle;
    MdlFileHeader *hdr;
    StamChunk *tani;
    StamChunk *root;
    u32 **counts;
    s32 **offsets;
    MdlRes ****models;
    const s8 *tag1;
    const s8 *tag2;
    const s8 *tag3;
    s32 size;

    i = 0;
    root = (StamChunk *)file->addr;
    chunk = (StamChunk *)((s8 *)root + root->child_offset);
    if (i < root->child_count) {
        models = out_models;
        counts = out_counts;
        offsets = out_offsets;
        tag1 = &mdl_tani_tag[1];
        tag2 = &mdl_tani_tag[2];
        tag3 = &mdl_tani_tag[3];
        do {
            switch (chunk->tag) {
            case TAG_STOI:
                child = (StamChunk *)((s8 *)chunk + chunk->child_offset);
                for (j = 0; j < chunk->child_count;
                        j++, child = (StamChunk *)((s8 *)child + child->size)) {
                    switch (child->tag) {
                    case TAG_STAM:
                        tani = Stam_FindChunk(child, (s32)(mdl_tani_tag[0] | (*tag1 << 8) |
                                                             (*tag2 << 16) | (*tag3 << 24)));
                        hdr = (MdlFileHeader *)Stam_GetChunkData(child);
                        size = hdr->mesh_count * sizeof(MdlMesh) + MDL_RES_HEADER_SIZE +
                               hdr->motion_count * sizeof(MdlMotion) +
                               hdr->track_count * sizeof(s32) +
                               hdr->hitg_count * sizeof(MdlHitGroup) +
                               hdr->kagg_count * sizeof(s32);
                        handle = Pool_Alloc(pool->pool, size);
                        Pool_ListAppend(&pool->models, handle);
                        memset((*handle), 0, size);
                        (*handle)->file = file;
                        (*handle)->mesh_count = hdr->mesh_count;
                        (*handle)->motion_count = hdr->motion_count;
                        (*handle)->track_count = hdr->track_count;
                        (*handle)->hitg_count = hdr->hitg_count;
                        (*handle)->kagg_count = hdr->kagg_count;
                        (*handle)->material_count = hdr->material_count;
                        (*handle)->ref_count = 0;
                        (*handle)->textures = 0;
                        (*handle)->flags = 0;
                        (*handle)->kind = hdr->kind;
                        (*handle)->allow_noclip = 0;
                        if (hdr->kind == MDL_KIND_SCALE_1 && hdr->unk_D_0 == 0 &&
                                hdr->unk_D_2 == 0) {
                            (*handle)->allow_noclip = 1;
                        }

                        (*handle)->owns_textures = 0;
                        (*handle)->shared_file = 1;
                        Mdl_Relocate(child, (*handle));
                        **models = handle;
                        if (tani != NULL) {
                            **counts = tani->block.count;
                            **offsets = Stam_GetChunkData(tani) - file->addr;
                        } else {
                            **counts = 0;
                            **offsets = 0;
                        }

                        counts++;
                        offsets++;
                        models++;
                    }
                }
            }

            i++;
            chunk = (StamChunk *)((s8 *)chunk + chunk->size);
        } while (i < root->child_count);
    }
}

s32 Mdl_FindMotionTable(MdlRes *res) {
    s32 chunk = (sptr)Stam_FindChunk((StamChunk *)res->file->addr,
            (s32)(mdl_tani_tag[0] | (mdl_tani_tag[1] << 8) | (mdl_tani_tag[2] << 0x10) |
                    (mdl_tani_tag[3] << 0x18)));

    if (chunk == 0) {
        return 0;
    }

    return chunk - (sptr)res->file->addr;
}

const s8 tex_prefix_txfn[8] = "TXFN";
const s8 mdl_tani_tag[8] = "TANI";

MdlRes **Mdl_LoadChunk(MdlPool *mp, MemPoolBlock *file, StamChunk *chunk) {
    MdlRes **handle;
    MdlFileHeader *hdr;
    s32 size;

    handle = NULL;
    switch (chunk->tag) {
    case TAG_STAM:
        hdr = (MdlFileHeader *)Stam_GetChunkData(chunk);
        size = hdr->mesh_count * sizeof(MdlMesh) + MDL_RES_HEADER_SIZE +
               hdr->motion_count * sizeof(MdlMotion) + hdr->track_count * sizeof(s32) +
               hdr->hitg_count * sizeof(MdlHitGroup) + hdr->kagg_count * sizeof(s32);
        handle = Pool_Alloc(mp->pool, size);
        Pool_ListAppend(&mp->models, handle);
        memset((*handle), 0, size);
        (*handle)->file = file;
        (*handle)->mesh_count = hdr->mesh_count;
        (*handle)->motion_count = hdr->motion_count;
        (*handle)->track_count = hdr->track_count;
        (*handle)->hitg_count = hdr->hitg_count;
        (*handle)->kagg_count = hdr->kagg_count;
        (*handle)->material_count = hdr->material_count;
        (*handle)->ref_count = 0;
        (*handle)->textures = 0;
        (*handle)->flags = 0;
        (*handle)->kind = hdr->kind;
        (*handle)->allow_noclip = 0;
        if (hdr->kind == MDL_KIND_SCALE_1 && hdr->unk_D_0 == 0 && hdr->unk_D_2 == 0) {
            (*handle)->allow_noclip = 1;
        }

        (*handle)->owns_textures = 0;
        (*handle)->shared_file = 1;
        Mdl_Relocate(chunk, (*handle));
    }

    return handle;
}

void Mdl_Free(MdlPool *mp, MdlRes **handle) {
    MdlRes *res;
    MemPoolBlock *file;
    MdlMaterial *mat;
    s32 i;

    res = *handle;
    file = res->file;
    mat = (MdlMaterial *)(file->addr + res->materials);
    res->ref_count--;
    if ((*handle)->ref_count <= 0) {
        if ((*handle)->textures && (*handle)->owns_textures) {
            Pool_Free(mp->pool, (*handle)->textures);
        }

        for (i = 0; i < (*handle)->material_count; i++, mat++) {
            if (mat->texture) {
                Tex_Release(MDL_TEXTURE(mat->texture));
            }

            if (mat->unk_3C) {
                Tex_Release(MDL_TEXTURE(mat->unk_3C));
            }
        }

        Pool_ListRemove(&mp->models, handle);
        if (!(*handle)->shared_file) {
            Pool_Free(mp->pool, file);
        }
    }
}

static s32 Mdl_Relocate(StamChunk *chunk, MdlRes *res) {
    u16 *hbbx;
    u32 j;
    StamChunk *child;
    u32 i;
    StamBlock *block;
    u8 *data;
    u16 *hitg;
    u32 k;
    StamBlock *block2;
    u8 *data2;

    switch (chunk->tag) {
    case TAG_STAM:
        block = &chunk->block;
        child = (StamChunk *)((u8 *)chunk + chunk->child_offset);
        sceVu0CopyVector(&res->center, &((MdlFileHeader *)Stam_GetData(block))->center);
        mdl_reloc.base = res->file->addr;
        mdl_reloc.meshes = res->meshes;
        mdl_reloc.mesh = 0;
        mdl_reloc.motion = 0;
        mdl_reloc.track = 0;
        mdl_reloc.hitg = 0;
        mdl_reloc.hbbx = 0;
        mdl_reloc.kagg = 0;
        mdl_reloc.tex_anim = 0;
        mdl_reloc.motions = (MdlMotion *)(mdl_reloc.meshes + res->mesh_count);
        mdl_reloc.tracks = (s32 *)(mdl_reloc.motions + res->motion_count);
        mdl_reloc.hitgs = (MdlHitGroup *)(mdl_reloc.tracks + res->track_count);
        mdl_reloc.kaggs = (s32 *)(mdl_reloc.hitgs + res->hitg_count);
        data = (u8 *)(mdl_reloc.kaggs + res->kagg_count);
        mdl_reloc.in_model = 0;
        mdl_reloc.tex_anims = (MdlTexAnim *)data;
        for (i = 0; i < chunk->child_count; i++) {
            Mdl_Relocate(child, res);
            child = (StamChunk *)((u8 *)child + child->size);
        }

        break;
    case TAG_MATL:
        block = &chunk->block;
        res->materials = Stam_GetData(block) - mdl_reloc.base;
        break;
    case TAG_MODL:
        child = (StamChunk *)((u8 *)chunk + chunk->child_offset);
        mdl_reloc.in_model = 1;
        for (i = 0; i < chunk->child_count; i++) {
            Mdl_Relocate(child, res);
            child = (StamChunk *)((u8 *)child + child->size);
        }

        mdl_reloc.in_model = 0;
        break;
    case TAG_WMRX:
        block = &chunk->block;
        data = Stam_GetData(block);
        if (mdl_reloc.in_model) {
            mdl_reloc.meshes[mdl_reloc.mesh].world_mtx = data - mdl_reloc.base;
        }

        break;
    case TAG_LMRX:
        block = &chunk->block;
        data = Stam_GetData(block);
        if (mdl_reloc.in_model) {
            mdl_reloc.meshes[mdl_reloc.mesh].local_mtx = data - mdl_reloc.base;
        }

        break;
    case TAG_GEOM:
        block = &chunk->block;
        block2 = (StamBlock *)((u8 *)block + block->next);
        data = Stam_GetData(block);
        data2 = Stam_GetData(block2);
        mdl_reloc.meshes[mdl_reloc.mesh].geom = data - mdl_reloc.base;
        mdl_reloc.meshes[mdl_reloc.mesh].verts = data2 - mdl_reloc.base;
        mdl_reloc.mesh++;
        break;
    case TAG_ANIM:
        child = (StamChunk *)((u8 *)chunk + chunk->child_offset);
        for (i = 0; i < chunk->child_count; i++) {
            Mdl_Relocate(child, res);
            child = (StamChunk *)((u8 *)child + child->size);
        }

        break;
    case TAG_ASEQ:
        block = &chunk->block;
        child = (StamChunk *)((u8 *)chunk + chunk->child_offset);
        mdl_reloc.motions[mdl_reloc.motion].data = Stam_GetData(block) - mdl_reloc.base;
        mdl_reloc.motions[mdl_reloc.motion].first_track = mdl_reloc.track;
        for (i = 0; i < chunk->child_count; i++) {
            Mdl_Relocate(child, res);
            child = (StamChunk *)((u8 *)child + child->size);
        }

        mdl_reloc.motion++;
        break;
    case TAG_TRK_:
        block = &chunk->block;
        mdl_reloc.tracks[mdl_reloc.track] = Stam_GetData(block) - mdl_reloc.base;
        mdl_reloc.track++;
        break;
    case TAG_ATBL:
        block = &chunk->block;
        res->key_values = Stam_GetData(block) - mdl_reloc.base;
        break;
    case TAG_STMI:
    case TAG_STCI:
    case TAG_STOI:
    case TAG_STSI:
    case TAG_STIM:
    case TAG_STEM:
    case TAG_SFXM:
        break;
    case TAG_STTE:
        child = (StamChunk *)((u8 *)chunk + chunk->child_offset);
        for (i = 0; i < chunk->child_count; i++) {
            if (child->unk_0C) {
                Mdl_Relocate(child, res);
            }

            child = (StamChunk *)((u8 *)child + child->size);
        }

        break;
    case TAG_MXTA:
        block = &chunk->block;
        mdl_reloc.tex_anims[mdl_reloc.tex_anim].frames = Stam_GetData(block) - mdl_reloc.base;
        mdl_reloc.tex_anims[mdl_reloc.tex_anim].id = (u32)chunk->block.count >> 16;
        mdl_reloc.tex_anims[mdl_reloc.tex_anim].frame_count = chunk->block.count & 0xFFF;
        mdl_reloc.tex_anim++;
        break;
    case TAG_TDIC:
        res->has_tex_dict = 1;
        break;
    case TAG_HITM:
        child = (StamChunk *)((u8 *)chunk + chunk->child_offset);
        for (i = 0; i < chunk->child_count; i++) {
            Mdl_Relocate(child, res);
            child = (StamChunk *)((u8 *)child + child->size);
        }

        break;
    case TAG_HITG:
        block = &chunk->block;
        data = Stam_GetData(block);
        block2 = (StamBlock *)((u8 *)block + block->next);
        data2 = Stam_GetData(block2);
        mdl_reloc.hitgs[mdl_reloc.hitg].hitg_offset = data - mdl_reloc.base;
        mdl_reloc.hitgs[mdl_reloc.hitg].verts_offset = data2 - mdl_reloc.base;
        hitg = (u16 *)data;
        for (k = 0; k < 8; k++) {
            if (*hitg == 0) {
                mdl_reloc.hitgs[mdl_reloc.hitg].hitg_offsets[k] = 0;
            } else {
                mdl_reloc.hitgs[mdl_reloc.hitg].hitg_offsets[k] =
                        (sptr)(data + 0xA0) - (sptr)mdl_reloc.base + hitg[8] * 32;
            }

            hitg++;
        }

        mdl_reloc.hitg++;
        break;
    case TAG_HBBX:
        block = &chunk->block;
        data = Stam_GetData(block);
        mdl_reloc.hitgs[mdl_reloc.hbbx].hbbx_offset = data - mdl_reloc.base;
        hbbx = (u16 *)data;
        for (j = 0; j < 8; j++) {
            if (*hbbx == 0) {
                mdl_reloc.hitgs[mdl_reloc.hbbx].hbbx_offsets[j] = 0;
            } else {
                mdl_reloc.hitgs[mdl_reloc.hbbx].hbbx_offsets[j] =
                        (sptr)(data + 0x120) - (sptr)mdl_reloc.base + hbbx[8] * 32;
            }

            hbbx++;
        }

        mdl_reloc.hbbx++;
        break;
    case TAG_KAGE:
    case TAG_KAGM:
        child = (StamChunk *)((u8 *)chunk + chunk->child_offset);
        for (i = 0; i < chunk->child_count; i++) {
            Mdl_Relocate(child, res);
            child = (StamChunk *)((u8 *)child + child->size);
        }

        break;
    case TAG_KAGG:
        block = &chunk->block;
        mdl_reloc.kaggs[mdl_reloc.kagg] = Stam_GetData(block) - mdl_reloc.base;
        mdl_reloc.kagg++;
        break;
    }

    return 1;
}

void Mdl_ReleaseTexAnims(MdlRes **handle) {
    MdlRes *res;
    s32 i;
    MdlTexAnim *anim;
    MdlMotion *motions;
    s32 *tracks;
    MdlHitGroup *hitgs;
    s32 *kaggs;

    res = *handle;
    i = 0;
    /* The integer round trip on the mesh table makes mwcc add the header offset first, as
       retail does; the other tables follow it. */
    motions = (MdlMotion *)((MdlMesh *)(uptr)res->meshes + res->mesh_count);
    tracks = (s32 *)(motions + res->motion_count);
    hitgs = (MdlHitGroup *)(tracks + res->track_count);
    kaggs = (s32 *)(hitgs + res->hitg_count);
    anim = (MdlTexAnim *)(kaggs + res->kagg_count);
    for (; i < res->tex_anim_count; i++) {
        TexAnim_Release(anim->id, res->file);
        anim++;
    }
}

void Mdl_RegisterTexAnims(MdlRes **handle) {
    MdlRes *res;
    u8 *base;
    s32 i;
    MdlTexAnim *anim;
    MdlMotion *motions;
    s32 *tracks;
    MdlHitGroup *hitgs;
    s32 *kaggs;

    i = 0;
    res = *handle;
    base = res->file->addr;
    motions = (MdlMotion *)((MdlMesh *)(uptr)res->meshes + res->mesh_count);
    tracks = (s32 *)(motions + res->motion_count);
    hitgs = (MdlHitGroup *)(tracks + res->track_count);
    kaggs = (s32 *)(hitgs + res->hitg_count);
    anim = (MdlTexAnim *)(kaggs + res->kagg_count);
    for (; i < res->tex_anim_count; i++, anim++) {
        if (res->has_tex_dict) {
            TexAnim_Register(
                    anim->id, anim->frame_count, (TexAnimFrame *)(base + anim->frames), res->file);
        } else {
            TexAnim_Register(
                    anim->id, anim->frame_count, (TexAnimFrame *)(base + anim->frames), NULL);
        }
    }
}

void Mdl_GetSectionPtrs(MdlRes *res, MdlSections *out) {
    out->meshes = res->meshes;
    out->motions = (MdlMotion *)(out->meshes + res->mesh_count);
    out->tracks = (s32 *)(out->motions + res->motion_count);
    out->hitgs = (MdlHitGroup *)(out->tracks + res->track_count);
    out->kaggs = (s32 *)(out->hitgs + res->hitg_count);
    out->tex_anims = (MdlTexAnim *)(out->kaggs + res->kagg_count);
}

void Mdl_StartMotion(MdlInst *inst, s16 motion, f32 speed, f32 blend_in, f32 blend_out) {
    f32 start;
    MdlFrame *cur;
    MdlFrame *frames;
    MdlFrame *other;
    s32 i;
    s32 stride;

    start = -1.0f * (inst->blend_out + blend_in);
    if (start < 0.0f) {
        frames = (MdlFrame *)inst->data;
        Mdl_Animate((s8 *)frames + gs_dbuff_index * MDL_FRAME_SIZE(inst->bone_count), inst,
                inst->first_mesh, inst->bone_count, inst->motion, inst->frame);
        stride = MDL_FRAME_SIZE(inst->bone_count);
        other = (MdlFrame *)((s8 *)frames + stride);
        cur = (MdlFrame *)((s8 *)frames + gs_dbuff_index * stride);
        for (i = 0; i < inst->bone_count + 1; i++) {
            sceVu0CopyMatrix(&frames->bones[i].blend_pose, &cur->bones[i].base);
            sceVu0CopyMatrix(&other->bones[i].blend_pose, &cur->bones[i].base);
        }
    }

    inst->frame = start;
    inst->prev_frame = start;
    inst->blend_frames = inst->frame;
    inst->motion_w = motion;
    inst->speed = speed;
    inst->blend_in = blend_in;
    inst->blend_out = blend_out;
    inst->blend_curve = 0;
}

void Mdl_Nop(void) {}

void Mdl_UpdateBoneMatrices(MdlInst *inst, Mtx *root, s32 sel) {
    MdlBone *bones;
    s32 i;
    MdlBone *bone;
    s32 hide;
    MdlBoneFlags flags;
    MdlBoneFlags parent_flags;

    if (inst == 0) {
        return;
    }

    bones = (MDL_FRAME(inst, sel))->bones;
    hide = (u8)inst->hide_frames;
    if (hide) {
        inst->hide_frames = hide + 0xFF;
    }

    sceVu0CopyMatrix(&bones->m, root);
    sceVu0AddVector(&bones->m.m[3], &bones->m.m[3], &inst->root_offset);
    bones->scale = Mtx_MaxAxisScale(&bones->m);
    flags.w = bones->flags.w;
    flags.tree_hidden = 0;
    flags.unk_0_2 = 0;
    if (flags.hide_tree) {
        flags.tree_hidden = 1;
    }

    if (flags.unk_0_1) {
        flags.unk_0_2 = 1;
    }

    bones->flags.w = flags.w;
    for (i = 1; i < inst->bone_count + 1; i++) {
        bone = &bones[i];
        flags.w = bone->flags.w;
        parent_flags.w = bones[bone->parent].flags.w;
        flags.tree_hidden = 0;
        flags.unk_0_2 = 0;
        if (flags.hide_tree) {
            flags.tree_hidden = 1;
        }

        if (flags.unk_0_1) {
            flags.unk_0_2 = 1;
        }

        if (!flags.detached) {
            sceVu0MulMatrix(&bone->m, &bones[bone->parent].m, &bone->base);
            if (parent_flags.tree_hidden) {
                flags.tree_hidden = 1;
            }

            if (parent_flags.unk_0_2) {
                flags.unk_0_2 = 1;
            }

            bone->flags.w = flags.w;
        } else {
            sceVu0MulMatrix(&bone->m, &bone->detached_parent, &bone->base);
            bone->flags.w = flags.w;
        }

        bone->scale = Mtx_MaxAxisScale(&bone->m);
    }
}

void Mdl_UpdateBoneMatricesCur(MdlInst *inst, Mtx *root) {
    Mdl_UpdateBoneMatrices(inst, root, gs_dbuff_index);
}

f32 Mtx_MaxAxisScale(Mtx *m) {
    Vec scales;

    VU0_MAX_AXIS_SCALE(&scales, m);

    return scales.x;
}

MdlFrame *Mdl_GetFrameData(MdlInst **handle) {
    s32 sel = gs_dbuff_index;
    MdlInst *inst;
    MdlFrame *frame;

    if (handle == NULL || (inst = *handle) == NULL) {
        return NULL;
    }

    frame = MDL_FRAME(inst, sel);
    frame->dma_offset = ((MemPoolBlock *)handle)->dest - (u8 *)inst;

    return frame;
}

static inline MdlFrame *Mdl_GetFrameInline(MdlInst **handle, s32 sel) {
    MdlInst *inst;
    MdlFrame *frame;

    if (handle == NULL || (inst = *handle) == NULL) {
        return NULL;
    }

    frame = MDL_FRAME(inst, sel);
    frame->dma_offset = ((MemPoolBlock *)handle)->dest - (u8 *)inst;

    return frame;
}

/* Walks the frames in steps of a bone from their start, not from their bones. */
void Mdl_CopyOtherFrame(MdlInst **handle) {
    MdlRes **res;
    s32 i;
    s8 *src;
    s8 *dst;

    dst = (s8 *)Mdl_GetFrameInline(handle, gs_dbuff_index);
    src = (s8 *)Mdl_GetFrameInline(handle, !gs_dbuff_index);
    if (dst == NULL || src == NULL) {
        return;
    }

    if (handle == NULL || *handle == NULL) {
        return;
    }

    res = (*handle)->res;
    if (res == NULL || *res == NULL) {
        return;
    }

    for (i = 0; i < (*res)->mesh_count + 1; i++) {
        sceVu0CopyMatrix((Mtx *)(dst + 0x140), (Mtx *)(src + 0x140));
        sceVu0CopyMatrix((Mtx *)(dst + 0xC0), (Mtx *)(src + 0xC0));
        src += 0x140;
        dst += 0x140;
    }
}

void Mdl_RunMotionEvents(MdlInst *inst, s32 motion, f32 t0, f32 t1, MdlMotionEventFn cb) {
    MdlMotion *mot;
    s32 *tracks;
    s32 bone;
    u8 *ptr;
    u32 event_count;
    u32 key_count;
    u32 n;
    MdlMotionParam *params;
    MdlMotionEvent *ev;
    u32 j;
    MotTrack *track;
    u8 *base;
    MdlRes *res;
    f32 start;
    f32 end;

    res = *inst->res;
    base = res->file->addr;
    mot = (MdlMotion *)((MdlMesh *)(uptr)res->meshes + res->mesh_count);
    n = motion;
    tracks = (s32 *)(mot + res->motion_count);
    if (res->motion_count != 0) {
        mot += n & 0xFFFF;
        tracks += mot->first_track;
        for (bone = 0; bone < inst->bone_count; bone++) {
            track = (MotTrack *)(base + tracks[bone + inst->first_mesh]);
            key_count = track->key_count;
            n = track->morph_key_count;
            event_count = track->event_count;
            ptr = (u8 *)(track + 1);
            if (key_count != 0) {
                ptr += track->key_size;
            }

            if (n != 0) {
                ptr += track->morph_size;
            }

            if (event_count != 0) {
                ev = (MdlMotionEvent *)ptr;
                params = (MdlMotionParam *)(ev + event_count);
                for (j = 0; j < event_count; j++, ev++) {
                    start = 0.00041666668f * ev->start;
                    end = 0.00041666668f * ev->end;
                    if (!(t0 <= t1) && !(t0 <= start) && t1 <= end) {
                        cb(inst, motion, bone, ev, t0, params, t1 <= start);
                    }
                }
            }
        }
    }
}

void Mdl_BlendMotion(MdlInst *inst, u16 motion, s32 start, s32 count, f32 t, f32 weight) {
    s8 buf[0x13F80];
    MdlFrame *frame;
    s32 i;

    if (weight == 1.0f) {
        Mdl_Animate(MDL_FRAME(inst, gs_dbuff_index), inst, start, count, motion, t);

        return;
    }

    frame = MDL_FRAME(inst, gs_dbuff_index);
    memcpy(buf, frame, MDL_FRAME_SIZE(inst->bone_count));
    Mdl_Animate(buf, inst, start, count, motion, t);
    for (i = start; i < start + count; i++) {
        Mtx_Lerp(&frame->bones[i].base, &frame->bones[i].base, &((MdlFrame *)buf)->bones[i].base,
                weight);
    }
}

void Mdl_AnimateBones(MdlInst *inst, u16 motion, u8 start_in, u8 count_in, f32 t) {
    s32 start = (s32)start_in;
    s32 count = (s32)count_in;

    Mdl_Animate(MDL_FRAME(inst, gs_dbuff_index), inst, start, count, motion, t);
}

void Mdl_AnimateIntoFrame(MdlInst *inst, u16 motion, s32 sel, f32 t) {
    Mdl_Animate(MDL_FRAME(inst, sel), inst, inst->first_mesh, inst->bone_count, motion, t);
}

void Mdl_AnimateAll(MdlInst *inst, u16 motion, f32 t) {
    Mdl_Animate(
            MDL_FRAME(inst, gs_dbuff_index), inst, inst->first_mesh, inst->bone_count, motion, t);
}

#define BONE(i) (&((MdlFrame *)out)->bones[(i) + 1])

/* out = the Hermite curve through p0 and p1 with tangents t0 and t1, at u. */
static inline void Key_Hermite(Vec *out, Vec *p0, Vec *p1, Vec *t0, Vec *t1, f32 u) {
    Vec coef;
    f32 u2 = u * u;
    f32 u3 = u2 * u;

    coef.x = 1.0f + (2.0f * u3 - 3.0f * u2);
    coef.y = -2.0f * u3 + 3.0f * u2;
    coef.z = u + (u3 - 2.0f * u2);
    coef.w = u3 - u2;
    VU0_VECTOR_BLEND4(out, p0, p1, t0, t1, &coef);
}

/* Poses bones start .. start + count - 1 for motion `motion` at time t (key times are in 1/2400 s):
 * the bone's key track, a Hermite curve between the two keys around t made into a
 * scale * rotX * rotZ * rotY * translation matrix (blended from the bone's other matrix while
 * t < 0), or its bind matrix when it has no keys; then its morph-weight track.
 * The bone loop is left unoptimised (bounds re-read from the parameter slots on every pass,
 * nothing hoisted or strength-reduced) though the loops inside it are optimised: once
 * CodeWarrior has deleted an empty loop, the loop around it is out of the later loop passes.
 * The empty loop is the one over the track's events at the end. */
static void Mdl_Animate(void *out, MdlInst *inst, u8 start, u8 count, u16 motion, f32 t) {
    MotKey key[2];
    Vec pos;
    Vec rot;
    Vec scl;
    Mtx m;
    V3 morph_keys[2][7];
    s32 k = 0;
    f32 scale = 0.0f;
    MdlRes *res;
    u8 *base;
    MdlMesh *meshes;
    MdlMotion *entry;
    s32 *tracks;
    u8 *values;
    s32 i;
    s32 have = 0;
    MotTrack *track;
    s32 have_morph;
    u32 j;
    s32 key_count;
    u8 *ptr;
    s32 morph_key_count;
    s32 *time0;
    s32 *time1;
    MotKeyH *key0;
    MotKeyH *key1;
    f32 t0;
    f32 t1;
    f32 u;
    f32 dt;
    f32 blend;
    u32 morph_count;
    u32 v;
    s32 *mtime0;
    s32 *mtime1;
    MotKeyH *mkey0;
    MotKeyH *mkey1;
    f32 *weights;
    f32 keep;

    res = *inst->res;
    base = res->file->addr;
    meshes = res->meshes;
    entry = (MdlMotion *)(meshes + res->mesh_count);
    tracks = (s32 *)(entry + res->motion_count);
    entry += motion;
    values = base + res->key_values;
    tracks += entry->first_track;
    switch (res->kind) {
    case MDL_KIND_SCALE_0:
        break;
    case MDL_KIND_SCALE_1:
        scale = 1.0f;
        break;
    case MDL_KIND_SCALE_1_16:
        scale = 0.0625f;
        break;
    }

    for (i = start; i < start + count; i++) {
        track = (MotTrack *)(base + tracks[i]);
        key_count = track->key_count;
        morph_key_count = track->morph_key_count;
        ptr = (u8 *)(track + 1);
        if (key_count != 0) {
            t0 = 0.0f;
            t1 = t0;
            time0 = NULL;
            time1 = NULL;
            switch (track->format) {
            case MOT_KEY_FLOAT:
            case MOT_KEY_SHORT:
                for (k = 0; k < key_count; k++) {
                    if (0.00041666668f * ((s32 *)ptr)[k] > t) {
                        k--;
                        break;
                    }
                }

                if (k == key_count) {
                    time1 = NULL;
                    time0 = (s32 *)ptr + key_count - 1;
                    t0 = 0.00041666668f * *time0;
                    t1 = t0;
                    k--;
                } else if (k < 0) {
                    time0 = NULL;
                    time1 = (s32 *)ptr;
                    k = 0;
                    t1 = 0.00041666668f * *time1;
                    t0 = t1;
                } else {
                    time0 = &((s32 *)ptr)[k];
                    time1 = time0 + 1;
                    t0 = 0.00041666668f * *time0;
                    t1 = 0.00041666668f * *time1;
                }

                have = (time0 != NULL) | ((time1 != NULL) << 1);
                break;
            case MOT_KEY_PACKED_FLOAT:
            case MOT_KEY_PACKED_FIXED:
                for (k = 0; k < key_count; k++) {
                    if (0.00041666668f * ((MotKeyH *)ptr)[k].time > t) {
                        k--;
                        break;
                    }
                }

                if (k == key_count) {
                    key1 = NULL;
                    key0 = (MotKeyH *)ptr + key_count - 1;
                    t0 = 0.00041666668f * key0->time;
                    t1 = t0;
                    k--;
                } else if (k < 0) {
                    key0 = NULL;
                    key1 = (MotKeyH *)ptr;
                    k = 0;
                    t1 = 0.00041666668f * key1->time;
                    t0 = t1;
                } else {
                    key0 = &((MotKeyH *)ptr)[k];
                    key1 = key0 + 1;
                    t0 = 0.00041666668f * key0->time;
                    t1 = 0.00041666668f * key1->time;
                }

                have = (key0 != NULL) | ((key1 != NULL) << 1);
                break;
            }

            switch (track->format) {
            case MOT_KEY_FLOAT:
                if (time0 != NULL) {
                    MotKeyF *src = (MotKeyF *)((s32 *)ptr + key_count) + k;

                    key[0].v[0].x = src->v[0].x;
                    key[0].v[0].y = src->v[0].y;
                    key[0].v[0].z = src->v[0].z;
                    key[0].v[1].x = src->v[1].x;
                    key[0].v[1].y = src->v[1].y;
                    key[0].v[1].z = src->v[1].z;
                    key[0].v[2].x = src->v[2].x;
                    key[0].v[2].y = src->v[2].y;
                    key[0].v[2].z = src->v[2].z;
                    key[0].v[3].x = src->v[3].x;
                    key[0].v[3].y = src->v[3].y;
                    key[0].v[3].z = src->v[3].z;
                    key[0].v[4].x = src->v[4].x;
                    key[0].v[4].y = src->v[4].y;
                    key[0].v[4].z = src->v[4].z;
                    key[0].v[5].x = src->v[5].x;
                    key[0].v[5].y = src->v[5].y;
                    key[0].v[5].z = src->v[5].z;
                    key[0].v[6].x = src->v[6].x;
                    key[0].v[6].y = src->v[6].y;
                    key[0].v[6].z = src->v[6].z;
                }

                if (time1 != NULL) {
                    MotKeyF *src = (MotKeyF *)((s32 *)ptr + key_count) + (k + 1);

                    key[1].v[0].x = src->v[0].x;
                    key[1].v[0].y = src->v[0].y;
                    key[1].v[0].z = src->v[0].z;
                    key[1].v[1].x = src->v[1].x;
                    key[1].v[1].y = src->v[1].y;
                    key[1].v[1].z = src->v[1].z;
                    key[1].v[2].x = src->v[2].x;
                    key[1].v[2].y = src->v[2].y;
                    key[1].v[2].z = src->v[2].z;
                    key[1].v[3].x = src->v[3].x;
                    key[1].v[3].y = src->v[3].y;
                    key[1].v[3].z = src->v[3].z;
                    key[1].v[4].x = src->v[4].x;
                    key[1].v[4].y = src->v[4].y;
                    key[1].v[4].z = src->v[4].z;
                    key[1].v[5].x = src->v[5].x;
                    key[1].v[5].y = src->v[5].y;
                    key[1].v[5].z = src->v[5].z;
                    key[1].v[6].x = src->v[6].x;
                    key[1].v[6].y = src->v[6].y;
                    key[1].v[6].z = src->v[6].z;
                }

                break;
            case MOT_KEY_SHORT:
                if (time0 != NULL) {
                    MotKeyS *src = (MotKeyS *)((s32 *)ptr + key_count) + k;

                    key[0].v[0].x = src->v[0].x * scale;
                    key[0].v[0].y = src->v[0].y * scale;
                    key[0].v[0].z = src->v[0].z * scale;
                    key[0].v[1].x = src->v[1].x * scale;
                    key[0].v[1].y = src->v[1].y * scale;
                    key[0].v[1].z = src->v[1].z * scale;
                    key[0].v[2].x = src->v[2].x * scale;
                    key[0].v[2].y = src->v[2].y * scale;
                    key[0].v[2].z = src->v[2].z * scale;
                    key[0].v[3].x = src->v[3].x / 4096.0f;
                    key[0].v[3].y = src->v[3].y / 4096.0f;
                    key[0].v[3].z = src->v[3].z / 4096.0f;
                    key[0].v[4].x = src->v[4].x / 4096.0f;
                    key[0].v[4].y = src->v[4].y / 4096.0f;
                    key[0].v[4].z = src->v[4].z / 4096.0f;
                    key[0].v[5].x = src->v[5].x / 4096.0f;
                    key[0].v[5].y = src->v[5].y / 4096.0f;
                    key[0].v[5].z = src->v[5].z / 4096.0f;
                    key[0].v[6].x = src->v[6].x / 4096.0f;
                    key[0].v[6].y = src->v[6].y / 4096.0f;
                    key[0].v[6].z = src->v[6].z / 4096.0f;
                }

                if (time1 != NULL) {
                    MotKeyS *src = (MotKeyS *)((s32 *)ptr + key_count) + (k + 1);

                    key[1].v[0].x = src->v[0].x * scale;
                    key[1].v[0].y = src->v[0].y * scale;
                    key[1].v[0].z = src->v[0].z * scale;
                    key[1].v[1].x = src->v[1].x * scale;
                    key[1].v[1].y = src->v[1].y * scale;
                    key[1].v[1].z = src->v[1].z * scale;
                    key[1].v[2].x = src->v[2].x * scale;
                    key[1].v[2].y = src->v[2].y * scale;
                    key[1].v[2].z = src->v[2].z * scale;
                    key[1].v[3].x = src->v[3].x / 4096.0f;
                    key[1].v[3].y = src->v[3].y / 4096.0f;
                    key[1].v[3].z = src->v[3].z / 4096.0f;
                    key[1].v[4].x = src->v[4].x / 4096.0f;
                    key[1].v[4].y = src->v[4].y / 4096.0f;
                    key[1].v[4].z = src->v[4].z / 4096.0f;
                    key[1].v[5].x = src->v[5].x / 4096.0f;
                    key[1].v[5].y = src->v[5].y / 4096.0f;
                    key[1].v[5].z = src->v[5].z / 4096.0f;
                    key[1].v[6].x = src->v[6].x / 4096.0f;
                    key[1].v[6].y = src->v[6].y / 4096.0f;
                    key[1].v[6].z = src->v[6].z / 4096.0f;
                }

                break;
            case MOT_KEY_PACKED_FLOAT:
            case MOT_KEY_PACKED_FIXED:
                if (key0 != NULL) {
                    Mdl_DecodeBoneKey(key[0].v, track->format, key0,
                            (u16 *)((sptr)((MotKeyH *)ptr + key_count) + key0->index_offset),
                            values, scale);
                }

                if (key1 != NULL) {
                    Mdl_DecodeBoneKey(key[1].v, track->format, key1,
                            (u16 *)((sptr)((MotKeyH *)ptr + key_count) + key1->index_offset),
                            values, scale);
                }

                break;
            }

            if (have == 3) {
                u = (t - t0) / (t1 - t0);
                dt = 30.0f * (t1 - t0);
                sceVu0ScaleVector(&key[1].v[1], &key[1].v[1], dt);
                sceVu0ScaleVector(&key[0].v[2], &key[0].v[2], dt);
                sceVu0ScaleVector(&key[1].v[4], &key[1].v[4], dt);
                sceVu0ScaleVector(&key[0].v[5], &key[0].v[5], dt);
                Key_Hermite(&pos, &key[0].v[0], &key[1].v[0], &key[0].v[2], &key[1].v[1], u);
                Key_Hermite(&rot, &key[0].v[3], &key[1].v[3], &key[0].v[5], &key[1].v[4], u);
                sceVu0InterVector(&scl, &key[1].v[6], &key[0].v[6], u);
            } else if (have == 1) {
                sceVu0CopyVector(&pos, &key[0].v[0]);
                sceVu0CopyVector(&rot, &key[0].v[3]);
                sceVu0CopyVector(&scl, &key[0].v[6]);
            } else if (have == 2) {
                sceVu0CopyVector(&pos, &key[1].v[0]);
                sceVu0CopyVector(&rot, &key[1].v[3]);
                sceVu0CopyVector(&scl, &key[1].v[6]);
            }

            sceVu0CopyMatrix(&m, &mdl_mtx_identity);
            m.m[0].x = scl.x;
            m.m[1].y = scl.y;
            m.m[2].z = scl.z;
            sceVu0RotMatrixX(&m, &m, WRAP(rot.x));
            sceVu0RotMatrixZ(&m, &m, WRAP(rot.z));
            sceVu0RotMatrixY(&m, &m, WRAP(rot.y));
            sceVu0TransMatrix(&m, &m, &pos);
            if (t < 0.0f) {
                blend = 1.0f - t / inst->blend_frames;
                switch (inst->blend_curve) {
                case MDL_BLEND_EASE_OUT_QUAD:
                    blend = blend * (2.0f - blend);
                    break;
                case MDL_BLEND_EASE_IN_QUAD:
                    blend = blend * blend;
                    break;
                case MDL_BLEND_SMOOTH:
                    blend = blend * (3.0f + blend * (blend - 3.0f));
                    break;
                case MDL_BLEND_EASE_IN_CUBIC:
                    blend = blend * (blend * blend);
                    break;
                }

                if (i == 0) {
                    Mtx_LerpNormalize(&m, &m, &BONE(i)->blend_pose, blend);
                } else if (inst->blend_normalize) {
                    Mtx_LerpNormalizeB(&m, &m, &BONE(i)->blend_pose, blend);
                } else {
                    Mtx_LerpScaledB((Vec *)&m, (Vec *)&m, (Vec *)&BONE(i)->blend_pose, blend);
                }
            }

            sceVu0CopyMatrix(&BONE(i)->base, &m);
            ptr += track->key_size;
        } else {
            sceVu0CopyMatrix(&BONE(i)->base, (Mtx *)(base + meshes[i].local_mtx));
        }

        if (morph_key_count != 0) {
            t0 = 0.0f;
            mtime0 = NULL;
            mtime1 = NULL;
            t1 = t0;
            morph_count = track->morph_count;
            have_morph = 0;
            for (j = 0; j < morph_key_count; j++) {
                weights = BONE(i)->morph_weights;
                sceVu0CopyVector((Vec *)BONE(i)->morph_weights, &mdl_mtx_identity.m[0]);
                sceVu0CopyVector((Vec *)&BONE(i)->morph_weights[4], &mdl_mtx_identity.m[0]);
                weights[4] = 0.0f;
                switch (track->format) {
                case MOT_KEY_FLOAT:
                case MOT_KEY_SHORT: {
                    s32 *times = (s32 *)ptr;

                    for (k = 0; k < morph_key_count; k++) {
                        if (0.00041666668f * times[k] > t) {
                            k--;
                            break;
                        }
                    }

                    if (k == morph_key_count) {
                        mtime1 = NULL;
                        mtime0 = times + morph_key_count - 1;
                        t0 = 0.00041666668f * *mtime0;
                        t1 = t0;
                    } else if (k < 0) {
                        mtime0 = NULL;
                        mtime1 = times;
                        t1 = 0.00041666668f * *mtime1;
                        t0 = t1;
                    } else {
                        mtime0 = &times[k];
                        mtime1 = mtime0 + 1;
                        t0 = 0.00041666668f * *mtime0;
                        t1 = 0.00041666668f * *mtime1;
                    }

                    have_morph = (mtime0 != NULL) | ((mtime1 != NULL) << 1);
                    break;
                }
                case MOT_KEY_PACKED_FLOAT:
                case MOT_KEY_PACKED_FIXED: {
                    MotKeyH *keys = (MotKeyH *)ptr;

                    for (k = 0; k < morph_key_count; k++) {
                        if (0.00041666668f * keys[k].time > t) {
                            k--;
                            break;
                        }
                    }

                    if (k == morph_key_count) {
                        mkey1 = NULL;
                        mkey0 = keys + morph_key_count - 1;
                        t0 = 0.00041666668f * mkey0->time;
                        t1 = t0;
                    } else if (k < 0) {
                        mkey0 = NULL;
                        mkey1 = keys;
                        t1 = 0.00041666668f * mkey1->time;
                        t0 = t1;
                    } else {
                        mkey0 = &keys[k];
                        mkey1 = mkey0 + 1;
                        t0 = 0.00041666668f * mkey0->time;
                        t1 = 0.00041666668f * mkey1->time;
                    }

                    have_morph = (mkey0 != NULL) | ((mkey1 != NULL) << 1);
                    break;
                }
                }

                switch (track->format) {
                case MOT_KEY_FLOAT:
                    if (mtime0 != NULL) {
                        f32 *src = (f32 *)((s32 *)ptr + morph_key_count) + k * morph_count * 3;
                        u32 v;

                        for (v = 0; v < morph_count; v++) {
                            morph_keys[0][v].x = src[0];
                            morph_keys[0][v].y = src[1];
                            morph_keys[0][v].z = src[2];
                            src += 3;
                        }
                    }

                    if (mtime1 != NULL) {
                        f32 *src =
                                (f32 *)((s32 *)ptr + morph_key_count) + (k + 1) * morph_count * 3;
                        u32 v;

                        for (v = 0; v < morph_count; v++) {
                            morph_keys[1][v].x = src[0];
                            morph_keys[1][v].y = src[1];
                            morph_keys[1][v].z = src[2];
                            src += 3;
                        }
                    }

                    break;
                case MOT_KEY_SHORT:
                    if (mtime0 != NULL) {
                        s16 *src = (s16 *)((s32 *)ptr + morph_key_count) + k * morph_count * 3;
                        u32 v;

                        for (v = 0; v < morph_count; v++) {
                            morph_keys[0][v].x = FIX12_SCALE * src[0];
                            morph_keys[0][v].y = FIX12_SCALE * src[1];
                            morph_keys[0][v].z = FIX12_SCALE * src[2];
                            src += 3;
                        }
                    }

                    if (mtime1 != NULL) {
                        s16 *src =
                                (s16 *)((s32 *)ptr + morph_key_count) + (k + 1) * morph_count * 3;
                        u32 v;

                        for (v = 0; v < morph_count; v++) {
                            morph_keys[1][v].x = FIX12_SCALE * src[0];
                            morph_keys[1][v].y = FIX12_SCALE * src[1];
                            morph_keys[1][v].z = FIX12_SCALE * src[2];
                            src += 3;
                        }
                    }

                    break;
                case MOT_KEY_PACKED_FLOAT:
                case MOT_KEY_PACKED_FIXED:
                    if (mkey0 != NULL) {
                        Mdl_DecodeMorphKey(morph_keys[0], morph_count, track->format, mkey0,
                                (u16 *)((sptr)((MotKeyH *)ptr + morph_key_count) +
                                        mkey0->index_offset),
                                values);
                    }

                    if (mkey1 != NULL) {
                        Mdl_DecodeMorphKey(morph_keys[1], morph_count, track->format, mkey1,
                                (u16 *)((sptr)((MotKeyH *)ptr + morph_key_count) +
                                        mkey1->index_offset),
                                values);
                    }

                    break;
                }

                if (have_morph == 3) {
                    f32 u = (t - t0) / (t1 - t0);
                    f32 u2 = u * u;
                    f32 u3 = u2 * u;
                    f32 c0 = 1.0f + (2.0f * u3 - 3.0f * u2);
                    f32 c1 = -2.0f * u3 + 3.0f * u2;
                    f32 c2 = u + (u3 - 2.0f * u2);
                    f32 c3 = u3 - u2;

                    for (v = 0; v < morph_count; v++) {
                        V3 *m0 = &morph_keys[0][v];
                        V3 *m1 = &morph_keys[1][v];

                        weights[v + 1] = m0->x * c0 + m1->x * c1 + m0->z * c2 + m1->y * c3;
                        weights[0] -= weights[v + 1];
                    }
                } else if (have_morph == 1) {
                    for (v = 0; v < morph_count; v++) {
                        weights[v + 1] = morph_keys[0][v].x;
                        weights[0] -= weights[v + 1];
                    }
                } else if (have_morph == 2) {
                    for (v = 0; v < morph_count; v++) {
                        weights[v + 1] = morph_keys[1][v].x;
                        weights[0] -= weights[v + 1];
                    }
                }

                if (weights[0] < 0.0f) {
                    keep = 1.0f + weights[0];
                    if (keep < 0.0f) {
                        keep = 0.0f;
                    }

                    for (v = 0; v < morph_count; v++) {
                        weights[v + 1] *= keep;
                    }

                    weights[0] = fabsf(weights[0]);
                }

                if (!(weights[0] <= 1.0f)) {
                    weights[0] = 1.0f;
                }
            }
        }

        /* the events are Mdl_RunMotionEvents's */
        for (j = 0; j < track->event_count; j++) {
        }
    }
}

f32 Mdl_GetMotionLength(MdlRes *res, u16 motion) {
    f32 len;

    if (res->motion_count == 0) {
        len = 0.0f;
    } else {
        len = 0.00041666668f * (f32) *
              (s32 *)(res->file->addr +
                      ((MdlMotion *)((MdlMesh *)(uptr)res->meshes + res->mesh_count))[motion].data +
                      4);
    }

    return len;
}
