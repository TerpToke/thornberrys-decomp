/* Shares out video memory to the textures.

   Free blocks are kept in a list for each size. To make room for a picture, the smallest free
   block that can hold it is split in two until its size is right. When both parts of a block
   are free again, they are joined. */

#include "vram.h"

#define IN_USE 512     /* the list of blocks that hold something */
#define UNUSED 513     /* the list of block numbers that stand for nothing */

#define blockSize(w, h) ((((h) - 1) >> 4) << 5 | (((w) - 1) >> 3))
#define blockWidth(size) ((((size) & 0x1F) + 1) * 8)
#define blockHeight(size) ((((size) & 0x1E0) >> 1) + 16)

extern int printf(char *format, ...);
extern void RTA_memSet(void *to, int value, int size);
extern void ClearImage(Rect *rect, unsigned char r, unsigned char g, unsigned char b);
extern int DrawSync(int mode);
void vramClear(unsigned short block);
unsigned short isOnSingleTPage(unsigned short x, unsigned short y, unsigned short w, unsigned short h, unsigned short depth);
unsigned short calculate_tpage(unsigned short x, unsigned short y, unsigned short depth);
void initVramRect(unsigned short x, unsigned short y, unsigned short w, unsigned short h);
void move_block_to_list(unsigned short block, unsigned short list);
void vramInitMainGame(int mode);
unsigned short split_vram_block(unsigned short block, unsigned short w, unsigned short h, unsigned short depth);
void list_available_vram(void);

extern unsigned short D_800C283C[514]; /* the first block in each list */

#define lists D_800C283C
#define blocks D_800C2C40

/* Not matching yet, so it is left out of the build. Two instructions differ: the
   original reads rect.w and rect.h as signed numbers when it takes 2 from them. */
#if 0
/* Paints a block that has just become free: a white edge, and a color inside that depends on
   where it is. */
void vramClear(unsigned short block)
{
    Rect rect;
    unsigned short size;
    unsigned short x, y;

    if ((x = blocks[block].x) && (y = blocks[block].y) &&
        (size = blocks[block].list) != UNUSED && size != IN_USE) {
        rect.x = x;
        rect.y = y;
        rect.w = blockWidth(size);
        rect.h = blockHeight(size);
        if (rect.x > 0 && rect.y > 0) {
            ClearImage(&rect, 255, 255, 255);
            rect.x = rect.x + 1;
            rect.y = rect.y + 1;
            rect.w = rect.w - 2;
            rect.h = rect.h - 2;
            ClearImage(&rect, rect.x / 4, rect.x / 8 + rect.y / 4, rect.y / 2);
            DrawSync(0);
        }
    }
}
#endif

/* A picture can only be drawn if all of it is on one texture page. */
unsigned short isOnSingleTPage(unsigned short x, unsigned short y, unsigned short w, unsigned short h, unsigned short depth)
{
    unsigned short first, last;
    unsigned short single;

    first = calculate_tpage(x, y, depth);
    last = calculate_tpage(x + w - 1, y + h - 1, depth);
    if (depth == 8) {
        first &= 0xFFFE;
        last &= 0xFFFE;
    }
    if (depth == 16) {
        first &= 0xFFFC;
        last &= 0xFFFC;
    }
    single = first == last;
    if (y + h > 512) {
        single = 0;
    }
    if (x + w > 1024) {
        single = 0;
    }
    return single;
}

unsigned short calculate_tpage(unsigned short x, unsigned short y, unsigned short depth)
{
    unsigned short page = 0x100;

    if (depth == 8) {
        page = 0x80;
    }
    if (depth == 4) {
        page = 0;
    }
    page |= x >> 6;
    if (y >= 256) {
        page |= 0x10;
    }
    return page;
}

#define initBlock(block, w, h, from) \
    blocks[block].size = blockSize(w, h); \
    blocks[block].left = 0; \
    blocks[block].right = 0; \
    blocks[block].parent = from

/* Adds a free block. */
void initVramRect(unsigned short x, unsigned short y, unsigned short w, unsigned short h)
{
    unsigned short block = lists[UNUSED];

    initBlock(block, w, h, 0);
    blocks[block].x = x;
    blocks[block].y = y;
    move_block_to_list(block, blocks[block].size);
}

