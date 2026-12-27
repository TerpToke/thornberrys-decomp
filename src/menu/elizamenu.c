/* The country maps and the Comvee: Eliza in the Comvee, the choice of country and the places on
   each map. */

#define ACTOR_DATA \
    int unkA4; \
    int unkA8; \
    char unkAC; \
    char unkAD; \
    char unkAE; \
    int unkB0;

#include "menu/menu.h"

extern int PSX_sfxIsPlaying(short voice);
extern void PSX_sfxStop(short voice);
extern int RTA_getVirtualButtons(int pad);
extern void RTA_getVirtualAxis(int pad, int *x, int *y);
extern void RTA_assignDefaultTrans(int a, int b);
extern int RTA_getYawToTarget(Actor *actor, Vector *target);
extern int findDistance(Vector *a, Vector *b);
extern int getTime(void);
extern void walk(Actor *actor);

extern int D_8008D924;           /* the country named last, from 0 */
extern unsigned short D_8008DA90;
extern int D_8008DAB0;
extern unsigned char D_8008DD64; /* the place named last, so it is only said once */
extern short D_8008DD66;         /* voice that names a part of the Comvee */
extern short D_8008DD68;         /* voice that names a place on the map */
extern int D_8008DD6C;           /* the selected country, from 0 */
extern int D_8008DD70;           /* frames until buttons are read */
extern unsigned char D_8008DD74; /* which part of the Comvee was named last */
extern int D_8008DD78;           /* the buttons held last frame */
extern int D_8008DD7C;           /* the photo being shown, from 1 */
extern short D_8008DD80;         /* voice that names a country */
extern Actor *D_8008DD84;        /* Eliza */
extern unsigned int D_8008DD88;  /* frames into leaving, or into a photo */
extern int D_8008DD94;           /* the selected country, for the pins */
extern int D_8008DE48;
extern int D_801F9074[];         /* the name to show for each country */
extern int D_801F9098[];         /* the map level of each country */

void func_801F7710(int buttons);
void automaticEliza(Actor *actor);
void roomSelect(Actor *actor, int buttons);
int getNextPicCam(int number);

void lev2Init(Actor *actor)
{
    Volume *volume;

    actor->seq = 0;
    actor->heading = 0;
    goToSeq(actor, 0, -1, 0);
    actor->flags |= 0x20;
    volume = findVolume(0, 4, "room");
    turnLayerOff(1, 6);
    turnLayerOff(1, 7);
    if (D_8008DA58 & (unsigned char)(1 << volume->time)) {
        turnLayerOff(1, 5);
    } else {
        findVolume(0, 4, "room")->unk30 |= 0x10;
    }
    D_8008DD64 = 0;
}

