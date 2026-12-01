#ifndef SCE_LIBMPEG_LIBMPEG_INTERNAL_H
#define SCE_LIBMPEG_LIBMPEG_INTERNAL_H

#include <libipu.h>
#include <libmpeg.h>

/* one entry of the callback table, by callback type */
typedef struct {
    sceMpegCallback func;
    void *data;
} MpegCb;

/* the arena the frame buffers and the stream-callback table are allocated
 * out of: the work area after the decoder record.  Allocations past the
 * dynamic mark are released by _alalcFree on each new sequence size. */
typedef struct {
    unsigned int base;
    unsigned int size;
    unsigned int cur; /* the next free byte */
    unsigned int dynamic; /* where the per-sequence allocations start */
} MpegHeap;

/* one reference's copy descriptor, the argument a lumaCopy or chromaCopy
 * routine takes: where the prediction goes, the horizontal fraction, the rows
 * read from the first and the second source block, the source row step and
 * the two source blocks (the second is the next block down) */
typedef struct {
    void *dst;
    int xoff;
    int rows0;
    int rows1;
    int stride;
    void *src0;
    void *src1;
} MCRefDesc;

typedef struct {
    int refBuf; /* scratchpad area the references land in */
    int ipuBuf; /* scratchpad area the IPU writes into */
    void *srcAddr[2][4];
    void (*lumaFn[4])();
    void (*chromaFn[4])();
    MCRefDesc luma[4];
    MCRefDesc chroma[4];
    void *dst;
    int count;
    int intra;
    int coded;
    int busy; /* the reference DMA is under way */
    int skip; /* no residual: the prediction is the block */
} MCRecord;

typedef struct {
    MCRecord rec[2];
    int cur;
    int aux;
} MCState;

typedef struct MpegSys {
    int isEnd; /* the stream's end was reached */
    int refCount; /* pictures decoded since the last flush */
    int outState; /* 0 none yet, 1 decoding, 2 output started */
    MpegCb cb[7]; /* by callback type */
    struct StrCb *strCb; /* sceMpegAddStrCallback's table, 64 entries */
    int nStrCb;
    sceIpuDmaEnv dmaEnv; /* what sceIpuStopDMA saves */
    int usePtsGap; /* sceMpegSetDefaultPtsGap */
    int pad74;
    long long ptsGap;
    int lastPts; /* the stamp of the picture last output */
    int pad84;
    long long lastShow; /* and its display count */
    int halfCount; /* odd half-gaps carried */
    int ni, np, nb; /* sceMpegSetDecodeMode */
    int iCount; /* I, P and B pictures seen in the GOP */
    int pCount;
    int bCount;
    int frameBase; /* _totalFrames at the first output */
    int csc; /* sceMpegGetPicture: convert to RGB */
    int centerOffX[3]; /* frame_centre_horizontal_offset */
    int centerOffY[3]; /* frame_centre_vertical_offset */
    int dispWidth; /* display_horizontal_size */
    int dispHeight; /* display_vertical_size */
    int picStructure; /* the first picture's structure */
    int imageBuff; /* the output buffer, uncached */
    int buffWidth; /* in pixels, 0 for a packed buffer */
    int buffHeight;
    int buffSize; /* in macroblocks */
    int brokenLink; /* sceSetBrokenLink */
    int padEC;
    long long ptm; /* sceSetPtm */
    int ptmState; /* 1 set, 2 armed, 0 used */
    int frameBuff[3]; /* the three reference frames */
    MpegHeap heap;
    int totalFrames;
    int isError;
    int isSecondField;
    int horizontal_size;
    int vertical_size;
    int widthMB;
    int heightMB;
    int bit_rate_value;
    int vbv_buffer_size_value;
    int progressive_sequence;
    int chroma_format;
    int matrix_coefficients;
    int display_horizontal_size;
    int display_vertical_size;
    int picture_coding_type;
    int full_pel_forward_vector;
    int forward_f_code;
    int full_pel_backward_vector;
    int backward_f_code;
    int f_code[2][2];
    int picture_structure;
    int top_field_first;
    int frame_pred_frame_dct;
    int concealment_motion_vectors;
    int repeat_first_field;
    int progressive_frame;
    int frame_center_horizontal_offset[3];
    int frame_center_vertical_offset[3];
    int closed_gop;
    int broken_link;
    int trFrameNumber;
    int sp_dcr;
    int qscqsc;
    int *forwFrame, *backFrame, *curFrame, *zFrame;
    int *forwTop, *backTop, *curTop, *zTop;
    int *forwBot, *backBot, *curBot, *zBot;
    int refFrame0[26], refFrame1[26], refFrame2[26];
    int refTop0[26], refTop1[26], refTop2[26];
    int refBot0[26], refBot1[26], refBot2[26];
    MCState mbcont; /* the macroblock state */
    int isTop32dirty;
    int refBlockp;
    int isOutputPicture;
    int pad824;
    long long headerPts;
    long long headerDts;
    int top32;
    int top32len;
    int load_intra_quantizer_matrix;
    int load_non_intra_quantizer_matrix;
    int isMpeg2;
    int tmpRefBase;
    int trFrameNumberA;
    int tmpRefGOPreset;
    sceMpeg *mp; /* the handle this record belongs to */
    int pad85C[9];
    long long tagBuf[264]; /* _sendDataToIPU's DMA chain, rounded up to a quadword */
} MpegSys;

