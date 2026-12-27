/* Demo mode: plays recorded buttons when the title menu is left alone. */

#include "level.h"

/* A recording starts with the level and the number of slices, in the same form. */
typedef struct DemoSlice {
    unsigned short buttons;
    unsigned short time; /* frames into the demo */
} DemoSlice;

extern int printf(char *format, ...);
extern int RTA_getControllerValue(int pad);
extern void PSX_midiStopAll(void);
extern int roomCurrent(void);
extern void roomSwitch(signed char room, unsigned char a);
extern void func_800312F0(char *text, int a, int x, int y, int b, int c, int *d); /* draws text */

extern unsigned int D_8008D8D4; /* when the next demo starts */
extern unsigned int D_8008DA04; /* frame counter */
extern int D_8008DA6C;
extern unsigned short D_8008DA90;
extern int D_8008DB9C;          /* the level before the demo */
extern int D_8008DBA0;          /* the next demo */
extern int D_8008DBA4;          /* demos started so far */
extern int D_8008DBA8;          /* 1 while a demo plays */
extern int D_8008DBAC;          /* frames into the demo */
extern DemoSlice *D_8008DBB0;   /* the last slice */
extern DemoSlice *D_8008DBB4;   /* the current slice */
extern DemoSlice *D_8008A09C[]; /* the three demos */
extern int *D_80094BE8[];

int demoPlaySlice(void);
void demoRestartTimer(void);

void demoStartPlayback(DemoSlice *demo)
{
    D_8008DB9C = roomCurrent();
    roomSwitch(demo->buttons, 1);
    D_8008DBA8 = 1;
    D_8008DBAC = 0;
    D_8008DBB4 = demo + 1;
    D_8008DBB0 = demo + demo->time;
}

void demoRestartTimer(void)
{
    D_8008DBA8 = 0;
    D_8008DBAC = 0;
    D_8008D8D4 = D_8008DA04 + 1800;
}

/* finished is 0 when a button stopped the demo. */
void demoStopPlayback(int finished)
{
    D_8008DBA8 = 0;
    demoRestartTimer();
    demoRestartTimer();
    D_8008DBB4 = 0;
    PSX_midiStopAll();
    if (finished) {
        D_8008DA6C = 1;
        D_8008DA90 = 0;
        roomSwitch(45, 1);
    } else {
        roomSwitch(45, 1);
    }
    demoRestartTimer();
}

/* Gives the recorded buttons for this frame. */
int demoPlaySlice(void)
{
    DemoSlice *next;

    if (D_8008DBA8 != 1) {
        return 0;
    }
    next = D_8008DBB4 + 1;
    if (D_8008DBAC >= next->time) {
        D_8008DBB4 = next;
    }
    if (D_8008DBB4 == D_8008DBB0) {
        demoStopPlayback(1);
    }
    return D_8008DBB4->buttons;
}

/* Replaces the player's buttons with the recorded ones during a demo. */
int demoHandleInput(int buttons)
{
    switch (D_8008DBA8) {
    case 0:
        return buttons;
    case 2:
        return buttons;
    case 1:
        return demoPlaySlice();
    }
    return buttons;
}

void demoHandle(void)
{
    unsigned short buttons;

    if (D_8008DA88->unk18 & 3) {
        D_8008DBAC = 0;
        D_8008D8D4 = D_8008DA04 + 1800;
        return;
    }
    buttons = RTA_getControllerValue(0);
    D_8008DBAC++;
    switch (D_8008DBA8) {
    case 0:
        if (roomCurrent() != 45) {
            D_8008DBAC = 0;
            D_8008D8D4 = D_8008DA04 + 1800;
            break;
        }
        if (buttons) {
            D_8008DBAC = 0;
            D_8008D8D4 = D_8008DA04 + 1800;
        }
        if (D_8008DA04 >= D_8008D8D4) {
            D_8008DBA4++;
            printf("Starting demo mode for the %d time\n", D_8008DBA4);
            demoStartPlayback(D_8008A09C[D_8008DBA0++ % 3]);
        }
        break;
    case 2:
        break;
    case 1:
        if (D_8008DBAC & 8) {
            func_800312F0("Demo Mode", 1, 206, 208, 100, 16, D_80094BE8[0] + 1999);
        }
        if (buttons) {
            demoStopPlayback(0);
        }
        break;
    }
}
