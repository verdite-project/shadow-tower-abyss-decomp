#include "game/interrupt.h"
#include "game/sound.h"

#include "sdk/ctype.h"
#include "sdk/string.h"
#include "sdk/stdio.h"
#include "sdk/eekernel.h"
#include "sdk/sifdev.h"
#include "sdk/libsdr.h"
#include "sdk/eeregs.h"
#include "game/mdl.h"

/* A rectangle in GS coordinates (12.4 fixed point) for the packet builders. */
typedef struct {
    u32 x, y, w, h;
} MovieRect;

/* An MPEG start code as it sits in the stream. */
typedef struct {
    u8 b[4];
} MpegStartCode;

static s32 MovieVideo_GetTs(MovieViBuf *vibuf, MovieTimeStamp *out);
static s32 MovieVideo_CheckTs(MovieViBuf *vibuf, s32 pos);
static s32 MovieVideo_RestartDma(MovieViBuf *vibuf);
static s32 MovieVideo_StopDma(MovieViBuf *vibuf);
static s32 MovieVideo_AddDma(MovieViBuf *vibuf);
static void MovieVideo_GetSpace(
        MovieViBuf *vibuf, sptr *area1, s32 *room1, sptr *area2, s32 *room2);
static s32 MovieVideo_Reset(MovieViBuf *vibuf);

/* MovieVideoDec.state: the libmpeg decode. */
typedef enum MovieVideoState {
    MOVIE_VIDEO_IDLE = 0,
    MOVIE_VIDEO_DECODING = 1,
    MOVIE_VIDEO_ENDED = 2,
    MOVIE_VIDEO_STOP = 3
} MovieVideoState;

static s32 MovieAudio_Send(MovieAudioDec *adec);

MovieParams movie_params;
MovieDisplay movie_display;
MovieStream movie_stream;
MovieBufs movie_bufs;
MovieArena movie_arena;
MovieVideoDec video_dec;
MovieAudioDec audio_dec;
VoBuf vo_buf;
s32 movie_zero_block[512];
u32 movie_disp_packet[96];
u32 movie_clear_packet[112];
MovieFade movie_fade;
s32 movie_vblank_misses;
s32 movie_handler_error;
s32 movie_odd_field;
s32 movie_frame_end;
s32 movie_vblank_count;
s32 movie_count_vblank;
const char movie_free_error_fmt[32] = "sceSifFreeIopHeap Error %s %d\n";
const char movie_source_name[16] = "fslibmpg.c";
const char movie_dev_cdrom[7] = "cdrom0\000";
const char movie_no_version[] = { 0, 0, 0, 0, 0, 0, 0, 0 };
const char movie_cd_version[8] = ";1\000\000\000\000\000\000";
const char movie_cd_path_fmt[5] = "%s%s\000";
const char movie_dev_path_fmt[8] = "%s:%s";
const char movie_dev_host[6] = "host0\000";
s32 movie_with_audio = 1;
MpegStartCode movie_seq_end_code = { { 0x00, 0x00, 0x01, 0xB7 } };

static s32 MovieFile_Open(MovieStrFile *f, const char *name) {
    sceCdRMode mode;
    char path[268];
    char dev[64];
    char *colon;
    s32 dev_len;
    s32 i;
    s32 rest_len;

    colon = index(name, ':');
    dev_len = colon - name;
    if (colon != NULL) {
        strncpy(dev, name, dev_len);
        dev[dev_len] = 0;
        if (strcmp(dev, movie_dev_cdrom) == 0) {
            rest_len = strlen(colon + 1);
            f->is_on_cd = 1;
            for (i = 0; i < rest_len; i++) {
                char *p = colon + i + 1;

                if (*p == '/') {
                    *p = 0x5C;
                }

                *p = toupper(*p);
            }

            sprintf(path, movie_cd_path_fmt, colon + 1,
                    index(name, ';') ? movie_no_version : movie_cd_version);
        } else {
            f->is_on_cd = 0;
            sprintf(path, movie_dev_path_fmt, dev, colon + 1);
        }
    } else {
        strcpy(dev, movie_dev_host);
        f->is_on_cd = 0;
        sprintf(path, movie_dev_path_fmt, dev, name);
    }

    if (f->is_on_cd != 0) {
        sceCdDiskReady(0);
        f->iop_buf = sceSifAllocIopHeap(0x28010);
        if (f->iop_buf == 0) {
            printf("SifAllocIopHeap Error\n");

            return 0;
        }

        if (sceCdStInit(0x50, 5, (void *)((f->iop_buf + 0xF) & ~0xF)) != 1) {
            printf("sceCdStInit Error \n");
            if (sceSifFreeSysMemory(f->iop_buf) < 0) {
                printf(movie_free_error_fmt, movie_source_name, 0xF1A);
            }

            return 0;
        }

        if (sceCdSearchFile(&f->fp, path) == 0) {
            printf("Cannot open '%s'(sceCdSearchFile)\n", path);
            while ((!sceCdStStop()) != 0) {
            }

            if (sceSifFreeSysMemory(f->iop_buf) < 0) {
                printf(movie_free_error_fmt, movie_source_name, 0xF22);
            }

            return 0;
        }

        f->size = f->fp.size;
        mode.trycount = 0;
        mode.spindlctrl = 0;
        mode.datapattern = 0;
        while ((!sceCdStStart(f->fp.lsn, &mode)) != 0) {
        }
    } else {
        f->fd = sceOpen((u8 *)path, 1);
        if (f->fd < 0) {
            printf("Cannot open '%s'(sceOpen)\n", path);

            return 0;
        }

        f->size = sceLseek(f->fd, 0, 2);
        if (f->size < 0) {
            printf("sceLseek() fails (%s): %d\n", path, f->size);
            sceClose(f->fd);

            return 0;
        }

        if (sceLseek(f->fd, 0, 0) < 0) {
            printf("sceLseek() fails (%s)\n", path);
            sceClose(f->fd);

            return 0;
        }
    }

    return 1;
}

static s32 Movie_EndImageHandler(void) {
    if (movie_count_vblank) {
        if (movie_frame_end) {
            if (vo_buf.count > 0) {
                vo_buf.count--;
            }

            movie_frame_end = 0;
        }
    }

    ExitHandler();

    return 0;
}

static inline Qword *Packet_PutReg(Qword *p, u64 v, s32 reg) {
    p->w[0] = v & 0xFFFFFFFF;
    p->w[1] = v >> 32;
    p->w[2] = reg;
    p->w[3] = 0;

    return p + 1;
}

static inline u64 Gs_Rgba(u8 r, u8 g, u8 b, u8 a) {
    return (u64)r | ((u64)g << 8) | ((u64)b << 16) | ((u64)a << 24);
}

static inline u64 MovieFade_Colour(void) {
    return Gs_Rgba(movie_fade.r, movie_fade.g, movie_fade.b, movie_fade.alpha);
}

static inline u8 VoBuf_IsEmpty(VoBuf *b) {
    return b->count == 0;
}

static inline VoTag *VoBuf_GetTag(VoBuf *b) {
    VoTag *tag;
    VoTag **unused = &tag; /* gives the frame retail's extra slot */

    if (VoBuf_IsEmpty(b)) {
        return 0;
    }

    return b->tag + (b->write - b->count + b->size) % b->size;
}

static inline void VoTag_StartDma(u8 *p) {
    *D2_TADR = (uptr)p & 0x0FFFFFFF;
    *D2_QWC = 0;
    *D2_CHCR = 0x105;
}

static s32 Movie_VblankHandler(void) {
    VoTag *tag;
    s32 i;

    movie_odd_field = (*GS_CSR >> 13) & 1;
    for (i = 0; i < 5; i++) {
        if (movie_fade.colour_regs[i][0]) {
            Packet_PutReg(movie_fade.colour_regs[i][0], MovieFade_Colour(), 1);
        }

        if (movie_fade.colour_regs[i][1]) {
            Packet_PutReg(movie_fade.colour_regs[i][1], MovieFade_Colour(), 1);
        }
    }

    if (movie_count_vblank) {
        movie_vblank_count++;
        movie_handler_error = sceGsSyncPath(1, 0);
        if (movie_handler_error == 0) {
            tag = VoBuf_GetTag(&vo_buf);
            if (tag == 0) {
                movie_vblank_misses++;
                ExitHandler();

                return 0;
            }

            if (movie_odd_field == 0 && tag->status == 2) {
                movie_display.disp.dispfb.FBP = movie_display.fbp[1];
                sceGsPutDispEnv(&movie_display.disp);
                VoTag_StartDma(tag->v0);
                tag->status = 1;
            } else if (movie_odd_field != 0 && tag->status == 1) {
                movie_display.disp.dispfb.FBP = movie_display.fbp[0];
                sceGsPutDispEnv(&movie_display.disp);
                VoTag_StartDma(tag->v1);
                tag->status = 0;
                movie_frame_end = 1;
            }
        }
    }

    ExitHandler();

    return 0;
}

