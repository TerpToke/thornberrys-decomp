/* Random numbers. */

extern int rand(void);

int gRandomLoopCount;
int gRandomSeed;

void RTA_randomInitModule(int seed)
{
    gRandomSeed = seed;
    gRandomLoopCount = 0;
}

/* Returns a random whole number from min to max, both included. */
int RTA_random(int min, int max)
{
    int temp;

    if (min > max) {
        temp = min;
        min = max;
        max = temp;
    }
    return min + (rand() + (rand() << 16)) % (max - min + 1);
}
