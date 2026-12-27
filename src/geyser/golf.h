/* The golf actors' own fields. The ball uses all of them. */

#define ACTOR_DATA \
    int unkA4; \
    int power;             /* 0xA8, of the shot being set up */ \
    Vector speed;          /* 0xAC */ \
    short inHole;          /* 0xB8 */

#include "level.h"