static Qword *Movie_BuildFadePacket(Qword *p, MovieRect *rect, s32 field, s32 pic) {
    u64 value;
    Qword *q_prim;
    Qword *q_xy0;
    Qword *q_rgba;
    Qword *q_xy1;
    Qword *end;

    p->w[0] = 0x146;
    p->w[1] = 0;
    p->w[2] = 0;
    p->w[3] = 0;
    q_prim = p + 1;
    q_prim->w[0] = 0x44;
    q_prim->w[1] = 0;
    q_prim->w[2] = 0x42;
    q_prim->w[3] = 0;
    q_xy0 = q_prim + 1;
    value = (u64)rect->x | ((u64)rect->y << 16);
    q_xy0->w[0] = value & 0xFFFFFFFF;
    q_xy0->w[1] = value >> 32;
    q_xy0->w[2] = 5;
    q_xy0->w[3] = 0;
    q_rgba = q_xy0 + 1;
    movie_fade.colour_regs[pic][field] = q_rgba;
    value = (u64)movie_fade.r | ((u64)movie_fade.g << 8) | ((u64)movie_fade.b << 16) |
            ((u64)movie_fade.alpha << 24);
    q_rgba->w[0] = value & 0xFFFFFFFF;
    q_rgba->w[1] = value >> 32;
    q_rgba->w[2] = 1;
    q_rgba->w[3] = 0;
    q_xy1 = q_rgba + 1;
    value = (u64)(u32)(rect->x + rect->w) | ((u64)(u32)(rect->y + rect->h) << 16);
    q_xy1->w[0] = value & 0xFFFFFFFF;
    q_xy1->w[1] = value >> 32;
    q_xy1->w[2] = 5;
    q_xy1->w[3] = 0;
    end = q_xy1 + 1;

    return end;
}

Qword *Movie_BuildClearPacket(Qword *p, MovieRect *rect, u32 color) {
    p = Packet_PutReg(p, 0x106, 0);
    p = Packet_PutReg(p, (u64)rect->x | ((u64)rect->y << 16), 5);
    p = Packet_PutReg(p,
            (u64)(color & 0xFF) | ((u64)((color >> 8) & 0xFF) << 8) |
                    ((u64)((color >> 16) & 0xFF) << 16) | ((u64)((color >> 24) & 0xFF) << 24),
            1);
    p = Packet_PutReg(p, (u64)(rect->x + rect->w) | ((u64)(rect->y + rect->h) << 16), 5);

    return p;
}

static inline Qword *Packet_CopyTagInline(Qword *p) {
    p->w[0] = 0x116;
    p->w[1] = 0;
    p->w[2] = 0;
    p->w[3] = 0;

    return p + 1;
}

static Qword *Movie_BuildCopyPacket(Qword *p, MovieRect *screen, MovieRect *uv) {
    p = Packet_CopyTagInline(p);
    p = Packet_PutReg(p, (u64)uv->x | ((u64)uv->y << 16), 3);
    p = Packet_PutReg(p, (u64)screen->x | ((u64)screen->y << 16), 5);
    p = Packet_PutReg(p, (u64)(uv->x + uv->w) | ((u64)(uv->y + uv->h) << 16), 3);
    p = Packet_PutReg(p, (u64)(screen->x + screen->w) | ((u64)(screen->y + screen->h) << 16), 5);

    return p;
}

static inline Qword *Packet_ClearTagInline(Qword *p) {
    p->w[0] = 0x8006;
    p->w[1] = 0x10000000;
    p->w[2] = 0xE;
    p->w[3] = 0;

    return p + 1;
}

static void Movie_ClearScreen(MovieDisplay *disp, s32 color) {
    MovieRect rect;
    uptr addr;
    Qword *p;

    rect.x = 0;
    rect.y = 0;
    rect.w = disp->w * 16;
    rect.h = ((disp->h * 2 + 31) / 32) << 9;
    addr = (uptr)movie_clear_packet & 0x0FFFFFFF;
    p = (Qword *)(addr | 0x20000000);
    p = Packet_ClearTagInline(p);
    p = Packet_PutReg(p, ((u64)(u32)(disp->h << 1) << 48) | ((u64)(u32)disp->w << 16), 0x40);
    p = Movie_BuildClearPacket(p, &rect, color);
    Packet_PutReg(p, ((u64)(u32)(disp->h - 1) << 48) | ((u64)(u32)(disp->w - 1) << 16), 0x40);
    *D2_MADR = addr;
    *D2_QWC = 7;
    *D2_CHCR = 0x101;
    sceGsSyncPath(0, 0);
}

static inline Qword *Packet_PutDwordInline(Qword *p, u64 v) {
    p->d[0] = v;

    return p + 1;
}

static inline Qword *Packet_PutWordsInline(Qword *p, s32 a, s32 b, s32 c, s32 d) {
    p->w[0] = a;
    p->w[1] = b;
    p->w[2] = c;
    p->w[3] = d;

    return p + 1;
}

static inline Qword *Packet_RefTagInline(Qword *p, u32 addr, s32 n) {
    p->d[0] = ((u64)(u32)((s32)addr & ~0xF) << 32) | 0x30000000 | n;

    return p + 1;
}

static void Movie_SetupDisplayPackets(MovieDisplay *disp, uptr buf, uptr src, s32 field, s32 pic) {
    MovieRect screen;
    MovieRect uv;
    Qword *p;
    s32 tbp;
    s32 tbw;
    s32 mb_w;
    s32 fb_w;
    s32 mb_h;
    s32 y;
    s32 x;
    u32 addr;
    u64 v;

    p = (Qword *)((buf & 0x0FFFFFFF) | 0x20000000);
    mb_w = disp->img_w >> 4;
    mb_h = disp->img_h >> 4;
    fb_w = (disp->w + 63) / 64 * 64;
    tbp = fb_w * ((disp->h / 2 + 31) / 32 * 32) * 2 / 64;
    tbw = fb_w / 64;
    if (field == 0) {
        screen.x = disp->x * 16;
        screen.y = disp->y * 16;
        screen.w = disp->w * 16;
        screen.h = disp->h / 2 * 16;
        uv.x = 8;
        uv.y = 0x18;
        uv.w = disp->img_w * 16;
        uv.h = disp->img_h * 16;
    } else {
        screen.x = disp->x * 16;
        screen.y = (disp->y + (disp->h / 2 + 31) / 32 * 32) * 16;
        screen.w = disp->w * 16;
        screen.h = disp->h / 2 * 16;
        uv.x = 8;
        uv.y = 8;
        uv.w = disp->img_w * 16;
        uv.h = disp->img_h * 16;
    }

    if (field == 0) {
        p = Packet_PutDwordInline(p, 0x10000003);
        p = Packet_PutWordsInline(p, 2, 0x10000000, 0xE, 0);
        p = Packet_PutReg(p, ((u64)(u32)tbp << 32) | ((u64)(u32)tbw << 48), 0x50);
        p = Packet_PutReg(p, 0x0000001000000010ULL, 0x52);
        for (y = 0; y < mb_w; y++) {
            for (x = 0; x < mb_h; x++) {
                p = Packet_PutDwordInline(p, 0x10000004);
                p = Packet_PutWordsInline(p, 2, 0x10000000, 0xE, 0);
                v = ((u64)(u32)(y * 16) << 32) | ((u64)(u32)(x * 16) << 48);
                p = Packet_PutReg(p, v, 0x51);
                p = Packet_PutReg(p, 0, 0x53);
                p = Packet_PutWordsInline(p, 0x40, 0x08000000, 0, 0);
                addr = src & 0x0FFFFFFF;
                p = Packet_RefTagInline(p, addr, 0x40);
                src += 0x400;
            }
        }
    }

    p = Packet_PutDwordInline(p, 0x10000009);
    p = Packet_PutWordsInline(p, 8, 0x10000000, 0xE, 0);
    p = Packet_PutReg(p, 0, 0x3F);
    p = Packet_PutReg(p, (u64)(u32)tbp | ((u64)(u32)tbw << 14) | 0xAA8000000ULL, 6);
    p = Packet_PutReg(p, 0x60, 0x14);
    p = Movie_BuildCopyPacket(p, &screen, &uv);
    p = Packet_PutDwordInline(p, 0x70000006);
    p = Packet_PutWordsInline(p, 0x8005, 0x10000000, 0xE, 0);
    Movie_BuildFadePacket(p, &screen, field, pic);
}

