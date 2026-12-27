/* Reading the disc. Nearly every file is inside GAME.BAF, which starts at sector 24. */

#include "level.h"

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

/* The one file that can be open. */
typedef struct File {
    int flags;             /* 1 for a file on the developers' PC, nothing sets it */
    CdFile cd;             /* 0x04 */
    int start;             /* 0x1C, its first sector */
    unsigned int sector;   /* 0x20, the next to read */
    char buffer[2048];     /* 0x24, the last sector, if only a part of it was asked for */
    unsigned short bufferPos; /* 0x824 */
    unsigned short bufferLeft;
    int unk828;
    int status;            /* 0x82C */
    int command;           /* 0x830, the last one */
    unsigned char result[8]; /* 0x834 */
    unsigned short mode;   /* 0x83C */
    unsigned char unk83E;  /* the mode again */
} File;

typedef struct BafFile {
    int offset;            /* in sectors */
    int size;
    char *name;
} BafFile;

enum {
    CD_NOP = 1,
    CD_SET_LOCATION = 2,
    CD_PAUSE = 9,
    CD_SET_MODE = 14,
    CD_GET_TRACK_COUNT = 19,
    CD_LID_OPEN = 0x10     /* a bit in CdStatus */
};

#define PAUSE_DISC 6       /* for pauseSet: no disc, or the lid is open */
#define BAF_FILES 323

extern File file;
extern BafFile bafFiles[BAF_FILES];

extern void *RTA_memSet(void *data, int value, unsigned int size);
extern void *RTA_memCopy(void *dest, void *source, unsigned int size);
extern int printf(char *format, ...);
extern int strlen(char *text);
extern int VSync(int mode);
extern int CdInit(void);
extern CdPos *CdIntToPos(int sector, CdPos *pos);
extern int CdControl(int command, void *param, unsigned char *result);
extern int CdControlB(int command, void *param, unsigned char *result);
extern int CdControlF(unsigned char command, void *param);
extern int CdSync(int mode, unsigned char *result);
extern int CdStatus(void);
extern int CdRead(int sectors, void *dest, int mode);
extern int CdReadSync(int mode, unsigned char *result);
extern int PCread(int handle, void *dest, int size);
extern int pauseCheck(int reason);
extern int pauseSet(int reason);
extern void pauseClear(int reason);

void fileCdSetMode(int mode);
char *bafGetFileName(int index);
int bafGetFileOffset(int index);
int bafGetFileSize(int index);
int file_CdOpenBySector(int sector, int size);
void file_CdSetToRead(int sector, int size);
int fileCdControl(int command, void *param, unsigned char *result);
void filePromptCleanCd(void);

void fileInitModule(void)
{
    RTA_memSet(&file, 0, sizeof(file));
    CdInit();
    fileCdSetMode(0x80);
}

void fileCdSetMode(int mode)
{
    unsigned char param = mode;

    if (file.mode != mode) {
        fileCdControl(CD_SET_MODE, &param, file.result);
        if ((file.mode & 0x80) != (mode & 0x80)) {
            VSync(3);
        }
        file.mode = mode;
        file.unk83E = param;
    }
}

int fileOpenBaf(int index)
{
    int sector;

    printf("fileOpenBaf( %d ) = %s\n", index, bafGetFileName(index));
    sector = bafGetFileOffset(index) + 24;
    return file_CdOpenBySector(sector, bafGetFileSize(index));
}

char *bafGetFileName(int index)
{
    return bafFiles[index].name;
}

int bafGetFileOffset(int index)
{
    return bafFiles[index].offset;
}

int bafGetFileSize(int index)
{
    return bafFiles[index].size;
}

int file_CdOpenBySector(int sector, int size)
{
    file_CdSetToRead(sector, size);
    printf("file_CdOpenBySector: File at sector %ld is %ld bytes long.\n", sector, size);
    return 1;
}

void file_CdSetToRead(int sector, int size)
{
    file.unk828 = 0;
    file.start = sector;
    file.sector = sector;
    file.bufferLeft = 0;
    CdIntToPos(sector, &file.cd.pos);
    file.cd.size = size;
    file.cd.name[0] = 0;
    fileCdSetMode(0x80);
    file.flags &= ~1;
}

int fileRead(char *dest, unsigned int size, int handle)
{
    unsigned int sectors;
    unsigned int done;

    if (!(file.flags & 1)) {
        if (file.bufferLeft) {
            if (size <= file.bufferLeft) {
                RTA_memCopy(dest, &file.buffer[file.bufferPos], size);
                file.bufferPos += size;
                file.bufferLeft -= size;
                return 1;
            }
            RTA_memCopy(dest, &file.buffer[file.bufferPos], file.bufferLeft);
            size -= (int)file.bufferLeft;
            dest += (int)file.bufferLeft;
            file.bufferLeft = 0;
        }
        sectors = size >> 11;
        done = 0;
        if (sectors) {
            CdIntToPos(file.sector, &file.cd.pos);
            fileCdControl(CD_SET_LOCATION, &file.cd.pos, file.result);
            CdSync(0, file.result);
            CdRead(sectors, dest, 0x80);
            while (CdReadSync(1, file.result) > 0) {
            }
            done = sectors << 11;
            file.sector += sectors;
        }
        size -= done;
        dest += done;
        if (size) {
            CdIntToPos(file.sector, &file.cd.pos);
            fileCdControl(CD_SET_LOCATION, &file.cd.pos, file.result);
            CdSync(0, file.result);
            CdRead(1, file.buffer, 0x80);
            while (CdReadSync(1, file.result) > 0) {
            }
            RTA_memCopy(dest, file.buffer, size);
            file.sector++;
            file.bufferLeft = 2048 - size;
            file.bufferPos = size;
        }
        return 1;
    }
    return PCread(handle, dest, size);
}