#define MPEG_SYS_AT(f, o) typedef char mpeg_sys_##f[(int)&((MpegSys *)0)->f == (o) ? 1 : -1]

typedef char mpeg_sys_size[sizeof(MpegSys) == 0x10C0 ? 1 : -1];

void _ErrMessage(char *msg);
void _Error(MpegSys *p, char *msg);
void _Error1(MpegSys *p, char *fmt, int val);
int _alalcAlloc(MpegSys *p, MpegHeap *heap, int size, unsigned int align);
void _alalcFree(MpegHeap *heap);
void _alalcInit(MpegHeap *heap, int base, int size);
void _alalcSetDynamic(MpegHeap *heap);

extern int _chroma_format;

void _clearEach(MpegSys *p);
void _clearOnce(MpegSys *p);
void _csc_storeRefImage(MpegSys *p, int *img);
int _decodeOrSkip(sceMpeg *mp, int count, int limit);
int _decodeOrSkipField(sceMpeg *mp, int count, int limit);
int _decodeOrSkipFrame(sceMpeg *mp, int count, int limit);
int _defRestartDMA(sceMpeg *mp, void *cbdata, void *data);
int _defStopDMA(sceMpeg *mp, void *cbdata, void *data);
int _dispatchMpegCallback(sceMpeg *mp, int *cbdata);
void _dispatchMpegCbNodata(sceMpeg *mp);

extern unsigned char _defIQM[64];
extern unsigned char _defNIQM[64];

void _doCSC2(MpegSys *p, int addr, int n);
int _getpic(sceMpeg *mp);
void _initRefImages(int *frame0, int *frame1, int *frame2, int *top0, int *top1, int *top2,
        int *bot0, int *bot1, int *bot2, int y, int cb, int cr, int width, int height);
void _initSeq(sceMpeg *mp);
void _initSeqAgain(MpegSys *p);
void _lastFrame(MpegSys *p);

extern int _maxval;

void _pictureSpatialScalableExtension(MpegSys *p);
void _pictureTemporalScalableExtension(MpegSys *p);
int _sceMpegFlush(sceMpeg *mp);
void _sendDataToIPU(MpegSys *p, int data, int size);
void _sequenceDisplayExtension(MpegSys *p);
void _sequenceExtension(MpegSys *p);
void _sequenceHeader(MpegSys *p);
void _sequenceScalableExtension(MpegSys *p);
void _setDefaultQM(MpegSys *p, int cmd, unsigned char *qm);
int _sysbitGet(int *self, int n);
void _sysbitInit(int *bs, int base, int wrap, int size);
void _sysbitJump(int *bs, int bytes);
int _sysbitMarker(int *self);
int _sysbitNext(void *bs, int n);
int _sysbitPtr(int *bs, int bits);
long long _type2id(int type, int ch);
void _unknown_extension(MpegSys *p);
int _motionComp0(MpegSys *p, int mba, int inc, int mb_type, int motion_type, int PMV[2][2][2],
        int mv_field_sel[2][2], int *dmvector);