static inline u32 *Packet_PutRegWordsInline(u32 *p, u64 v, s32 reg) {
    p[0] = v & 0xFFFFFFFF;
    p[1] = v >> 32;
    p[2] = reg;
    p[3] = 0;

    return p + 4;
}

static inline u32 *Packet_InitTagInline(u32 *p) {
    p[0] = 0x8007;
    p[1] = 0x10000000;
    p[2] = 0xE;
    p[3] = 0;

    return p + 4;
}

static void Movie_InitDisplay(
        MovieDisplay *disp, s32 x, s32 y, s32 w, s32 h, s32 img_w, s32 img_h) {
    s32 half_h;
    s32 fb_w;
    u32 addr;
    u32 *p;

    movie_count_vblank = 0;
    movie_vblank_count = 0;
    movie_frame_end = 0;
    movie_odd_field = 0;
    movie_handler_error = 0;
    disp->fbp[0] = 0;
    half_h = h / 2;
    fb_w = (w + 63) / 64 * 64;
    disp->fbp[1] = (fb_w * ((half_h + 31) / 32 * 32)) >> 11;
    disp->x = x;
    disp->y = y;
    disp->w = w;
    disp->h = h;
    disp->img_w = img_w;
    disp->img_h = img_h;
    sceGsSyncV(0);
    sceGsResetGraph(0, 1, movie_params.omode, 1);
    sceGsSetDefDispEnv(&disp->disp, 0, w, half_h, movie_params.dx, movie_params.dy);
    disp->disp.dispfb.FBW = fb_w / 64;
    FlushCache(0);
    sceGsSyncV(0);
    sceGsPutDispEnv(&disp->disp);
    addr = (uptr)movie_disp_packet & 0x0FFFFFFF;
    p = (u32 *)(((uptr)movie_disp_packet & 0x0FFFFFFF) | 0x20000000);
    p = Packet_InitTagInline(p);
    p = Packet_PutRegWordsInline(p, 1, 0x1A);
    p = Packet_PutRegWordsInline(
            p, (u64)disp->fbp[0] | ((u64)(u32)((disp->w + 63) / 64 * 64 / 64) << 16), 0x4C);
    p = Packet_PutRegWordsInline(p, (u64)disp->fbp[0] | ((u64)0x3A << 24) | ((u64)1 << 32), 0x4E);
    p = Packet_PutRegWordsInline(p, 0x30000, 0x47);
    p = Packet_PutRegWordsInline(p, 0, 0x18);
    p = Packet_PutRegWordsInline(
            p, ((u64)(u32)(disp->h - 1) << 48) | ((u64)(u32)(disp->w - 1) << 16), 0x40);
    Packet_PutRegWordsInline(p, 5, 8);
    *D2_MADR = addr;
    *D2_QWC = 8;
    *D2_CHCR = 0x101;
    sceGsSyncPath(0, 0);
}

static s32 MovieCb_TimeStamp(void *unused, sceMpegCbDataTimeStamp *cb_ts) {
    MovieTimeStamp ts;

    MovieVideo_GetTs(&video_dec.vibuf, &ts);
    cb_ts->pts = ts.pts;
    cb_ts->dts = ts.dts;

    return 1;
}

static s32 MovieCb_Background(s32 mp, s32 cb_data, s32 any_data, s32 unused) {
    MovieAudio_Send(&audio_dec);

    return 1;
}

static s32 MovieCb_RestartDma(void) {
    MovieVideo_RestartDma(&video_dec.vibuf);

    return 1;
}

static s32 MovieCb_StopDma(void) {
    MovieVideo_StopDma(&video_dec.vibuf);

    return 1;
}

static s32 MovieCb_Nodata(s32 mp, s32 cb_data, s32 any_data, s32 unused) {
    MovieAudio_Send(&audio_dec);
    RotateThreadReadyQueue(1);
    MovieVideo_AddDma(&video_dec.vibuf);

    return 1;
}

static s32 MovieCb_Error(void) {
    return 1;
}

static inline u8 *VoBuf_GetFreeInline(void) {
    if ((u8)(vo_buf.count == vo_buf.size) == 0) {
        return vo_buf.data + vo_buf.write * 0x118000;
    }

    return 0;
}

static s32 Movie_Decode(MovieVideoDec *mp) {
    s32 result = 1;
    u8 *pic;

    while (!sceMpegIsEnd((sceMpeg *)mp)) {
        if (mp->state == 1) {
            result = -1;
            break;
        }

        while ((pic = VoBuf_GetFreeInline()) == 0) {
            RotateThreadReadyQueue(1);
        }

        sceMpegGetPicture((sceMpeg *)mp, pic, 0x460);
        DIntr();
        vo_buf.tag[vo_buf.write].status = 2;
        vo_buf.count++;
        vo_buf.write = (vo_buf.write + 1) % vo_buf.size;
        EIntr();
        RotateThreadReadyQueue(1);
    }

    sceMpegReset((sceMpeg *)mp);

    return result;
}

static void Movie_DecodeMain(MovieVideoDec *vdec) {
    MovieVideo_Reset(&vdec->vibuf);
    vo_buf.count = 0;
    vo_buf.write = 0;
    Movie_Decode((void *)vdec);
    while (vo_buf.count) {
    }

    vdec->state = MOVIE_VIDEO_STOP;
}

static inline s32 Movie_CopyToRingInline(
        u8 *dst1, s32 room1, u8 *dst2, s32 room2, u8 *src1, s32 len1, u8 *src2, s32 len2) {
    if (room1 + room2 < len1 + len2) {
        return 0;
    }

    if (room1 <= len1) {
        memcpy(dst1, src1, room1);
        memcpy(dst2, src1 + room1, len1 - room1);
        memcpy(dst2 + len1 - room1, src2, len2);
    } else if (!(len2 < room1 - len1)) {
        memcpy(dst1, src1, len1);
        memcpy(dst1 + len1, src2, room1 - len1);
        memcpy(dst2, src2 + room1 - len1, len2 - (room1 - len1));
    } else {
        memcpy(dst1, src1, len1);
        memcpy(dst1 + len1, src2, len2);
    }

    return len1 + len2;
}

static s32 MovieVideo_Flush(MovieVideoDec *vdec) {
    sptr area1;
    sptr area2;
    MpegStartCode code;
    s32 room1;
    s32 room2;
    s32 len;
    u8 *dst1;
    u8 *dst2;

    code = movie_seq_end_code;
    MovieVideo_GetSpace(&vdec->vibuf, &area1, &room1, &area2, &room2);
    if (room1 + room2 < 4) {
        return 0;
    }

    dst1 = (u8 *)(((uptr)area1 & 0x0FFFFFFF) | 0x20000000);
    dst2 = (u8 *)(((uptr)area2 & 0x0FFFFFFF) | 0x20000000);
    len = Movie_CopyToRingInline(dst1, room1, dst2, room2, code.b, 4, NULL, 0);
    WaitSema(video_dec.vibuf.sema);
    video_dec.vibuf.read_bytes += len;
    video_dec.vibuf.total_bytes += len;
    SignalSema(video_dec.vibuf.sema);
    WaitSema(vdec->vibuf.sema);
    vdec->vibuf.read_bytes = (vdec->vibuf.read_bytes + 0x7FF) / 0x800 * 0x800;
    SignalSema(vdec->vibuf.sema);
    if (vdec->state == MOVIE_VIDEO_IDLE) {
        vdec->state = MOVIE_VIDEO_ENDED;
    }

    return 1;
}

