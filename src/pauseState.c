/* Pausing: why the game is paused, the pause screen and the screens at the end of a chapter. */

#include "level.h"

/* The game can be paused for several reasons at once. Each has a row in D_80062134, which says
   what stops. */
enum {
    PAUSE_CHECKPOINT = 1,  /* the first part of a chapter is done */
    PAUSE_WON = 2,         /* the chapter is done */
    PAUSE_QUIT = 3,        /* asking whether to quit or to reset */
    PAUSE_CONTROLLER = 4,  /* there is no controller */
    PAUSE_DISC = 6,        /* there is no disc */
    PAUSE_PLAYER = 7       /* START was pressed */
};

enum {
    BUTTON_SELECT = 1,
    BUTTON_START = 8,
    BUTTON_TRIANGLE = 0x1000,
    BUTTON_CROSS = 0x4000,
    BUTTON_SQUARE = 0x8000
};

typedef struct Pause {
    int unk00;
    int stopped;           /* 0x04, what is stopped */
    unsigned int reasons;  /* 0x08, one bit for each reason */
} Pause;

typedef struct PauseReason {
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
} PauseReason;

extern Pause D_800CEB7C;
extern PauseReason D_80062134[9];
extern short D_8008DAD0;           /* the disc has been missing, never set back to 0 */
extern int D_8008DAD4;             /* the buttons that were down the last time */
extern int D_8008DAD8;             /* how long START and SELECT have been held */
extern short D_8008DADC;           /* text of the end of a chapter */
extern short D_8008DAE0;           /* text of the pause screen */
extern int D_8008DAE4;             /* the sound is paused */
extern signed char D_8008DAE8;     /* the room to go to next: 44 is the Comvee, 45 starts the game over */
extern int D_8008DAEC;             /* frames until then */
extern int D_8008DAF0;             /* save first */
extern unsigned short D_8008DA90;
extern short D_8008D8A4;
extern int *D_80094BE8[];
extern char D_800CE8B8[200];
extern char D_800CE980[200];
extern char D_800CEA48[8];         /* the password */
extern char D_800CEA50[300];
/* What the pause screen says in each room. */
extern char SavHelpText[], Sav2HelpText[], BamHelpText[], WilHelpText[], RavHelpText[], StaHelpText[], CovHelpText[], NilHelpText[];
extern char JinHelpText[], WalHelpText[], Wal2HelpText[], MonHelpText[], VinHelpText[], GriHelpText[], GulHelpText[], GeyAHelpText[];

extern void RTA_memSet(void *dest, int value, int size);
extern void *memcpy(void *dest, void *source, int size);
extern int sprintf(char *dest, char *format, ...);
extern char *strcat(char *dest, char *source);
extern int xaIsPlaying(void);
extern void xaStopNow(void);
extern void xaStop(void);
extern void setCurrentPassword(int room);
extern void getASCIIPassword(char *password);
extern int func_80031500(char *text, int x, int y, int w, short h, int kind);
extern void displayFont(char *text, int x, int y, int w, short h, int *ot);
extern void fontTaskRender(short task, int *ot);
extern void fontTaskRenderPause(short task, int *ot);
extern void fontTaskFree(short *task);
extern int inputIsValidController(int player);
extern int RTA_getControllerValue(int player);
extern void func_8002B000(int a, int b);        /* probably fades the picture out */
extern void roomSwitch(signed char room, unsigned char a);
extern void PSX_midiVolumeMuteAll(int time);
extern void PSX_sfxVolumeMuteAll(int time);
extern void PSX_midiVolumeDeMuteAll(int time);
extern void PSX_sfxVolumeDeMuteAll(int time);
extern void MemCardStart(void);
extern void MemCardStop(void);
extern void SsEnd(void);
extern void SsQuit(void);
extern void SsInit(void);
extern void SsSetTickMode(int mode);
extern void SsStart(void);
extern int loadsaveGame(int load);
extern void RTA_videoInitModule(void);
extern void stopLoadScreen(void);
extern void startLoadScreen(void);

int pauseSet(int reason);
void pauseSound(void);
void unpauseSound(void);
void messages(char *text, int buttons);
int memCard(int load);

void pauseModuleInit(void)
{
    RTA_memSet(&D_800CEB7C, 0, sizeof(Pause));
    D_800CEB7C.unk00 = 1;
    D_8008DAE4 = 0;
    D_8008DAD0 = 0;
    D_8008DAE0 = 0;
    D_8008DADC = 0;
}

void pauseClear(int reason)
{
    if (reason == PAUSE_DISC && D_8008DAD0) {
        xaStopNow();
    }
    D_800CEB7C.reasons &= ~(1 << reason);
    pauseSet(0);
}

