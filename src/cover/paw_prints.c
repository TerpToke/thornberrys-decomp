/* The tiger's paw prints in "Cover Your Tracks". N, E, S and W are the way they point. */

#include "cover/cover.h"

extern char *strcpy(char *dest, char *source);

void unlockVolume(Actor *actor);

void pawPrintsInit1N(Actor *actor)
{
    goToSeq(actor, 0, -1, 0);
    actor->seq = 1;
    actor->unk62 = 1;
    actor->flags = 0x2E000;
    actor->u.print.room = 1;
    actor->u.print.visible = 1;
    strcpy(actor->name, "pawprint");
    actor->heading = 0;
    actor->unk8E = 0;
    actor->u.print.swept = 0;
    activePawPrintsCount[actor->u.print.room]++;
}

void pawPrintsInit1E(Actor *actor)
{
    goToSeq(actor, 0, -1, 0);
    actor->seq = 1;
    actor->unk62 = 1;
    actor->flags = 0x2E000;
    actor->u.print.room = 1;
    actor->u.print.visible = 1;
    strcpy(actor->name, "pawprint");
    actor->heading = 1024;
    actor->unk8E = 0;
    activePawPrintsCount[actor->u.print.room]++;
    actor->u.print.swept = 0;
}

void pawPrintsInit1S(Actor *actor)
{
    goToSeq(actor, 0, -1, 0);
    actor->seq = 1;
    actor->unk62 = 1;
    actor->flags = 0x2E000;
    actor->u.print.room = 1;
    actor->u.print.visible = 1;
    strcpy(actor->name, "pawprint");
    actor->heading = 2048;
    actor->unk8E = 0;
    activePawPrintsCount[actor->u.print.room]++;
    actor->u.print.swept = 0;
}

void pawPrintsInit1W(Actor *actor)
{
    goToSeq(actor, 0, -1, 0);
    actor->seq = 1;
    actor->unk62 = 1;
    actor->flags = 0x2E000;
    actor->u.print.room = 1;
    actor->u.print.visible = 1;
    strcpy(actor->name, "pawprint");
    actor->heading = 3072;
    actor->unk8E = 0;
    activePawPrintsCount[actor->u.print.room]++;
    actor->u.print.swept = 0;
}

void pawPrintsInit2N(Actor *actor)
{
    goToSeq(actor, 0, -1, 0);
    actor->seq = 1;
    actor->unk62 = 1;
    actor->flags = 0x2E000;
    actor->u.print.room = 2;
    actor->u.print.visible = 1;
    strcpy(actor->name, "pawprint");
    actor->heading = 0;
    actor->unk8E = 0;
    activePawPrintsCount[actor->u.print.room]++;
    actor->u.print.swept = 0;
}

void pawPrintsInit2E(Actor *actor)
{
    goToSeq(actor, 0, -1, 0);
    actor->seq = 1;
    actor->unk62 = 1;
    actor->flags = 0x2E000;
    actor->u.print.room = 2;
    actor->u.print.visible = 1;
    strcpy(actor->name, "pawprint");
    actor->heading = 1024;
    actor->unk8E = 0;
    activePawPrintsCount[actor->u.print.room]++;
    actor->u.print.swept = 0;
}

void pawPrintsInit2S(Actor *actor)
{
    goToSeq(actor, 0, -1, 0);
    actor->seq = 1;
    actor->unk62 = 1;
    actor->flags = 0x2E000;
    actor->u.print.room = 2;
    actor->u.print.visible = 1;
    strcpy(actor->name, "pawprint");
    actor->heading = 2048;
    actor->unk8E = 0;
    activePawPrintsCount[actor->u.print.room]++;
    actor->u.print.swept = 0;
}

void pawPrintsInit2W(Actor *actor)
{
    goToSeq(actor, 0, -1, 0);
    actor->seq = 1;
    actor->unk62 = 1;
    actor->flags = 0x2E000;
    actor->u.print.room = 2;
    actor->u.print.visible = 1;
    strcpy(actor->name, "pawprint");
    actor->heading = 3072;
    actor->unk8E = 0;
    activePawPrintsCount[actor->u.print.room]++;
    actor->u.print.swept = 0;
}

void pawPrintsInit3N(Actor *actor)
{
    goToSeq(actor, 0, -1, 0);
    actor->seq = 1;
    actor->unk62 = 1;
    actor->flags = 0x2E000;
    actor->u.print.room = 3;
    actor->u.print.visible = 1;
    strcpy(actor->name, "pawprint");
    actor->heading = 0;
    actor->unk8E = 0;
    activePawPrintsCount[actor->u.print.room]++;
    actor->u.print.swept = 0;
}

void pawPrintsInit3E(Actor *actor)
{
    goToSeq(actor, 0, -1, 0);
    actor->seq = 1;
    actor->unk62 = 1;
    actor->flags = 0x2E000;
    actor->u.print.room = 3;
    actor->u.print.visible = 1;
    strcpy(actor->name, "pawprint");
    actor->heading = 1024;
    actor->unk8E = 0;
    activePawPrintsCount[actor->u.print.room]++;
    actor->u.print.swept = 0;
}

void pawPrintsInit3S(Actor *actor)
{
    goToSeq(actor, 0, -1, 0);
    actor->seq = 1;
    actor->unk62 = 1;
    actor->flags = 0x2E000;
    actor->u.print.room = 3;
    actor->u.print.visible = 1;
    strcpy(actor->name, "pawprint");
    actor->heading = 2048;
    actor->unk8E = 0;
    activePawPrintsCount[actor->u.print.room]++;
    actor->u.print.swept = 0;
}