static s32 MovieVideo_GetTs(MovieViBuf *vibuf, MovieTimeStamp *out) {
    s32 madr;
    s32 bit_pos;
    u32 ipu_bp;
    u32 ring_size;
    s32 found;
    s32 passed;
    s32 count;
    s32 i;
    s32 base;
    s32 last;
    s32 idx;
    s32 drop;
    u32 pos;
    u32 fifo;

    found = 0;
    madr = *D4_MADR;
    passed = 0;
    ipu_bp = *IPU_BP;
    bit_pos = vibuf->env.ipubp & 0x7F;
    ring_size = vibuf->n << 11;
    WaitSema(vibuf->sema);
    out->pts = -1;
    out->dts = -1;
    count = vibuf->count_ts;
    fifo = ((ipu_bp >> 16) & 3);
    fifo += ((ipu_bp >> 8) & 0xF);
    madr = madr - fifo * 16;
    pos = (ring_size + (madr + (bit_pos >> 3)) - vibuf->data) % ring_size;
    last = vibuf->wt_ts;
    if (count > 0) {
        base = last - count;
        pos += ring_size;
        for (i = 0; i < count && found == 0; i++) {
            idx = (i + (vibuf->n_ts + base)) % vibuf->n_ts;
            if ((s32)(pos - vibuf->ts[idx].pos) % (s32)ring_size < vibuf->ts[idx].len) {
                if (vibuf->ts[idx].pts >= 0) {
                    out->pts = vibuf->ts[idx].pts;
                    out->dts = vibuf->ts[idx].dts;
                    vibuf->ts[idx].pts = -1;
                    vibuf->ts[idx].dts = -1;
                }

                found = 1;
            } else {
                passed++;
            }
        }

        drop = vibuf->count_ts;
        drop = (drop < passed) ? drop : passed;
        vibuf->count_ts -= drop;
    }

    SignalSema(vibuf->sema);

    return 1;
}

static inline void MovieTs_ReleaseInline(MovieTimeStamp *ts) {
    if (ts->pts >= 0) {
        ts->pts = -1;
        ts->dts = -1;
        ts->pos = 0;
        ts->len = 0;
    }
}

static inline void MovieTs_DecCountInline(MovieViBuf *vibuf) {
    s32 count = vibuf->count_ts - 1;

    vibuf->count_ts = count < 0 ? 0 : count;
}

static s32 MovieVideo_ModifyTs(MovieViBuf *vibuf, MovieTimeStamp *new_ts) {
    MovieTimeStamp *ts;
    s32 i;
    s32 ring_size;
    s32 more = 1;
    s32 overlap;

    i = (vibuf->n_ts + (vibuf->wt_ts - vibuf->count_ts)) % vibuf->n_ts;
    ring_size = vibuf->n << 11;
    if (vibuf->count_ts > 0) {
        do {
            ts = &vibuf->ts[i];
            if (ts->len == 0 || new_ts->len == 0) {
                break;
            }

            if (MovieVideo_CheckTs((void *)vibuf, new_ts->pos)) {
                MovieTs_ReleaseInline(ts);
                MovieTs_DecCountInline(vibuf);
            } else if ((ts->pos + ring_size - new_ts->pos) % ring_size < new_ts->len) {
                overlap = new_ts->pos + new_ts->len - ts->pos;
                ts->pos = ts->pos + overlap;
                ts->len = ts->len - overlap;
                if (ts->len == 0) {
                    MovieTs_ReleaseInline(ts);
                    MovieTs_DecCountInline(vibuf);
                }
            } else {
                more = 0;
            }

            i = (i + 1) % vibuf->n_ts;
        } while (more);
    }

    return 0;
}

static s32 MovieVideo_CheckTs(MovieViBuf *vibuf, s32 pos) {
    s32 count;
    s32 result;
    s32 ring_size;
    s32 found;
    s32 last;
    s32 i;
    MovieTimeStamp *ts;

    found = 0;
    count = vibuf->count_ts;
    result = 0;
    last = vibuf->wt_ts;
    ring_size = vibuf->n << 11;
    if (count > 0) {
        for (i = 0; i < count && found == 0; i++) {
            ts = &vibuf->ts[(i + (vibuf->n_ts + (last - count))) % vibuf->n_ts];
            if ((pos + ring_size - ts->pos) % ring_size < ts->len) {
                found = 1;
                result = 1;
            }
        }
    }

    return result;
}

static s32 MovieVideo_RestartDma(MovieViBuf *vibuf) {
    s32 chcr3;
    u32 cmd;
    u32 madr;
    u32 qwc;
    u32 tadr;
    u32 chcr;
    u32 ctrl;
    s32 fifo;
    u32 cur;
    s32 same;
    u32 ring_size;
    s32 n;
    u32 base;
    s32 dist;
    u32 end;
    u32 i;
    u32 j;
    u32 fp;

    ctrl = vibuf->env.ipubp;
    fp = (ctrl >> 16) & 3;
    cmd = ctrl & 0x7F;
    fifo = fp + ((ctrl >> 8) & 0xF);
    madr = vibuf->env.d4madr - fifo * 16;
    qwc = vibuf->env.d4qwc + fifo;
    tadr = vibuf->env.d4tadr;
    chcr = vibuf->env.d4chcr | 0x100;
    WaitSema(vibuf->sema);
    if (madr < vibuf->data) {
        qwc = (vibuf->data - madr) >> 4;
        same = 1;
        n = vibuf->n;
        tadr = vibuf->tag & 0x0FFFFFFF;
        ring_size = n << 11;
        madr += ring_size;
        if (vibuf->env.d4madr != vibuf->data && vibuf->env.d4madr != vibuf->data + ring_size) {
            same = 0;
        }

        chcr = (vibuf->env.d4chcr & 0x0FFFFFFF) | ((same ? 0 : 3) << 28) | 0x100;
        dist = (n - vibuf->dma_start) % n;
        if (0 > dist || dist >= vibuf->dma_n) {
            vibuf->dma_start = n - 1;
            vibuf->dma_n++;
        }
    } else {
        n = (*vibuf).n;
        base = vibuf->tag;
        cur = vibuf->env.d4madr;
        end = (base + (n + 1) * 16) & 0x0FFFFFFF;
        i = (cur == end) ? 0 : (cur - vibuf->data) >> 11;
        j = (madr == end) ? 0 : (madr - vibuf->data) >> 11;
        if (i != j) {
            tadr = (base + i * 16) & 0x0FFFFFFF;
            qwc = (vibuf->data + (i << 11) - madr) >> 4;
            same = (vibuf->data + (cur - vibuf->data) % (u32)(n << 11) ==
                           vibuf->data + (((vibuf->dma_start + vibuf->dma_n) % n) << 11))
                           ? 0
                           : 3;
            chcr = (vibuf->env.d4chcr & 0x0FFFFFFF) | (same << 28) | 0x100;
            dist = (s32)(j + n - vibuf->dma_start) % n;
            if (0 > dist || dist >= vibuf->dma_n) {
                vibuf->dma_start = j;
                vibuf->dma_n++;
            }
        }
    }

    if (vibuf->env.d3madr && vibuf->env.d3qwc) {
        *D3_MADR = vibuf->env.d3madr;
        *D3_QWC = vibuf->env.d3qwc;
        chcr3 = vibuf->env.d3chcr | 0x100;
        DIntr();
        *D_ENABLEW = *D_ENABLER | 0x10000;
        *D3_CHCR = chcr3;
        *D_ENABLEW = *D_ENABLER & ~0x10000;
        EIntr();
    }

    if (vibuf->dma_n) {
        while (*IPU_CTRL < 0)
            ;

        *IPU_CMD = cmd;
        while (*IPU_CTRL < 0)
            ;
    }

    *D4_MADR = madr;
    *D4_TADR = tadr;
    *D4_QWC = qwc;
    if (vibuf->dma_n) {
        DIntr();
        *D_ENABLEW = *D_ENABLER | 0x10000;
        *D4_CHCR = chcr;
        *D_ENABLEW = *D_ENABLER & ~0x10000;
        EIntr();
    }

    *IPU_CTRL = vibuf->env.ipuctrl;
    vibuf->is_active = 1;
    SignalSema(vibuf->sema);

    return 1;
}

static s32 MovieVideo_StopDma(MovieViBuf *vibuf) {
    WaitSema(vibuf->sema);
    vibuf->is_active = 0;
    DIntr();
    *D_ENABLEW = *D_ENABLER | 0x10000;
    *D4_CHCR = 5;
    *D_ENABLEW = *D_ENABLER & ~0x10000;
    EIntr();
    vibuf->env.d4madr = *D4_MADR;
    vibuf->env.d4tadr = *D4_TADR;
    vibuf->env.d4qwc = *D4_QWC;
    vibuf->env.d4chcr = *D4_CHCR;
    while (*IPU_CTRL & 0xF0)
        ;

    DIntr();
    *D_ENABLEW = *D_ENABLER | 0x10000;
    *D3_CHCR = 0;
    *D_ENABLEW = *D_ENABLER & ~0x10000;
    EIntr();
    vibuf->env.d3madr = *D3_MADR;
    vibuf->env.d3qwc = *D3_QWC;
    vibuf->env.d3chcr = *D3_CHCR;
    vibuf->env.ipubp = *IPU_BP;
    vibuf->env.ipuctrl = *IPU_CTRL;
    SignalSema(vibuf->sema);

    return 1;
}

