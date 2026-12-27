/* BGLoad.c: a queue of files to read in the background, one step per frame. */
#define MAX_TASKS 52

enum { BG_ERROR = -1, BG_IDLE, BG_START, BG_READING, BG_DONE };

typedef struct Task {
    int status;
    int file;
    int sector;
    int sectors;
    void *dest;
    int dest2;
    int file2;
    void (*callback)(struct Task *task);
} Task;

typedef struct {
    int status;
    unsigned short count;       /* tasks waiting */
    unsigned short current;
    Task tasks[MAX_TASKS];
} BGLoad;

extern int printf(char *format, ...);
extern void RTA_memClear(void *dest, int size);
extern int asyncSeekAndRead(int handle, int sector, int sectors, void *dest);
extern int asyncReadStatus(void);

extern BGLoad gBGLoad;
extern void *gBGLoadBuffer;

static Task *bgloadGetCurrentTask(void);
static int bgloadSetNextTask(void);

static Task *bgloadGetUnusedTask(void)
{
    unsigned short i = gBGLoad.current + gBGLoad.count;

    while (i >= MAX_TASKS) {
        i -= MAX_TASKS;
    }
    return &gBGLoad.tasks[i];
}

/* Returns 0 when there is more to do right away. */
static int bgloadTaskUpdate(void)
{
    Task *task = bgloadGetCurrentTask();
    int done;

    switch (task->status) {
    case -2:
    case BG_ERROR:
        task->status = BG_START;
        done = 1;
        break;
    case BG_IDLE:
        done = bgloadSetNextTask();
        break;
    case BG_START:
        task->status = asyncSeekAndRead(task->file, task->sector, task->sectors, task->dest);
        if (task->status == BG_READING) {
            done = 1;
        } else {
            done = 0;
        }
        break;
    case BG_READING:
        task->status = asyncReadStatus();
        if (task->status == BG_DONE) {
            done = 0;
        } else {
            done = 1;
        }
        break;
    case BG_DONE:
        if (task->callback) {
            task->callback(task);
        }
        task->status = BG_IDLE;
        done = bgloadSetNextTask();
        break;
    default:
        task->status = BG_ERROR;
        done = 1;
        break;
    }
    gBGLoad.status = task->status;
    return done;
}

static Task *bgloadGetCurrentTask(void)
{
    return &gBGLoad.tasks[gBGLoad.current];
}

static int bgloadSetNextTask(void)
{
    if (gBGLoad.count) {
        gBGLoad.count--;
        gBGLoad.current++;
        if (gBGLoad.current >= MAX_TASKS) {
            gBGLoad.current = 0;
        }
        return 0;
    }
    return 1;
}

void RTA_bgloadInitModule(void)
{
    RTA_memClear(&gBGLoad, sizeof(gBGLoad));
    gBGLoadBuffer = 0;
}

int RTA_bgloadRequest(int file, int sector, int sectors, void *dest, int dest2, int file2,
                      void (*callback)(Task *task))
{
    Task *task;

    printf("BGTC: %d\n", gBGLoad.count);
    if (gBGLoad.count >= MAX_TASKS - 1 || gBGLoad.current >= MAX_TASKS || !dest) {
        return gBGLoad.status = BG_ERROR;
    }
    task = bgloadGetUnusedTask();
    task->status = BG_START;
    task->file = file;
    task->sector = sector;
    task->sectors = sectors;
    task->dest = dest;
    task->dest2 = dest2;
    task->file2 = file2;
    task->callback = callback;
    gBGLoad.count++;
    if (gBGLoad.status == BG_IDLE) {
        gBGLoad.status = BG_START;
    }
    while (!bgloadTaskUpdate()) {
    }
    return gBGLoad.status;
}

int RTA_bgloadUpdate(void)
{
    if (gBGLoad.status == BG_ERROR) {
        return gBGLoad.status;
    }
    if (gBGLoad.count >= MAX_TASKS || gBGLoad.current >= MAX_TASKS) {
        return gBGLoad.status = BG_ERROR;
    }
    while (!bgloadTaskUpdate()) {
    }
    return gBGLoad.status;
}
