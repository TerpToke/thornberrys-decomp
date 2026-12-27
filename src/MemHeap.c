/* Memory: a heap that hands out blocks of 16 bytes and up.

   In the developers' map this file is called Mem.c, a name too short for the compiler to take
   as C. The map has two more functions that the finished game does not: memRemoveChunk and
   RTA_memResize. */

/* What comes before each block. */
typedef struct MemChunk {
    int next;
    int prev;
    int freeNext;          /* 0x08, the heap it came from while it is in use */
    int freePrev;          /* 0x0C, IN_USE while it is in use */
} MemChunk;

#define IN_USE -1
#define CHUNK(address) ((MemChunk *)(address))

typedef struct MemHeap {
    int size;
    int end;
    int first;
    int free;              /* 0x0C */
} MemHeap;

extern MemHeap gHeap[8];
extern unsigned int gHeapOver; /* bytes asked for that did not fit */
extern unsigned int gNumHeaps;
extern int gHeapUsed;
extern int gHeapFree;
extern int gHeapFrag;

extern int RTA_memIsValidPointer(void *data);

unsigned int memGetChunkSize(MemChunk *chunk, int heap);
void memAppendChunk(MemChunk *chunk, MemChunk *added);
void memAppendFreeChunk(MemChunk *chunk, MemChunk *added);
void memRemoveFreeChunk(MemChunk *chunk, int heap);
void memInsertFreeChunk(MemChunk *chunk, int heap);
void memMergeNextChunk(MemChunk *chunk, int heap);
void memMergePrevChunk(MemChunk *chunk, int heap);
void *RTA_memClear(void *data, unsigned int size);

void *RTA_memAlloc2(unsigned int size);

/* Not matching yet: two instructions at the start, 0x80010300 and 0x80010304, are the other
   way around. */
#if 0
void *RTA_memAlloc2(unsigned int size)
{
    unsigned int heap;
    unsigned int found;
    MemChunk *chunk;
    MemChunk *rest;

    size += 15;
    size &= ~15;
    for (heap = 0; heap < gNumHeaps; heap++) {
        chunk = CHUNK(gHeap[heap].free);
        while (chunk) {
            found = memGetChunkSize(chunk, heap);
            if (found < size) {
                chunk = CHUNK(chunk->freeNext);
            } else {
                if (found > size) {
                    rest = (MemChunk *)((char *)(chunk + 1) + size);
                    memAppendChunk(chunk, rest);
                    memAppendFreeChunk(chunk, rest);
                }
                memRemoveFreeChunk(chunk, heap);
                chunk->freeNext = heap;
                chunk->freePrev = IN_USE;
                gHeapFree -= size + 16;
                gHeapUsed += size + 16;
                return chunk + 1;
            }
        }
    }
    gHeapOver += size;
    return 0;
}
#endif

void *RTA_memCAlloc2(unsigned int size)
{
    void *data;

    size += 15;
    size &= ~15;
    data = RTA_memAlloc2(size);
    if (data) {
        RTA_memClear(data, size);
    }
    return data;
}

void *RTA_memClear(void *data, unsigned int size)
{
    unsigned int i;
    unsigned int count;

    for (i = 0; i < (size & 3); i++) {
        ((char *)data)[i] = 0;
    }
    size -= i;
    count = size >> 2;
    for (i = 0; i < count; i++) {
        ((int *)data)[i] = 0;
    }
    count = size & 3;
    i = size - count;
    while (count--) {
        ((char *)data)[i++] = 0;
    }
    return data;
}

/* chunk is the block itself, just after its MemChunk. */
void RTA_memFree2(MemChunk *chunk)
{
    int heap;
    int size;

    if (chunk && RTA_memIsValidPointer(chunk) && ((int)chunk & 15) == 0 &&
        (chunk--)[-1].freePrev == IN_USE) {
        heap = chunk->freeNext;
        if (RTA_memIsValidPointer((void *)chunk->next) &&
            RTA_memIsValidPointer((void *)chunk->prev)) {
            size = memGetChunkSize(chunk, heap) + sizeof(MemChunk);
            gHeapFree += size;
            gHeapUsed -= size;
            memInsertFreeChunk(chunk, heap);
            memMergeNextChunk(chunk, heap);
            memMergePrevChunk(chunk, heap);
        }
    }
}

