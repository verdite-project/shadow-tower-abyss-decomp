#ifndef GAME_EE_H
#define GAME_EE_H

#include "common.h"
#include "sdk/libmc.h"

/* McState.cmd: the Mc_Step* Mc_Update runs; Mc_Start* set it. 1 and 2 have no starter and
   Mc_Update fails them. */
typedef enum McCommand {
    MC_CMD_NONE = 0,
    MC_CMD_INVALID_1 = 1,
    MC_CMD_INVALID_2 = 2,
    MC_CMD_GET_INFO = 3,
    MC_CMD_GET_DIR = 4,
    MC_CMD_WRITE_CHECKED = 5,
    MC_CMD_READ_CHECKED = 6,
    MC_CMD_WRITE = 7,
    MC_CMD_COPY_FILE = 8,
    MC_CMD_FORMAT = 9,
    MC_CMD_CHDIR = 10,
    MC_CMD_MKDIR = 11,
    MC_CMD_READ = 12,
    MC_CMD_FIND_FILE = 13
} McCommand;

/* McState.type, sceMcGetInfo's card type. */
typedef enum McCardType {
    MC_CARD_PS2 = 2,
    MC_CARD_POCKETSTATION = 3
} McCardType;

/* McState.err values Mc_StepFindFile stores instead of an operation error. */
#define MC_FILE_NOT_FOUND 0x2D
#define MC_FILE_FOUND 0x2E

/* The memory-card driver state. Mc_Start* fill the request fields and set cmd,
 * Mc_Step* advance step. */
typedef union {
    u32 w;
    u8 b[4];
} ColorWord;

typedef struct {
    s32 type[2][4]; /* [port][slot] */
    s32 free[2][4];
    s32 format[2][4];
    s32 res[2][4];
    s32 port;
    s32 slot;
    s32 cmd; /* McCommand */
    s32 step;
    s32 status;
    s32 result;
    s32 err;
    s32 retry;
    char *name; /* path or file name */
    char *path2; /* sceMcChdir's current-directory buffer, the host file a copy reads */
    u32 size; /* the byte count, or sceMcGetDir's mode */
    s32 count; /* sceMcGetDir's maxent, the copy's byte count (0: the whole file) */
    sceMcTblGetDir *dir_table;
    u8 *buf; /* where a read goes */
    u8 *data; /* what a write sends */
} McState;

/* Codes lo..hi map to glyphs base + (code - lo). */
typedef struct {
    u16 lo, hi, base;
} GsFontRange;

typedef struct {
    f32 u0, v0, u1, v1;
    s16 bearing, width, advance, tag;
} GsGlyph;

/* A font file: header, code ranges, glyph table (offsets from the header). */
typedef struct {
    s32 format; /* 0x200: glyphs name a texture (GsText_EmitGlyph) */
    u8 pad04[4];
    u16 height;
    u8 pad0A[6];
    u16 range_count;
    u32 ranges; /* an offset in the file; Font_Load makes the UI font's a pointer on the PS2 */
    u32 glyphs;
} GsFont;

/* GsTextStyle.align: 1 right, 2 centre, 4 centre vertically; 3 is the horizontal pair. */
typedef enum GsTextAlign {
    GS_TEXT_ALIGN_LEFT = 0,
    GS_TEXT_ALIGN_RIGHT = 1,
    GS_TEXT_ALIGN_CENTER = 2,
    GS_TEXT_ALIGN_HORIZONTAL = 3,
    GS_TEXT_ALIGN_MIDDLE = 4
} GsTextAlign;

/* GsTextState.u.flags bits the renderer tests by mask (the bitfields beside them name the rest). */
#define GS_TEXT_FLAG_AUTO_FLUSH (1ULL << 48)
#define GS_TEXT_FLAG_CONTEXT2 (1ULL << 50)
#define GS_TEXT_FLAG_HALF_Y (1ULL << 51)

/* The GS TEX0_1 / TEX1_1 values for one glyph texture (GsText_EmitQuad, GsText_SetQword). */
typedef struct {
    u64 tex0;
    u64 tex1;
} GsTexRegs;