void move_block_to_list(unsigned short block, unsigned short list)
{
    unsigned short from, prev, next;

    if (block) {
        next = blocks[block].next;
        prev = blocks[block].prev;
        from = blocks[block].list;
        if (prev) {
            blocks[prev].next = next;
        } else {
            lists[from] = next;
        }
        if (next) {
            blocks[next].prev = prev;
        }
        next = lists[list];
        if (next) {
            blocks[next].prev = block;
        }
        lists[list] = block;
        blocks[block].list = list;
        blocks[block].next = next;
        blocks[block].prev = 0;
        vramClear(block);
    }
}

/* The parts of video memory that are for textures. The rest is for the two frames, or for
   the movie in mode 1. */
void vramInitMainGame(int mode)
{
    switch (mode) {
    case 0:
        initVramRect(0, 256, 256, 16);
        initVramRect(0, 272, 256, 240);
        initVramRect(256, 256, 256, 256);
        initVramRect(512, 256, 256, 256);
        initVramRect(768, 256, 256, 256);
        break;
    case 1:
        initVramRect(512, 256, 256, 16);
        initVramRect(512, 272, 256, 240);
        initVramRect(768, 256, 256, 224);
        break;
    }
}

#define newBlock(part) \
    new = lists[UNUSED]; \
    if (!new) { \
        printf("(split_vram_block) Ran out of unused vram structs\n"); \
        return 0; \
    } \
    blocks[block].part = new

/* Cuts a piece of the right size from a block, and returns its number, or 0 if the picture
   wouldn't be on a single page. It cuts across the longer side first. */
unsigned short split_vram_block(unsigned short block, unsigned short w, unsigned short h, unsigned short depth)
{
    unsigned short size = blocks[block].size;
    unsigned short x = blocks[block].x;
    unsigned short y = blocks[block].y;
    unsigned short width = blockWidth(size);
    unsigned short height = blockHeight(size);
    unsigned short offset = 0;
    unsigned short new;

    if (!isOnSingleTPage(x, y, w, h, depth)) {
        offset = width - w;
        if (!isOnSingleTPage(x + offset, y, w, h, depth)) {
            return 0;
        }
    }
    move_block_to_list(block, IN_USE);
    if (height >= width) {
        if (w != width) {
            newBlock(right);
            initBlock(new, width - w, height, block);
            if (offset == 0) {
                blocks[new].x = x + w;
            } else {
                blocks[new].x = x;
            }
            blocks[new].y = y;
            move_block_to_list(new, blocks[new].size);
            newBlock(left);
            initBlock(new, w, height, block);
            if (offset == 0) {
                blocks[new].x = x + offset;
            } else {
                blocks[new].x = x + (width - w);
            }
            blocks[new].y = y;
            move_block_to_list(new, IN_USE);
            block = new;
        }
        if (h != height) {
            /* These two should start at the x of the block that is being split, which isn't
               the same if it was cut from the right side above. */
            newBlock(right);
            initBlock(new, w, height - h, block);
            blocks[new].x = x;
            blocks[new].y = y + h;
            move_block_to_list(new, blocks[new].size);
            newBlock(left);
            initBlock(new, w, h, block);
            blocks[new].x = x;
            blocks[new].y = y;
            move_block_to_list(new, IN_USE);
            block = new;
        }
    } else {
        if (h != height) {
            newBlock(right);
            initBlock(new, width, height - h, block);
            blocks[new].x = x;
            blocks[new].y = y + h;
            move_block_to_list(new, blocks[new].size);
            newBlock(left);
            initBlock(new, width, h, block);
            blocks[new].x = x;
            blocks[new].y = y;
            move_block_to_list(new, IN_USE);
            block = new;
        }
        if (w != width) {
            newBlock(right);
            initBlock(new, width - w, h, block);
            if (offset == 0) {
                blocks[new].x = x + w;
            } else {
                blocks[new].x = x;
            }
            blocks[new].y = y;
            move_block_to_list(new, blocks[new].size);
            newBlock(left);
            initBlock(new, w, h, block);
            if (offset == 0) {
                blocks[new].x = x + offset;
            } else {
                blocks[new].x = x + (width - w);
            }
            blocks[new].y = y;
            move_block_to_list(new, IN_USE);
            block = new;
        }
    }
    return block;
}

