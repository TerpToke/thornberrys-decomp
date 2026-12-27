/* The golf actors' own fields. The rabbit keeps other things in the same place as the ball. */

#define ACTOR_DATA \
    int timer;             /* 0xA4, the rabbit's */ \
    union { \
        struct { \
            int power;     /* 0xA8, of the shot being set up */ \
            Vector speed;  /* 0xAC */ \
            unsigned short inHole; /* 0xB8 */ \
        } ball; \
        Vector target;     /* 0xA8, where the rabbit is going */ \
    } u;

#include "level.h"
