/* Vibration. Each controller has nine strengths for its big motor, each with a timer. */

typedef struct Shock {
    short time[9];         /* frames left at each strength */
    short smallTime;       /* 0x12, frames left for the small motor */
    unsigned char big;     /* 0x14, what the motors are doing now */
    unsigned char small;
} Shock;

extern Shock gShockInfo[2];
extern short noShock;      /* vibration is off */
extern int D_8008DBA8;     /* a demo is playing */

extern void *RTA_memClear(void *data, unsigned int size);
extern int pauseGet(void);
extern void RTA_inputVibrateController(unsigned char big, unsigned char small, int pad);

void RTA_shockStopVibrate(int pad);
void RTA_shockServiceVibration(void);

/* Only the first controller's timers are cleared. */
void RTA_shockInitModule(void)
{
    RTA_memClear(gShockInfo, sizeof(Shock));
    noShock = 0;
}

void RTA_shockInit(void)
{
    RTA_shockStopVibrate(0);
    RTA_shockStopVibrate(1);
    RTA_shockServiceVibration();
    RTA_memClear(gShockInfo, sizeof(Shock));
}

void RTA_shockStopVibrate(int pad)
{
    unsigned char i;

    for (i = 0; i < 9; i++) {
        gShockInfo[pad].time[i] = 0;
    }
    gShockInfo[pad].smallTime = 0;
}

void RTA_shockServiceVibration(void)
{
    int pad;
    Shock *shock;
    unsigned char i;
    unsigned char big;
    unsigned char small;

    if (noShock == 0) {
        for (pad = 0; pad < 1; pad++) {
            shock = &gShockInfo[pad];
            if (shock->smallTime > 0 && !(pauseGet() & 1)) {
                shock->smallTime--;
                small = 1;
            } else {
                small = 0;
            }
            big = 0;
            if (!(pauseGet() & 1)) {
                for (i = 0; i < 9; i++) {
                    if (shock->time[i] > 0) {
                        shock->time[i]--;
                        if (big < i * 32 - 1) {
                            big = i * 32 - 1;
                        }
                    }
                }
            }
            if (small != shock->small || big != shock->big) {
                RTA_inputVibrateController(big, small, pad);
                shock->small = small;
                shock->big = big;
            }
        }
    }
}

void RTA_shockServiceOFF(void)
{
    RTA_shockInit();
    noShock = 1;
}

void RTA_shockServiceON(void)
{
    noShock = 0;
}

void RTA_shockStartVibrateMain(int pad, int strength, unsigned int time)
{
    Shock *shock;
    short *left;

    if (D_8008DBA8 == 0) {
        shock = &gShockInfo[pad];
        left = shock->time;
        left += strength;
        if (*left < time) {
            *left = time;
        }
    }
}
