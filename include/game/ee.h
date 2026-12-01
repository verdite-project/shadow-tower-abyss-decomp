/* Declarations src/game/ee/ owns (or that only it uses so far). */
#ifndef GAME_EE_H
#define GAME_EE_H

#include "common.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
    s32 x10;
    s32 x14;
    s32 x18;
    s32 x1C;
} V;

typedef struct {
    u32 start;
    char p[0x1C];
    u32 end;
} EaseSpan;

/* The memory-card driver state. Mc_Start* fill the request fields and set cmd,
 * Mc_Step* advance step. */
typedef struct {
    s32 type[2][4]; /* 0x00 [port][slot] */
    s32 free[2][4]; /* 0x20 */
    s32 format[2][4]; /* 0x40 */
    s32 res[2][4]; /* 0x60 */
    s32 port; /* 0x80 */
    s32 slot; /* 0x84 */
    s32 cmd; /* 0x88 */
    s32 step; /* 0x8C */
    s32 status; /* 0x90 */
    s32 result; /* 0x94 */
    s32 err; /* 0x98 */
    s32 retry; /* 0x9C */
    s32 name; /* 0xA0 path or file name */
    s32 xA4;
    u32 size; /* 0xA8 */
    s32 xAC;
    s32 xB0;
    u8 *buf; /* 0xB4 */
    s32 xB8;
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
    s32 ranges;
    s32 glyphs;
} GsFont;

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
/* *gs_text_00201E5C, the text renderer's packet state (src/game/ee/gs_text_*.c,
 * 0x138 bytes from GsText_Init). Units that reach the font or packet through
 * their own pointee types keep their own view. */
/* *gs_text_00201E5C, the text renderer's packet state (src/game/ee/gs_text_*.c). */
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
            u64 b50 : 1;
            u64 half_y : 1;
            u64 : 12;
        } f;
    } u;
    s32 packet_base;
    union {
        s32 *w;
        Qword *q;
    } cursor;
    u32 packet_bytes;
    u32 capacity;
    u32 queue_base;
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
extern GsTextState *gs_text_00201E5C;
/* The attributes the text escapes set (GsText_ParseEscape; the escape character is '#'):
 * #C colour, #c default colour, #B/#b bold, #I/#i italic, #R/#r ruby (small text above the
 * line that does not advance the pen). */
typedef struct {
    u32 color; /* 0xAARRGGBB */
    s32 bold;
    s32 italic;
    s32 ruby;
} GsTextAttr;
/* *gs_text_style_00201E60, the text renderer's pen and style (0x90 bytes from GsText_Init). */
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
extern GsTextStyle *gs_text_style_00201E60;
void *GsText_Alloc(s32 size, s32 align);
void GsText_Init(s32 arg0, u8 auto_flush, u16 wide_len);
void GsText_ResetState(void);
void GsText_SetFont(GsFont *font);
void GsText_SetQword(s32, s64, s64);
void GsText_SetVram(s32 arg0, u32 arg1);
s32 GsText_GetVramOffset(s32);
s32 GsText_PackColor(s32, s32);
void GsText_SetFlag(s32);
void GsText_SetRange(s32 arg0, s32 arg1);
s32 GsText_GetCount(void);
int GsText_GlyphSize(u16 x);
s32 GsText_Begin(void);
s32 GsText_End(void);
void GsText_FlushPacket(void);
void GsText_Kick(void);
void GsText_WaitDma(void);
s32 GsText_DrawString(f32 *pos, u16 *text);
void GsText_Printf(const char *fmt, ...);
void GsText_PrintfAt(f32 *pos, const char *fmt, ...);
void GsText_Print(u8 *sjis);
void GsText_PrintAt(f32 *pos, u8 *sjis);
s32 GsText_Measure(u16 *text, f32 *width, f32 *height, s32 single_line);
GsGlyph *GsText_FindGlyph(u16 code);
s32 GsText_EmitGlyph(GsGlyph *glyph);
s32 GsText_EmitQuad(GsTextPacket *packet);
void GsText_EmitTag(GsTextVertex *v);
void GsText_SetVertex(GsTextPacket *packet, s32 index, f32 x, f32 y, f32 u, f32 v);
u16 *GsText_ParseEscape(u16 *p, GsTextAttr *attr);
u16 *GsText_ParseHex(u16 *p, u32 *out);
GsTextAttr GsText_GetAttr(void);
void GsText_SetAttr(GsTextAttr *attr);
void GsText_SetColor(u32 color);
void GsText_SetBold(s32 on);
void GsText_SetItalic(s32 on);
void GsText_SetRuby(s32 on);
void GsText_SetEscapeChar(s16 c);
void GsText_SetAlign(s32 align);
void GsText_SetLineSpacing(f32 spacing);
void GsText_SetItalicSlant(f32 slant);
void GsText_SetPos(f32 *pos);
void GsText_GetPos(f32 *pos);
void GsText_SetScale(Vec2 *scale);
void GsText_SetScaleUniform(f32 height);
void GsText_SetRubyScale(Vec2 *scale);
void GsText_SetClip(f32 left, f32 right, f32 top, f32 bottom);
typedef struct {
    u16 rectKeyCount, colorKeyCount;
    u8 type;
    u8 pad05[3];
    s32 rectOffset;
    u8 *relativeColorKeys; /* Stored relative to the start of this entry. */
    union {
        s32 textOffset;
        s32 imageOffset;
    };
    u8 pad14[0xC];
    struct {
        u16 x, y, width, height;
    } imageUv; /* Image entries, in thousandths. */
    u8 pad28[0x18];
} CreditsEntry;
typedef struct {
    f32 x, y;
} CreditsPoint;
typedef struct CreditsNode {
    struct CreditsNode *next;
    CreditsEntry *entry;
    void (*update)(struct CreditsNode *);
    void (*draw)(struct CreditsNode *);
    u8 *rectKeys, *colorKeys;
    union {
        u16 *text;
        u8 *imageResource;
    };
    s32 skipDraw;
    /* Image nodes use this area for four corners. Text nodes have their own layout. */
    struct {
        CreditsPoint position[4]; /* 0x20 */
        u8 color[4][4]; /* 0x40 */
        CreditsPoint uv[4]; /* 0x50 */
    } image;
    u8 pad70[0x10];
} CreditsNode;
typedef struct {
    s32 x0, y0, x1, y1;
} Rect;
void Gs_DrawSpriteDirect(Rect *, u32 *, CreditsNode *);
s32 Credits_Alloc(s32 arg0, s32 arg1);
void Credits_BindCallbacks(CreditsNode *);
void Credits_ParseHeader(CreditsNode *);
/* Below: generated by tools/headers.py from the units' own declarations. */