/* Sends a command to the disc drive until it is taken. After 15 tries it looks at the lid. If
   CdSync answers 0 after a command that was not taken, it never leaves the loop. */
int fileCdControl(int command, void *param, unsigned char *result)
{
    int tries = 15;
    int taken;
    int sync;
    int status;

    if (command == CD_PAUSE && file.command == CD_PAUSE) {
        return 1;
    }
    file.command = command;
    while (tries > 0) {
        if (command == CD_GET_TRACK_COUNT) {
            taken = CdControlB(command, param, file.result);
        } else {
            taken = CdControl(command, param, file.result);
        }
        if (taken) {
            break;
        }
        sync = CdSync(1, file.result);
        while (sync == 0) {
            if (sync == 5) {
                goto done;
            }
        }
        tries--;
        if (tries == 0) {
            CdControl(CD_NOP, 0, 0);
            status = CdStatus();
            if (!(status & CD_LID_OPEN)) {
                break;
            }
            if ((command != CD_GET_TRACK_COUNT && command != CD_NOP) ||
                (file.status & CD_LID_OPEN) != (status & CD_LID_OPEN)) {
                file.status = status;
                filePromptCleanCd();
            }
            if (pauseCheck(PAUSE_DISC)) {
                break;
            }
            tries = 25;
        }
    }
done:
    file.status = 0;
    if (command == CD_SET_LOCATION) {
        while (CdSync(1, file.result) == 0) {
        }
    }
    return taken;
}

void fileClose(int handle)
{
}

int fileGetlength(int handle)
{
    return file.cd.size;
}

/* Runs in every frame, and pauses the game while the lid is open. */
void checkCD(void)
{
    int status;

    if (CdControlF(CD_NOP, 0)) {
        status = CdStatus();
    }
    if ((status & 1) || (status & CD_LID_OPEN)) {
        if (!pauseCheck(PAUSE_DISC)) {
            pauseSet(PAUSE_DISC);
        }
    } else if (!(status & 1) && !(status & CD_LID_OPEN)) {
        if (pauseCheck(PAUSE_DISC)) {
            pauseClear(PAUSE_DISC);
        }
    }
}

/* Waits for the lid to be opened or closed, and then for the disc to be ready. In a level it
   leaves that to the pause screen. */
void filePromptCleanCd(void)
{
    int status = CdStatus();
    int wait = status & CD_LID_OPEN;

    while ((wait && (status & CD_LID_OPEN)) || (!wait && !(status & CD_LID_OPEN))) {
        if (!(D_8008DA88->unk18 & 3)) {
            if (!pauseCheck(PAUSE_DISC)) {
                pauseSet(PAUSE_DISC);
            }
            return;
        }
        if (CdControlF(CD_NOP, 0)) {
            status = CdStatus();
        }
    }
    wait = 1;
    while (wait == 1) {
        if (CdControlF(CD_NOP, 0)) {
            status = CdStatus();
            if (!(status & 1) && !(status & CD_LID_OPEN)) {
                wait = 0;
            }
        }
    }
    if (pauseCheck(PAUSE_DISC)) {
        pauseClear(PAUSE_DISC);
    }
}

/* The name can leave out the folders. 0 if there is no such file. */
int bafGetIndexFromName(char *name)
{
    int length = strlen(name);
    int i;
    int j;
    int fullLength;
    int same;

    for (i = 0; i < BAF_FILES; i++) {
        fullLength = strlen(bafFiles[i].name);
        if (fullLength >= length &&
            (fullLength == length || bafFiles[i].name[fullLength - length - 1] == '\\')) {
            same = 1;
            for (j = 0; j < length; j++) {
                if (name[j] != bafFiles[i].name[fullLength - (length - j)]) {
                    same = 0;
                    break;
                }
            }
            if (same) {
                return i;
            }
        }
    }
    return 0;
}

int bafIsFileType(int index, char *type)
{
    char *name = bafGetFileName(index);
    int length = strlen(name);
    int typeLength = strlen(type);
    int same = 1;
    short i;

    if (length < typeLength) {
        same = 0;
    } else {
        for (i = 0; i < typeLength; i++) {
            if (name[length - (typeLength - i)] != type[i]) {
                same = 0;
                break;
            }
        }
    }
    return same;
}