/* Names the place Eliza is at, and remembers its level for her. */
void lev2Response(int message, Actor *actor)
{
    readJoystick(0);
    turnLayerOff(1, 1);
    turnLayerOff(1, 2);
    turnLayerOff(1, 3);
    if (message) {
        turnLayerOn(1, message);
    } else {
        turnLayerOn(1, 1);
    }
    switch (D_8008DA88->level) {
    case 37:
        if (!PSX_sfxIsPlaying(D_8008DD68) && message == 0 && D_8008DD64 != 1) {
            D_8008DD68 = PSX_sfxPlayR(1, 3, 60, 0, 80, 80);
            D_8008DD64 = 1;
            D_8008DD84->unk62 = 0;
        } else if (!PSX_sfxIsPlaying(D_8008DD68) && message == 2 && D_8008DD64 != 2) {
            D_8008DD68 = PSX_sfxPlayR(1, 1, 60, 0, 80, 80);
            D_8008DD64 = 2;
            D_8008DD84->unk62 = 31;
        } else if (!PSX_sfxIsPlaying(D_8008DD68) && message == 3 && D_8008DD64 != 3) {
            D_8008DD68 = PSX_sfxPlayR(1, 0, 60, 0, 80, 80);
            D_8008DD64 = 3;
            D_8008DD84->unk62 = 2;
        }
        break;
    case 38:
        if (!PSX_sfxIsPlaying(D_8008DD68) && message == 0 && D_8008DD64 != 1) {
            D_8008DD68 = PSX_sfxPlayR(1, 0, 60, 0, 80, 80);
            D_8008DD64 = 1;
            D_8008DD84->unk62 = 0;
        } else if (!PSX_sfxIsPlaying(D_8008DD68) && message == 2 && D_8008DD64 != 2) {
            D_8008DD68 = PSX_sfxPlayR(1, 1, 60, 0, 80, 80);
            D_8008DD64 = 2;
            D_8008DD84->unk62 = 33;
        } else if (!PSX_sfxIsPlaying(D_8008DD68) && message == 3 && D_8008DD64 != 3) {
            D_8008DD68 = PSX_sfxPlayR(1, 2, 60, 0, 80, 80);
            D_8008DD64 = 3;
            D_8008DD84->unk62 = 25;
        }
        break;
    case 39:
        if (!PSX_sfxIsPlaying(D_8008DD68) && message == 0 && D_8008DD64 != 1) {
            D_8008DD68 = PSX_sfxPlayR(1, 0, 60, 0, 80, 80);
            D_8008DD64 = 1;
            D_8008DD84->unk62 = 0;
        } else if (!PSX_sfxIsPlaying(D_8008DD68) && message == 2 && D_8008DD64 != 2) {
            D_8008DD68 = PSX_sfxPlayR(1, 1, 60, 0, 80, 80);
            D_8008DD64 = 2;
            D_8008DD84->unk62 = 4;
        } else if (!PSX_sfxIsPlaying(D_8008DD68) && message == 3 && D_8008DD64 != 3) {
            D_8008DD68 = PSX_sfxPlayR(1, 2, 60, 0, 80, 80);
            D_8008DD64 = 3;
            D_8008DD84->unk62 = 27;
        }
        break;
    case 40:
        if (!PSX_sfxIsPlaying(D_8008DD68) && message == 0 && D_8008DD64 != 1) {
            D_8008DD68 = PSX_sfxPlayR(1, 0, 60, 0, 80, 80);
            D_8008DD64 = 1;
            D_8008DD84->unk62 = 0;
        } else if (!PSX_sfxIsPlaying(D_8008DD68) && message == 2 && D_8008DD64 != 2) {
            D_8008DD68 = PSX_sfxPlayR(1, 1, 60, 0, 80, 80);
            D_8008DD64 = 2;
            D_8008DD84->unk62 = 32;
        } else if (!PSX_sfxIsPlaying(D_8008DD68) && message == 3 && D_8008DD64 != 3) {
            D_8008DD68 = PSX_sfxPlayR(1, 2, 60, 0, 80, 80);
            D_8008DD64 = 3;
            D_8008DD84->unk62 = 16;
        }
        break;
    case 41:
        if (!PSX_sfxIsPlaying(D_8008DD68) && message == 0 && D_8008DD64 != 1) {
            D_8008DD68 = PSX_sfxPlayR(1, 0, 60, 0, 80, 80);
            D_8008DD64 = 1;
            D_8008DD84->unk62 = 0;
        } else if (!PSX_sfxIsPlaying(D_8008DD68) && message == 2 && D_8008DD64 != 2) {
            D_8008DD68 = PSX_sfxPlayR(1, 1, 60, 0, 80, 80);
            D_8008DD64 = 2;
            D_8008DD84->unk62 = 26;
        } else if (!PSX_sfxIsPlaying(D_8008DD68) && message == 3 && D_8008DD64 != 3) {
            D_8008DD68 = PSX_sfxPlayR(1, 2, 60, 0, 80, 80);
            D_8008DD64 = 3;
            D_8008DD84->unk62 = 18;
        }
        break;
    case 42:
        if (!PSX_sfxIsPlaying(D_8008DD68) && message == 0 && D_8008DD64 != 1) {
            D_8008DD68 = PSX_sfxPlayR(1, 0, 60, 0, 80, 80);
            D_8008DD64 = 1;
            D_8008DD84->unk62 = 0;
        } else if (!PSX_sfxIsPlaying(D_8008DD68) && message == 2 && D_8008DD64 != 2) {
            D_8008DD68 = PSX_sfxPlayR(1, 1, 60, 0, 80, 80);
            D_8008DD64 = 2;
            D_8008DD84->unk62 = 17;
        } else if (!PSX_sfxIsPlaying(D_8008DD68) && message == 3 && D_8008DD64 != 3) {
            D_8008DD68 = PSX_sfxPlayR(1, 2, 60, 0, 80, 80);
            D_8008DD64 = 3;
            D_8008DD84->unk62 = 5;
        }
        break;
    case 43:
        if (!PSX_sfxIsPlaying(D_8008DD68) && message == 0 && D_8008DD64 != 1) {
            D_8008DD68 = PSX_sfxPlayR(1, 0, 60, 0, 80, 80);
            D_8008DD64 = 1;
            D_8008DD84->unk62 = 0;
        } else if (!PSX_sfxIsPlaying(D_8008DD68) && message == 2 && D_8008DD64 != 2) {
            D_8008DD68 = PSX_sfxPlayR(1, 1, 61, 0, 80, 80);
            D_8008DD64 = 2;
            D_8008DD84->unk62 = 28;
        } else if (!PSX_sfxIsPlaying(D_8008DD68) && message == 3 && D_8008DD64 != 3) {
            D_8008DD68 = PSX_sfxPlayR(1, 2, 60, 0, 80, 80);
            D_8008DD64 = 3;
            D_8008DD84->unk62 = 43;
        }
        break;
    }
}