void pawPrintsInit3W(Actor *actor)
{
    goToSeq(actor, 0, -1, 0);
    actor->seq = 1;
    actor->unk62 = 1;
    actor->flags = 0x2E000;
    actor->u.print.room = 3;
    actor->u.print.visible = 1;
    strcpy(actor->name, "pawprint");
    actor->heading = 3072;
    actor->unk8E = 0;
    activePawPrintsCount[actor->u.print.room]++;
    actor->u.print.swept = 0;
}

void pawPrintsInit4N(Actor *actor)
{
    goToSeq(actor, 0, -1, 0);
    actor->seq = 1;
    actor->unk62 = 1;
    actor->flags = 0x2E000;
    actor->u.print.room = 4;
    actor->u.print.visible = 1;
    strcpy(actor->name, "pawprint");
    actor->heading = 0;
    actor->unk8E = 0;
    activePawPrintsCount[actor->u.print.room]++;
    actor->u.print.swept = 0;
}

void pawPrintsInit4E(Actor *actor)
{
    goToSeq(actor, 0, -1, 0);
    actor->seq = 1;
    actor->unk62 = 1;
    actor->flags = 0x2E000;
    actor->u.print.room = 4;
    actor->u.print.visible = 1;
    strcpy(actor->name, "pawprint");
    actor->heading = 1024;
    actor->unk8E = 0;
    activePawPrintsCount[actor->u.print.room]++;
    actor->u.print.swept = 0;
}

void pawPrintsInit4S(Actor *actor)
{
    goToSeq(actor, 0, -1, 0);
    actor->seq = 1;
    actor->unk62 = 1;
    actor->flags = 0x2E000;
    actor->u.print.room = 4;
    actor->u.print.visible = 1;
    strcpy(actor->name, "pawprint");
    actor->heading = 2048;
    actor->unk8E = 0;
    activePawPrintsCount[actor->u.print.room]++;
    actor->u.print.swept = 0;
}

void pawPrintsInit4W(Actor *actor)
{
    goToSeq(actor, 0, -1, 0);
    actor->seq = 1;
    actor->unk62 = 1;
    actor->flags = 0x2E000;
    actor->u.print.room = 4;
    actor->u.print.visible = 1;
    strcpy(actor->name, "pawprint");
    actor->heading = 3072;
    actor->unk8E = 0;
    activePawPrintsCount[actor->u.print.room]++;
    actor->u.print.swept = 0;
}

/* 6 is Eliza sweeping it. It moves differently when she goes the way it points. */
void pawPrintsResponse(int message, Actor *actor)
{
    unsigned int heading;

    if (message == 6 && actor->u.print.swept != 1) {
        actor->u.print.swept = 1;
        actor->u.print.timer = 0;
        actor->seq = 2;
        activePawPrintsCount[actor->u.print.room]--;
        if (!activePawPrintsCount[actor->u.print.room]) {
            unlockVolume(actor);
        }
        heading = elizaTigerPtr->heading;
        if (heading > 512 && heading < 1536) {
            if (actor->heading == 1024) {
                goToSeq(actor, 1, -1, 0);
            } else {
                goToSeq(actor, 2, -1, 0);
            }
        } else if (heading >= 1536 && heading < 2560) {
            if (actor->heading == 2048) {
                goToSeq(actor, 1, -1, 0);
            } else {
                goToSeq(actor, 2, -1, 0);
            }
        } else if (heading >= 2560 && heading < 3584) {
            if (actor->heading == 3072) {
                goToSeq(actor, 1, -1, 0);
            } else {
                goToSeq(actor, 2, -1, 0);
            }
        } else {
            if (actor->heading == 0) {
                goToSeq(actor, 1, -1, 0);
            } else {
                goToSeq(actor, 2, -1, 0);
            }
        }
    }
}

/* Opens the way to the next room. */
void unlockVolume(Actor *actor)
{
    switch (D_8008DA88->unk03) {
    case 1:
        findVolume(0, 4, "cova1a")->unk30 &= ~0x10;
        findVolume(0, 4, "cova1b")->unk30 &= ~0x10;
        break;
    case 2:
        findVolume(0, 4, "cova2a")->unk30 &= ~0x10;
        findVolume(0, 4, "cova2b")->unk30 &= ~0x10;
        break;
    case 3:
        findVolume(0, 4, "cova3a")->unk30 &= ~0x10;
        findVolume(0, 4, "cova3b")->unk30 &= ~0x10;
        break;
    case 4:
        findVolume(0, 4, "cova4a")->unk30 &= ~0x10;
        break;
    }
}

/* seq 1 is lying there, 2 being swept. */
void pawPrintsAI(Actor *actor)
{
    if (D_8008DA88->unk03 != actor->u.print.room) {
        actor->flags |= 0x20;
        return;
    }
    if (actor->u.print.visible == 1) {
        actor->flags &= ~0x20;
    } else {
        actor->flags |= 0x20;
        return;
    }
    RTA_max3dPlaySequence(D_800C8AF8[actor->object], &actor->move, &actor->frame, &actor->unk4C);
    if (actor->seq == 2) {
        if (actor->u.print.timer < 18) {
            actor->u.print.timer++;
        } else {
            actor->u.print.visible = 0;
        }
    }
}

void pawPrintsExit(void)
{
}
