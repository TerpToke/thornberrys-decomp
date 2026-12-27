/* The arrow that shows where the next shot will go, and how hard. */

#include "geyser/golf.h"

extern int readJoystick(int pad);
extern Actor *findCharacter(Actor *after, char *name);

void golfArrowInit(Actor *actor)
{
    goToSeq(actor, 1, -1, 0);
    actor->flags &= ~0x20000;
    actor->u.ball.power = 0;
}

void golfArrowResponse(void)
{
}

/* The arrow stays with the ball while the ball is still, and its frame shows the power. */
void golfArrowAI(Actor *actor)
{
    Actor *ball;

    readJoystick(0);
    RTA_max3dPlaySequence(D_800C8AF8[actor->object], &actor->move, &actor->frame, &actor->unk4C);
    ball = findCharacter(0, "golfball");
    if (ball && !ball->u.ball.speed.x && !ball->u.ball.speed.y && !ball->u.ball.speed.z) {
        actor->pos.x = ball->pos.x;
        actor->pos.y = ball->pos.y;
        actor->pos.z = ball->pos.z;
        actor->heading = ball->heading;
        actor->frame = ball->u.ball.power / 10;
        if (actor->frame > 32) {
            actor->frame = 32;
        }
    }
}

void golfArrowExit(void)
{
}