void lev2AI(Actor *actor)
{
    RTA_max3dPlaySequence(D_800C8AF8[actor->object], &actor->move, &actor->frame, &actor->unk4C);
}

void lev2Exit(void)
{
}

void elizaMenuInit(Actor *actor)
{
    if (actor->unk42) {
        D_8008DA90 = 0;
        D_8008DD84 = actor;
        actor->heading = 2048;
        goToSeq(actor, 0, -1, 0);
        actor->seq = 1;
        actor->unk62 = 1;
        actor->flags |= 0x10001000;
        actor->unkA4 = 0;
        actor->unkAC = 0;
        actor->unkAE = 0;
        RTA_assignDefaultTrans(0, 1);
        D_8008DD70 = 10;
        D_8008DD88 = 0;
        D_8008DA88->unk21 = 0;
        D_8008DA88->unk22 = 0;
        D_8008DA88->unk23 = 0;
        D_8008DA88->unk24 = 0;
        D_8008DA88->unk26 = 1;
        D_8008DE48 = 0;
        if ((D_8008DA88->unk03 == 1 && D_8008DA88->level == 36) || D_8008DA88->level == 44) {
            RTA_cameraSetFOV(192);
        } else {
            RTA_cameraSetFOV(440);
        }
        D_8008DD6C = 0;
        if (D_8008DA88->level == 44) {
            D_8008DAB0 = 80;
        }
    }
}

void elizaMenuResponse(int message, Actor *actor)
{
    if (message == 8 && actor->seq != 8) {
        actor->unkB0 = getTime();
        actor->seq = 8;
    }
    if (message == 1) {
        actor->seq = 9;
    }
    if (message == 2) {
        actor->seq = 1;
    }
    if (message == 9) {
        actor->seq = 1;
        goToSeq(actor, 0, -1, 0);
    }
}

/* seq: 1 stands, 2 walks and 5 stops. 9 chooses a country, 10 leaves for it, 11 is the sound
   settings, 12 shows the photos, 13 leaves for the credits, 14 leaves a map and 15 goes back to the
   title menu. unk62 is the level she is standing at, and unk66 the country's map. */
