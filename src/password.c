/* The password screen. There is one actor for each of the four places in the password, with the
   place's number in unk66. seq is the picture it shows, 0 to 16. setRoomsFromPassword never accepts
   picture 16. */

#include "level.h"

extern int readJoystick(int pad);
extern int PSX_sfxIsPlaying(short voice);
extern void turnLayerOn(int group, int layer);
extern void turnLayerOff(int group, int layer);
extern void setRoomCam(int camera);
extern void roomSwitch(signed char room, unsigned char a);
extern void func_8002B000(int a, int b); /* probably fades the picture out */
extern int setRoomsFromPassword(unsigned char *password);

extern int D_8008DB68;              /* frames left of the wrong password sign */
extern int D_8008DB6C;              /* frames until the game starts */
extern short D_8008DB70;            /* voice that says the password is wrong */
extern int D_8008DB74;              /* the buttons held last frame */
extern int D_8008DB78;              /* the selected place, from 0 */
extern unsigned char D_8008DB7C[4]; /* the password */

void passwordInit(Actor *actor)
{
    Volume *volume = 0;

    do {
        volume = findVolume(volume, 4, "pass");
        if (pointInVolume(&volume->bounds, &actor->pos)) {
            actor->unk66 = volume->time;
            break;
        }
    } while (volume);
    goToSeq(actor, 0, -1, 0);
    actor->seq = 0;
    turnLayerOff(4, 4);
    turnLayerOff(4, 5);
    D_8008DB78 = 0;
    D_8008DB6C = -1;
    D_8008DB68 = -1;
    actor->flags |= 0x20;
}

void passwordResponse(void)
{
}

void passwordAI(Actor *actor)
{
    int buttons;

    if (D_8008DA88->unk03 != 4) {
        actor->flags |= 0x20;
        return;
    }
    actor->flags &= ~0x20;
    D_8008DB7C[actor->unk66] = actor->seq;
    goToSeq(actor, actor->seq, -1, 0);
    RTA_max3dPlaySequence(D_800C8AF8[actor->object], &actor->move, &actor->frame, &actor->unk4C);
    switch (D_8008DB78) {
    case 0:
        turnLayerOn(4, 1);
        turnLayerOn(4, 2);
        turnLayerOn(4, 3);
        break;
    case 1:
        turnLayerOff(4, 1);
        turnLayerOn(4, 2);
        turnLayerOn(4, 3);
        break;
    case 2:
        turnLayerOff(4, 1);
        turnLayerOff(4, 2);
        turnLayerOn(4, 3);
        break;
    case 3:
        turnLayerOff(4, 1);
        turnLayerOff(4, 2);
        turnLayerOff(4, 3);
        break;
    }
    if (actor->unk66 == D_8008DB78) {
        if (D_8008DB68 > 0) {
            D_8008DB68--;
        }
        if (D_8008DB68 == 0) {
            turnLayerOff(4, 4);
            D_8008DB68 = -1;
        }
        buttons = readJoystick(0) & 0xFFFF;
        if (buttons != D_8008DB74) {
            switch (buttons) {
            case 0x10:
                PSX_sfxPlayR(0, 1, 60, 0, 100, 100);
                actor->seq--;
                if ((short)actor->seq < 0) {
                    actor->seq = 16;
                }
                break;
            case 0x40:
                PSX_sfxPlayR(0, 1, 60, 0, 100, 100);
                actor->seq++;
                if (actor->seq > 16) {
                    actor->seq = 0;
                }
                break;
            case 0x80:
                PSX_sfxPlayR(0, 0, 60, 0, 100, 100);
                if (--D_8008DB78 < 0) {
                    D_8008DB78 = 0;
                }
                break;
            case 0x20:
                PSX_sfxPlayR(0, 0, 60, 0, 100, 100);
                if (++D_8008DB78 > 3) {
                    D_8008DB78 = 3;
                }
                break;
            case 0x4000:
                if (D_8008DB78 >= 3) {
                    turnLayerOn(4, 4);
                    if (!setRoomsFromPassword(D_8008DB7C)) {
                        D_8008DB68 = 10;
                        if (!PSX_sfxIsPlaying(D_8008DB70)) {
                            D_8008DB70 = PSX_sfxPlayR(1, 10, 60, 0, 100, 100);
                        }
                    } else {
                        PSX_sfxPlayR(0, 0, 60, 0, 100, 100);
                        D_8008DB6C = 10;
                        func_8002B000(6, 10);
                    }
                }
                break;
            case 0x1000:
                PSX_sfxPlayR(0, 1, 60, 0, 100, 100);
                turnLayerOn(4, 5);
                turnLayerOff(1, 1);
                turnLayerOff(2, 1);
                turnLayerOff(3, 1);
                setRoomCam(3);
                break;
            }
        }
        D_8008DB74 = buttons;
        if (D_8008DB6C > 0) {
            if (--D_8008DB6C == 0) {
                roomSwitch(44, 3);
            }
        }
    }
}

void passwordExit(void)
{
}
