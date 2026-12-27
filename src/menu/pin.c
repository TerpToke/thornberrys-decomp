/* The Comvee's pins, sound settings and photos: the pin on each country of the map, the marks on
   the volume and vibration controls, and the photo of each finished chapter. */

#include "menu/menu.h"

extern void PSX_cdMasterVolumeSet(short left, short right);
extern void PSX_sfxMasterVolumeSet(short left, short right);
extern void PSX_midiMasterVolumeSet(short left, short right);
extern void RTA_shockServiceON(void);
extern void RTA_shockServiceOFF(void);

extern int D_8008D928;           /* the selected control: effects, music or vibration */
extern signed char D_8008D948;   /* effects volume, 0 to 9 */
extern signed char D_8008D949;   /* music volume, 0 to 9 */
extern signed char D_8008D94A;   /* vibration is on */
extern Actor *D_8008DD84;        /* Eliza in the Comvee */
extern int D_8008DD8C;           /* the buttons held last frame */
extern int D_8008DD90;           /* the buttons held now */
extern int D_8008DD94;           /* the selected country */
extern Actor *D_8008DD98;        /* the last pin, but nothing reads it */
extern int D_8008DD9C;           /* photos shown so far */

/* unk66 is the pin's country. */
void pinInit(Actor *actor)
{
    D_8008DD98 = actor;
    actor->seq = 0;
    actor->heading = 0;
    if (pointInVolume(&findVolume(0, 4, "aus")->bounds, &actor->pos)) {
        actor->unk66 = 6;
    }
    if (pointInVolume(&findVolume(0, 4, "bel")->bounds, &actor->pos)) {
        actor->unk66 = 1;
    }
    if (pointInVolume(&findVolume(0, 4, "col")->bounds, &actor->pos)) {
        actor->unk66 = 2;
    }
    if (pointInVolume(&findVolume(0, 4, "egy")->bounds, &actor->pos)) {
        actor->unk66 = 4;
    }
    if (pointInVolume(&findVolume(0, 4, "ice")->bounds, &actor->pos)) {
        actor->unk66 = 3;
    }
    if (pointInVolume(&findVolume(0, 4, "ken")->bounds, &actor->pos)) {
        actor->unk66 = 5;
    }
    if (pointInVolume(&findVolume(0, 4, "van")->bounds, &actor->pos)) {
        actor->unk66 = 0;
        actor->seq = 1;
        D_8008DD94 = 0;
        goToSeq(actor, 1, -1, 0);
    } else {
        goToSeq(actor, 0, -1, 0);
    }
}

void pinResponse(void)
{
}

void pinAI(Actor *actor)
{
    RTA_max3dPlaySequence(D_800C8AF8[actor->object], &actor->move, &actor->frame, &actor->unk4C);
    if (D_8008DA88->unk03 == 4) {
        actor->flags &= ~0x20;
    } else {
        actor->flags |= 0x20;
    }
    if (D_8008DD94 == actor->unk66) {
        actor->seq = 1;
        goToSeq(actor, 1, -1, 0);
    } else {
        actor->seq = 0;
        goToSeq(actor, 0, -1, 0);
    }
}

void pinExit(void)
{
}

/* unkA4 is the control the mark belongs to, and unkAC the setting it stands for. */
void gaugeInit(Actor *actor)
{
    Volume *volume;

    actor->heading = 0;
    actor->flags |= 0x100000;
    volume = findVolume(0, 4, "gauge");
    do {
        if (pointInVolume(&volume->bounds, &actor->pos)) {
            break;
        }
        volume = findVolume(volume, 4, "gauge");
    } while (volume);
    actor->unkA4 = volume->time;
    actor->unkAC = volume->unk50;
    goToSeq(actor, 0, -1, 0);
}

void gaugeResponse(void)
{
}

