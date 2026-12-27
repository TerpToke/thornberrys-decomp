/* Memory: setting up the heap in MemHeap.c. */

typedef struct MemChunk {
    int next;
    int prev;
    int freeNext;
    int freePrev;
} MemChunk;

typedef struct MemHeap {
    int size;
    int end;
    MemChunk *first;
    MemChunk *free;
} MemHeap;

extern MemHeap gHeap[8];
extern unsigned int gHeapOver;
extern unsigned int gNumHeaps;
extern int gHeapUsed;
extern int gHeapFree;
extern int gHeapFrag;
extern int gHeapSize;
extern int gHeapStart;

extern int printf(char *format, ...);
extern void InitHeap(int start, int size);
extern void *malloc(int size);

void RTA_memInitModule(void)
{
    gHeapFree = gHeapSize;
    gHeapUsed = 0;
    gHeapOver = 0;
    gHeapFrag = 0;
    InitHeap(gHeapStart, gHeapSize);
    gNumHeaps = 0;
}

/* The heap is taken from the console's own library if start is 0. */
void RTA_memInitHeap(int start, int size)
{
    MemChunk *chunk;

    if (start & 15) {
        printf("(RTA_memInitHeap): Invalid heap pointer");
        return;
    }
    if (gNumHeaps >= 8) {
        printf("(RTA_memInitHeap): Maximum number of heaps exceeded");
        return;
    }
    if (start == 0) {
        chunk = malloc(size + 16);
        if (chunk == 0) {
            printf("(RTA_memInitHeap): Unable to allocate memory for heap");
        }
        chunk = (MemChunk *)(((int)chunk + 15) & ~15);
    } else {
        chunk = (MemChunk *)start;
    }
    chunk->next = 0;
    chunk->prev = 0;
    chunk->freeNext = 0;
    chunk->freePrev = 0;
    gHeap[gNumHeaps].first = chunk;
    gHeap[gNumHeaps].free = chunk;
    gHeap[gNumHeaps].size = size;
    gHeap[gNumHeaps].end = size + (int)gHeap[gNumHeaps].free;
    gNumHeaps++;
}

int RTA_memIsValidPointer(void *data)
{
    return 1;
}