int pauseSet(int reason)
{
    unsigned int i;
    unsigned int next;

    if (reason == PAUSE_DISC) {
        D_8008DAD0 = 1;
    }
    D_800CEB7C.reasons |= 1 << reason;
    D_800CEB7C.stopped = 0;
    for (i = 1; i < 9; i = next) {
        if (D_800CEB7C.reasons & (1 << i)) {
            D_800CEB7C.stopped |= D_80062134[i].unk00 ? 1 : 0;
            D_800CEB7C.stopped |= D_80062134[i].unk04 ? 2 : 0;
            D_800CEB7C.stopped |= D_80062134[i].unk08 ? 4 : 0;
            D_800CEB7C.stopped |= D_80062134[i].unk0C ? 8 : 0;
        }
        next = i + 1;
    }
    return D_800CEB7C.stopped;
}

int pauseGet(void)
{
    return D_800CEB7C.stopped;
}

int pauseCheck(int reason)
{
    return D_800CEB7C.reasons & (1 << reason) ? 1 : 0;
}

/* Shows the password at the end of a chapter, or halfway through one. */
void gameCheckpoint(signed char next, int reason)
{
    D_8008DAF0 = 0;
    D_8008DAEC = 0;
    D_8008DAE8 = next;
    setCurrentPassword(D_8008DA88->level);
    getASCIIPassword(D_800CEA48);
    D_800CEA48[4] = 0;
    if (reason == PAUSE_CHECKPOINT) {
        sprintf(D_800CE8B8, "Checkpoint!\nYou have completed the first part of the challenge.\nYour password is: ");
        strcat(D_800CE8B8, D_800CEA48);
        sprintf(D_800CE980, "\nPress START To Continue\nSELECT to go back to Commvee without Saving or \n\x1f to Save and play next game");
        strcat(D_800CE8B8, D_800CE980);
        D_8008DADC = func_80031500(D_800CE8B8, 130, 40, 245, 160, 2);
    } else {
        sprintf(D_800CE8B8, "Congratulations! You won!\nYour password is: ");
        strcat(D_800CE8B8, D_800CEA48);
        sprintf(D_800CE980, "\nPress START To Continue without Saving or\n\x1f to Save and play next game");
        strcat(D_800CE8B8, D_800CE980);
        D_8008DADC = func_80031500(D_800CE8B8, 130, 40, 245, 160, 2);
    }
    pauseSet(reason);
}

