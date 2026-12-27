/* The controllers themselves, through the console's library. See input.h. */

#include "input.h"

enum {
    PAD_FIND = 1,          /* what PadGetState says */
    PAD_FIND_CTP = 2,
    PAD_STABLE = 6
};

/* What the library fills in for a controller. */
typedef struct PadBuffer {
    unsigned char status;  /* 0 when there is one */
    unsigned char id;
    unsigned short buttons; /* a bit is 0 when the button is down */
    PadData data;          /* x and y of the right stick, then of the left */
} PadBuffer;

typedef struct PadHistory {
    char unk00[2];
    unsigned char motors[2]; /* 0x02, small, then big */
    unsigned char aligned; /* 0x04, the library knows which motor is which */
} PadHistory;

/* A way to turn real buttons into virtual ones. */
typedef int Translator[14];

extern unsigned char align[6];
extern unsigned short gNativeButtons[14];
extern Translator gDefaultEdgeTrans[4];
extern Translator gDefaultHoldTrans[4];
extern Translator gDefaultReleaseTrans[4];
extern PadHistory history[2];
extern PadBuffer padBuffer[2];

extern void *RTA_memSet(void *data, int value, unsigned int size);
extern void *RTA_memClear(void *data, unsigned int size);
extern int ResetCallback(void);
extern void PadInitDirect(void *pad1, void *pad2);
extern void PadStartCom(void);
extern int PadGetState(int port);
extern int PadInfoMode(int port, int term, int offset);
extern void PadSetAct(int port, unsigned char *data, int length);
extern int PadSetActAlign(int port, unsigned char *data);
extern void MemCardInit(int a);
extern void RTA_shockInitModule(void);
extern int demoHandleInput(int buttons);
extern int RTA_analog2digitalLeft(int queue);
extern int RTA_analog2digitalRight(int queue);

void RTA_clearPlayerVBs(int player);
void RTA_assignTranslatorToPlayer(int player, int kind, int *trans);
void RTA_assignDefaultTrans(int player, int set);
void RTA_resetAnalogOverideLeft(int player);
void RTA_resetAnalogOverideRight(int player);
int inputIsValidController(int pad);

void RTA_createPlayer(int player)
{
    Translator trans;
    unsigned char i;

    if (!(gPlayers[player].flags & 2)) {
        gPlayers[player].flags &= ~1;
        gPlayers[player].flags |= 2;
        for (i = 0; i < 14; i++) {
            trans[i] = 0;
        }
        RTA_clearPlayerVBs(player);
        RTA_assignTranslatorToPlayer(player, 0, (int *)trans);
        RTA_assignTranslatorToPlayer(player, 1, (int *)trans);
        RTA_assignTranslatorToPlayer(player, 2, (int *)trans);
    }
}

void RTA_clearPlayerVBs(int player)
{
    RTA_clearVBStruct(&gPlayers[player].vb);
}

void RTA_inputInitModuleNative(void)
{
    ResetCallback();
    RTA_memClear(padBuffer, sizeof(padBuffer));
    PadInitDirect(&padBuffer[0], &padBuffer[1]);
    MemCardInit(1);
    PadStartCom();
    RTA_memSet(gPlayers, 0, sizeof(gPlayers));
    gPlayers[0].flags |= 1;
    RTA_createPlayer(0);
    RTA_assignDefaultTrans(0, 0);
    gPlayers[0].native.buttons = 0;
    PadGetState(0x10);
    RTA_shockInitModule();
}

void RTA_assignDefaultTrans(int player, int set)
{
    RTA_assignTranslatorToPlayer(player, 0, gDefaultEdgeTrans[set]);
    RTA_assignTranslatorToPlayer(player, 1, gDefaultHoldTrans[set]);
    RTA_assignTranslatorToPlayer(player, 2, gDefaultReleaseTrans[set]);
    RTA_resetAnalogOverideLeft(player);
    RTA_resetAnalogOverideRight(player);
}

void RTA_assignTranslatorToPlayer(int player, int kind, int *trans)
{
    int *dest;
    unsigned char i;

    if (!(gPlayers[player].flags & 1)) {
        switch (kind) {
        case 0:
            dest = gPlayers[player].native.edge;
            break;
        case 1:
            dest = gPlayers[player].native.hold;
            break;
        case 2:
            dest = gPlayers[player].native.release;
            break;
        }
        for (i = 0; i < 14; i++) {
            dest[i] = trans[i];
        }
    }
}

