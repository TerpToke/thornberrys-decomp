/* The title menu: new game, load game or password. */

#include "menu/menu.h"

extern void demoRestartTimer(void);
extern int memCard(int a);

extern int D_8008DDA0;            /* frames until the choice is carried out, -1 if there is none */
extern int D_8008DDA4;            /* the buttons held last frame */
extern int D_8008DDA8;            /* the choice is to load a game */
extern short D_8008DDAC;          /* the password for a finished game was entered */
extern short D_8008DDB0;          /* and what that unlocks has been shown */
extern int D_8008DDB4;            /* the selected item, from 0 */
extern Actor *D_8008DDB8;         /* the menu, but nothing reads it */

void menuInit(Actor *actor)
{
    D_8008DDB8 = actor;
    D_8008DDB4 = 0;
    D_8008DDA0 = -1;
    turnLayerOff(1, 1);
    turnLayerOff(2, 1);
    turnLayerOff(3, 1);
    demoRestartTimer();
    D_8008DDB0 = 0;
    D_8008DA59 = 0;
    D_8008DA58 = 0;
    D_8008DDAC = 0;
}

void menuResponse(int message, Actor *actor)
{
    if (message == 9) {
        setRoomCam(3);
    }
}

void menuAI(Actor *actor)
{
    int buttons = readJoystick(0) & 0xFFFF;

    if (D_8008DA88->unk03 == 4) {
        buttons = 0;
    }
    if (D_8008DDA0 > 0 && --D_8008DDA0 == 0) {
        if (D_8008DDA8 == 0) {
            roomSwitch(44, 1);
        } else if (memCard(1)) {
            roomSwitch(44, 1);
        } else {
            roomSwitch(45, 1);
        }
    }
    if (buttons != D_8008DDA4 && D_8008DDA0 < 0) {
        switch (buttons) {
        case 0x20:
            PSX_sfxPlayR(0, 1, 60, 0, 80, 80);
            if (++D_8008DDB4 > 2) {
                D_8008DDB4 = 0;
            }
            setRoomCam(D_8008DDB4 + 1);
            turnLayerOff(1, 1);
            turnLayerOff(2, 1);
            turnLayerOff(3, 1);
            break;
        case 0x80:
            PSX_sfxPlayR(0, 1, 60, 0, 80, 80);
            if (--D_8008DDB4 < 0) {
                D_8008DDB4 = 2;
            }
            setRoomCam(D_8008DDB4 + 1);
            turnLayerOff(1, 1);
            turnLayerOff(2, 1);
            turnLayerOff(3, 1);
            break;
        case 0x4000:
            PSX_sfxPlayR(0, 0, 60, 0, 80, 80);
            switch (D_8008DDB4) {
            case 0:
                turnLayerOn(1, 1);
                D_8008DDA0 = 10;
                func_8002B000(6, 10);
                D_8008DDA8 = 0;
                D_8008DA59 = 0;
                D_8008DA58 = 0;
                break;
            case 1:
                turnLayerOn(2, 1);
                D_8008DDA0 = 10;
                func_8002B000(6, 10);
                D_8008DDA8 = 1;
                break;
            case 2:
                PSX_sfxPlayR(1, 9, 60, 0, 80, 80);
                turnLayerOn(3, 1);
                setRoomCam(4);
                D_8008DDA8 = 0;
                break;
            }
            break;
        }
    }
    D_8008DDA4 = buttons;
}

void menuExit(void)
{
}
