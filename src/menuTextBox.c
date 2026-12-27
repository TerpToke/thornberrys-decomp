/* The menu's text box. Only this is left of it. */

extern void RTA_memSet(void *dest, int value, int size);

extern char D_800CE874[68];

void menuTextBoxInit(void)
{
    RTA_memSet(D_800CE874, 0, sizeof(D_800CE874));
}