void _getAllRefs(MpegSys *p, int x, int y, int mbflags, int motion_type, int PMV[2][2][2],
        int mv_field_sel[2][2], int *dmvector);
void _getRef0(MpegSys *p, int *img, int lineOff, int predIdx, int yoff, int h, int x, int y,
        int mvx, int mvy, int fld, int avg);
void _doMC(MpegSys *p, int idx);
void _copyAddRefImage(void *dst, void *ref, void *diff);
void _copyRefImage(void *dst, void *src);
void _ipuSetMPEG1(int on);
int _waitBdecOut(MpegSys *p);
int _dmVector(MpegSys *p);
void _dualPrimeVector(MpegSys *p, int *DMV, int *dmvector, int mvx, int mvy);
int _mbAddressIncrement(MpegSys *p);
int _pictureData0(MpegSys *p);
int _sliceA0(MpegSys *p, int total, int *mba, int *inc, int PMV[2][2][2]);
int _slice0(MpegSys *p, int total);
int _skipMB0(MpegSys *p, int PMV[2][2][2], int *motion_type, int mv_field_sel[2][2], int *mb_type);
int _decMB0(MpegSys *p, int *mb_type, int *motion_type, int *dct_type, int PMV[2][2][2],
        int mv_field_sel[2][2], int *dmvector);
void _decode_motion_vector(int *pred, int r_size, int motion_code, int motion_r, int full_pel);
void _motionVectors(MpegSys *p, int PMV[2][2][2], int *dmvector, int mv_field_sel[2][2], int s,
        int mv_count, int mv_format, int h_r_size, int v_r_size, int dmv, int mvscale);
void _motionVector(MpegSys *p, int *PMV, int *dmvector, int h_r_size, int v_r_size, int dmv,
        int mvscale, int full_pel);
void _sendIpuCommand(MpegSys *p, unsigned int cmd);
void _waitIpuIdle(MpegSys *p);
long long _waitIpuIdle64(MpegSys *p);
int _ipuVdec(MpegSys *p, int tbl);
int _peepBit(MpegSys *p, int bits);
void _flushBuf(MpegSys *p, int bits);
unsigned int _nextBit(MpegSys *p, int bits);
void _nextStartCode(MpegSys *p);
int _sliceB(MpegSys *p);
int _nextHeader(MpegSys *p);
void _pictureHeader(MpegSys *p);
void _extensionAndUserData(MpegSys *p);
void _pictureCodingExtension(MpegSys *p);
void _extrainfo(MpegSys *p);
void _updateTempTackData(MpegSys *p, int tr);
void _groupOfPicturesHeader(MpegSys *p);
void _quantMatrixExtension(MpegSys *p);
void _pictureDisplayExtension(MpegSys *p);
void _copyrightExtension(MpegSys *p);
int _decPicture(MpegSys *p);
void _outputFrame(MpegSys *p, int frame, int refCount);
int _updateRefImage(MpegSys *p, int second);
int _isOutSizeOK(MpegSys *p, int *pq);
void _cpr8(MpegSys *p, int *im);
int _markOutput(MpegSys *p);
void _getPtsDtsFlags(MpegSys *p, int *img, long long *pts, long long *dts, long long *flags);
void _dispRefImage(MpegSys *p, int *img, int frame);
void _dispRefImageField(MpegSys *p, int *top, int *bot, int frame);
#endif /* SCE_LIBMPEG_LIBMPEG_INTERNAL_H */