void elizaMenuAI(Actor *actor)
{
    int x;
    int y;
    Vector target;
    int buttons;
    int pressed;
    short distance;
    short turn;

    if (--D_8008DD70 < 0) {
        D_8008DD70 = 0;
    }
    if (actor->seq != 9 && actor->seq != 10 && actor->seq != 11 && actor->seq != 12 && actor->seq != 13) {
        y = 0;
        x = 0;
        RTA_getVirtualAxis(1, &x, &y);
        buttons = RTA_getVirtualButtons(1);
        pressed = readJoystick(0) & 0xFFFF;
        if (D_8008DA88->level != 44 && D_8008DD70 == 0 && actor->seq != 14) {
            if (pressed == 0x1000) {
                D_8008DD88 = 0;
                actor->seq = 14;
                actor->unk62 = 44;
                func_801F7710(pressed);
            } else if (pressed == 0x4000 && actor->unk62 != 0) {
                if (actor->unk62 == 43) {
                    actor->unk62 = 0;
                }
                D_8008DD88 = 0;
                actor->seq = 14;
                func_801F7710(pressed);
            }
        } else {
            turnLayerOff(2, 1);
            turnLayerOff(2, 2);
            findVolume(0, 4, "map");
            if (D_8008DA88->unk03 == 1 && !PSX_sfxIsPlaying(D_8008DD66) && D_8008DD74 != 2) {
                D_8008DD66 = PSX_sfxPlayR(1, 11, 60, 0, 80, 80);
                D_8008DD74 = 2;
            }
            if (D_8008DA88->unk03 == 1 && pressed == 0x4000 && actor->seq == 1 && D_8008DD70 == 0) {
                actor->seq = 9;
                PSX_sfxPlayR(0, 1, 60, 0, 80, 80);
                D_8008DD78 = 0x4000;
            }
            if (pointInVolume(&findVolume(0, 4, "sound")->bounds, &actor->pos)) {
                if (!PSX_sfxIsPlaying(D_8008DD66) && D_8008DD74 != 1) {
                    D_8008DD66 = PSX_sfxPlayR(1, 7, 60, 0, 80, 80);
                    D_8008DD74 = 1;
                }
                turnLayerOff(2, 2);
                turnLayerOn(2, 1);
                if (buttons & 0x400 && actor->seq == 1) {
                    PSX_sfxPlayR(0, 1, 60, 0, 80, 80);
                    actor->seq = 11;
                }
            }
            if (pointInVolume(&findVolume(0, 4, "pictures")->bounds, &actor->pos)) {
                if (!PSX_sfxIsPlaying(D_8008DD66) && D_8008DD74 != 2) {
                    D_8008DD66 = PSX_sfxPlayR(1, 12, 60, 0, 120, 120);
                    D_8008DD74 = 2;
                }
                if (pressed == 0x4000 && actor->seq == 1) {
                    PSX_sfxPlayR(0, 1, 60, 0, 80, 80);
                    actor->seq = 12;
                    D_8008DD88 = 0;
                    D_8008DD7C = 0;
                }
            }
            if (pointInVolume(&findVolume(0, 4, "credits")->bounds, &actor->pos)) {
                if (!PSX_sfxIsPlaying(D_8008DD66) && D_8008DD74 != 2) {
                    D_8008DD66 = PSX_sfxPlayR(1, 8, 60, 0, 80, 80);
                    D_8008DD74 = 2;
                }
                turnLayerOff(2, 1);
                turnLayerOn(2, 2);
                if (pressed == 0x4000 && actor->seq == 1) {
                    PSX_sfxPlayR(0, 1, 60, 0, 80, 80);
                    actor->seq = 13;
                    D_8008DD88 = 0;
                }
            }
        }
        if (buttons & 1) {
            if (buttons & 2) {
                y = -2896;
                x = 2896;
            } else if (buttons & 8) {
                y = -2896;
                x = -2896;
            } else {
                y = -4096;
                x = 0;
            }
        } else if (buttons & 4) {
            if (buttons & 2) {
                y = 2896;
                x = 2896;
            } else if (buttons & 8) {
                y = 2896;
                x = -2896;
            } else {
                y = 4096;
                x = 0;
            }
        } else if (buttons & 2) {
            y = 0;
            x = 4096;
        } else if (buttons & 8) {
            y = 0;
            x = -4096;
        }
        target = actor->pos;
        target.x += x;
        target.z += y;
        distance = findDistance(&actor->pos, &target);
        if (distance > 0) {
            turn = -RTA_getYawToTarget(actor, &target);
        } else {
            turn = 0;
        }
        automaticEliza(actor);
    }
    RTA_max3dPlaySequence(D_800C8AF8[actor->object], &actor->move, &actor->frame, &actor->unk4C);
    actor->flags &= ~0x20;
    buttons = readJoystick(0) & 0xFFFF;
    if (buttons == 0x1000 && D_8008DD78 != buttons && actor->seq != 9 && actor->seq != 11 && actor->seq != 12) {
        PSX_sfxPlayR(0, 1, 60, 0, 80, 80);
        actor->seq = 15;
        D_8008DD88 = 0;
    }
    switch (actor->seq) {
    case 11:
        actor->flags |= 0x20;
        if (D_8008DA88->unk03 != 5) {
            D_8008DAB0 = 60;
            setRoomCam(5);
            RTA_cameraSetFOV(440);
        }
        if (buttons & 0x1000 && D_8008DD78 != buttons) {
            PSX_sfxPlayR(0, 1, 60, 0, 80, 80);
            actor->seq = 1;
            D_8008DAB0 = 80;
            setRoomCam(2);
            RTA_cameraSetFOV(192);
        }
        break;
    case 9:
        roomSelect(actor, buttons);
        actor->flags |= 0x20;
        if (D_8008DA88->unk03 != 4) {
            D_8008DAB0 = 60;
            setRoomCam(4);
        }
        if (buttons == 0x1000 && D_8008DD78 != buttons) {
            PSX_sfxPlayR(0, 1, 60, 0, 80, 80);
            actor->seq = 1;
            D_8008DAB0 = 80;
            setRoomCam(1);
        } else if (buttons == 0x4000 && D_8008DD78 != buttons) {
            PSX_sfxPlayR(0, 0, 60, 0, 80, 80);
            actor->seq = 10;
            D_8008DD88 = 0;
        }
        break;
    case 12:
        if (buttons && D_8008DD78 != buttons) {
            D_8008DD88 = 0;
        }
        if (buttons == 0x1000 && D_8008DD78 != buttons) {
            PSX_sfxPlayR(0, 1, 60, 0, 80, 80);
            D_8008DD7C = passwordToPictCount();
        }
        if (D_8008DD88 % 120 == 0) {
            if (++D_8008DD7C > passwordToPictCount()) {
                actor->seq = 1;
                setRoomCam(3);
                D_8008DD88 = 0;
            } else {
                PSX_sfxPlayR(0, 1, 60, 0, 80, 80);
                setRoomCam(getNextPicCam(D_8008DD7C) + 6);
            }
        }
        D_8008DD88++;
        break;
    case 10:
        switch (++D_8008DD88) {
        case 1:
            func_8002B000(6, 10);
            break;
        case 11:
            roomSwitch(actor->unk66, 1);
            break;
        }
        break;
    case 14:
        switch (++D_8008DD88) {
        case 1:
            func_8002B000(6, 10);
            break;
        case 11:
            roomSwitch(actor->unk62, 1);
            break;
        }
        break;
    case 13:
        switch (++D_8008DD88) {
        case 1:
            func_8002B000(6, 10);
            break;
        case 11:
            D_8008DA88->unk04 = 1;
            roomSwitch(44, 1);
            break;
        }
        break;
    case 15:
        switch (++D_8008DD88) {
        case 1:
            func_8002B000(6, 10);
            break;
        case 11:
            RTA_cameraSetFOV(440);
            roomSwitch(45, 1);
            break;
        }
        break;
    case 1:
        goToSeq(actor, 0, -1, 1);
        if (distance > 1501) {
            actor->seq = 2;
            goToSeq(actor, 2, -1, 0);
        } else if (distance > 0) {
            actor->heading += turn;
            actor->heading &= 0xFFF;
        }
        break;
    case 2:
        actor->heading += turn;
        actor->heading &= 0xFFF;
        if (distance > 1500) {
            goToSeq(actor, 2, -1, 1);
        } else {
            actor->seq = 5;
        }
        break;
    case 5:
        if (goToSeq(actor, 0, -1, 0)) {
            actor->seq = 1;
        }
        break;
    }
    D_8008DD78 = buttons;
    walk(actor);
}