void RTA_resetAnalogOverideLeft(int player)
{
    gPlayers[player].flags &= ~0x20;
}

void RTA_resetAnalogOverideRight(int player)
{
    gPlayers[player].flags &= ~0x10;
}

void RTA_setAnalogOverideLeft(int player)
{
    gPlayers[player].flags |= 0x20;
}

void RTA_setAnalogOverideRight(int player)
{
    gPlayers[player].flags |= 0x10;
}

void RTA_updatePlayerVBs(unsigned char player)
{
    unsigned int pad = player;
    VirtualButtons *vb = &gPlayers[player].vb;
    unsigned short *old = &gPlayers[player].native.buttons;
    NativePlayer *native = &gPlayers[player].native;
    unsigned short buttons;
    unsigned short i;

    RTA_clearPlayerVBs(player);
    if (!inputIsValidController(pad)) {
        vb->edge |= 0x80;
        vb->hold |= 0x80;
        return;
    }
    switch (PadInfoMode(player << 4, 1, 0)) {
    case 5:
        native->data = padBuffer[pad].data;
        native->type = 5;
        break;
    case 7:
        native->data.bytes[0] = padBuffer[pad].data.bytes[2];
        native->data.bytes[1] = padBuffer[pad].data.bytes[3];
        native->data.bytes[2] = padBuffer[pad].data.bytes[0];
        native->data.bytes[3] = padBuffer[pad].data.bytes[1];
        native->type = 7;
        break;
    case 1:
    case 2:
    case 6:
        break;
    default:
        native->type = 0;
        break;
    }
    buttons = ~padBuffer[pad].buttons;
    buttons = demoHandleInput(buttons);
    if ((gPlayers[player].flags & 0x10) && !(buttons & 0xF000)) {
        buttons |= (unsigned short)RTA_analog2digitalRight(player);
    }
    if ((gPlayers[player].flags & 0x20) && !(buttons & 0xF0)) {
        buttons |= (unsigned short)RTA_analog2digitalLeft(player);
    }
    for (i = 0; (int)i < 14; i++) {
        if (buttons & gNativeButtons[i]) {
            if (*old & gNativeButtons[i]) {
                vb->hold |= native->hold[i];
            } else {
                vb->edge |= native->edge[i];
            }
        } else if (*old & gNativeButtons[i]) {
            vb->release |= native->release[i];
        }
    }
    vb->any = vb->release | (vb->edge | vb->hold);
    *old = buttons;
}

int inputIsValidController(int pad)
{
    int mode;
    int valid;
    int port;

    if (padBuffer[pad].status != 0) {
        history[pad].aligned = 0;
        return 0;
    }
    port = pad << 4;
    if (PadGetState(port) == PAD_FIND) {
        history[pad].aligned = 0;
    }
    if (PadInfoMode(port, 2, 0) != 0) {
        mode = PadInfoMode(port, 2, 0);
        if (mode == 7 || mode == 4) {
            valid = 1;
        } else {
            valid = 0;
            history[pad].aligned = 0;
        }
    } else if (PadInfoMode(port, 1, 0) == 4) {
        valid = 1;
    } else {
        valid = 0;
        history[pad].aligned = 0;
    }
    return valid;
}

int RTA_getControllerValue(int pad)
{
    if (!inputIsValidController(pad)) {
        return 0;
    }
    return ~padBuffer[pad].buttons;
}

/* The motors are always set for the first controller. */
void RTA_inputVibrateController(unsigned char big, unsigned char small, int pad)
{
    int state = PadGetState(pad << 4);

    if (state != 0) {
        history[pad].motors[0] = small;
        history[pad].motors[1] = big;
        if (state == PAD_FIND) {
            history[pad].aligned = 0;
        }
        if (history[pad].aligned == 0) {
            PadSetAct(0, history[pad].motors, 2);
            if (state == PAD_FIND_CTP) {
                history[pad].aligned = 1;
            }
            if (state == PAD_STABLE) {
                if (PadSetActAlign(0, align)) {
                    history[pad].aligned = 1;
                }
            }
        }
    }
}
