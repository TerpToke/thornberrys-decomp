/* Reading the disc in the background. Up to ten files can be open. */

typedef struct CdPos {
    unsigned char minute;
    unsigned char second;
    unsigned char sector;
    unsigned char track;
} CdPos;

typedef struct CdFile {
    CdPos pos;
    int size;
    char name[16];
} CdFile;

enum {
    ASYNC_READING = 2,
    ASYNC_DONE = 3
};

extern int cdFpSector[10];
extern CdFile cdFp[10];
extern unsigned char asyncCdResult[8];

extern int printf(char *format, ...);
extern CdPos *CdIntToPos(int sector, CdPos *pos);
extern int CdRead(int sectors, void *dest, int mode);
extern int CdReadSync(int mode, unsigned char *result);
extern int fileCdControl(unsigned char command, void *param, unsigned char *result);
extern char *bafGetFileName(int file);
extern int bafGetFileOffset(int file);
extern int bafGetFileSize(int file);

int async_CdFindEmptyFpEntry(void);

int async_CdOpenBySector(int sector, int size)
{
    int i = async_CdFindEmptyFpEntry();

    CdIntToPos(sector, &cdFp[i].pos);
    cdFp[i].size = size;
    cdFp[i].name[0] = 0;
    cdFpSector[i] = sector;
    printf("async_CdOpenBySector: File at sector '%ld' is %ld bytes long.\n", sector, size);
    return i;
}

int async_CdFindEmptyFpEntry(void)
{
    int i;

    for (i = 0; i < 10; i++) {
        if (cdFp[i].size == 0 && cdFp[i].name[0] == 0) {
            return i;
        }
    }
    return -1;
}

void asyncInitModule(void)
{
    int i;

    for (i = 0; i < 10; i++) {
        cdFp[i].size = 0;
        cdFp[i].name[0] = 0;
        cdFpSector[i] = 0;
    }
}

void asyncClose(int handle)
{
    cdFp[handle].size = 0;
    cdFp[handle].name[0] = 0;
}

int asyncReadStatus(void)
{
    int left = CdReadSync(1, asyncCdResult);

    if (left > 0) {
        return ASYNC_READING;
    } else if (left == 0) {
        return ASYNC_DONE;
    } else if (left == -1) {
        return -1;
    }
    return -1;
}

int asyncSeekAndRead(int handle, int sector, int sectors, void *dest)
{
    int i = handle;

    CdIntToPos(sector + cdFpSector[handle], &cdFp[i].pos);
    fileCdControl(2, &cdFp[i].pos, asyncCdResult);
    CdRead(sectors, dest, 0x80);
    return asyncReadStatus();
}

int asyncGetLength(int handle)
{
    return cdFp[handle].size;
}

/* The first 24 sectors of GAME.BAF are not counted in its list of files. */
int asyncOpenBaf(int file)
{
    int sector;

    printf("asyncOpenBaf( %d ) = %s\n", file, bafGetFileName(file));
    sector = bafGetFileOffset(file) + 24;
    return async_CdOpenBySector(sector, bafGetFileSize(file));
}