void *RTA_memSet(void *data, int value, unsigned int size)
{
    unsigned int i;
    unsigned int count;
    unsigned int fill;

    for (i = 0; i < (size & 3); i++) {
        ((char *)data)[i] = value;
    }
    size -= i;
    fill = value;
    fill = (fill << 8) | fill;
    count = size >> 2;
    fill = (fill << 16) | fill;
    for (i = 0; i < count; i++) {
        ((int *)data)[i] = fill;
    }
    count = size & 3;
    i = size - count;
    while (count--) {
        ((char *)data)[i++] = value;
    }
    return data;
}

void *RTA_memCopy(void *dest, void *source, unsigned int size)
{
    unsigned int i;
    unsigned int count;

    if (((int)dest & 3) || ((int)source & 3)) {
        for (i = 0; i < size; i++) {
            ((unsigned char *)dest)[i] = ((unsigned char *)source)[i];
        }
    } else {
        count = size >> 2;
        for (i = 0; i < count; i++) {
            ((int *)dest)[i] = ((int *)source)[i];
        }
        count = size & 3;
        i = size - count;
        while (count--) {
            ((unsigned char *)dest)[i] = ((unsigned char *)source)[i];
            i++;
        }
    }
    return dest;
}

unsigned int memGetChunkSize(MemChunk *chunk, int heap)
{
    if (chunk->next == 0) {
        return gHeap[heap].end - (int)chunk - sizeof(MemChunk);
    } else {
        return chunk->next - (int)chunk - sizeof(MemChunk);
    }
}

void memAppendChunk(MemChunk *chunk, MemChunk *added)
{
    added->prev = (int)chunk;
    added->next = chunk->next;
    chunk->next = (int)added;
    if (added->next) {
        CHUNK(added->next)->prev = (int)added;
    }
}

void memAppendFreeChunk(MemChunk *chunk, MemChunk *added)
{
    added->freePrev = (int)chunk;
    added->freeNext = chunk->freeNext;
    chunk->freeNext = (int)added;
    if (added->freeNext) {
        CHUNK(added->freeNext)->freePrev = (int)added;
    }
}

void memRemoveFreeChunk(MemChunk *chunk, int heap)
{
    if (chunk->freePrev) {
        CHUNK(chunk->freePrev)->freeNext = chunk->freeNext;
    } else {
        gHeap[heap].free = chunk->freeNext;
    }
    if (chunk->freeNext) {
        CHUNK(chunk->freeNext)->freePrev = chunk->freePrev;
    }
    if (chunk->next && (CHUNK(chunk->next)->freePrev == IN_USE || CHUNK(chunk->next)->next)) {
        gHeapFrag -= chunk->next - (int)chunk;
    }
}

void memInsertFreeChunk(MemChunk *chunk, int heap)
{
    chunk->freePrev = 0;
    chunk->freeNext = gHeap[heap].free;
    gHeap[heap].free = (int)chunk;
    if (chunk->freeNext) {
        CHUNK(chunk->freeNext)->freePrev = (int)chunk;
    }
}

void memMergeNextChunk(MemChunk *chunk, int heap)
{
    MemChunk *next = CHUNK(chunk->next);

    if (next) {
        if (next->freePrev == IN_USE || next->next) {
            gHeapFrag += (int)next - (int)chunk;
        }
        if (next->freePrev != IN_USE) {
            if (next->freePrev) {
                CHUNK(next->freePrev)->freeNext = next->freeNext;
            }
            if (next->freeNext) {
                CHUNK(next->freeNext)->freePrev = next->freePrev;
            }
            chunk->next = next->next;
            if (next->next) {
                CHUNK(next->next)->prev = (int)chunk;
            }
        }
    }
}

void memMergePrevChunk(MemChunk *chunk, int heap)
{
    MemChunk *prev = CHUNK(chunk->prev);

    if (prev) {
        if (prev->freePrev != IN_USE && chunk->next == 0) {
            gHeapFrag -= (int)chunk - (int)prev;
        }
        if (prev->freePrev != IN_USE) {
            if (CHUNK(gHeap[heap].free) == chunk) {
                gHeap[heap].free = chunk->freeNext;
            }
            CHUNK(chunk->freeNext)->freePrev = 0;
            prev->next = chunk->next;
            if (chunk->next) {
                CHUNK(chunk->next)->prev = (int)prev;
            }
        }
    }
}
