#ifndef LIBMPEG_H
#define LIBMPEG_H

typedef struct {
    int width;
    int height;
    int frameCount;
    long long pts;
    long long dts;
    long long flags;
    long long pts2nd;
    long long dts2nd;
    long long flags2nd;
    struct MpegSys *sys;
} sceMpeg;

typedef int (*sceMpegCallback)(sceMpeg *mp, void *cbdata, void *anyData);

void sceMpegInit(void);
int sceMpegCreate(sceMpeg *mp, void *work_area, int work_area_size);
int sceMpegDelete(sceMpeg *mp);
void sceMpegAddBs(sceMpeg *mp, int data, int size);
int sceMpegGetPicture(sceMpeg *mp, unsigned int rgb32, int mbcount);
int sceMpegGetPictureRAW8(sceMpeg *mp, unsigned int raw8, int mbcount, int a3);
int sceMpegGetPictureRAW8xy(sceMpeg *mp, unsigned int raw8, int mbw, int mbh);
void sceMpegSetDecodeMode(sceMpeg *mp, int ni, int np, int nb);
void sceMpegGetDecodeMode(sceMpeg *mp, int *ni, int *np, int *nb);
int sceMpegIsEnd(sceMpeg *mp);
int sceMpegIsRefBuffEmpty(sceMpeg *mp);
void sceMpegReset(sceMpeg *mp);
int sceMpegClearRefBuff(sceMpeg *mp);
sceMpegCallback sceMpegAddCallback(sceMpeg *mp, int type, sceMpegCallback callback, void *anyData);
int sceMpegAddStrCallback(sceMpeg *mp, int type, int ch, sceMpegCallback callback, void *anyData);
void sceMpegSetDefaultPtsGap(sceMpeg *mp, long long gap);
void sceMpegResetDefaultPtsGap(sceMpeg *mp);
void sceMpegSetImageBuff(sceMpeg *mp, int buff);
int sceMpegDispWidth(sceMpeg *mp);
int sceMpegDispHeight(sceMpeg *mp);
int *sceMpegDispCenterOffX(sceMpeg *mp);
int *sceMpegDispCenterOffY(sceMpeg *mp);
int sceMpegDemuxPss(sceMpeg *mp, void *pss, int pss_size);
int sceMpegDemuxPssRing(sceMpeg *mp, void *pss, int pss_size, int ring, int ring_size);
#endif