static s32 MovieVideo_AddDma(MovieViBuf *vibuf) {
    u32 chcr, madr;
    s32 chain_grew = 0;
    u64 addr_bits;
    u32 tag_id;
    s32 block, consumed, put_block, new_blocks, i, last;

    WaitSema(vibuf->sema);
    if (vibuf->is_active == 0) {
        return 0;
    }

    DIntr();
    *D_ENABLEW = *D_ENABLER | 0x10000;
    *D4_CHCR = 5;
    *D_ENABLEW = *D_ENABLER & ~0x10000;
    EIntr();
    chcr = *D4_CHCR;
    madr = *D4_MADR;
    if (madr == ((vibuf->tag + (vibuf->n + 1) * 16) & 0x0FFFFFFF)) {
        block = 0;
    } else {
        block = (madr - vibuf->data) >> 11;
    }

    consumed = (block + vibuf->n - vibuf->dma_start) % vibuf->n;
    vibuf->dma_start = (vibuf->dma_start + consumed) % vibuf->n;
    vibuf->dma_n -= consumed;
    put_block = (vibuf->dma_start + vibuf->dma_n) % vibuf->n;
    new_blocks = vibuf->read_bytes / 2048;
    vibuf->read_bytes = vibuf->read_bytes % 2048;
    if (new_blocks > 0) {
        chain_grew = 1;
        last = (vibuf->n + (vibuf->dma_start + vibuf->dma_n - 1)) % vibuf->n;
        ((u64 *)vibuf->tag)[last * 2] = ((u64)(vibuf->data + last * 0x800) << 32) | 0x30000080;
    }

    for (i = 0; i < new_blocks; i++) {
        addr_bits = (u64)(vibuf->data + put_block * 0x800) << 32;
        if (i == new_blocks - 1) {
            tag_id = 0;
        } else {
            tag_id = 3;
        }

        ((u64 *)vibuf->tag)[put_block * 2] = addr_bits | ((u64)tag_id << 28) | 0x80;
        put_block = (put_block + 1) % vibuf->n;
    }

    vibuf->dma_n += new_blocks;
    if (vibuf->dma_n != 0) {
        if (chain_grew) {
            chcr = (chcr & 0x0FFFFFFF) | 0x30000000;
        }

        DIntr();
        *D_ENABLEW = *D_ENABLER | 0x10000;
        *D4_CHCR = chcr | 0x100;
        *D_ENABLEW = *D_ENABLER & ~0x10000;
        EIntr();
    }

    SignalSema(vibuf->sema);

    return 1;
}

static void MovieVideo_GetSpace(
        MovieViBuf *vibuf, sptr *area1, s32 *room1, sptr *area2, s32 *room2) {
    s32 pending, dma_n, put, room;

    WaitSema(vibuf->sema);
    dma_n = vibuf->dma_n;
    pending = vibuf->read_bytes;
    put = (sptr)((u8 *)(sptr)((vibuf->dma_start + dma_n) * 0x800) + pending) % vibuf->buff_size;
    room = (vibuf->n - 2 - dma_n) * 0x800 - pending;
    if (vibuf->buff_size - put >= room) {
        *area1 = vibuf->data + put;
        *room1 = room;
        *area2 = 0;
        *room2 = 0;
    } else {
        *area1 = vibuf->data + put;
        *room1 = vibuf->buff_size - put;
        *area2 = vibuf->data;
        *room2 = room - (vibuf->buff_size - put);
    }

    SignalSema(vibuf->sema);
}

static s32 MovieVideo_Reset(MovieViBuf *vibuf) {
    s32 i;

    vibuf->dma_start = 0;
    vibuf->dma_n = 0;
    vibuf->read_bytes = 0;
    vibuf->is_active = 1;
    vibuf->total_bytes = 0;
    vibuf->env.d4madr = 0;
    vibuf->env.d4tadr = 0;
    vibuf->env.d4qwc = 0;
    vibuf->env.d4chcr = 0;
    for (i = 0; i < vibuf->n; i++) {
        ((u64 *)vibuf->tag)[i * 2] = ((u64)(vibuf->data + i * 0x800) << 32) | 0x30000080;
    }

    ((u64 *)vibuf->tag)[i * 2] = ((u64)(vibuf->tag & 0x0FFFFFFF) << 32) | 0x20000000;
    *D4_QWC = 0;
    *D4_MADR = vibuf->data & 0x0FFFFFFF;
    *D4_TADR = vibuf->tag & 0x0FFFFFFF;
    DIntr();
    *D_ENABLEW = *D_ENABLER | 0x10000;
    *D4_CHCR = 5;
    *D_ENABLEW = *D_ENABLER & ~0x10000;
    EIntr();

    return 1;
}

static s32 MovieVideo_Create(
        void *vibuf_in, u32 data_in, void *tags_in, s32 count, MovieTimeStamp *ts, s32 ts_count) {
    u32 tag_addr;
    MovieViBuf *vibuf;
    s32 addr;
    u64(*tags)[2];
    s32 i;
    struct SemaParam sema;

    vibuf = vibuf_in;
    tags = tags_in;
    tag_addr = (uptr)tags_in & 0x0FFFFFFF;
    addr = data_in;
    vibuf->data = addr;
    vibuf->tag = tag_addr | 0x20000000;
    vibuf->n = count;
    vibuf->dma_start = 0;
    vibuf->dma_n = 0;
    vibuf->read_bytes = 0;
    vibuf->buff_size = count << 11;
    vibuf->is_active = 1;
    vibuf->total_bytes = 0;
    vibuf->ts = ts;
    vibuf->n_ts = ts_count;
    vibuf->count_ts = 0;
    vibuf->wt_ts = 0;
    for (i = 0; i < ts_count; i++) {
        vibuf->ts[i].pts = -1;
        vibuf->ts[i].dts = -1;
        vibuf->ts[i].pos = 0;
        vibuf->ts[i].len = 0;
    }

    sema.initCount = 1;
    sema.maxCount = 1;
    vibuf->sema = CreateSema(&sema);
    for (i = 0; i < vibuf->n; i++) {
        tags[i][0] = ((u64)(u32)addr << 32) | 0x30000080;
        addr += 0x800;
    }

    tags[i][0] = ((u64)tag_addr << 32) | 0x20000000;
    *D4_QWC = 0;
    *D4_MADR = vibuf->data & 0x0FFFFFFF;
    *D4_TADR = vibuf->tag & 0x0FFFFFFF;
    DIntr();
    *D_ENABLEW = *D_ENABLER | 0x10000;
    *D4_CHCR = 5;
    *D_ENABLEW = *D_ENABLER & ~0x10000;
    EIntr();

    return 1;
}

static inline void MovieAudio_DmaInline(s32 src, s32 dst, s32 size) {
    sceSifDmaData dma;
    s32 id;

    dma.src = src;
    dma.dest = dst;
    dma.size = size;
    dma.u.attr = 0;
    FlushCache(0);
    id = sceSifSetDma(&dma, 1);
    while (sceSifDmaStat(id) >= 0) {
    }
}

static s32 MovieAudio_Transfer(
        s32 dst1, s32 room1, s32 dst2, s32 room2, s32 src1, s32 len1, s32 src2, s32 len2) {
    s32 excess;

    if (room1 + room2 < len1 + len2) {
        excess = (len1 + len2) - (room1 + room2);
        if (excess >= len2) {
            len1 -= excess - len2;
            len2 = 0;
        } else {
            len2 -= excess;
        }
    }

    if (len1 >= room1) {
        if (room1 > 0) {
            MovieAudio_DmaInline(src1, dst1, room1);
        }

        if (len1 - room1 > 0) {
            MovieAudio_DmaInline(src1 + room1, dst2, len1 - room1);
        }

        if (len2 > 0) {
            MovieAudio_DmaInline(src2, dst2 + len1 - room1, len2);
        }
    } else if (len2 >= room1 - len1) {
        if (len1 > 0) {
            MovieAudio_DmaInline(src1, dst1, len1);
        }

        if (room1 - len1 > 0) {
            MovieAudio_DmaInline(src2, dst1 + len1, room1 - len1);
        }

        if (len2 - (room1 - len1) > 0) {
            MovieAudio_DmaInline(src2 + room1 - len1, dst2, len2 - (room1 - len1));
        }
    } else {
        if (len1 > 0) {
            MovieAudio_DmaInline(src1, dst1, len1);
        }

        if (len2 > 0) {
            MovieAudio_DmaInline(src2, dst1 + len1, len2);
        }
    }

    return len1 + len2;
}