void gaugeAI(Actor *actor)
{
    PSX_cdMasterVolumeSet(D_8008D948 * 14, D_8008D948 * 14);
    PSX_sfxMasterVolumeSet(D_8008D948 * 14, D_8008D948 * 14);
    PSX_midiMasterVolumeSet(D_8008D949 * 14, D_8008D949 * 14);
    if (D_8008DD84->seq == 11) {
        RTA_max3dPlaySequence(D_800C8AF8[actor->object], &actor->move, &actor->frame, &actor->unk4C);
        if (actor->unkA4 == D_8008D928) {
            goToSeq(actor, 1, -1, 0);
        } else {
            goToSeq(actor, 0, -1, 0);
        }
        switch (actor->unkA4) {
        case 1:
            if (actor->unkAC != D_8008D949) {
                actor->seq = 0;
            } else {
                actor->seq = 1;
            }
            break;
        case 0:
            if (actor->unkAC != D_8008D948) {
                actor->seq = 0;
            } else {
                actor->seq = 1;
            }
            break;
        case 2:
            if (actor->unkAC != D_8008D94A) {
                actor->seq = 0;
            } else {
                actor->seq = 1;
            }
            break;
        }
        switch (actor->seq) {
        case 1:
            actor->flags &= ~0x20;
            break;
        case 0:
            actor->flags |= 0x20;
            break;
        }
        /* The first mark handles the buttons for all of them. */
        if (actor->unkA4 == 0 && actor->unkAC == 0) {
            D_8008DD90 = readJoystick(0) & 0xFFFF;
            if (D_8008DD90 & 0x20 && D_8008DD90 != D_8008DD8C) {
                switch (D_8008D928) {
                case 0:
                    PSX_sfxPlayR(1, 7, 60, 0, 100, 100);
                    D_8008D948++;
                    if (D_8008D948 > 9) {
                        D_8008D948 = 9;
                    }
                    break;
                case 1:
                    PSX_sfxPlayR(0, 1, 60, 0, 80, 80);
                    D_8008D949++;
                    if (D_8008D949 > 9) {
                        D_8008D949 = 9;
                    }
                    break;
                case 2:
                    PSX_sfxPlayR(0, 1, 60, 0, 80, 80);
                    D_8008D94A = D_8008D94A ? 0 : 1;
                    if (D_8008D94A) {
                        RTA_shockServiceON();
                        func_800178E4(0, 8, 10);
                    } else {
                        RTA_shockServiceOFF();
                    }
                    break;
                }
            } else if (D_8008DD90 & 0x80 && D_8008DD90 != D_8008DD8C) {
                switch (D_8008D928) {
                case 0:
                    PSX_sfxPlayR(1, 7, 60, 0, 80, 80);
                    D_8008D948--;
                    if (D_8008D948 < 0) {
                        D_8008D948 = 0;
                    }
                    break;
                case 1:
                    PSX_sfxPlayR(0, 1, 60, 0, 80, 80);
                    D_8008D949--;
                    if (D_8008D949 < 0) {
                        D_8008D949 = 0;
                    }
                    break;
                case 2:
                    PSX_sfxPlayR(0, 1, 60, 0, 80, 80);
                    D_8008D94A = D_8008D94A ? 0 : 1;
                    if (D_8008D94A) {
                        RTA_shockServiceON();
                        func_800178E4(0, 8, 10);
                    } else {
                        RTA_shockServiceOFF();
                    }
                    break;
                }
            } else if (D_8008DD90 & 0x40 && D_8008DD90 != D_8008DD8C) {
                PSX_sfxPlayR(0, 1, 60, 0, 80, 80);
                if (++D_8008D928 > 2) {
                    D_8008D928 = 0;
                }
            } else if (D_8008DD90 & 0x10 && D_8008DD90 != D_8008DD8C) {
                PSX_sfxPlayR(0, 1, 60, 0, 80, 80);
                if (--D_8008D928 < 0) {
                    D_8008D928 = 2;
                }
            }
            D_8008DD8C = D_8008DD90;
        }
    }
}

void gaugeExit(void)
{
}

void pictureInit(Actor *actor)
{
    goToSeq(actor, 0, -1, 0);
    D_8008DD9C = 0;
    actor->flags |= 0x20;
    if ((D_8008DA88->unk03 == 1 && D_8008DA88->level == 36) || D_8008DA88->level == 44) {
        RTA_cameraSetFOV(192);
    } else {
        RTA_cameraSetFOV(440);
    }
}

void pictureResponse(void)
{
}

void pictureAI(Actor *actor)
{
    RTA_max3dPlaySequence(D_800C8AF8[actor->object], &actor->move, &actor->frame, &actor->unk4C);
    if (D_8008DA88->unk03 >= 4) {
        D_8008DD9C = 0;
        actor->flags |= 0x20;
    } else {
        if (passwordToPictCount()) {
            turnLayerOff(3, 4);
        }
        if (D_8008DD9C < passwordToPictCount()) {
            D_8008DD9C++;
            actor->flags &= ~0x20;
        }
    }
}

/* Counts the finished chapters, which is also the number of photos. */
int passwordToPictCount(void)
{
    int count = 0;
    int i;

    for (i = 0; i < 7; i++) {
        if (D_8008DA58 >> i & 1) {
            count++;
        }
        if (D_8008DA59 >> i & 1) {
            count++;
        }
    }
    return count;
}

void pictureExit(void)
{
}