/* GsText_EmitGlyph constructs one packet per glyph. Each vertex occupies two
 * 16-byte vectors: the position, then the texture coordinates and the packed
 * color. GsText_SetVertex needs the two float arrays: ee-gcc keeps a constant
 * array index in the variable part of the address, so each store gets its own
 * address sum, which combine and reload then leave apart. */
/* 8-aligned: retail copies it with doubleword moves (ld/sd). */
typedef struct {
    f32 pos[4];
    union {
        f32 f[2];
        u32 w[2]; /* GsText_EmitTag copies them into the packet as words */
    } uv;
    ColorWord color; /* 0xAARRGGBB, GsTextStyle.attr.color */
    u8 pad1C[4];
} __attribute__((aligned(8))) GsTextVertex;

typedef struct {
    GsTextVertex vertices[4];
    s32 tag;
    s32 clip;
    s32 pad88[2];
} GsTextPacket;

/* *gs_text, the text renderer's packet state (0x138 bytes from GsText_Init). */
typedef struct {
    union {
        u64 flags;
        struct {
            s32 depth; /* GsText_Begin / GsText_End nesting */
            u16 count; /* glyphs in the packet */
            u16 bits;
        } h;
        struct {
            u64 : 48;
            u64 auto_flush : 1;
            u64 b49 : 1;
            u64 context2 : 1; /* draw with GS context 2 (XYOFFSET_2, TEST_2, ALPHA_2, PRIM.CTXT) */
            u64 half_y : 1;
            u64 : 12;
        } f;
    } u;
    sptr packet_base;
    union {
        s32 *w;
        Qword *q;
    } cursor;
    u32 packet_bytes;
    u32 capacity;
    uptr queue_base;
    GsTextPacket *queue_cursor;
    u32 queue_bytes;
    s32 queued;
    GsFont *font;
    u16 tag;
    u8 pad2E[2];
    GsTexRegs tex[16];
    u16 wide_len;
    u16 *wide_buf;
} GsTextState;

/* The attributes the text escapes set (GsText_ParseEscape; the escape character is '#'):
 * #C colour, #c default colour, #B/#b bold, #I/#i italic, #R/#r ruby (small text above the
 * line that does not advance the pen). */
typedef struct {
    u32 color; /* 0xAARRGGBB */
    s32 bold;
    s32 italic;
    s32 ruby;
} GsTextAttr;

/* *gs_text_style, the text renderer's pen and style (0x90 bytes from GsText_Init). */
typedef struct {
    f32 line_x; /* where a new line starts */
    u8 pad04[0xC];
    Vec pos;
    Vec ruby_pos; /* above the last glyph drawn outside ruby */
    f32 scale_x;
    f32 scale_y;
    u8 pad38[8];
    f32 ruby_scale_x; /* relative to scale */
    f32 ruby_scale_y;
    u32 default_color; /* what %c restores */
    GsTextAttr attr;
    s32 align; /* 1 right, 2 centre, 4 centre vertically */
    f32 italic_slant;
    f32 line_spacing;
    u8 pad68[8];
    f32 clip_left;
    f32 clip_top;
    f32 clip_right;
    f32 clip_bottom;
    u16 escape_char;
    u8 pad82[0xE];
} GsTextStyle;

/* The credits file: this header, entry_count entries from 0x20, then the keys, texts, fonts
 * and font textures the entries and the resource table point to. */
typedef struct CreditsFile {
    u8 pad_0[4];
    u32 length; /* the time the credits end at */
    u16 entry_count; /* Credits_GetWorkSize: one CreditsNode each */
    u8 unk_A;
    u8 unk_B; /* Credits_Load: 0-3 picks CreditsState.step */
    u32 res_offset; /* a table of three font texture offsets, a word, three font offsets */
    u8 pad_10[0x10];
} CreditsFile;

/* One animation key of an entry. From `time` the entry moves towards the next key's value,
 * eased by credits_ease_funcs[ease]. The rectangle keys and the colour keys hold their value
 * in different places. */