static s32 MovieAudio_Send(MovieAudioDec *adec) {
    s32 sent;
    s32 dst1, room1, dst2, room2;
    s32 iop_base, played, src1, len1, len2, avail;

    sent = 0;
    switch (adec->state) {
    case 0:
        return 0;
    case 1:
        dst1 = adec->iop_buf + adec->total_sent % adec->iop_buf_size;
        room1 = adec->iop_buf_size - adec->total_sent;
        dst2 = 0;
        room2 = 0;
        break;
    case 2:
        iop_base = adec->iop_buf;
        played = sceSdRemote(1, 0x8100, 0, 0) & 0xFFFFFF;
        dst1 = adec->iop_buf_size;
        played -= iop_base;
        played = (played + dst1 - adec->iop_pos - 0x400) % dst1;
        played = played / 1024 * 1024;
        room1 = dst1 - adec->iop_pos;
        if (!(room1 < played)) {
            dst1 = iop_base + adec->iop_pos;
            room1 = played;
            dst2 = 0;
            room2 = 0;
        } else {
            dst2 = adec->iop_buf;
            room2 = played - room1;
            dst1 = dst2 + adec->iop_pos;
        }

        break;
    case 3:
        return 0;
    }

    src1 = adec->data + (adec->size + (adec->put - adec->count)) % adec->size;
    avail = adec->count / 1024 * 1024;
    len1 = adec->data + adec->size - src1;
    if (avail < len1) {
        len1 = avail;
    }

    len2 = avail - len1;
    if (room1 + room2 >= 0x400 && len1 + len2 >= 0x400) {
        sent = MovieAudio_Transfer(dst1, room1, dst2, room2, src1, len1, adec->data, len2);
    }

    adec->count -= sent;
    adec->total_sent += sent;
    adec->iop_pos = (adec->iop_pos + sent) % adec->iop_buf_size;

    return sent;
}

void MovieAudio_GetSpace(MovieAudioDec *adec, sptr *area1, s32 *room1, sptr *area2, s32 *room2) {
    s32 room;

    if (adec->state == 0) {
        *area1 = adec->hdr_count + (sptr)adec + 4;
        *room1 = 0x28 - adec->hdr_count;
        *area2 = adec->data;
        *room2 = adec->size;

        return;
    }

    room = adec->size - adec->count;
    if (adec->size - adec->put >= room) {
        *area1 = adec->data + adec->put;
        *room1 = room;
        *area2 = 0;
        *room2 = 0;
    } else {
        *area1 = adec->data + adec->put;
        *room1 = adec->size - adec->put;
        *area2 = adec->data;
        *room2 = room - (adec->size - adec->put);
    }
}

static s32 MovieAudio_Reset(MovieAudioDec *adec) {
    sceSdRemote(1, 0x8010, 0xF80, 0);
    sceSdRemote(1, 0x8010, 0x1080, 0);
    sceSdRemote(1, 0x8010, 0xF81, 0);
    sceSdRemote(1, 0x8010, 0x1081, 0);
    sceSdRemote(1, 0x8010, 0xD81, 0);
    sceSdRemote(1, 0x8010, 0xE81, 0);
    sceSdRemote(1, 0x8010, 0x980, 0);
    sceSdRemote(1, 0x8010, 0xA80, 0);
    sceSdRemote(1, 0x8010, 0x981, 0);
    sceSdRemote(1, 0x8010, 0xA81, 0);
    sceSdRemote(1, 0x80E0, 0, 2, 0, 0);
    sceSdRemote(1, 0x80E0, 1, 2, 0, 0);
    adec->state = 0;
    adec->hdr_count = 0;
    adec->put = 0;
    adec->count = 0;
    adec->total_bytes = 0;
    adec->total_sent = 0;
    adec->iop_pos = 0;
    adec->iop_pause_pos = 0;

    return 0;
}

static s32 MovieAudio_Create(MovieAudioDec *adec, s32 data, s32 size, s32 iop_size) {
    sceSifDmaData dma;
    s32 id;
    s32 value;

    adec->state = 0;
    adec->hdr_count = 0;
    adec->data = data;
    adec->put = 0;
    adec->count = 0;
    adec->size = size;
    adec->total_bytes = 0;
    adec->total_sent = 0;
    adec->iop_buf_size = iop_size;
    adec->iop_pos = 0;
    adec->iop_pause_pos = 0;
    adec->iop_buf = sceSifAllocIopHeap(iop_size);
    if (adec->iop_buf < 0) {
        return 0;
    }

    adec->iop_zero = sceSifAllocIopHeap(0x800);
    if (adec->iop_zero < 0) {
        return 0;
    }

    memset(movie_zero_block, 0, sizeof(movie_zero_block));
    value = adec->iop_zero;
    dma.src = (uptr)movie_zero_block;
    dma.dest = value;
    dma.size = 0x800;
    dma.u.attr = 0;
    FlushCache(0);
    id = sceSifSetDma(&dma, 1);
    while (sceSifDmaStat(id) >= 0) {
    }

    value = movie_params.volume;
    for (id = 0; id < 2; id++) {
        sceSdRemote(1, 0x8010, id | 0x980, value);
        sceSdRemote(1, 0x8010, id | 0xA80, value);
    }

    return 1;
}

static s32 MovieCb_AudioStream(s32 mp, sceMpegCbDataStr *str, u8 *ring_in) {
    u8 *dst2;
    s32 split;
    u8 *buf;
    u8 *src;
    s32 len2;
    s32 total;
    u8 *dst1;
    s32 len1;
    s32 room;
    s32 avail;
    s32 size;
    u8 *end;
    u8 *area1;
    u8 *area2;
    s32 room1;
    s32 n2;
    u32 hdr_take;
    s32 left;

    buf = ring_in;
    src = str->data + 4;
    size = *(s32 *)(buf + 0x50008);
    end = buf + size;
    if (src >= end) {
        src -= size;
    }

    len1 = end - src;
    avail = str->len - 4;
    len1 = (avail < len1) ? avail : len1;
    len2 = avail - len1;
    MovieAudio_GetSpace(&audio_dec, (void *)&area1, &room1, (void *)&area2, &n2);
    total = len1 + len2;
    dst2 = area2;
    room = room1;
    dst1 = area1;
    if (room + n2 < total) {
        total = 0;
    } else if (len1 >= room) {
        memcpy(dst1, src, room);
        memcpy(dst2, src + room, len1 - room);
        memcpy(dst2 + len1 - room, buf, len2);
    } else {
        split = room - len1;
        if (len2 >= split) {
            memcpy(dst1, src, len1);
            memcpy(dst1 + len1, buf, split);
            memcpy(dst2, buf + room - len1, len2 - split);
        } else {
            memcpy(dst1, src, len1);
            memcpy(dst1 + len1, buf, len2);
        }
    }

    left = total;
    if (audio_dec.state == 0) {
        hdr_take = 0x28 - audio_dec.hdr_count;
        hdr_take = (hdr_take < (u32)total) ? hdr_take : total;
        audio_dec.hdr_count += hdr_take;
        if ((u32)audio_dec.hdr_count >= 40U) {
            audio_dec.state = 1;
        }

        left -= hdr_take;
    }

    audio_dec.put = (audio_dec.put + left) % audio_dec.size;
    audio_dec.count += left;
    audio_dec.total_bytes += left;

    return total > 0;
}