extern s32 AlignUpB(s32, s32);
s32 AlignUp(s32 arg0, u32 arg1);
void CreditsCb_DrawImage(CreditsNode *);
void CreditsCb_DrawRect(CreditsNode *);
void CreditsCb_DrawSprites(CreditsNode *);
void CreditsCb_DrawText(CreditsNode *);
s32 Credits_Run(void);
void Credits_SetSpeed(u32);
void Credits_Setup(void);
s32 Credits_Step(void);
void Gs_UploadTim(void *, u64 *, u64 *);
s32 HexDigit(u16 c);
s32 Mc_GetCardStatus(s32, s32);
s32 Mc_GetFreeClusters(s32, s32);
s32 Mc_GetInfoStatus(s32 n);
s32 Mc_GetResult(void);
s32 Mc_GetState(void);
s32 Mc_Init();
void Mc_SetErrorStatus(s32);
s32 Mc_StartReadChecked(u32 a, u32 b, s32 c, s32 d, s32 e);
s32 Mc_StepChdir(void);
s32 Mc_StepCheck(void);
s32 Mc_StepCopyFile(void);
s32 Mc_StepFindFile(void);
s32 Mc_StepFormat(void);
s32 Mc_StepGetDir(void);
s32 Mc_StepGetInfo(s32 a0, s32 a1, s32 *type, s32 *free, s32 *format, u32 st);
s32 Mc_StepMkdir(void);
s32 Mc_StepReadChecked(void);
s32 Mc_StepRead(void);
s32 Mc_StepWrite(void);
s32 Mc_Update(void);
u8 *Sjis_DecodeChar(u16 *c, u8 *s);
void Vu0_CopyQword(void *, void *);
void Vu0_LoadMatrixVf1(Mtx *);
void Vu0_ProjectToScreen(void *, Vec *);
/* Declared here by their owner, for the units that call them (the definition's spelling). */
CreditsNode *Credits_AllocNode(CreditsEntry *a);
void Credits_EvalRect(s32 a, s32 b, V *v, u8 flags);
s32 Credits_InitText(s32 arg0);
s32 Credits_Load(s32 data_in, s32 size);
f32 Ease_InOut(EaseSpan *r, u32 x);
f32 Ease_In(EaseSpan *r, u32 x);
f32 Ease_Linear(EaseSpan *r, u32 x);
f32 Ease_Out(EaseSpan *r, u32 x);
f32 Ease_Smooth(EaseSpan *r, u32 x);
u32 *GifTag_Build(void *p, s32 nloop, s32 eop, s32 prim, s32 flg, s32 nreg, u64 regs);
u32 *GifTag_SetAd(u64 *p, u16 a, s32 b);
u32 *GifTag_SetReg(void *arg0, s64 arg1, s64 arg2);
s32 Mc_StartChdir(u32 a, u32 b, char *c);
s32 Mc_StartCheck(u32 a, u32 b);
s32 Mc_StartFormat(u32 a, u32 b);
s32 Mc_StartRead(u32 a, u32 b, const void *c, s32 d, s32 e, const void *f);
s32 Mc_StartWriteChecked(s32 a_in, s32 b_in, char *c_in, s32 d, u32 e_in);
s32 Mc_StartWrite(s32 a_in, s32 b_in, char *c_in, void *d_in, u32 e_in);
s32 Sjis_ToWide(u16 *d, s32 n, u8 *s, s32 len);
u32 *Vec4i_Set(void *p_in, u32 a, u32 b, u32 c, u32 d);
#endif
