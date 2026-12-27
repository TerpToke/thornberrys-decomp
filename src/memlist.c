/* Lists of up to 200 small blocks of memory of the same size. */

typedef struct Memlist {
    void *items[200];
    void *blocks[200];     /* 0x320, what each item was allocated as part of */
    unsigned int size;     /* 0x640, of one item */
    unsigned char used;    /* 0x644 */
    unsigned char count;   /* 0x645, items allocated */
    unsigned char grow;    /* 0x646, how many to allocate when it runs out */
    unsigned char flags;   /* 0x647 */
} Memlist;

enum {
    LIST_GROW_ONE = 1,
    LIST_GROW = 2,
    LIST_GROW_MANY = 4,
    LIST_CLEAR = 8,        /* clear each item before it is used */
    LIST_ROOM_FOR = 0x10,  /* the count is for the whole list, not to be added */
    LIST_SEPARATE = 0x20   /* allocate each item by itself */
};

extern Memlist gMemlists[3];

extern void *RTA_memAlloc2(unsigned int size);
extern void *RTA_memClear(void *data, unsigned int size);

void memlistListSetGrowRate(int list, unsigned char grow);
void memlistChunkAlloc(int list, unsigned char count);

void memlistInitModule(void)
{
    RTA_memClear(gMemlists, sizeof(gMemlists));
}

void memlistListInit(int list, int size)
{
    unsigned char i;

    if (gMemlists[list].size == 0) {
        gMemlists[list].size = size;
        for (i = 0; i < 200; i++) {
            gMemlists[list].items[i] = 0;
            gMemlists[list].blocks[i] = 0;
        }
        gMemlists[list].grow = 1;
        gMemlists[list].flags = LIST_GROW | LIST_CLEAR;
        gMemlists[list].count = 0;
        gMemlists[list].used = 0;
    }
}

void memlistListAlloc(int list, short count, unsigned char flags)
{
    Memlist *memlist = &gMemlists[list];
    unsigned char grow = memlist->grow;

    if (flags & LIST_SEPARATE) {
        memlist->flags |= LIST_SEPARATE;
    } else {
        memlist->flags &= ~LIST_SEPARATE;
    }
    memlistListSetGrowRate(list, count);
    if (flags & LIST_ROOM_FOR) {
        if (memlist->used < count) {
            memlistChunkAlloc(list, count - memlist->used);
        }
    } else {
        memlistChunkAlloc(list, count);
    }
    memlistListSetGrowRate(list, grow);
}

void memlistListSetGrowRate(int list, unsigned char grow)
{
    Memlist *memlist = &gMemlists[list];

    if (grow == 0) {
        memlist->flags &= ~LIST_GROW;
        memlist->flags |= LIST_GROW_ONE;
        memlist->grow = grow;
    } else if (grow == 1) {
        memlist->flags &= ~(LIST_GROW_ONE | LIST_GROW_MANY);
        memlist->flags |= LIST_GROW;
        memlist->grow = grow;
    } else {
        memlist->flags |= LIST_GROW | LIST_GROW_MANY;
        memlist->flags &= ~LIST_GROW_ONE;
        memlist->grow = grow;
    }
}

void memlistChunkAlloc(int list, unsigned char count)
{
    Memlist *memlist = &gMemlists[list];
    unsigned char i;
    void *block;

    if (memlist->flags & LIST_SEPARATE) {
        for (i = 0; i < count; i++) {
            memlist->items[memlist->count] = RTA_memAlloc2(memlist->size);
            memlist->blocks[memlist->count] = memlist->items[memlist->count];
            memlist->count++;
        }
    } else {
        memlist->items[memlist->count] = RTA_memAlloc2(memlist->size * count);
        memlist->blocks[memlist->count] = memlist->items[memlist->count];
        block = memlist->items[memlist->count];
        memlist->count++;
        for (i = 1; i < count; i++) {
            memlist->items[memlist->count] = (char *)block + memlist->size * i;
            memlist->blocks[memlist->count] = block;
            memlist->count++;
        }
    }
}

void *memlistPtrGet(int list)
{
    Memlist *memlist = &gMemlists[list];
    void *item;

    if (memlist->items[memlist->used] == 0) {
        if (memlist->flags & LIST_GROW) {
            memlistChunkAlloc(list, memlist->grow);
        } else if (memlist->flags & LIST_GROW_ONE) {
            memlistChunkAlloc(list, 1);
        }
    }
    item = memlist->items[memlist->used];
    if (item == 0) {
        return 0;
    }
    memlist->used++;
    if (memlist->flags & LIST_CLEAR) {
        RTA_memClear(item, memlist->size);
    }
    return item;
}
