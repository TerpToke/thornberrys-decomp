/* Loads level files (.WDL). A level file is a header, a list of chunk headers and the chunks'
   data. Each kind of chunk has a handler, set by the module that uses it.

   The developers' map has two more functions here that the finished game does not:
   groupChunkHandler and levelAddToMemlist. */

typedef struct WDLHeader {
    unsigned int count;    /* the number of chunks */
    char unk04[12];
} WDLHeader;

typedef struct Chunk {
    char type[12];
    unsigned int size;
} Chunk;

typedef struct DataType {
    char type[12];
    int (*handler)(void *data, unsigned int size); /* the data is freed when it returns 0 */
} DataType;

#define MAX_DATATYPES 32

extern int D_8008DA14;              /* a level is loading */
extern Chunk *D_8008DA18;           /* the level's chunk headers */
extern unsigned int D_8008DA1C;     /* how many kinds of chunk have a handler */
extern int D_8008DA20;              /* the level file */
extern unsigned int D_8008DA24;     /* the chunk being loaded */
extern void *D_8008DA28;            /* its data */
extern unsigned int D_8008DA2C;     /* size and address of the last read */
extern void *D_8008DA30;
extern int D_8008DA34;              /* only ever set to 0, like the next one */
extern int D_8008DA38;
extern WDLHeader D_800C8728;
extern DataType D_800C8738[MAX_DATATYPES];
extern int D_800C89B8[2];

extern int fileOpenBaf(int file);
extern int fileRead(void *dest, unsigned int size, int file);
extern int fileClose(int file);
extern void *RTA_memAlloc2(unsigned int size);
extern void RTA_memFree2(void *data);
extern int strcmp(char *a, char *b);
extern int strlen(char *s);
extern char *strcpy(char *dest, char *src);
extern int printf(char *format, ...);

void levelReadWDLHeader(int file, WDLHeader *header);
void levelReadChunkHeaders(int file, WDLHeader *header, Chunk *chunks);
int RTA_levelExecuteChunkHandler(Chunk *chunk, void *data);
void RTA_levelReadChunk(int file, Chunk *chunk, void **data);
void RTA_levelRegisterDataType(char *type, int (*handler)());

int terminatorChunkHandler(void)
{
    D_8008DA14 = 0;
    return -1;
}

/* For a chunk that is in a file of its own. It opens that file but then reads from the level
   file, so it can't have worked. */
int filenameChunkHandler(int name)
{
    Chunk chunk;
    void *data;
    int file;

    data = 0;
    file = fileOpenBaf(name);
    if (file == 0) {
        printf("Cannot open file offset=%d\n", name);
    } else {
        RTA_levelReadChunk(D_8008DA20, &chunk, &data);
        RTA_levelExecuteChunkHandler(&chunk, data);
        fileClose(file);
    }
    return 0;
}

void levelReadChunkBody(int file, Chunk *chunk, void **data)
{
    if (chunk->size != 0) {
        D_8008DA2C = chunk->size;
        *data = RTA_memAlloc2(D_8008DA2C);
        D_8008DA30 = *data;
        fileRead(D_8008DA30, D_8008DA2C, file);
    } else {
        *data = 0;
    }
}

void RTA_levelInitModule(void)
{
    D_8008DA38 = 0;
    D_8008DA34 = 0;
    D_8008DA1C = 0;
    RTA_levelRegisterDataType("FILENAME", filenameChunkHandler);
    RTA_levelRegisterDataType("TERMINATOR", terminatorChunkHandler);
    D_8008DA18 = RTA_memAlloc2(2048);
    D_8008DA14 = 0;
}

/* Sets the handler for a kind of chunk. Setting one a second time doesn't replace it: the new
   handler goes into the first free place instead, where the next new kind overwrites it. */
void RTA_levelRegisterDataType(char *type, int (*handler)())
{
    unsigned int i;

    if (strlen(type) >= 12) {
        printf("(RTA_levelRegisterDatatype): ID string must be less than 12 characters");
        return;
    }
    for (i = 0; i < D_8008DA1C; i++) {
        if (strcmp(type, D_800C8738[i].type) == 0) {
            D_800C8738[D_8008DA1C].handler = handler;
            return;
        }
    }
    if (D_8008DA1C >= MAX_DATATYPES) {
        printf("(RTA_levelregister_datatype): Out of datatypes (Max = %d)", MAX_DATATYPES);
        return;
    }
    strcpy(D_800C8738[D_8008DA1C].type, type);
    D_800C8738[D_8008DA1C].handler = handler;
    D_8008DA1C++;
}

int RTA_levelIsRunning(void)
{
    return D_800C89B8[0] & 0x10 ? 0 : 1;
}

/* Loads one chunk of a level file, or all of them if number is -1. */
int RTA_levelLoadWDL(int name, unsigned int number)
{
    if ((D_8008DA20 = fileOpenBaf(name)) == -1) {
        return D_8008DA20;
    }
    D_8008DA14 = 1;
    levelReadWDLHeader(D_8008DA20, &D_800C8728);
    levelReadChunkHeaders(D_8008DA20, &D_800C8728, D_8008DA18);
    for (D_8008DA24 = 0; D_8008DA24 < D_800C8728.count; D_8008DA24++) {
        if (number != -1 && number < D_8008DA24) {
            D_8008DA14 = 0;
            fileClose(D_8008DA20);
            return 1;
        }
        levelReadChunkBody(D_8008DA20, &D_8008DA18[D_8008DA24], &D_8008DA28);
        if (number != -1 && D_8008DA24 < number) {
            RTA_memFree2(D_8008DA28);
        } else {
            RTA_levelExecuteChunkHandler(&D_8008DA18[D_8008DA24], D_8008DA28);
        }
    }
    fileClose(D_8008DA20);
    return 1;
}

void levelReadWDLHeader(int file, WDLHeader *header)
{
    fileRead(header, sizeof(WDLHeader), file);
}

void levelReadChunkHeaders(int file, WDLHeader *header, Chunk *chunks)
{
    fileRead(chunks, header->count * sizeof(Chunk), file);
}

int RTA_levelExecuteChunkHandler(Chunk *chunk, void *data)
{
    unsigned int i;
    int result;

    result = 0;
    for (i = 0; i < D_8008DA1C; i++) {
        if (strcmp(chunk->type, D_800C8738[i].type) == 0) {
            if (D_800C8738[i].handler != 0) {
                result = D_800C8738[i].handler(data, chunk->size);
                if (result == 0) {
                    RTA_memFree2(data);
                }
                break;
            }
            printf("Function for datatype %s is NULL.", chunk);
        }
    }
    if (i == D_8008DA1C) {
        printf("Chunk type %s is not registered", chunk);
        D_8008DA14 = 0;
    }
    return result;
}

/* Reads a chunk's header and data. */
void RTA_levelReadChunk(int file, Chunk *chunk, void **data)
{
    D_8008DA2C = sizeof(Chunk);
    D_8008DA30 = chunk;
    fileRead(D_8008DA30, D_8008DA2C, file);
    levelReadChunkBody(file, chunk, data);
}