typedef struct {
    u32 time;
    u32 unk_4;
    u8 hidden; /* 1: the entry is not drawn until the next key */
    u8 ease;
    u8 pad_A[6];
    union {
        Vec rect; /* x, y, width, height */
        struct {
            u8 pad_10[0xC];
            Color color;
        } c;
    } value;
} CreditsKey;

/* CreditsEntry.align's two nibbles: where the entry's rectangle is anchored. */
typedef enum CreditsAlign {
    CREDITS_ALIGN_CENTER = 0,
    CREDITS_ALIGN_LEFT = 1,
    CREDITS_ALIGN_RIGHT = 2
} CreditsAlign;

typedef enum CreditsVAlign {
    CREDITS_VALIGN_CENTER = 0,
    CREDITS_VALIGN_TOP = 1,
    CREDITS_VALIGN_BOTTOM = 2
} CreditsVAlign;

/* CreditsFile.unk_B: the frame time Credits_Load picks (16.67, 20, 33.33 or 40 ms). */
typedef enum CreditsFrameRate {
    CREDITS_60FPS = 0,
    CREDITS_50FPS = 1,
    CREDITS_30FPS = 2,
    CREDITS_25FPS = 3
} CreditsFrameRate;

/* CreditsEntry.type: 0 and 1 are both texts (the same node), 2 is an image. */
typedef enum CreditsEntryType {
    CREDITS_ENTRY_TEXT = 0,
    CREDITS_ENTRY_TEXT_B = 1,
    CREDITS_ENTRY_IMAGE = 2
} CreditsEntryType;

/* One entry of the credits file: a text (type 0 or 1) or an image (type 2). */
typedef struct {
    u16 key_count[2]; /* the rectangle keys, the colour keys */
    u8 type;
    u8 align; /* low nibble: 0 centre, 1 left, 2 right; high nibble: 0 centre vertically */
    u8 pad_6[2];
    u8 *keys[2]; /* the rectangle and the colour keys, relative to the entry */
    s32 data_offset; /* the text or the image, from the entry */
    u32 start; /* the time the entry appears at */
    u8 pad_18[8];
    union {
        struct {
            u16 x, y, width, height; /* thousandths */
        } image_uv;
        struct {
            u32 font;
            u8 pad_24[4];
            f32 line_spacing;
            s8 key_pos; /* nonzero: the position comes from the keys, else it follows the pen */
        } text;
    } u;
    u8 pad_30[0x10];
} CreditsEntry;

typedef struct {
    f32 x, y;
} CreditsPoint;

/* A CreditsPoint copied as 8 bytes: the text nodes' position copies are unaligned (ldl/sdl). */
typedef struct {
    u8 b[8];
} CreditsPointBytes;

/* A text position: copied as doublewords (ld/sd). */
typedef struct {
    f32 x, y;
    s32 end[0];
} __attribute__((aligned(8))) CreditsPen;

/* One corner Credits_EvalAnim writes (four per entry). */
typedef struct {
    CreditsPoint pos;
    f32 z, w;
    u32 color; /* 0xAARRGGBB */
    u8 pad_14[8];
} CreditsVertex;

typedef struct CreditsNode {
    struct CreditsNode *next;
    CreditsEntry *entry;
    void (*update)(struct CreditsNode *);
    void (*draw)(struct CreditsNode *);
    u8 *rect_keys;
    u8 *color_keys;
    union {
        u16 *text;
        u8 *tim;
    } data;
    s32 hidden;
    union {
        struct {
            CreditsPoint position[4];
            u8 color[4][4];
            CreditsPoint uv[4];
        } image;
        struct {
            union {
                CreditsPoint pt;
                CreditsPointBytes bytes;
            } pos;
            u8 pad_28[8];
            u8 color[4];
            u8 flags; /* 1: trail filled */
            u8 pad_35[0xB];
            CreditsPointBytes trail[8]; /* the positions of the last frames, newest first */
        } text;
    } u;
} CreditsNode;