/* Plays the country's sound when leaving its map. The linker map, from an older build, has no such
   function, so its name is unknown. */
void func_801F7710(int buttons)
{
    if (buttons == 0x4000 || buttons == 0x1000) {
        switch (D_8008DA88->level) {
        case 37:
            PSX_sfxPlayR(0, 3, 60, 0, 80, 80);
            break;
        case 38:
            PSX_sfxPlayR(0, 4, 60, 0, 80, 80);
            break;
        case 39:
            PSX_sfxPlayR(0, 2, 60, 0, 80, 80);
            break;
        case 40:
            PSX_sfxPlayR(0, 2, 60, 0, 80, 80);
            break;
        case 41:
            PSX_sfxPlayR(0, 0, 60, 0, 80, 80);
            break;
        case 42:
            PSX_sfxPlayR(0, 0, 60, 0, 80, 80);
            break;
        case 43:
            PSX_sfxPlayR(0, 4, 60, 0, 80, 80);
            break;
        }
    }
}

/* Tells the names on the map which place Eliza is at. */
void automaticEliza(Actor *actor)
{
    Volume *volume;
    Actor *name;
    int found;

    if ((D_8008DA88->unk03 == 1 && D_8008DA88->level == 36) || D_8008DA88->level == 44) {
        RTA_cameraSetFOV(192);
    } else {
        RTA_cameraSetFOV(440);
    }
    volume = findVolume(0, 4, "name");
    found = 0;
    while (volume) {
        if (pointInVolume(&volume->bounds, &actor->pos)) {
            name = findCharacter(0, "lev2");
            while (name) {
                name->response((unsigned char)volume->time, name);
                name = findCharacter(name, "lev2");
                found = 1;
            }
        }
        volume = findVolume(volume, 4, "name");
    }
    if (!found) {
        for (name = findCharacter(0, "lev2"); name; name = findCharacter(name, "lev2")) {
            name->response(0, name);
        }
    }
}