static s32 MovieCb_VideoStream(s32 mp, sceMpegCbDataStr *str, u8 *buf) {
    uptr dst2;
    s32 split;
    u8 *ring;
    u32 len1;
    s32 len2;
    uptr dst1;
    s32 total;
    u8 *src;
    s32 room;
    u32 len;
    sptr area1;
    sptr area2;
    s32 room1;
    s32 room2;
    MovieTimeStamp ts;

    src = str->data;
    len = str->len;
    ring = buf;
    len1 = ring + *(s32 *)(ring + 0x50008) - src;
    len1 = len < len1 ? len : len1;
    len2 = len - len1;
    MovieVideo_GetSpace(&video_dec.vibuf, &area1, &room1, &area2, &room2);
    room = room1;
    total = len1 + len2;
    dst1 = ((uptr)area1 & 0x0FFFFFFF) | 0x20000000;
    dst2 = ((uptr)area2 & 0x0FFFFFFF) | 0x20000000;
    if (room + room2 < total) {
        total = 0;
    } else if ((s32)len1 >= room) {
        memcpy((void *)dst1, src, room);
        memcpy((void *)dst2, (void *)((u8 *)src + room), len1 - room);
        memcpy((void *)(dst2 + len1 - room), ring, len2);
    } else {
        split = room - len1;
        if (len2 >= split) {
            memcpy((void *)dst1, src, len1);
            memcpy((void *)(dst1 + len1), ring, split);
            memcpy((void *)dst2, (void *)((u8 *)ring + room - len1), len2 - split);
        } else {
            memcpy((void *)dst1, src, len1);
            memcpy((void *)(dst1 + len1), ring, len2);
        }
    }

    if (total > 0) {
        {
            s64 pts = str->pts;
            s64 dts = str->dts;

            ts.pts = pts;
            ts.dts = dts;
        }
        ts.pos = area1 - video_dec.vibuf.data;
        ts.len = total;
        WaitSema(video_dec.vibuf.sema);
        if (video_dec.vibuf.count_ts < video_dec.vibuf.n_ts) {
            MovieVideo_ModifyTs(&video_dec.vibuf, (void *)&ts);
            video_dec.vibuf.ts[video_dec.vibuf.wt_ts].pts = ts.pts;
            video_dec.vibuf.ts[video_dec.vibuf.wt_ts].dts = ts.dts;
            video_dec.vibuf.ts[video_dec.vibuf.wt_ts].pos = ts.pos;
            video_dec.vibuf.ts[video_dec.vibuf.wt_ts].len = ts.len;
            video_dec.vibuf.count_ts++;
            video_dec.vibuf.wt_ts = (video_dec.vibuf.wt_ts + 1) % video_dec.vibuf.n_ts;
        }

        SignalSema(video_dec.vibuf.sema);
    }

    WaitSema(video_dec.vibuf.sema);
    video_dec.vibuf.read_bytes += total;
    video_dec.vibuf.total_bytes += total;
    SignalSema(video_dec.vibuf.sema);

    return total > 0;
}

static void Movie_IdleThread(void) {
loop_1:
    RotateThreadReadyQueue(1);
    goto loop_1;
}

static void Movie_Shutdown(void) {
    s32 ch;

    TerminateThread((movie_stream.decode_thread));
    DeleteThread((movie_stream.decode_thread));
    TerminateThread((movie_stream.idle_thread));
    DeleteThread((movie_stream.idle_thread));
    DisableDmac(2);
    RemoveDmacHandler(2, (video_dec.hid_endimage));
    DisableIntc(2);
    RemoveIntcHandler(2, (video_dec.hid_vblank));
    DIntr();
    *D_ENABLEW = *D_ENABLER | 0x10000;
    *D4_CHCR = 5;
    *D_ENABLEW = *D_ENABLER & ~0x10000;
    EIntr();
    *D4_QWC = 0;
    *D4_MADR = 0;
    *D4_TADR = 0;
    DeleteSema((video_dec.vibuf.sema));
    sceMpegDelete((sceMpeg *)&video_dec);
    if (sceSifFreeSysMemory((audio_dec.iop_buf)) < 0) {
        printf(movie_free_error_fmt, movie_source_name, 0x407);
    }

    if (sceSifFreeSysMemory((audio_dec.iop_zero)) < 0) {
        printf(movie_free_error_fmt, movie_source_name, 0x409);
    }

    ch = 0;
    do {
        sceSdRemote(1, 0x8010, ch | 0x980, 0);
        sceSdRemote(1, 0x8010, ch | 0xA80, 0);
        ch += 1;
    } while (ch < 2);

    if (movie_stream.file.is_on_cd != 0) {
        do {
        } while ((!sceCdStStop()) != 0);

        if (sceSifFreeSysMemory((movie_stream.file.iop_buf)) < 0) {
            printf(movie_free_error_fmt, movie_source_name, 0xF6F);
        }
    } else {
        sceClose((movie_stream.file.fd));
    }
}

static void Movie_Init(const char *path) {
    MovieReadBuf *ring;
    s32 video_data;
    sptr video_tags;
    sptr timestamps;
    s32 i;
    ThreadParam tp;

    *D_CTRL |= 3;
    *D_STAT = 4;
    ring = movie_bufs.read_buf;
    ring->count = 0;
    ring->put = 0;
    ring->size = 0x50000;
    timestamps = movie_bufs.timestamps;
    video_tags = movie_bufs.video_tags;
    video_data = movie_bufs.video_data;
    sceMpegCreate(&video_dec.mpeg, (void *)movie_bufs.mpeg_work, 0x13C768);
    sceMpegAddCallback(&video_dec.mpeg, 0, (sceMpegCallback)MovieCb_Error, 0);
    sceMpegAddCallback(&video_dec.mpeg, 1, (sceMpegCallback)MovieCb_Nodata, 0);
    sceMpegAddCallback(&video_dec.mpeg, 2, (sceMpegCallback)MovieCb_StopDma, 0);
    sceMpegAddCallback(&video_dec.mpeg, 3, (sceMpegCallback)MovieCb_RestartDma, 0);
    sceMpegAddCallback(&video_dec.mpeg, 4, (sceMpegCallback)MovieCb_Background, 0);
    sceMpegAddCallback(&video_dec.mpeg, 5, (sceMpegCallback)MovieCb_TimeStamp, 0);
    video_dec.state = MOVIE_VIDEO_IDLE;
    MovieVideo_Create(
            &video_dec.vibuf, video_data, (void *)video_tags, 0x80, (void *)timestamps, 0x280);
    MovieAudio_Create(&audio_dec, movie_bufs.audio_data, 0xC000, 0x6000);
    sceMpegAddStrCallback(
            &video_dec.mpeg, 0, 0, (sceMpegCallback)MovieCb_VideoStream, movie_bufs.read_buf);
    if (movie_with_audio != 0) {
        sceMpegAddStrCallback(
                &video_dec.mpeg, 2, 0, (sceMpegCallback)MovieCb_AudioStream, movie_bufs.read_buf);
    }

    vo_buf.count = 0;
    vo_buf.write = 0;
    vo_buf.data = (u8 *)((movie_bufs.images & 0x0FFFFFFF) | 0x20000000);
    vo_buf.size = 5;
    vo_buf.tag = movie_bufs.vo_tags;
    vo_buf.tag[0].status = 0;
    vo_buf.tag[1].status = 0;
    vo_buf.tag[2].status = 0;
    vo_buf.tag[3].status = 0;
    vo_buf.tag[4].status = 0;
    for (i = 0; i < vo_buf.size; i++) {
        Movie_SetupDisplayPackets(
                &movie_display, (uptr)vo_buf.tag[i].v0, ((sptr)vo_buf.data + i * 0x118000), 0, i);
        Movie_SetupDisplayPackets(
                &movie_display, (uptr)vo_buf.tag[i].v1, ((sptr)vo_buf.data + i * 0x118000), 1, i);
    }

    tp.entry = Movie_IdleThread;
    tp.stack = (void *)movie_bufs.idle_stack;
    tp.stackSize = 0x800;
    tp.initPriority = 1;
    tp.gpReg = &_gp;
    tp.option = 0;
    movie_stream.idle_thread = CreateThread((struct ThreadParam *)&tp);
    StartThread(movie_stream.idle_thread, NULL);
    tp.entry = Movie_DecodeMain;
    tp.stack = (void *)movie_bufs.decode_stack;
    tp.stackSize = 0x4000;
    tp.initPriority = 1;
    tp.gpReg = &_gp;
    tp.option = 0;
    movie_stream.decode_thread = CreateThread((struct ThreadParam *)&tp);
    StartThread(movie_stream.decode_thread, &video_dec);
    while ((!MovieFile_Open(&movie_stream.file, path)) != 0) {
        printf("Can't Open file %s\n", path);
    }

    video_dec.hid_vblank = AddIntcHandler(2, (s32 (*)(s32))Movie_VblankHandler, 0);
    EnableIntc(2);
    video_dec.hid_endimage = AddDmacHandler(2, (s32 (*)(s32))Movie_EndImageHandler, 0);
    EnableDmac(2);
}

static inline s32 Movie_MinInline(s32 a, s32 b) {
    if (a < b) {
        return a;
    }

    return b;
}

