/* Plays speech and music straight from the disc (XA audio). */

#include "level.h"

#define CdlNop 1
#define CdlPause 9
#define CdlMute 11
#define CdlDemute 12
#define CdlSetfilter 13
#define CdlGetlocP 17
#define CdlReadS 27

#define PAUSE_DISC 6

/* xa.status */
enum { XA_IDLE = 1, XA_STARTING, XA_PLAYING, XA_STOPPING, XA_STOPPED };

/* xa.flags: what xa_Start still has to do */
#define XA_SET_MODE 1
#define XA_SET_FILTER 2
#define XA_READ 4

typedef void (*XaCallback)(int sector, int channel, int stopped);
typedef void (*CdCallback)(unsigned char event, unsigned char *result);

typedef struct CdlLOC {
    unsigned char minute;
    unsigned char second;
    unsigned char sector;
    unsigned char track;
} CdlLOC;

typedef struct CdlFILTER {
    unsigned char file;
    unsigned char chan;
    unsigned short pad;
} CdlFILTER;

typedef struct Xa {
    unsigned int sector;
    int channel;
    XaCallback onStart;
    XaCallback onStop;       /* 0x0C */
    volatile unsigned char status;
    int flags;               /* 0x14 */
    CdlFILTER filter;        /* 0x18 */
    CdlLOC loc;              /* 0x1C */
    CdCallback oldCallback;  /* 0x20 */
} Xa;

extern int fileCdSetMode(int mode);
extern int fileCdControl(int command, unsigned char *param, unsigned char *result);
extern int CdSync(int mode, unsigned char *result);
extern CdCallback CdReadyCallback(CdCallback callback);
extern int CdGetSector(void *buffer, int words);
extern int CdLastCom(void);
extern int CdPosToInt(CdlLOC *loc);
extern CdlLOC *CdIntToPos(int sector, CdlLOC *loc);
extern int CdControlB(int command, unsigned char *param, unsigned char *result);
extern int pauseCheck(int reason);
extern void pauseSet(int reason);
extern void RTA_memSet(void *data, int value, int size);
extern int printf(char *format, ...);
extern unsigned int D_8008DA04; /* frame counter */

extern int xaInfo[]; /* where each XA file starts on the disc */
extern Xa xa;
extern unsigned char cdResult[8];
extern int checkCdPos;
extern unsigned int xatime;
extern unsigned int starttime;
extern unsigned char muted;
extern unsigned char xaStarted;

void xaPlay(int sector, int channel, XaCallback onStart, XaCallback onStop);
void xaStopNow(void);
void xaStop(void);
int xaIsPlaying(void);

void xa_SetStatus(unsigned char status)
{
    xa.status = status;
    switch (xa.status) {
    case 0:
        break;
    case XA_IDLE:
        break;
    case XA_STARTING:
        break;
    case XA_PLAYING:
        break;
    case XA_STOPPING:
        break;
    case XA_STOPPED:
        break;
    }
}

void xa_Prepare(void)
{
    fileCdSetMode(232);
    xaStopNow();
    xa_SetStatus(XA_IDLE);
}

void xa_CdReadyCallback(unsigned char event, unsigned char *result);

void xa_Start(void)
{
    if ((xa.flags & XA_SET_MODE) && CdSync(1, cdResult)) {
        fileCdSetMode(232);
        xa.flags &= ~XA_SET_MODE;
    }
    if (!(xa.flags & XA_SET_MODE) && (xa.flags & XA_SET_FILTER) && CdSync(1, cdResult)) {
        xa.flags &= ~XA_SET_FILTER;
        if (!fileCdControl(CdlSetfilter, (unsigned char *)&xa.filter, 0)) {
            xaStop();
        }
    }
    if (!(xa.flags & XA_SET_MODE) && !(xa.flags & XA_SET_FILTER) && (xa.flags & XA_READ) && CdSync(1, cdResult)) {
        xa.flags &= ~XA_READ;
        if (fileCdControl(CdlReadS, (unsigned char *)&xa.loc, 0)) {
            xa.oldCallback = CdReadyCallback(xa_CdReadyCallback);
        } else {
            xaStop();
        }
    }
}

/* Called for each sector. The end of the sound is a data sector in its own channel. */
void xa_CdReadyCallback(unsigned char event, unsigned char *result)
{
    char header[8];

    if (event & 16) {
        if (!pauseCheck(PAUSE_DISC)) {
            pauseSet(PAUSE_DISC);
        }
    } else {
        CdGetSector(header, 2);
        if (header[5] == xa.channel && (header[6] & 8)) {
            xaStop();
        }
    }
}