/* credits_state, the credits player. */
typedef struct {
    f32 time;
    f32 step; /* added to time by each Credits_Step */
    CreditsFile *file;
    CreditsEntry *entries;
    s32 unk_10;
    sptr heap; /* Credits_Alloc's cursor in the work area */
    CreditsNode *nodes;
    GsFont *fonts[3];
    void *tims[3]; /* the font textures */
    u8 pad_34[4];
    u64 tex0[3];
    u64 tex1[3];
    u8 pad_68[8];
    CreditsPen pen; /* where the last text ended */
    u32 speed; /* Credits_SetSpeed (0-8): the trail drawn behind the texts */
    u8 pad_7C[4];
} CreditsState;

typedef f32 (*CreditsEaseFunc)(CreditsKey *key, u32 time);

typedef struct {
    s32 x0, y0, x1, y1;
} Rect;

extern CreditsEaseFunc credits_ease_funcs[6];
extern u16 credits_empty_text[];
extern CreditsState credits_state;
extern volatile f32 credits_step_30fps;
extern volatile f32 credits_step_60fps;
extern f32 credits_trail_spacing;
extern GsTextState *gs_text;
extern sptr gs_text_heap;
extern const f32 gs_text_ruby_scale_default;
extern GsTextStyle *gs_text_style;
extern const f32 gs_text_subpixel_bias;
extern const u16 sjis_table_81[31][189];
extern u16 sjis_table_e0[11][189];

sptr AlignUp(sptr value, u32 align);
extern sptr AlignUpB(sptr value, s32 align);
void CreditsCb_DrawImage(CreditsNode *);
void CreditsCb_DrawText(CreditsNode *node);
void CreditsCb_UpdateImage(CreditsNode *node);
void CreditsCb_UpdateText(CreditsNode *node);
void *Credits_Alloc(s32 size, s32 align);
CreditsNode *Credits_AllocNode(CreditsEntry *a);
s32 Credits_EvalAnim(u32 time, CreditsEntry *entry, CreditsVertex *v);
void Credits_EvalColor(u32 time, CreditsKey *key, CreditsVertex *verts);
void Credits_EvalRect(u32 time, CreditsKey *key, CreditsVertex *verts, u8 align);
s32 Credits_GetWorkSize(CreditsFile *file);
void Credits_InitImageNode(CreditsNode *);
void Credits_InitTextNode(CreditsNode *);
Color Credits_InterpColor(u32 time, CreditsKey *key);
Float4 Credits_InterpRect(u32 time, CreditsKey *key);
s32 Credits_Load(CreditsFile *file, sptr work);
void Credits_Nop(void);
s32 Credits_Run(void);
void Credits_SetSpeed(u32 speed);
void Credits_Setup(void);
s32 Credits_Step(void);
u32 *DmaTag_Set(u64 *p, u16 qwc, s32 id);
f32 Ease_InCubic(CreditsKey *key, u32 time);
f32 Ease_InQuad(CreditsKey *key, u32 time);
f32 Ease_Linear(CreditsKey *key, u32 time);
f32 Ease_OutCubic(CreditsKey *key, u32 time);
f32 Ease_OutQuad(CreditsKey *key, u32 time);
u32 *GifTag_Build(void *p, s32 nloop, s32 eop, s32 prim, s32 flg, s32 nreg, u64 regs);
u64 *GifTag_SetReg(u64 *p, u64 addr, u64 data);
void *GsText_Alloc(s32 size, s32 align);
s32 GsText_Begin(void);
s32 GsText_DrawString(f32 *pos, u16 *text);
s32 GsText_EmitGlyph(GsGlyph *glyph);
s32 GsText_EmitQuad(GsTextPacket *packet);
void GsText_EmitTag(GsTextVertex *vert);
s32 GsText_End(void);
GsGlyph *GsText_FindGlyph(u16 code);
void GsText_FlushPacket(void);
GsTextAttr GsText_GetAttr(void);
s32 GsText_GetCount(void);
s32 GsText_GetPacketSize(s32 mode, s32 glyphs);
void GsText_GetPos(f32 *pos);
s32 GsText_GetWorkSize(s32 wide_len);
s32 GsText_GlyphSize(u16 glyph);
void GsText_Init(sptr heap, u8 auto_flush, u16 wide_len);
void GsText_Kick(void);
s32 GsText_Measure(u16 *text, f32 *width, f32 *height, s32 single_line);
u16 *GsText_ParseEscape(u16 *p, GsTextAttr *attr);
u16 *GsText_ParseHex(u16 *p, u32 *out);
void GsText_Print(u8 *sjis);
void GsText_PrintAt(f32 *pos, u8 *sjis);
void GsText_Printf(const char *fmt, ...);
void GsText_PrintfAt(f32 *pos, const char *fmt, ...);
void GsText_ResetState(void);
void GsText_SetAlign(s32 align);
void GsText_SetAttr(GsTextAttr *attr);
void GsText_SetBold(s32 on);
void GsText_SetClip(f32 left, f32 right, f32 top, f32 bottom);
void GsText_SetColor(u32 color);
void GsText_SetEscapeChar(s16 c);
void GsText_SetFlag(s32 on);
void GsText_SetFont(GsFont *font);
void GsText_SetItalic(s32 on);
void GsText_SetItalicSlant(f32 slant);
void GsText_SetLineSpacing(f32 spacing);
void GsText_SetPacketBuf(sptr buf, u32 bytes);
void GsText_SetPos(f32 *pos);
void GsText_SetQueue(s32 base, s32 bytes);
void GsText_SetQword(s32 idx, s64 tex0, s64 tex1);
void GsText_SetRuby(s32 on);
void GsText_SetRubyScale(Vec2 *scale);
void GsText_SetScale(Vec2 *scale);
void GsText_SetScaleUniform(f32 size);
void GsText_SetVertex(GsTextPacket *packet, s32 index, f32 x, f32 y, f32 u, f32 v);
void GsText_WaitDma(void);
void Gs_DrawSpriteDirect(Rect *rect, u32 *uv, CreditsNode *node);
void Gs_UploadTim(void *image_data, u64 *tex0, u64 *tex1);
s32 HexDigit(u16 c);
s32 Mc_GetCardStatus(s32 port, s32 slot);
s32 Mc_GetError(void);
s32 Mc_GetFreeClusters(s32 port, s32 slot);
s32 Mc_GetInfoStatus(s32 result);
s32 Mc_GetResult(void);
s32 Mc_Init(void);
s32 Mc_PollGetInfo(s32 port, s32 slot, s32 *type, s32 *free, s32 *format, u32 step);
void Mc_SetErrorStatus(s32 result);
s32 Mc_StartFormat(u32 port, u32 slot);
s32 Mc_StartGetDir(
        u32 port, u32 slot, char *name, s32 mode, s32 max_entries, sceMcTblGetDir *table);
