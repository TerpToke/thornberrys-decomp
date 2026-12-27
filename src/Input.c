/* The queues of virtual buttons. See input.h. */

#include "input.h"

extern void *RTA_memSet(void *data, int value, unsigned int size);
extern void RTA_updatePlayerVBs(unsigned char player);
extern void RTA_shockServiceVibration(void);
extern void RTA_inputInitModuleNative(void);

unsigned char *RTA_inputGetAnalogValues(unsigned char player);

/* From 0 to 255, with nothing from 100 to 155, to -4096 to 4096. */
#define SCALE_AXIS(axis, value) \
    axis = value; \
    if (axis < 100) { \
        axis -= 100; \
    } else if (axis > 155) { \
        axis -= 155; \
    } else { \
        axis = 0; \
    } \
    axis *= 41; \
    if (axis > 4096) { \
        axis = 4096; \
    } else if (axis < -4096) { \
        axis = -4096; \
    }

void RTA_inputUpdate(void)
{
    unsigned int i;
    unsigned int j;
    InputQueue *queue;
    unsigned char *sticks;

    for (i = 0; i < 1; i++) {
        RTA_updatePlayerVBs(i);
        RTA_inputGetAnalogValues(i);
    }
    RTA_shockServiceVibration();
    for (i = 0; i < 60; i++) {
        queue = &gInputQueues[i];
        RTA_clearVBStruct(&queue->vb);
        if (!(queue->flags & 1) && queue->count) {
            for (j = 0; j < queue->count; j++) {
                queue->vb.edge |= gPlayers[queue->players[j]].vb.edge;
                queue->vb.hold |= gPlayers[queue->players[j]].vb.hold;
                queue->vb.release |= gPlayers[queue->players[j]].vb.release;
                queue->vb.any |= gPlayers[queue->players[j]].vb.any;
                if ((sticks = RTA_inputGetAnalogValues(j)) != 0) {
                    SCALE_AXIS(queue->axis[0], sticks[0])
                    SCALE_AXIS(queue->axis[1], sticks[1])
                    SCALE_AXIS(queue->axis[2], sticks[2])
                    SCALE_AXIS(queue->axis[3], sticks[3])
                } else {
                    queue->axis[0] = queue->axis[1] = 0;
                    queue->axis[2] = queue->axis[3] = 0;
                }
            }
        }
    }
}

unsigned char *RTA_inputGetAnalogValues(unsigned char player)
{
    if (gPlayers[player].native.type == 5) {
        return gPlayers[player].native.data.bytes;
    } else if (gPlayers[player].native.type == 7) {
        return gPlayers[player].native.data.bytes;
    } else {
        return 0;
    }
}

void RTA_clearVBStruct(VirtualButtons *vb)
{
    vb->hold = vb->any = vb->release = vb->edge = 0;
}

void RTA_inputInitModule(void)
{
    unsigned char i;

    RTA_inputInitModuleNative();
    RTA_memSet(gInputQueues, 0, sizeof(gInputQueues));
    for (i = 0; i < 60; i++) {
        gInputQueues[i].flags |= 1;
    }
}

/* 255 is for the next queue that is not in use, after the first two. */
unsigned char RTA_activateInputQueue(int queue)
{
    unsigned char n;
    unsigned char i;
    InputQueue *q;

    n = queue;
    if (queue == 255) {
        for (n = 2; (gInputQueues[n].flags & 2) && n < 60; n++) {
        }
    }
    q = &gInputQueues[n];
    q->flags &= ~1;
    q->flags |= 2;
    RTA_clearVBStruct(&q->vb);
    q->count = 0;
    for (i = 0; i < 1; i++) {
        q->players[i] = 255;
    }
    return n;
}

unsigned char RTA_addPlayerToQueue(unsigned char player, unsigned char queue)
{
    InputQueue *q = &gInputQueues[queue];
    unsigned char i;

    if (q->count) {
        for (i = 0; i < 1; i++) {
            if (q->players[i] == player) {
                return i;
            }
        }
    }
    q->players[q->count] = player;
    q->count++;
    return q->count;
}

int RTA_getVirtualButtons(int queue)
{
    if (gInputQueues[queue].flags & 1) {
        return 0;
    }
    return gInputQueues[queue].vb.any;
}

void RTA_getVirtualAxis(int queue, int *x, int *y)
{
    if (gInputQueues[queue].flags & 1) {
        *x = 0;
        *y = 0;
    }
    *x = gInputQueues[queue].axis[0];
    *y = gInputQueues[queue].axis[1];
}

void RTA_getVirtualAxis2(int queue, int *x, int *y)
{
    if (gInputQueues[queue].flags & 1) {
        *x = 0;
        *y = 0;
    }
    *x = gInputQueues[queue].axis[2];
    *y = gInputQueues[queue].axis[3];
}

/* The directions as the controller has them: 0x10 up, 0x20 right, 0x40 down, 0x80 left. A stick
   pushed nearly all the way on one side (over 3784) and more than 1567 on the other gives
   nothing at all. */
int RTA_analog2digitalLeft(int queue)
{
    int x;
    int y;

    RTA_getVirtualAxis(queue, &x, &y);
    if (x == 0 && y == 0) {
        return 0;
    }
    if (x >= -1567 && x < 1568) {
        if (y < -3783) {
            return 0x10;
        }
        if (y > 3783) {
            return 0x40;
        }
    }
    if (y >= -1567 && y < 1568) {
        if (x < -3783) {
            return 0x80;
        }
        if (x > 3783) {
            return 0x20;
        }
    }
    if (x >= 1567 && x < 3785) {
        if (y < -1566 && y >= -3784) {
            return 0x30;
        }
        if (y >= 1567 && y < 3785) {
            return 0x60;
        }
    }
    if (x < -1566 && x >= -3784) {
        if (y < -1566 && y >= -3784) {
            return 0x90;
        }
        if (y >= 1567 && y < 3785) {
            return 0xC0;
        }
    }
    return 0;
}

/* The same for the buttons on the right: 0x1000, 0x2000, 0x4000 and 0x8000. */
int RTA_analog2digitalRight(int queue)
{
    int x;
    int y;

    RTA_getVirtualAxis2(queue, &x, &y);
    if (x == 0 && y == 0) {
        return 0;
    }
    if (x >= -1567 && x < 1568) {
        if (y < -3783) {
            return 0x1000;
        }
        if (y > 3783) {
            return 0x4000;
        }
    }
    if (y >= -1567 && y < 1568) {
        if (x < -3783) {
            return 0x8000;
        }
        if (x > 3783) {
            return 0x2000;
        }
    }
    if (x >= 1567 && x < 3785) {
        if (y < -1566 && y >= -3784) {
            return 0x3000;
        }
        if (y >= 1567 && y < 3785) {
            return 0x6000;
        }
    }
    if (x < -1566 && x >= -3784) {
        if (y < -1566 && y >= -3784) {
            return 0x9000;
        }
        if (y >= 1567 && y < 3785) {
            return 0xC000;
        }
    }
    return 0;
}