void xaModuleInit(void)
{
    RTA_memSet(&xa, 0, sizeof(xa));
    xa_SetStatus(XA_IDLE);
    xa_Prepare();
}

void xaPlayIndex(int index, int channel, XaCallback onStart, XaCallback onStop)
{
    xaPlay(xaInfo[index], channel, onStart, onStop);
}

void xaPlay(int sector, int channel, XaCallback onStart, XaCallback onStop)
{
    unsigned char status;

    if ((status = xa.status) == XA_PLAYING || status == XA_STARTING || status == XA_STOPPING) {
        xaStopNow();
        if (xa.onStart) {
            xa.onStart = 0;
        }
        if (xa.onStop) {
            xa.onStop = 0;
        }
    }
    xa_SetStatus(XA_STARTING);
    xa.sector = sector;
    xa.channel = channel;
    xa.onStart = onStart;
    xa.onStop = onStop;
    xa.filter.file = 1;
    xa.filter.chan = xa.channel;
    CdIntToPos(xa.sector, &xa.loc);
    xa.flags |= XA_SET_MODE | XA_SET_FILTER | XA_READ;
    xa_Start();
}

void xaStopNow(void)
{
    xaStop();
    fileCdControl(CdlMute, 0, 0);
    xa_SetStatus(XA_STOPPED);
    fileCdControl(CdlPause, 0, 0);
    fileCdControl(CdlDemute, 0, 0);
    xa.flags = 0;
    xa_SetStatus(XA_IDLE);
}

void xaUpdate(void)
{
    unsigned int sector;
    unsigned char status;

    if ((status = xa.status) == XA_STARTING || status == XA_PLAYING) {
        if (xa.flags & (XA_SET_MODE | XA_SET_FILTER | XA_READ)) {
            xa_Start();
            if (xa.flags & (XA_SET_MODE | XA_SET_FILTER | XA_READ)) {
                return;
            }
        }
        switch (CdSync(1, cdResult)) {
        case 5:
            if (!fileCdControl(CdlReadS, (unsigned char *)&xa.loc, 0)) {
                xaStop();
            }
            return;
        case 2:
            if (checkCdPos) {
                if (CdLastCom() == CdlGetlocP) {
                    sector = CdPosToInt((CdlLOC *)&cdResult[5]);
                }
                fileCdControl(CdlGetlocP, 0, cdResult);
            }
            break;
        case 0:
            return;
        }
        switch (xa.status) {
        case XA_STARTING:
            checkCdPos = 1;
            if (sector >= xa.sector) {
                CdControlB(CdlNop, 0, cdResult);
                if ((cdResult[0] & 0x20) && !(cdResult[0] & 0x40)) {
                    xa_SetStatus(XA_PLAYING);
                    if (xa.onStart) {
                        xa.onStart(xa.sector, xa.channel, 0);
                        xa.onStart = 0;
                    }
                }
            }
            break;
        case XA_PLAYING:
            break;
        }
    } else if (status == XA_STOPPING) {
        xaStopNow();
    }
}

void xaStop(void)
{
    XaCallback onStart = xa.onStart;
    XaCallback onStop = xa.onStop;
    CdCallback oldCallback = xa.oldCallback;
    int sector = xa.sector;
    int channel = xa.channel;

    xa.onStart = 0;
    xa.onStop = 0;
    xa.oldCallback = 0;
    CdReadyCallback(oldCallback);
    xa_SetStatus(XA_STOPPING);
    if (onStart) {
        onStart(sector, channel, 0);
    }
    if (onStop) {
        onStop(sector, channel, 1);
    }
}

void xaCallbackDummy(int sector, int channel, int stopped)
{
    if (stopped == 0) {
        xaStarted = 1;
    } else {
        xaStarted = 0;
    }
}

void xaTest(int index, int channel, int seconds)
{
    if (!(D_8008DA88->unk18 & 3)) {
        if (!xaIsPlaying()) {
            xatime = seconds * 60;
            xaPlayIndex(index, channel, xaCallbackDummy, xaCallbackDummy);
            starttime = D_8008DA04;
        } else {
            printf("Attempting to Play an XA failed... make sure you check with xaIsPlaying()!!!\n");
        }
    }
}

int xaIsPlaying(void)
{
    if (xa.status == XA_IDLE) {
        return 0;
    }
    return 1;
}

/* Stops the sound when its time is up, with the speaker off so that nothing else is heard. */
void muteXa(void)
{
    if (xaIsPlaying() && starttime + xatime < D_8008DA04) {
        fileCdControl(CdlMute, 0, 0);
        muted = 1;
    } else if (muted == 1 && !xaIsPlaying()) {
        xaStopNow();
        fileCdControl(CdlDemute, 0, 0);
        muted = 0;
        xatime = 0;
    }
}