void roomSelect(Actor *actor, int buttons)
{
    int i;

    if (buttons & 0x80 && D_8008DD78 != buttons) {
        if (--D_8008DD6C < 0) {
            D_8008DD6C = 6;
        }
    } else if (buttons & 0x20 && D_8008DD78 != buttons) {
        if (++D_8008DD6C > 6) {
            D_8008DD6C = 0;
        }
    }
    switch (D_8008DD6C) {
    case 0:
        if (D_8008D924 != 0) {
            if (PSX_sfxIsPlaying(D_8008DD80)) {
                PSX_sfxStop(D_8008DD80);
            }
            D_8008DD80 = PSX_sfxPlayR(1, 1, 60, 0, 100, 100);
        }
        D_8008D924 = 0;
        break;
    case 1:
        if (D_8008D924 != 1) {
            if (PSX_sfxIsPlaying(D_8008DD80)) {
                PSX_sfxStop(D_8008DD80);
            }
            D_8008DD80 = PSX_sfxPlayR(1, 5, 60, 0, 100, 100);
        }
        D_8008D924 = 1;
        break;
    case 2:
        if (D_8008D924 != 2) {
            if (PSX_sfxIsPlaying(D_8008DD80)) {
                PSX_sfxStop(D_8008DD80);
            }
            D_8008DD80 = PSX_sfxPlayR(1, 2, 60, 0, 100, 100);
        }
        D_8008D924 = 2;
        break;
    case 3:
        if (D_8008D924 != 3) {
            if (PSX_sfxIsPlaying(D_8008DD80)) {
                PSX_sfxStop(D_8008DD80);
            }
            D_8008DD80 = PSX_sfxPlayR(1, 3, 60, 0, 100, 100);
        }
        D_8008D924 = 3;
        break;
    case 4:
        if (D_8008D924 != 4) {
            if (PSX_sfxIsPlaying(D_8008DD80)) {
                PSX_sfxStop(D_8008DD80);
            }
            D_8008DD80 = PSX_sfxPlayR(1, 4, 60, 0, 100, 100);
        }
        D_8008D924 = 4;
        break;
    case 5:
        if (D_8008D924 != 5) {
            if (PSX_sfxIsPlaying(D_8008DD80)) {
                PSX_sfxStop(D_8008DD80);
            }
            D_8008DD80 = PSX_sfxPlayR(1, 0, 60, 0, 100, 100);
        }
        D_8008D924 = 5;
        break;
    case 6:
        if (D_8008D924 != 6) {
            if (PSX_sfxIsPlaying(D_8008DD80)) {
                PSX_sfxStop(D_8008DD80);
            }
            D_8008DD80 = PSX_sfxPlayR(1, 6, 60, 0, 100, 100);
        }
        D_8008D924 = 6;
        break;
    }
    actor->unk66 = D_801F9098[D_8008DD6C];
    D_8008DD94 = D_8008DD6C;
    for (i = 1; i < 8; i++) {
        turnLayerOff(4, i);
    }
    turnLayerOn(4, D_801F9074[D_8008DD6C]);
}

/* Finds the camera of a photo, by counting the finished chapters up to it. */
int getNextPicCam(int number)
{
    int count = 0;
    int i;

    for (i = 0; i < 7; i++) {
        if (D_8008DA58 >> i & 1) {
            count++;
            if (number == count) {
                break;
            }
        }
    }
    if (i != 7) {
        return i;
    }
    for (i = 0; i < 7; i++) {
        if (D_8008DA59 >> i & 1) {
            count++;
            if (number == count) {
                break;
            }
        }
    }
    if (i != 7) {
        return i + 7;
    }
    return -1;
}

void elizaMenuExit(void)
{
}
