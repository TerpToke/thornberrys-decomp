/* The controllers. A player is what a real controller does, turned into virtual buttons by
   three tables. A queue puts together the virtual buttons of the players in it, and is what
   the rest of the game reads. */

/* Virtual buttons, one bit each. */
typedef struct VirtualButtons {
    int hold;              /* was down before and still is */
    int edge;              /* just went down */
    int release;           /* just went up */
    int any;               /* all of these together */
} VirtualButtons;

/* What a controller sends after its buttons. */
typedef struct PadData {
    unsigned char bytes[30];
} PadData;

typedef struct NativePlayer {
    int edge[14];          /* what each real button gives */
    int hold[14];
    int release[14];
    unsigned short buttons; /* 0xA8, what was down in the last frame */
    unsigned short type;   /* 0xAA, 7 for a controller with sticks, 5 for an older one */
    PadData data;          /* 0xAC, x and y of the left stick, then of the right */
} NativePlayer;

typedef struct Player {
    int flags;             /* 1 closed, 2 in use, 0x10 and 0x20 use the sticks as buttons */
    NativePlayer native;
    VirtualButtons vb;     /* 0xD0 */
} Player;

typedef struct InputQueue {
    unsigned short count;
    unsigned char players[1];
    int flags;             /* 0x04, 1 closed, 2 in use */
    VirtualButtons vb;     /* 0x08 */
    int axis[4];           /* 0x18, x and y of the left stick, then of the right */
} InputQueue;

extern Player gPlayers[1];
extern InputQueue gInputQueues[60];

void RTA_clearVBStruct(VirtualButtons *vb);
