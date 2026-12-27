/* Jac.c in the developers' list. It has a longer name here because the compiler takes very
   short ones for C++. */

/* Unpacks data. Each piece starts with a byte that says what it is:
   1ddddddd dddlllll  repeats l bytes from d bytes back
   01llllll           the next byte, l times
   00llllll           the next l bytes as they are
   00000000           the end */
void RTA_jacDecompress(unsigned char *source, unsigned char *dest, int *size)
{
    unsigned char *start = dest;
    unsigned char *from;
    unsigned char code;
    unsigned int length;
    unsigned int back;
    unsigned int i;

    for (;;) {
        code = *source++;
        if (code == 0) {
            break;
        }
        if (code & 0x80) {
            back = (code & 0x7F) << 3;
            code = *source++;
            back |= (code & 0xE0) >> 5;
            length = code & 0x1F;
            from = dest - back;
            for (i = 0; i < length; i++) {
                *dest++ = *from++;
            }
        } else if (code & 0x40) {
            length = code & 0x3F;
            for (i = 0; i < length; i++) {
                *dest++ = *source;
            }
            source++;
        } else {
            length = code;
            for (i = 0; i < length; i++) {
                *dest++ = *source++;
            }
        }
    }
    *size = dest - start;
}
