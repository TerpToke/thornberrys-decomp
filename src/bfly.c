/* Butterflies. They sit still until the player comes near, then fly off and settle again. */

#define ACTOR_DATA \
    unsigned char camera;  /* 0xA4, the only camera that shows it */

#include "level.h"

#define ACTOR_HIDDEN 0x20

enum {
    BFLY_SIT,
    BFLY_TAKE_OFF,
    BFLY_RISE,
    BFLY_SINK,
    BFLY_LAND,
    BFLY_FLAP
};

extern int findDistance(Vector *a, Vector *b);
extern int canSeeSimple(Vector *from, Vector *to);
extern int moveCharacter(Actor *actor, Vector *velocity);
extern int func_8003BBD0(int angle); /* sine */
extern int func_8003BCA0(int angle); /* cosine */
extern unsigned char gBflySpeed;
extern Actor *gPlayerPtr;
extern unsigned char D_8008DC2B;

void bflyInit1(Actor *actor)
{
    goToSeq(actor, 0, -1, 0);
    actor->seq = BFLY_SIT;
    actor->unk62 = 0;
    actor->camera = 1;
    actor->flags |= 0x2E000;
}

void bflyInit2(Actor *actor)
{
    goToSeq(actor, 0, -1, 0);
    actor->seq = BFLY_SIT;
    actor->unk62 = 0;
    actor->camera = 2;
    actor->flags |= 0x2E000;
}

void bflyInit3(Actor *actor)
{
    goToSeq(actor, 0, -1, 0);
    actor->seq = BFLY_SIT;
    actor->unk62 = 0;
    actor->camera = 3;
    actor->flags |= 0x2E000;
}

/* The same as bflyInit3. */
void bflyInit4(Actor *actor)
{
    goToSeq(actor, 0, -1, 0);
    actor->seq = BFLY_SIT;
    actor->unk62 = 0;
    actor->camera = 3;
    actor->flags |= 0x2E000;
}

void bflyResponse(unsigned char message, Actor *actor)
{
}

void bflyAI(Actor *actor)
{
    Vector velocity;

    velocity.x = velocity.y = velocity.z = 0;
    if (D_8008DA88->unk03 != actor->camera || D_8008DC2B == 1) {
        actor->flags |= ACTOR_HIDDEN;
        return;
    }
    actor->flags &= ~ACTOR_HIDDEN;
    switch (actor->seq) {
    case BFLY_SIT:
        if (gPlayerPtr != 0 && findDistance(&actor->pos, &gPlayerPtr->pos) < 900) {
            if (findDistance(&actor->pos, &gPlayerPtr->pos) < 400) {
                actor->seq = BFLY_TAKE_OFF;
                actor->heading = gPlayerPtr->heading + RTA_random(-1024, 1024);
            } else if (canSeeSimple(&actor->pos, &gPlayerPtr->pos)) {
                actor->seq = BFLY_TAKE_OFF;
                actor->heading = gPlayerPtr->heading + RTA_random(-1024, 1024);
            }
        }
        if (RTA_random(-2, 400) <= 0) {
            actor->seq = BFLY_FLAP;
            goToSeq(actor, 3, -1, 0);
        }
        break;
    case BFLY_FLAP:
        if (goToSeq(actor, 0, 3, 1)) {
            actor->seq = BFLY_SIT;
        }
        break;
    case BFLY_TAKE_OFF:
        goToSeq(actor, 1, -1, 0);
        actor->unk68 = 10;
        actor->seq = BFLY_RISE;
        break;
    case BFLY_RISE:
        goToSeq(actor, 1, -1, 1);
        velocity.x = gBflySpeed * func_8003BBD0(actor->heading) / 4096;
        velocity.z = gBflySpeed * func_8003BCA0(actor->heading) / 4096;
        if (actor->frame > 0) {
            velocity.y = actor->frame * 3;
        } else {
            actor->unk68--;
            if (actor->unk68 == 0) {
                actor->seq = BFLY_SINK;
                actor->unk68 = RTA_random(5, 30);
            } else {
                actor->heading += (short)RTA_random(-200, 200);
            }
        }
        moveCharacter(actor, &velocity);
        break;
    case BFLY_SINK:
        goToSeq(actor, 2, -1, 1);
        velocity.y = -8;
        actor->unk68--;
        velocity.x = gBflySpeed * func_8003BBD0(actor->heading) / 4096;
        velocity.z = gBflySpeed * func_8003BCA0(actor->heading) / 4096;
        if (actor->unk68 == 0) {
            if (findDistance(&actor->pos, &gPlayerPtr->pos) > 2000) {
                actor->seq = BFLY_LAND;
            } else {
                actor->unk68 = RTA_random(3, 5);
                if (actor->pos.y < 80) {
                    actor->unk68 += 2;
                }
                actor->seq = BFLY_RISE;
            }
        }
        moveCharacter(actor, &velocity);
        break;
    case BFLY_LAND:
        goToSeq(actor, 2, -1, 1);
        velocity.x = gBflySpeed * func_8003BBD0(actor->heading) / 4096 >> 1;
        velocity.z = gBflySpeed * func_8003BCA0(actor->heading) / 4096 >> 1;
        velocity.y = -8;
        if (actor->pos.y < 10) {
            goToSeq(actor, 0, -1, 0);
            actor->seq = BFLY_SIT;
        }
        moveCharacter(actor, &velocity);
        break;
    }
    RTA_max3dPlaySequence(D_800C8AF8[actor->object], &actor->move, &actor->frame, &actor->unk4C);
}

void bflyExit(Actor *actor)
{
}