static s32 Movie_ReadLoop(
        MovieVideoDec *vdec, MovieReadBuf *buf, MovieStrFile *file, s32 (*cancel)(void)) {
    u8 *src;
    s32 started;
    s32 demux_left;
    s32 cancelled;
    s32 read_left;
    u32 value;
    u8 *dst;
    s32 n;
    s32 m;
    s32 frames_since;
    s32 count;
    s32 ok;
    s32 unused;

    started = 0;
    cancelled = 0;
    read_left = file->size;
    demux_left = read_left;
    while (demux_left > 4 && vdec->state != MOVIE_VIDEO_STOP) {
        if (cancel != NULL && cancelled == 0 && vdec->mpeg.frameCount > 10 && cancel() != 0) {
            cancelled = 1;
            movie_fade.start_frame = vdec->mpeg.frameCount;
        }

        if (cancelled != 0 && vdec->mpeg.frameCount > 10) {
            frames_since = vdec->mpeg.frameCount - movie_fade.start_frame;
            if (movie_fade.frames == 0 || frames_since >= movie_fade.frames) {
                video_dec.state = MOVIE_VIDEO_DECODING;
            } else {
                movie_fade.alpha = frames_since * 127 / movie_fade.frames;
                if (movie_with_audio != 0) {
                    value = movie_params.volume -
                            (u32)(movie_params.volume * frames_since) / (u32)movie_fade.frames;
                    if (value > 0x3FFF) {
                        value = 0;
                    }

                    SndDrv_SetPan(0, value, value);
                    SndDrv_SetPan(1, value, value);
                }
            }
        }

        count = buf->size - buf->count;
        if (count != 0) {
            src = buf->data + buf->put;
        }

        if (read_left > 0 && count >= 0x10000) {
            n = MovieFile_Read(file, (void *)(src), (s32)(0x10000),
                    file->fp.lsn + (file->size - read_left) / 0x800);
            m = Movie_MinInline(n, buf->size - buf->count);
            read_left -= n;
            buf->put = (buf->put + m) % buf->size;
            buf->count += m;
        }

        RotateThreadReadyQueue(1);
        count = buf->count;
        if (count != 0) {
            dst = buf->data + (buf->size + (buf->put - count)) % buf->size;
        }

        if (count > 0) {
            n = sceMpegDemuxPssRing((sceMpeg *)vdec, dst, count, buf, buf->size);
            m = Movie_MinInline(n, buf->count);
            demux_left -= n;
            buf->count -= m;
        }

        if (started == 0 && vo_buf.count == vo_buf.size) {
            if (movie_with_audio != 0) {
                ok = !(audio_dec.total_sent < audio_dec.iop_buf_size);
            } else {
                ok = 1;
            }

            if (ok) {
                while (sceGsSyncV(0) == 1) {
                }

                movie_count_vblank = 1;
                movie_vblank_misses = 0;
                movie_vblank_count = 0;
                if (movie_with_audio != 0) {
                    sceSdRemote(1, 0x8010, 0x800, 0xC0);
                    sceSdRemote(1, 0x8010, 0x801, 0xC);
                    sceSdRemote(1, 0x80E0, 0, 0x10, audio_dec.iop_buf,
                            audio_dec.iop_buf_size / 1024 * 1024);
                    sceSdRemote(1, 0x8010, 0xF80, 0x7FFF);
                    sceSdRemote(1, 0x8010, 0x1080, 0x7FFF);
                    sceSdRemote(1, 0x8010, 0xF81, 0x7FFF);
                    sceSdRemote(1, 0x8010, 0x1081, 0x7FFF);
                    sceSdRemote(1, 0x8010, 0xD81, 0x7FFF);
                    sceSdRemote(1, 0x8010, 0xE81, 0x7FFF);
                    sceSdRemote(1, 0x8010, 0x980, movie_params.volume);
                    sceSdRemote(1, 0x8010, 0xA80, movie_params.volume);
                    sceSdRemote(1, 0x8010, 0x981, movie_params.volume);
                    sceSdRemote(1, 0x8010, 0xA81, movie_params.volume);
                    audio_dec.state = 2;
                }

                started = 1;
            }
        }
    }

    while (isZero(MovieVideo_Flush((void *)vdec))) {
        RotateThreadReadyQueue(1);
    }

    goto check;
    do {
        RotateThreadReadyQueue(1);
check:
        value = 0;
        WaitSema(vdec->vibuf.sema);
        read_left = vdec->vibuf.read_bytes + (vdec->vibuf.dma_n << 11);
        SignalSema(vdec->vibuf.sema);
        if (read_left == 0 && sceMpegIsRefBuffEmpty((sceMpeg *)vdec) != 0) {
            value = 1;
        }
    } while (value == 0 && vdec->state != MOVIE_VIDEO_STOP);

    movie_count_vblank = 0;
    movie_vblank_misses = 0;
    if (movie_with_audio != 0) {
        MovieAudio_Reset(&audio_dec);
    }

    return 1;
}

static s32 Movie_PlayFile(const char *path, s32 (*cancel)(void)) {
    s32 result;

    Movie_Init(path);
    result = Movie_ReadLoop(&video_dec, movie_bufs.read_buf, &movie_stream.file, cancel);
    Movie_Shutdown();

    return result;
}

static inline sptr Movie_ArenaAllocInline(u32 size) {
    u8 *ptr = (u8 *)(((uptr)movie_arena.cur + 0x3F) & ~0x3F);

    if (movie_arena.end < ptr + size) {
        ptr = 0;
    } else {
        movie_arena.cur = ptr + size;
    }

    return (sptr)ptr;
}

s32 Movie_Start(const char *path, u8 *buf, s32 size, s32 (*cancel)(void), s32 volume, s16 omode,
        s16 dx, s16 dy) {
    movie_arena.base = buf;
    movie_arena.cur = buf;
    movie_arena.end = buf + size - 1;
    if ((movie_bufs.idle_stack = Movie_ArenaAllocInline(0x800)) == 0) {
        return -1;
    }

    if ((movie_bufs.decode_stack = Movie_ArenaAllocInline(0x4000)) == 0) {
        return -1;
    }

    if ((movie_bufs.mpeg_work = Movie_ArenaAllocInline(0x13C768)) == 0) {
        return -1;
    }

    if ((movie_bufs.audio_data = Movie_ArenaAllocInline(0xC000)) == 0) {
        return -1;
    }

    if ((movie_bufs.video_data = Movie_ArenaAllocInline(0x40000)) == 0) {
        return -1;
    }

    if ((movie_bufs.video_tags = Movie_ArenaAllocInline(0x810)) == 0) {
        return -1;
    }

    if ((movie_bufs.images = Movie_ArenaAllocInline(0x578000)) == 0) {
        return -1;
    }

    if ((movie_bufs.vo_tags = (VoTag *)Movie_ArenaAllocInline(0x10AF40)) == 0) {
        return -1;
    }

    if ((movie_bufs.timestamps = Movie_ArenaAllocInline(0x3C00)) == 0) {
        return -1;
    }

    if ((movie_bufs.unk_24 = Movie_ArenaAllocInline(0x100)) == 0) {
        return -1;
    }

    if ((movie_bufs.read_buf = (MovieReadBuf *)Movie_ArenaAllocInline(0x5000C)) == 0) {
        return -1;
    }

    movie_params.dy = dy;
    movie_params.omode = omode;
    movie_params.dx = dx;
    Movie_InitDisplay(&movie_display, 0, 0, 0x280, 0x1C0, 0x280, 0x1C0);
    Movie_ClearScreen(&movie_display, 0);
    if ((u32)volume > 0x3FFF) {
        volume = 0x3FFF;
    }

    movie_params.volume = volume;
    Movie_PlayFile(path, cancel);
    Movie_ClearScreen(&movie_display, 0);
    movie_fade.r = 0;
    movie_fade.g = 0;
    movie_fade.b = 0;
    movie_fade.alpha = 0;
    movie_fade.frames = 0;
    movie_fade.start_frame = 0;
    memset(movie_fade.colour_regs, 0, sizeof(movie_fade.colour_regs));

    return 0;
}

void Movie_SetParams(s8 r, s8 g, s8 b, s32 frames) {
    movie_fade.frames = frames;
    movie_fade.r = r;
    movie_fade.g = g;
    movie_fade.b = b;
    movie_fade.alpha = 0;
    movie_fade.start_frame = 0;
    memset(movie_fade.colour_regs, 0, sizeof(movie_fade.colour_regs));
}