s32 Mc_StartGetInfo(u32 port, u32 slot);
s32 Mc_StartMkdir(u32 port, u32 slot, char *name);
s32 Mc_StartReadChecked(u32 port, u32 slot, char *name, void *buf, s32 size);
s32 Mc_StartWrite(s32 port_in, s32 slot_in, char *name, void *data, u32 size);
s32 Mc_StartWriteChecked(s32 port_in, s32 slot_in, char *name, void *data, u32 size);
s32 Mc_StepChdir(void);
s32 Mc_StepCopyFile(void);
s32 Mc_StepFindFile(void);
s32 Mc_StepFormat(void);
s32 Mc_StepGetDir(void);
s32 Mc_StepGetInfo(void);
s32 Mc_StepMkdir(void);
s32 Mc_StepRead(void);
s32 Mc_StepReadChecked(void);
s32 Mc_StepWrite(void);
s32 Mc_StepWriteChecked(void);
s32 Mc_Update(void);
u8 *Sjis_DecodeChar(u16 *c, u8 *s);
s32 Sjis_ToWide(u16 *dst, s32 dst_len, const u8 *src, s32 src_len);
u32 *Vec4i_Set(u32 *p, u32 x, u32 y, u32 z, u32 w);
void Vu0_CopyQword(void *, void *);
void Vu0_LoadMatrixVf1(Mtx *);
void Vu0_ProjectToScreen(void *, Vec *);
#endif