/* Prints what is left, when there wasn't room for a picture. */
void list_available_vram(void)
{
    unsigned short i;
    unsigned short block;
    unsigned short count;
    unsigned short w, h;

    printf("VRAM is available as follows:\n");
    for (i = 0; i < 512; i++) {
        block = lists[i];
        if (block) {
            count = 1;
            while (blocks[block].next) {
                count++;
                block = blocks[block].next;
            }
            w = blockWidth(i);
            h = blockHeight(i);
            printf("%d %d*%d block", count, w, h);
            if (count == 1) {
                printf("\n");
            } else {
                printf("s\n");
            }
        }
    }
}

void RTA_initVram(int mode)
{
    unsigned int i;

    RTA_memSet(lists, 0, sizeof(lists));
    RTA_memSet(blocks, 0, sizeof(blocks));
    for (i = 1; i < 1024; i++) {
        move_block_to_list(i, UNUSED);
    }
    vramInitMainGame(mode);
}

#define roundUp(n, to) \
    if ((n) % (to)) { \
        (n) += (unsigned short)((to) - (n) % (to)); \
    }

/* Not matching yet, so it is left out of the build. It does the same, but the
   original keeps x and y in other registers. */
#if 0
/* Finds room for a picture, and says where it is. Returns its block, or 0 if there is none. */
unsigned short RTA_allocVram(unsigned short w, unsigned short h, unsigned short depth, VramPlace *place)
{
    unsigned short j, free, block, x, y, i, columns, rows, size;
    unsigned short dots = w;
    unsigned short lines = h;

    if (depth == 4) {
        roundUp(w, 4);
    } else if (depth == 8) {
        if (w % 2) {
            w++;
        }
    }
    if (w > 256) {
        return 0;
    }
    if (h > 256) {
        return 0;
    }
    if (depth == 4) {
        w >>= 2;
    } else if (depth == 8) {
        w >>= 1;
    }
    roundUp(w, 8);
    roundUp(h, 16);
    size = blockSize(w, h);
    columns = (w - 1) >> 3;
    block = lists[size];
    rows = (h - 1) >> 4;
    if (block) {
        x = blocks[block].x;
        y = blocks[block].y;
        if (!isOnSingleTPage(x, y, w, h, depth)) {
            block = 0;
        }
    }
    if (!block) {
        for (i = rows; i < 16 && !block; i++) {
            for (j = columns; j < 32 && !block; j++) {
                free = lists[(unsigned short)(i << 5 | j)];
                x = blocks[free].x;
                y = blocks[free].y;
                if (!isOnSingleTPage(x, y, w, h, depth)) {
                    free = 0;
                }
                if (free) {
                    block = split_vram_block(free, w, h, depth);
                }
            }
        }
        if (!block) {
            printf("(RTA_allocVram) failed to allocate vram for %dx%dx%d sprite\n", dots, lines, depth);
            list_available_vram();
            return 0;
        }
    } else {
        move_block_to_list(block, IN_USE);
    }
    x = blocks[block].x;
    y = blocks[block].y;
    place->page = calculate_tpage(x, y, depth);
    place->v = y % 256;
    switch (depth) {
    case 4:
        place->u = x % 64 * 4;
        break;
    case 8:
        place->u = x % 64 * 2;
        break;
    case 16:
        place->u = x % 64;
        break;
    }
    return block;
}
#endif

/* Frees a block, and joins it with the other half if that is free too. */
int RTA_freeVram(unsigned short block)
{
    unsigned short left, right;

    if (!block) {
        return 0;
    }
    left = blocks[block].left;
    right = blocks[block].right;
    if (left && blocks[left].list == IN_USE) {
        return 0;
    }
    if (right && blocks[right].list == IN_USE) {
        return 0;
    }
    if (left) {
        move_block_to_list(left, UNUSED);
        blocks[block].left = 0;
    }
    if (right) {
        move_block_to_list(right, UNUSED);
        blocks[block].right = 0;
    }
    move_block_to_list(block, blocks[block].size);
    RTA_freeVram(blocks[block].parent);
    return 1;
}
