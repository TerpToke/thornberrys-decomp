/* Saving and loading, with the memory card screens of Sony's McGui library. */

/* What McGui is told: the file to use and how its screens look. */
typedef struct McGui {
    char fileName[21];
    char title[65];            /* 0x15 */
    unsigned char unk56;
    unsigned char unk57;
    int dataSize;              /* 0x58 */
    void *icon;                /* 0x5C */
    signed char *data;         /* 0x60 */
    short unk64;
    char unk66;
    char unk67;
    char unk68[4];
    void *pad1;                /* 0x6C */
    void *pad2;                /* 0x70 */
    int unk74[4];
    int unk84[2];
    int unk8C[4];
    int unk9C[2];
    int unkA4[2];
    int unkAC[3];
    int unkB8[5];
    void *soundHeader;         /* 0xCC */
    void *soundBody;           /* 0xD0 */
    int volumeLeft;            /* 0xD4 */
    int unkD8[5];
    void *background;          /* 0xEC */
    unsigned char unkF0[4];
} McGui;

extern void RTA_memClear(void *dest, int size);
extern int sprintf(char *dest, char *format, ...);
extern int func_80056430(McGui *gui, int language);
extern int McGuiSave(McGui *gui);
extern int McGuiLoad(McGui *gui);
extern void PSX_sfxMasterVolumeGet(int *left, int *right);
extern void PSX_cdMasterVolumeSet(short left, short right);
extern void PSX_sfxMasterVolumeSet(short left, short right);
extern void PSX_midiMasterVolumeSet(short left, short right);
extern void RTA_shockServiceON(void);
extern void RTA_shockServiceOFF(void);
extern int DrawSync(int mode);
extern int VSync(int mode);

extern McGui D_800F76F8;
extern char D_800D3D08[8192];
extern signed char *D_8008D8C0;      /* the save data */
extern unsigned char D_8008DA58;     /* progress, one bit for each finished chapter */
extern unsigned char D_8008DA59;     /* the same for the other seven */
extern signed char D_8008D948;       /* sound volume */
extern signed char D_8008D949;       /* music volume */
extern signed char D_8008D94A;       /* vibration */
extern unsigned short D_8007EA9C[][2]; /* for digits, capitals and small letters */
extern unsigned short D_8007EAA8[];  /* for the other characters */
extern char D_8007EAEC[];
extern char D_80082D0C[];
extern char D_80082DAC[];
extern char D_8008351C[];
extern char D_800C86CC[];
extern char D_800C86EE[];

void str2jis(unsigned char *dest, unsigned char *source);
int ascii2sjis(unsigned char c);

/* Loads the game, or saves it when load is 0. Gives 1 if that worked. */
int loadsaveGame(int load)
{
    char title[32];

    RTA_memClear(&D_800F76F8, sizeof(D_800F76F8));
    RTA_memClear(D_800D3D08, 8192);
    sprintf(D_800F76F8.fileName, "BASLUS-01128WILDTHRN");
    sprintf(title, "Wild Thornberrys Animal Adv");
    str2jis((unsigned char *)D_800F76F8.title, (unsigned char *)title);
    D_800F76F8.unk56 = 1;
    D_800F76F8.unk57 = 1;
    D_800F76F8.dataSize = 128;
    D_800F76F8.icon = D_80082D0C;
    D_800F76F8.data = D_8008D8C0;
    func_80056430(&D_800F76F8, 1);
    D_800F76F8.background = D_8007EAEC;
    D_800F76F8.unk64 = 0;
    D_800F76F8.unk66 = 7;
    D_800F76F8.unk67 = 2;
    D_800F76F8.unkF0[0] = 0;
    D_800F76F8.unkF0[1] = 0;
    D_800F76F8.unkF0[2] = 64;
    D_800F76F8.unkF0[3] = 128;
    D_800F76F8.pad1 = D_800C86CC;
    D_800F76F8.pad2 = D_800C86EE;
    D_800F76F8.unk74[0] = 1;
    D_800F76F8.unk74[1] = 64;
    D_800F76F8.unk74[2] = 16;
    D_800F76F8.unk74[3] = 0;
    D_800F76F8.unk8C[0] = 1;
    D_800F76F8.unk8C[1] = 64;
    D_800F76F8.unk8C[2] = 16;
    D_800F76F8.unk8C[3] = 0;
    D_800F76F8.unkA4[0] = 127;
    D_800F76F8.unkA4[1] = 0;
    D_800F76F8.unkB8[0] = 127;
    D_800F76F8.unkB8[1] = 1;
    D_800F76F8.unkB8[2] = 4;
    D_800F76F8.unkB8[3] = 32;
    D_800F76F8.unkB8[4] = 1;
    D_800F76F8.soundHeader = D_8008351C;
    D_800F76F8.soundBody = D_80082DAC;
    PSX_sfxMasterVolumeGet(&D_800F76F8.volumeLeft, &D_800F76F8.volumeLeft);
    D_800F76F8.unkD8[0] = 0;
    D_800F76F8.unkD8[1] = 2;
    D_800F76F8.unkD8[2] = 1;
    D_800F76F8.unkD8[3] = 0;
    D_800F76F8.unkD8[4] = 3;
    DrawSync(0);
    VSync(0);
    if (load == 0) {
        D_8008D8C0[0] = D_8008DA58;
        D_8008D8C0[1] = D_8008DA59;
        D_8008D8C0[2] = D_8008D948;
        D_8008D8C0[3] = D_8008D949;
        D_8008D8C0[4] = D_8008D94A;
        if (McGuiSave(&D_800F76F8) == 1) {
            return 1;
        }
        return 0;
    }
    if (McGuiLoad(&D_800F76F8) == 1) {
        D_8008DA58 = D_8008D8C0[0];
        D_8008DA59 = D_8008D8C0[1];
        D_8008D948 = D_8008D8C0[2];
        D_8008D949 = D_8008D8C0[3];
        D_8008D94A = D_8008D8C0[4];
        PSX_cdMasterVolumeSet(D_8008D948 * 14, D_8008D948 * 14);
        PSX_sfxMasterVolumeSet(D_8008D948 * 14, D_8008D948 * 14);
        PSX_midiMasterVolumeSet(D_8008D949 * 14, D_8008D949 * 14);
        if (D_8008D94A) {
            RTA_shockServiceON();
        } else {
            RTA_shockServiceOFF();
        }
        return 1;
    }
    return 0;
}

/* The memory card's own screen shows titles in Shift-JIS, two bytes a character. */
void str2jis(unsigned char *dest, unsigned char *source)
{
    unsigned short c;

    while (*source) {
        c = ascii2sjis(*source);
        *dest = c >> 8;
        *++dest = c & 0xFF;
        dest++;
        source++;
    }
}

int ascii2sjis(unsigned char c)
{
    int row;
    int other = 0;

    if (c >= ' ' && c <= '/') {
        other = 1;
    } else if (c >= '0' && c <= '9') {
        row = 0;
    } else if (c >= ':' && c <= '@') {
        other = 11;
    } else if (c >= 'A' && c <= 'Z') {
        row = 1;
    } else if (c >= '[' && c <= '`') {
        other = 37;
    } else if (c >= 'a' && c <= 'z') {
        row = 2;
    } else if (c >= '{' && c <= '~') {
        other = 63;
    }
    if (other) {
        return D_8007EAA8[c - ' ' - (other - 1)];
    }
    return D_8007EA9C[row][0] + c - D_8007EA9C[row][1];
}