/* Holding START and SELECT for a second asks whether to reset the game. */
void pauseMenuAi(void)
{
    int buttons;
    signed char room;
    short task;
    int save;
    int quit;

    if (D_8008DA88->level == 35) {
        return;
    }
    if (inputIsValidController(0) == 0 && pauseCheck(PAUSE_CONTROLLER) == 0) {
        D_8008DAF0 = 0;
        pauseSet(PAUSE_CONTROLLER);
    }
    if (pauseCheck(PAUSE_CONTROLLER)) {
        D_8008DAF0 = 0;
        sprintf(D_800CEA50, "Game Paused                         No Controller Detected");
        displayFont(D_800CEA50, 200, 100, 135, 60, D_80094BE8[0] + 1999);
        if (inputIsValidController(0)) {
            pauseClear(PAUSE_CONTROLLER);
        }
        D_8008DAEC = 0;
    }
    if (pauseCheck(PAUSE_DISC)) {
        D_8008DAF0 = 0;
        sprintf(D_800CEA50, "Game Paused\t\t\t\t\t\tCD missing");
        displayFont(D_800CEA50, 200, 100, 135, 60, D_80094BE8[0] + 1999);
        D_8008DAEC = 0;
    }
    if ((room = D_8008DA88->level) == 44 || room == 45 || room == 37 || room == 38 || room == 39 || room == 40
        || room == 41 || room == 42 || room == 43) {
        D_800CEB7C.reasons = 0;
        pauseSet(0);
        return;
    }
    if (D_800CEB7C.stopped & 1) {
        pauseSound();
    } else {
        unpauseSound();
    }
    buttons = RTA_getControllerValue(0) & 0xFFFF;
    if (buttons == (BUTTON_START | BUTTON_SELECT) && pauseGet() == 0) {
        buttons = 0;
        D_8008DAD8++;
    } else {
        D_8008DAD8 = 0;
    }
    if (D_8008DAD8 > 60) {
        pauseSet(PAUSE_QUIT);
        sprintf(D_800CEA50, "Are you sure you want to Reset Game?                        \x1c -- YES   \x1e -- NO");
        D_8008DAE0 = func_80031500(D_800CEA50, 155, 100, 200, 60, 3);
        D_8008DAE8 = 45;
    }
    if (buttons == BUTTON_START && D_8008DAD4 != BUTTON_START) {
        if (pauseCheck(PAUSE_PLAYER)) {
            fontTaskFree(&D_8008DAE0);
            pauseClear(PAUSE_PLAYER);
        } else if (pauseGet() == 0) {
            pauseSet(PAUSE_PLAYER);
            messages(D_800CEA50, buttons);
        }
    }
    if (pauseCheck(PAUSE_PLAYER)) {
        if (task = D_8008DAE0) {
            fontTaskRenderPause(task, D_80094BE8[0] + 1999);
        }
        D_8008DAF0 = 0;
        if (buttons & BUTTON_SELECT) {
            pauseClear(PAUSE_PLAYER);
            pauseSet(PAUSE_QUIT);
            D_8008DAE8 = 44;
            fontTaskFree(&D_8008DAE0);
            sprintf(D_800CEA50, "Are you sure you want to Quit?                        \x1c -- YES   \x1e -- NO");
            D_8008DAE0 = func_80031500(D_800CEA50, 155, 100, 200, 60, 3);
        }
    } else if (pauseCheck(PAUSE_QUIT)) {
        if (task = D_8008DAE0) {
            fontTaskRender(task, D_80094BE8[0] + 1999);
        }
        if (buttons == BUTTON_CROSS) {
            D_8008DAEC = 10;
            D_8008DAF0 = 0;
            func_8002B000(6, 10);
        } else if (buttons == BUTTON_TRIANGLE) {
            fontTaskFree(&D_8008DAE0);
            pauseClear(PAUSE_QUIT);
            D_8008DAEC = 0;
            D_8008DAF0 = 0;
        }
    } else if (pauseCheck(PAUSE_CHECKPOINT)) {
        if (task = D_8008DADC) {
            fontTaskRender(task, D_80094BE8[0] + 1999);
        }
        if (save = buttons & BUTTON_SQUARE) {
            D_8008DAF0 = 1;
        }
        if (buttons & BUTTON_START) {
            pauseClear(PAUSE_CHECKPOINT);
            fontTaskFree(&D_8008DADC);
        }
        if (quit = buttons & BUTTON_SELECT) {
            D_8008DAE8 = 44;
        }
        if (quit || save) {
            D_8008DAEC = 10;
            D_8008DA88->unk04 = 1;
            D_8008DA90 = 0;
            func_8002B000(6, 10);
        }
    } else if (pauseCheck(PAUSE_WON)) {
        if (task = D_8008DADC) {
            fontTaskRender(task, D_80094BE8[0] + 1999);
        }
        D_8008DA90 = 0;
        D_8008DA88->unk04 = 1;
        if (buttons & BUTTON_SQUARE) {
            D_8008DAF0 = 1;
        }
        if (buttons & BUTTON_SQUARE || buttons & BUTTON_START) {
            D_8008DAEC = 10;
            func_8002B000(6, 10);
        }
    }
    if (D_8008DAEC && --D_8008DAEC == 0) {
        if (D_8008DAF0) {
            memCard(0);
        }
        if (pauseCheck(PAUSE_CHECKPOINT)) {
            pauseClear(PAUSE_CHECKPOINT);
            fontTaskFree(&D_8008DADC);
        } else if (pauseCheck(PAUSE_WON)) {
            pauseClear(PAUSE_WON);
            fontTaskFree(&D_8008DADC);
        } else if (pauseCheck(PAUSE_QUIT)) {
            pauseClear(PAUSE_QUIT);
            fontTaskFree(&D_8008DAE0);
        }
        roomSwitch(D_8008DAE8, 1);
    }
    D_8008DAD4 = buttons;
}

void pauseSound(void)
{
    if (D_8008DAE4 == 0) {
        PSX_midiVolumeMuteAll(100);
        PSX_sfxVolumeMuteAll(50);
        if (pauseCheck(PAUSE_DISC) == 0) {
            xaStop();
        }
        D_8008D8A4 = 1;
        D_8008DAE4 = 1;
    }
}

void unpauseSound(void)
{
    if (D_8008DAE4) {
        PSX_midiVolumeDeMuteAll(500);
        PSX_sfxVolumeDeMuteAll(500);
        D_8008DAE4 = 0;
    }
}

/* The pause screen has the room's instructions. The holes of the golf game share a text, and
   the number in it is written over. */
