/* Clips the segment from a sphere centre (o, radius o->w) along -u (length u->w),
 * taken to view space, against the near/far planes and four side planes (pl).
 * Writes the kept parameter range to fr->t0/t1; returns -1 when the segment is
 * outside, 2 when it was clipped, 0 when untouched. Then-branches clip p, else-
 * branches q, each with its own scale (s / s2); side planes 3-4 use e1/e2. */
#include "common.h"
typedef struct { f32 t0; f32 t1; f32 n; f32 f; } Fr;
extern Flags8 D_00222A50[];
extern Mtx gMdlDrawWithOverlayBss_002F15C0;
void sceVu0CopyVector(Vec *, Vec *);
void sceVu0ApplyMatrix(Vec *, void *, Vec *);

s32 Mdl_ClipFrustum_0_0016BD00(u8 *m, Vec *o, Vec *u, f32 *pl, Fr *fr) {
    Vec p;
    Vec q;
    u8 c;
    f32 len;
    f32 r;
    f32 t0;
    f32 t1;
    f32 f;
    f32 a;
    f32 b;
    f32 k;
    f32 s;
    f32 d;
    f32 d1;
    f32 d2;
    f32 s2;
    f32 e1;
    f32 e2;
    f32 pa;
    f32 pb;
    f32 pc;
    f32 pd;

    t1 = 1.0f;
    len = u->w;
    r = o->w;
    t0 = 0.0f;
    c = 0;
    if (D_00222A50[0].f.b3) return 2;
    sceVu0CopyVector(&p, o);
    p.w = 1.0f;
    sceVu0ApplyMatrix(&p, m, &p);
    sceVu0ApplyMatrix(&p, &gMdlDrawWithOverlayBss_002F15C0, &p);
    q.x = p.x + -u->x * len;
    q.y = p.y + -u->y * len;
    q.z = p.z + -u->z * len;
    p.z = -p.z;
    q.z = -q.z;
    f = fr->f;
    k = fr->n - r;
    a = -p.z;
    b = -q.z;
    if (a <= k) {
        if (b <= k) return -1;
        c = 1;
        s = (k + p.z) / (q.z - p.z);
        p.x = p.x - s * (q.x - p.x);
        p.y = p.y - s * (q.y - p.y);
        p.z = -k;
        d = -t1 * s;
        t0 += d;
        t1 -= d;
    } else if (b <= k) {
        c = 1;
        s2 = (k + p.z) / (q.z - p.z);
        q.x = p.x - s2 * (q.x - p.x);
        q.y = p.y - s2 * (q.y - p.y);
        q.z = -k;
        t1 = -t1 * s2;
    }
    k = f + r;
    if (!(a < k)) {
        if (!(b < k)) return -1;
        c = 1;
        s = (k + p.z) / (q.z - p.z);
        p.x = p.x - s * (q.x - p.x);
        p.y = p.y - s * (q.y - p.y);
        p.z = -k;
        d = -t1 * s;
        t0 += d;
        t1 -= d;
    } else if (!(b < k)) {
        c = 1;
        s2 = (k + p.z) / (q.z - p.z);
        t1 = -t1 * s2;
        q.x = p.x - s2 * (q.x - p.x);
        q.y = p.y - s2 * (q.y - p.y);
        q.z = -k;
    }
    k = -r;
    pa = pl[0];
    pb = pl[1];
    d1 = pa * p.x - pb * p.z;
    d2 = pa * q.x - pb * q.z;
    if (d1 <= k) {
        if (d2 <= k) return -1;
        c = 1;
        s = (k - d1) / (d2 - d1);
        p.x = p.x + s * (q.x - p.x);
        d = t1 * s;
        t0 += d;
        t1 -= d;
        p.y = p.y + s * (q.y - p.y);
        p.z = p.z + s * (q.z - p.z);
    } else if (d2 <= k) {
        c = 1;
        s2 = (k - d1) / (d2 - d1);
        q.x = p.x + s2 * (q.x - p.x);
        q.y = p.y + s2 * (q.y - p.y);
        q.z = p.z + s2 * (q.z - p.z);
        t1 = t1 * s2;
    }
    d1 = -pa * p.x - pb * p.z;
    d2 = -pa * q.x - pb * q.z;
    if (d1 <= k) {
        if (d2 <= k) return -1;
        c = 1;
        s = (k - d1) / (d2 - d1);
        p.x = p.x + s * (q.x - p.x);
        d = t1 * s;
        t0 += d;
        t1 -= d;
        p.y = p.y + s * (q.y - p.y);
        p.z = p.z + s * (q.z - p.z);
    } else if (d2 <= k) {
        c = 1;
        s2 = (k - d1) / (d2 - d1);
        q.x = p.x + s2 * (q.x - p.x);
        q.y = p.y + s2 * (q.y - p.y);
        q.z = p.z + s2 * (q.z - p.z);
        t1 = t1 * s2;
    }
    pc = pl[2];
    pd = pl[3];
    e1 = -pc * p.y - pd * p.z;
    e2 = -pc * q.y - pd * q.z;
    if (e1 <= k) {
        if (e2 <= k) return -1;
        c = 1;
        s = (k - e1) / (e2 - e1);
        p.x = p.x + s * (q.x - p.x);
        d = t1 * s;
        t0 += d;
        t1 -= d;
        p.y = p.y + s * (q.y - p.y);
        p.z = p.z + s * (q.z - p.z);
    } else if (e2 <= k) {
        c = 1;
        s2 = (k - e1) / (e2 - e1);
        q.x = p.x + s2 * (q.x - p.x);
        q.y = p.y + s2 * (q.y - p.y);
        q.z = p.z + s2 * (q.z - p.z);
        t1 = t1 * s2;
    }
    e1 = pc * p.y - pd * p.z;
    e2 = pc * q.y - pd * q.z;
    if (e1 <= k) {
        if (e2 <= k) return -1;
        c = 1;
        s = (k - e1) / (e2 - e1);
        p.x = p.x + s * (q.x - p.x);
        d = t1 * s;
        t0 += d;
        p.y = p.y + s * (q.y - p.y);
        t1 -= d;
        p.z = p.z + s * (q.z - p.z);
    } else if (e2 <= k) {
        c = 1;
        s2 = (k - e1) / (e2 - e1);
        q.x = p.x + s2 * (q.x - p.x);
        q.y = p.y + s2 * (q.y - p.y);
        q.z = p.z + s2 * (q.z - p.z);
        t1 = t1 * s2;
    }
    fr->t0 = t0;
    fr->t1 = t1;
    return c == 0 ? 0 : 2;
}
