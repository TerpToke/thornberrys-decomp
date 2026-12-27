/* The menu's help box. Only this is left of it. */

extern void RTA_memSet(void *dest, int value, int size);

extern char D_800CE7CC[168];

void menuHelpBoxInit(void)
{
    RTA_memSet(D_800CE7CC, 0, sizeof(D_800CE7CC));
}