void messages(char *text, int buttons)
{
    switch (D_8008DA88->level) {
    case 28:
    case 29:
        D_8008DAE0 = func_80031500(SavHelpText, 50, 53, 400, 137, 1);
        break;
    case 30:
        D_8008DAE0 = func_80031500(Sav2HelpText, 50, 53, 400, 137, 1);
        break;
    case 0:
    case 1:
        D_8008DAE0 = func_80031500(BamHelpText, 50, 53, 400, 137, 1);
        break;
    case 4:
        D_8008DAE0 = func_80031500(WilHelpText, 50, 53, 400, 137, 1);
        break;
    case 27:
        D_8008DAE0 = func_80031500(RavHelpText, 50, 53, 400, 137, 1);
        break;
    case 31:
        D_8008DAE0 = func_80031500(StaHelpText, 50, 53, 400, 137, 1);
        break;
    case 2:
    case 3:
        D_8008DAE0 = func_80031500(CovHelpText, 50, 53, 400, 137, 1);
        break;
    case 26:
        D_8008DAE0 = func_80031500(NilHelpText, 50, 53, 400, 137, 1);
        break;
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
    case 23:
    case 24:
        D_8008DAE0 = func_80031500(JinHelpText, 50, 53, 400, 137, 1);
        break;
    case 33:
        D_8008DAE0 = func_80031500(WalHelpText, 50, 53, 400, 137, 1);
        break;
    case 34:
        D_8008DAE0 = func_80031500(Wal2HelpText, 50, 53, 400, 137, 1);
        break;
    case 25:
        D_8008DAE0 = func_80031500(MonHelpText, 50, 53, 400, 137, 1);
        break;
    case 32:
        D_8008DAE0 = func_80031500(VinHelpText, 50, 53, 400, 137, 1);
        break;
    case 16:
        D_8008DAE0 = func_80031500(GriHelpText, 50, 53, 400, 137, 1);
        break;
    case 17:
        D_8008DAE0 = func_80031500(GulHelpText, 50, 53, 400, 137, 1);
        break;
    case 5:
        memcpy(GeyAHelpText, "HOLE 1", 6);
        D_8008DAE0 = func_80031500(GeyAHelpText, 50, 53, 400, 137, 1);
        break;
    case 6:
        memcpy(GeyAHelpText, "HOLE 2", 6);
        D_8008DAE0 = func_80031500(GeyAHelpText, 50, 53, 400, 137, 1);
        break;
    case 7:
        memcpy(GeyAHelpText, "HOLE 3", 6);
        D_8008DAE0 = func_80031500(GeyAHelpText, 50, 53, 400, 137, 1);
        break;
    case 8:
        memcpy(GeyAHelpText, "HOLE 4", 6);
        D_8008DAE0 = func_80031500(GeyAHelpText, 50, 53, 400, 137, 1);
        break;
    case 9:
        memcpy(GeyAHelpText, "HOLE 5", 6);
        D_8008DAE0 = func_80031500(GeyAHelpText, 50, 53, 400, 137, 1);
        break;
    case 10:
        memcpy(GeyAHelpText, "HOLE 6", 6);
        D_8008DAE0 = func_80031500(GeyAHelpText, 50, 53, 400, 137, 1);
        break;
    case 11:
        memcpy(GeyAHelpText, "HOLE 7", 6);
        D_8008DAE0 = func_80031500(GeyAHelpText, 50, 53, 400, 137, 1);
        break;
    case 12:
        memcpy(GeyAHelpText, "HOLE 8", 6);
        D_8008DAE0 = func_80031500(GeyAHelpText, 50, 53, 400, 137, 1);
        break;
    case 13:
        memcpy(GeyAHelpText, "HOLE 9", 6);
        D_8008DAE0 = func_80031500(GeyAHelpText, 50, 53, 400, 137, 1);
        break;
    case 14:
    case 15:
        D_8008DAE0 = func_80031500(GeyAHelpText, 50, 53, 400, 137, 1);
        break;
    default:
        sprintf(text, "Game Paused                         Press START To Continue or SELECT to Quit");
        D_8008DAE0 = func_80031500(text, 200, 100, 135, 80, 1);
        break;
    }
}

/* Opens the memory card screens. The sound is shut down for them and started again after. */
int memCard(int load)
{
    int result;

    MemCardStart();
    SsEnd();
    SsQuit();
    result = loadsaveGame(load);
    MemCardStop();
    SsInit();
    SsSetTickMode(1);
    SsStart();
    RTA_videoInitModule();
    if (D_8008DA88->unk04 == 0) {
        stopLoadScreen();
        startLoadScreen();
    }
    return result;
}
