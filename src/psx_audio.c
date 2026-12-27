/* Plays music (SEQ and SEP files) and sounds (VAB banks) through the console's sound library. */

#define MIDI_MAX 25
#define VOICE_MAX 24
#define LIST_MAX 20
#define SEP_MAX 5

typedef void (*AudioCallback)(short handle);
typedef void (*MarkCallback)(short midi, short mark);

/* A piece of music inside a SEP file. */
typedef struct SeqInfo {
    short id;
    short resolution;
    int tempo;             /* 0x04, beats per minute */
    short rhythm;
    int size;              /* 0x0C */
    unsigned char *data;
} SeqInfo;

typedef struct SepInfo {
    int id;
    short version;
    short count;
    unsigned char *data;   /* 0x08 */
    SeqInfo seqs[SEP_MAX]; /* 0x0C */
} SepInfo;

/* A loaded music file. */
typedef struct Sep {
    unsigned char *data;
    int size;
    short count;           /* 0x08, pieces of music in it; 0 for a SEQ file */
    struct {
        short accessNum;
        short vab;
    } open[2];             /* 0x0A */
    short openCount;       /* 0x12 */
} Sep;

typedef struct MidiHandle {
    short handle;
    short index;
} MidiHandle;

/* Music that is playing. */
typedef struct Midi {
    short used;
    short sep;
    short vab;
    short seq;
    short left;            /* 0x08 */
    short right;
    int tempo;             /* 0x0C */
    int tempoOriginal;     /* 0x10 */
    MarkCallback markCallback; /* 0x14 */
    AudioCallback volumeCallback; /* 0x18, called when the volume has been reached */
    short leftTarget;      /* 0x1C */
    int leftStep;          /* 0x20 */
    int leftRest;
    short rightTarget;     /* 0x28 */
    int rightStep;         /* 0x2C */
    int rightRest;
    short leftSaved;       /* 0x34 */
    short rightSaved;
    short muted;           /* 0x38 */
    AudioCallback tempoCallback; /* 0x3C */
    int tempoTarget;       /* 0x40 */
    int tempoStep;
    int tempoRest;         /* 0x48 */
} Midi;

/* One of the console's 24 voices. */
typedef struct Voice {
    short handle;          /* 0 when free */
    short voice;
    short age;             /* 0x04, frames */
    short priority;
    short keyOn;           /* 0x08 */
    short stop;
    short status;          /* 0x0C */
    short vab;
    short program;         /* 0x10 */
    short tone;
    short note;            /* 0x14 */
    short fine;
    short left;            /* 0x18 */
    short right;
    short pitch;           /* 0x1C */
    short flags;
    AudioCallback volumeCallback; /* 0x20 */
    short leftTarget;      /* 0x24 */
    int leftStep;          /* 0x28 */
    int leftRest;
    short rightTarget;     /* 0x30 */
    int rightStep;         /* 0x34 */
    int rightRest;
    short leftSaved;       /* 0x3C */
    short rightSaved;
    short muted;           /* 0x40 */
    AudioCallback pitchCallback; /* 0x44 */
    short pitchTarget;     /* 0x48 */
    int pitchStep;         /* 0x4C */
    int pitchRest;
} Voice;

typedef struct SfxHandle {
    short handle;
    Voice *voice;
} SfxHandle;

typedef struct Vab {
    unsigned char *head;
    short id;
} Vab;

/* A priority for a sound other than the one in its bank. */
typedef struct Priority {
    short vab;
    short program;
    short tone;
    short priority;
} Priority;

/* A group limits how many of its sounds play together. */
typedef struct Group {
    short group;
    short max;
    short count;
} Group;

/* A sound that belongs to a group. */
typedef struct GroupSfx {
    short group;
    short vab;
    short program;         /* 0x04 */
    short tone;
    short count;           /* 0x08 */
    Voice *voices[VOICE_MAX]; /* 0x0C */
    short max;             /* 0x6C */
    short flags;
} GroupSfx;

typedef struct PsxAudio {
    char table[0x1130];    /* used by the sound library */
    short midiLeft;        /* 0x1130 */
    short midiRight;
    short midiVoices;      /* 0x1134, voices kept for music */
    short sepCount;
    Sep seps[SEP_MAX];     /* 0x1138 */
    short midiCount;       /* 0x119C */
    short midiReference;
    MidiHandle midiHandles[SEP_MAX]; /* 0x11A0 */
    Midi midis[MIDI_MAX];  /* 0x11B4 */
    short openCount;       /* 0x1920 */
    short unk1922;
    short sfxLeft;         /* 0x1924 */
    short sfxRight;
    short sfxVolumeChanged; /* 0x1928 */
    unsigned char *vabHead; /* 0x192C */
    unsigned char *vabBody;
    short sfxReference;    /* 0x1934 */
    short sfxCount;
    SfxHandle sfx[VOICE_MAX]; /* 0x1938 */
    short vabCount;        /* 0x19F8 */
    Vab vabs[4];           /* 0x19FC */
    Voice voices[VOICE_MAX]; /* 0x1A1C */
    short priorityCount;   /* 0x21FC */
    Priority priorities[LIST_MAX]; /* 0x21FE */
    short unk229E;
    short groupCount;      /* 0x22A0 */
    Group groups[LIST_MAX]; /* 0x22A2 */
    short groupFlags;      /* 0x231A */
    short groupSfxCount;   /* 0x231C */
    GroupSfx groupSfx[LIST_MAX]; /* 0x2320 */
    short cdLeft;          /* 0x2BE0 */
    short cdRight;
    short unk2BE4[5];
    short stereo;          /* 0x2BEE */
    short frameTime;       /* 0x2BF0, milliseconds */
} PsxAudio;

extern PsxAudio psxAudio;
extern short gPsxAudio;    /* free voices */

extern void RTA_memSet(void *dest, int value, int size);
extern void RTA_memFree2(void *data);
extern void RTA_levelRegisterDataType(char *name, int (*handler)());

extern short SsVabOpenHead(unsigned char *head, short id);
extern short SsVabTransBody(unsigned char *body, short id);
extern short SsVabTransCompleted(short wait);
extern void SsVabClose(short id);
extern void SsInit(void);
extern void SsStart(void);
extern void SsEnd(void);
extern void SsQuit(void);
extern void SsSetMute(char mute);
extern void SsSetStereo(void);
extern void SsSetMono(void);
extern void SsSetTickMode(int mode);
extern void SsSetTableSize(char *table, short s, short t);
extern char SsSetReservedVoice(char voices);
extern short SsSepOpen(unsigned char *data, short vab, short count);
extern short SsSeqOpen(unsigned char *data, short vab);
extern void SsSepClose(short num);
extern void SsSeqClose(short num);
extern void SsSepPlay(short num, short seq, char mode, short loops);
extern void SsSeqPlay(short num, char mode, short loops);
extern void SsSepStop(short num, short seq);
extern void SsSeqStop(short num);
extern void SsSepSetVol(short num, short seq, short left, short right);
extern void SsSeqSetVol(short num, short left, short right);
extern void SsSetTempo(short num, short seq, short tempo);
extern short SsIsEos(short num, short seq);
extern void SsSetMarkCallback(short num, short seq, void (*callback)(short num, short seq, short data));
extern void SsChannelMute(short num, short seq, int channels);
extern int SsGetChannelMute(short num, short seq);
extern short SsUtKeyOnV(short voice, short vab, short program, short tone, short note, short fine, short left, short right);
extern short SsUtKeyOffV(short voice);
extern short SsUtSetVVol(short voice, short left, short right);
extern short SsUtChangePitch(short voice, short vab, short program, short note, short fine, short newNote, short newFine);
extern void SsUtReverbOn(void);
extern void SsUtReverbOff(void);
extern short SsUtSetReverbType(short type);
extern void SsUtSetReverbDepth(short left, short right);
extern void SsUtSetReverbFeedback(short feedback);
extern void SsUtSetReverbDelay(short delay);
extern int SpuReserveReverbWorkArea(int on);
extern int SpuClearReverbWorkArea(int type);
extern unsigned int SpuWrite0(unsigned int size);
extern int SpuIsTransferCompleted(int wait);
extern void SpuGetAllKeysStatus(char *status);
extern void SpuSetCommonMasterVolume(short left, short right);
extern void SpuSetCommonCDVolume(short left, short right);
extern void SpuSetCommonCDMix(int on);

int PSX_audioChunkHandlerMidiSep(unsigned char *data, int size);
int PSX_audioChunkHandlerMidiSeq(unsigned char *data, int size);
int PSX_audioChunkHandlerSfxVb(unsigned char *data, int size);
int PSX_audioChunkHandlerSfxVh(unsigned char *data, int size);
void PSX_audioReverbSet(short type, short left, short right, short feedback, short delay);
void PSX_audioSepInfo(unsigned char *data, int size, SepInfo *info);
short PSX_audioStereoGetOnOff(void);
void PSX_audioStereoSetOnOff(short on);
int PSX_audioVabInit(unsigned char *head, unsigned char *body);
void PSX_cdMasterVolumeSet(short left, short right);
void PSX_midiFreeAll(void);
void PSX_midiFreeSep(short sep);
short PSX_midiIsPlaying(short midi);
void PSX_midiMasterVolumeSet(short left, short right);
void PSX_midiOncePerFrame(void);
short PSX_midiReferenceGet(short midi);
void PSX_midiStop(short midi);
void PSX_midiStopAll(void);
void PSX_midiStopSep(short sep);
int PSX_midiTempoOriginal(short midi);
void PSX_midiVoiceMax(short voices);
void PSX_sfxFreeAll(void);
void PSX_sfxFreeVab(short vab);
void PSX_sfxGroupFlagsDefault(short flags);
void PSX_sfxGroupFree(short group);
void PSX_sfxGroupSfxCountSubtract(Voice *voice);
void PSX_sfxGroupSfxDelete(GroupSfx *sfx);
GroupSfx *PSX_sfxGroupSfxGetPtr(short vab, short program, short tone);
void PSX_sfxHandleFree(short handle);
void PSX_sfxMasterVolumeSet(short left, short right);
void PSX_sfxOncePerFrame(void);
void PSX_sfxPriorityFreeVab(short vab);
short PSX_sfxPriorityGet(short vab, short program, short tone);
unsigned char PSX_sfxPriorityGetOriginal(short vab, short program, short tone);
Priority *PSX_sfxPriorityGetPtr(short vab, short program, short tone);
void PSX_sfxStopAll(void);
void PSX_sfxStopVab(short vab);
Voice *PSX_sfxVoiceGetPtr(short handle);
void PSX_vagFreeAll(void);
void PSX_vagOncePerFrame(void);
void PSX_vagStopAll(void);

/* Moves a value towards a target, in 1/32 steps. Returns 1 when it changed. */
int PSX_audioAdjustLong(int *value, int target, int step, int *rest)
{
    int diff = target - *value;

    if (diff != 0) {
        *rest += step;
        step = (short)(*rest >> 5);
        if (step != 0) {
            *rest -= step << 5;
            if (diff > 0) {
                *value += step;
                if (*value > target)
                    *value = target;
            } else if (diff < 0) {
                *value -= step;
                if (*value < target)
                    *value = target;
            }
            return 1;
        }
    }
    return 0;
}

/* The same for a short, in 1/128 steps. */
int PSX_audioAdjustShort(short *value, short target, int step, int *rest)
{
    int diff = target - *value;
    short move;

    if (diff != 0) {
        *rest += step;
        move = *rest >> 7;
        if (move != 0) {
            *rest -= move << 7;
            if (diff > 0) {
                *value += move;
                if (*value > target)
                    *value = target;
            } else if (diff < 0) {
                *value -= move;
                if (*value < target)
                    *value = target;
            }
            return 1;
        }
    }
    return 0;
}

void PSX_audioChunkHandlerInit(void)
{
    RTA_levelRegisterDataType("MIDI_SEP", PSX_audioChunkHandlerMidiSep);
    RTA_levelRegisterDataType("MIDI_SEQ", PSX_audioChunkHandlerMidiSeq);
    RTA_levelRegisterDataType("SFX_VH", PSX_audioChunkHandlerSfxVh);
    RTA_levelRegisterDataType("SFX_VB", PSX_audioChunkHandlerSfxVb);
}

int PSX_audioChunkHandlerMidiSep(unsigned char *data, int size)
{
    SepInfo info;

    PSX_audioSepInfo(data, size, &info);
    psxAudio.seps[psxAudio.sepCount].data = data;
    psxAudio.seps[psxAudio.sepCount].size = size;
    psxAudio.seps[psxAudio.sepCount].count = info.count;
    psxAudio.sepCount++;
    return -2;
}

int PSX_audioChunkHandlerMidiSeq(unsigned char *data, int size)
{
    psxAudio.seps[psxAudio.sepCount].data = data;
    psxAudio.seps[psxAudio.sepCount].size = size;
    psxAudio.seps[psxAudio.sepCount].count = 0;
    psxAudio.sepCount++;
    return -2;
}

/* Opens a sound bank once both its files are loaded. */
void PSX_audioChunkHandlerSfx(unsigned char *data, int kind)
{
    if (kind == 0)
        psxAudio.vabHead = data;
    else if (kind == 1)
        psxAudio.vabBody = data;
    if (psxAudio.vabHead != 0 && psxAudio.vabBody != 0) {
        psxAudio.vabs[psxAudio.vabCount].head = psxAudio.vabHead;
        psxAudio.vabs[psxAudio.vabCount].id = PSX_audioVabInit(psxAudio.vabHead, psxAudio.vabBody);
        psxAudio.vabCount++;
        RTA_memFree2(psxAudio.vabBody);
        psxAudio.vabBody = 0;
        psxAudio.vabHead = 0;
    }
}

int PSX_audioChunkHandlerSfxVb(unsigned char *data, int size)
{
    PSX_audioChunkHandlerSfx(data, 1);
    return -2;
}

int PSX_audioChunkHandlerSfxVh(unsigned char *data, int size)
{
    PSX_audioChunkHandlerSfx(data, 0);
    return -2;
}

/* Turns microseconds per beat into beats per minute. */
int PSX_audioGet3ByteLongTempo(unsigned char *data)
{
    return 60000000 / ((data[0] << 16) | (data[1] << 8) | data[2]);
}

int PSX_audioGetLong(unsigned char *data)
{
    return (data[0] << 24) | (data[1] << 16) | (data[2] << 8) | data[3];
}

unsigned short PSX_audioGetShort(unsigned char *data)
{
    return (data[0] << 8) | data[1];
}

void PSX_audioLevelInit(void)
{
    PSX_audioStereoSetOnOff(psxAudio.stereo);
    SpuSetCommonCDMix(707);
    SpuSetCommonMasterVolume(0x3F80, 0x3F80);
    PSX_cdMasterVolumeSet(psxAudio.cdLeft, psxAudio.cdRight);
    PSX_midiMasterVolumeSet(psxAudio.midiLeft, psxAudio.midiRight);
    PSX_sfxMasterVolumeSet(psxAudio.sfxLeft, psxAudio.sfxRight);
    SsSetMute(0);
}

void PSX_audioMillisecondsPerFrame(short time)
{
    if (time <= 0)
        time = 33;
    psxAudio.frameTime = time;
}

void PSX_audioModuleFree(void)
{
    SsSetMute(1);
    PSX_midiStopAll();
    PSX_sfxStopAll();
    PSX_vagStopAll();
    PSX_midiFreeAll();
    PSX_sfxFreeAll();
    PSX_vagFreeAll();
    SpuWrite0(0x80000);
    SpuIsTransferCompleted(1);
    PSX_audioReverbSet(0, 0, 0, 0, 0);
    SsEnd();
    SsQuit();
}

void PSX_audioModuleInit(void)
{
    RTA_memSet(&psxAudio, 0, sizeof(PsxAudio));
    PSX_audioMillisecondsPerFrame(33);
    PSX_midiVoiceMax(8);
    PSX_sfxGroupFlagsDefault(1);
    psxAudio.stereo = 1;
    SsInit();
    SsSetTableSize(psxAudio.table, SEP_MAX, SEP_MAX);
    SsSetTickMode(5);
    SsStart();
    psxAudio.midiLeft = 98;
    psxAudio.midiRight = 98;
    psxAudio.sfxLeft = 70;
    psxAudio.sfxRight = 70;
    psxAudio.cdLeft = 70;
    psxAudio.cdRight = 70;
}

void PSX_audioOncePerFrame(void)
{
    PSX_midiOncePerFrame();
    PSX_sfxOncePerFrame();
    PSX_vagOncePerFrame();
}

void PSX_audioReverbSet(short type, short left, short right, short feedback, short delay)
{
    SsUtReverbOff();
    if ((left != 0 || right != 0) && type != 0) {
        SpuClearReverbWorkArea(type);
        SpuReserveReverbWorkArea(1);
        SsUtSetReverbType(type);
        SsUtSetReverbDepth(left, right);
        SsUtSetReverbFeedback(feedback);
        SsUtSetReverbDelay(delay);
        SsUtReverbOn();
    } else {
        SpuReserveReverbWorkArea(0);
    }
}

/* The library's number for a music file opened with a sound bank, or -1. */
short PSX_audioSepAccessNum(short sep, short vab)
{
    short num = -1;
    short i;

    for (i = 0; i < psxAudio.seps[sep].openCount; i++) {
        if (psxAudio.seps[sep].open[i].vab == vab) {
            num = psxAudio.seps[sep].open[i].accessNum;
            break;
        }
    }
    return num;
}

/* Reads the headers of a SEP file. */
void PSX_audioSepInfo(unsigned char *data, int size, SepInfo *info)
{
    unsigned char *p;
    unsigned char *end;
    unsigned int i;

    RTA_memSet(info, 0, sizeof(SepInfo));
    p = data;
    end = data + size;
    info->data = data;
    info->id = PSX_audioGetLong(p);
    p += 4;
    info->version = PSX_audioGetShort(p);
    p += 2;
    for (i = 0; i < SEP_MAX;) {
        info->seqs[i].id = PSX_audioGetShort(p);
        p += 2;
        if (info->seqs[i].id == i) {
            info->seqs[i].resolution = PSX_audioGetShort(p);
            p += 2;
            info->seqs[i].tempo = PSX_audioGet3ByteLongTempo(p);
            p += 3;
            info->seqs[i].rhythm = PSX_audioGetShort(p);
            p += 2;
            info->seqs[i].size = PSX_audioGetLong(p);
            p += 4;
            info->seqs[i].data = p;
            p += info->seqs[i].size;
        } else {
            info->seqs[i].id = 0;
            break;
        }
        i++;
        if (p >= end)
            break;
    }
    info->count = i;
}

/* Reads the header of a SEQ file. */
void PSX_audioSeqInfo(unsigned char *data, int size, SeqInfo *info)
{
    unsigned char *p;

    RTA_memSet(info, 0, sizeof(SeqInfo));
    p = data;
    p += 4;
    info->data = data;
    p += 4;
    info->id = 0;
    info->resolution = PSX_audioGetShort(p);
    p += 2;
    info->tempo = PSX_audioGet3ByteLongTempo(p);
    p += 3;
    info->rhythm = PSX_audioGetShort(p);
    p += 2;
    info->size = PSX_audioGetLong(p);
    p += 4;
    info->data = p;
}

/* In mono both sides get the louder volume. */
void PSX_audioStereoAdjustVolume(short *left, short *right)
{
    short l;
    short r;

    if (PSX_audioStereoGetOnOff() == 0) {
        if ((l = *left) > (r = *right))
            *right = l;
        else
            *left = r;
    }
}

short PSX_audioStereoGetOnOff(void)
{
    return psxAudio.stereo;
}

void PSX_audioStereoSetOnOff(short on)
{
    psxAudio.stereo = on;
    if (psxAudio.stereo != 0)
        SsSetStereo();
    else
        SsSetMono();
}

int PSX_audioVabInit(unsigned char *head, unsigned char *body)
{
    short id = SsVabOpenHead(head, -1);

    if (id == -1)
        return -1;
    if (SsVabTransBody(body, id) != id)
        return -1;
    SsVabTransCompleted(1);
    return id;
}

void PSX_cdMasterVolumeGet(short *left, short *right)
{
    *left = psxAudio.cdLeft;
    *right = psxAudio.cdRight;
}

void PSX_cdMasterVolumeSet(short left, short right)
{
    SpuSetCommonCDVolume(left << 8, right << 8);
    psxAudio.cdLeft = left;
    psxAudio.cdRight = right;
}

/* The muted channels, one bit each. */
int PSX_midiChannelMuteGet(short midi)
{
    int channels = 0;
    short index;
    short sep;
    short vab;
    short seq;
    short num;

    if (midi > 0) {
        index = PSX_midiReferenceGet(midi);
        if (index != -1 && psxAudio.midis[index].used != 0) {
            sep = psxAudio.midis[index].sep;
            vab = psxAudio.midis[index].vab;
            num = PSX_audioSepAccessNum(sep, vab);
            seq = psxAudio.midis[index].seq;
            channels = SsGetChannelMute(num, seq);
        }
    }
    return channels;
}

void PSX_midiChannelMuteSet(short midi, int channels)
{
    short index;
    short sep;
    short vab;
    short seq;
    short num;

    if (midi > 0) {
        index = PSX_midiReferenceGet(midi);
        if (index != -1 && psxAudio.midis[index].used != 0) {
            sep = psxAudio.midis[index].sep;
            vab = psxAudio.midis[index].vab;
            num = PSX_audioSepAccessNum(sep, vab);
            seq = psxAudio.midis[index].seq;
            SsChannelMute(num, seq, channels);
        }
    }
}

void PSX_midiFreeAll(void)
{
    while (psxAudio.sepCount > 0)
        PSX_midiFreeSep(psxAudio.sepCount - 1);
}

void PSX_midiFreeSep(short sep)
{
    short i;

    PSX_midiStopSep(sep);
    if (psxAudio.seps[sep].data != 0) {
        while (psxAudio.seps[sep].openCount > 0) {
            i = psxAudio.seps[sep].openCount - 1;
            if (psxAudio.seps[sep].count > 0)
                SsSepClose(psxAudio.seps[sep].open[i].accessNum);
            else
                SsSeqClose(psxAudio.seps[sep].open[i].accessNum);
            psxAudio.seps[sep].open[i].accessNum = 0;
            psxAudio.seps[sep].open[i].vab = 0;
            psxAudio.seps[sep].openCount--;
            psxAudio.openCount--;
        }
    }
    RTA_memFree2(psxAudio.seps[sep].data);
    psxAudio.sepCount--;
}

void PSX_midiFreeSepLastLoaded(void)
{
    if (psxAudio.sepCount > 0)
        PSX_midiFreeSep(psxAudio.sepCount - 1);
}

void PSX_midiHandleFree(short midi)
{
    short i = 0;

    while (i < psxAudio.midiCount) {
        if (psxAudio.midiHandles[i].handle == midi) {
            psxAudio.midis[psxAudio.midiHandles[i].index].used = 0;
            psxAudio.midiCount--;
            psxAudio.midiHandles[i].handle = psxAudio.midiHandles[psxAudio.midiCount].handle;
            psxAudio.midiHandles[i].index = psxAudio.midiHandles[psxAudio.midiCount].index;
            i = 0;
        } else {
            i++;
        }
    }
}

void PSX_midiHandleGarbageCollect(void)
{
    short i;

    for (i = 0; i < psxAudio.midiCount; i++) {
        if (PSX_midiIsPlaying(psxAudio.midiHandles[i].handle) == 0)
            PSX_midiStop(psxAudio.midiHandles[i].handle);
    }
}

short PSX_midiHandleGetFromAccessNum(short accessNum, short seq)
{
    short midi = 0;
    short i;
    short index;
    short sep;
    short vab;
    short num;
    short s;

    for (i = 0; i < psxAudio.midiCount; i++) {
        index = psxAudio.midiHandles[i].index;
        if (psxAudio.midis[index].used != 0) {
            sep = psxAudio.midis[index].sep;
            vab = psxAudio.midis[index].vab;
            num = PSX_audioSepAccessNum(sep, vab);
            s = psxAudio.midis[index].seq;
            if (num == accessNum && s == seq) {
                midi = psxAudio.midiHandles[i].handle;
                break;
            }
        }
    }
    return midi;
}

short PSX_midiHandleGetFromReference(short index)
{
    short midi = 0;
    short i;

    for (i = 0; i < psxAudio.midiCount; i++) {
        if (psxAudio.midiHandles[i].index == index)
            midi = psxAudio.midiHandles[i].handle;
    }
    return midi;
}

void PSX_midiHandleNew(short *midi, short *index)
{
    short found;
    short tries;
    short i;

    *midi = 0;
    *index = -1;
    found = 0;
    tries = 0;
    while (found == 0 && tries < 2) {
        for (i = 0; i < MIDI_MAX; i++) {
            if (psxAudio.midis[i].used == 0) {
                RTA_memSet(&psxAudio.midis[i], 0, sizeof(Midi));
                *index = i;
                found = 1;
                break;
            }
        }
        if (found == 0) {
            PSX_midiHandleGarbageCollect();
            tries++;
        }
    }
    if (found != 0) {
        psxAudio.midiReference++;
        if (psxAudio.midiReference <= 0)
            psxAudio.midiReference = 1;
        *midi = psxAudio.midiReference;
        psxAudio.midiHandles[psxAudio.midiCount].handle = *midi;
        psxAudio.midiHandles[psxAudio.midiCount].index = *index;
        psxAudio.midis[*index].used = 1;
        psxAudio.midiCount++;
    }
}

short PSX_midiIsPlaying(short midi)
{
    short playing = 0;
    short index;
    short sep;
    short vab;
    short seq;
    short num;

    if (midi == 0)
        return 0;
    index = PSX_midiReferenceGet(midi);
    if (index == -1)
        return 0;
    if (psxAudio.midis[index].used != 0) {
        sep = psxAudio.midis[index].sep;
        vab = psxAudio.midis[index].vab;
        num = PSX_audioSepAccessNum(sep, vab);
        seq = psxAudio.midis[index].seq;
        if (SsIsEos(num, seq) != 0)
            playing = 1;
        else
            playing = playing;
    }
    return playing;
}

/* Called by the sound library at a mark in the music. */
void PSX_midiMarkCallback(short accessNum, short seq, short mark)
{
    short midi = PSX_midiHandleGetFromAccessNum(accessNum, seq);
    short index;

    if (midi != 0) {
        index = PSX_midiReferenceGet(midi);
        if (index != -1 && psxAudio.midis[index].used != 0 && psxAudio.midis[index].markCallback != 0)
            psxAudio.midis[index].markCallback(midi, mark);
    }
}

/* Returns the function that was set before. */
MarkCallback PSX_midiMarkCallbackSet(short midi, MarkCallback callback)
{
    MarkCallback old = 0;
    short index;
    short sep;
    short vab;
    short seq;
    short num;

    if (midi > 0) {
        index = PSX_midiReferenceGet(midi);
        if (index != -1 && psxAudio.midis[index].used != 0) {
            sep = psxAudio.midis[index].sep;
            vab = psxAudio.midis[index].vab;
            num = PSX_audioSepAccessNum(sep, vab);
            seq = psxAudio.midis[index].seq;
            old = psxAudio.midis[index].markCallback;
            SsSetMarkCallback(num, seq, PSX_midiMarkCallback);
            psxAudio.midis[index].markCallback = callback;
        }
    }
    return old;
}

void PSX_midiMasterVolumeGet(short *left, short *right)
{
    *left = psxAudio.midiLeft;
    *right = psxAudio.midiRight;
}

void PSX_midiMasterVolumeSet(short left, short right)
{
    short i;
    short midi;
    short index;
    short sep;
    short vab;
    short seq;
    short count;
    short num;

    PSX_audioStereoAdjustVolume(&left, &right);
    psxAudio.midiLeft = left;
    psxAudio.midiRight = right;
    for (i = 0; i < psxAudio.midiCount; i++) {
        if (psxAudio.midiHandles[i].handle != 0) {
            midi = psxAudio.midiHandles[i].handle;
            index = PSX_midiReferenceGet(midi);
            sep = psxAudio.midis[index].sep;
            vab = psxAudio.midis[index].vab;
            seq = psxAudio.midis[index].seq;
            count = psxAudio.seps[sep].count;
            num = PSX_audioSepAccessNum(sep, vab);
            if (count > 0)
                SsSepSetVol(num, seq, psxAudio.midis[index].left * psxAudio.midiLeft / 127,
                            psxAudio.midis[index].right * psxAudio.midiRight / 127);
            else
                SsSeqSetVol(num, psxAudio.midis[index].left * psxAudio.midiLeft / 127,
                            psxAudio.midis[index].right * psxAudio.midiRight / 127);
        }
    }
}

/* Changes the volume and tempo of the music little by little. */
void PSX_midiOncePerFrame(void)
{
    SepInfo info;
    short i;
    short midi;
    int changed;

    for (i = 0; i < MIDI_MAX; i++) {
        if (psxAudio.midis[i].used != 0) {
            midi = PSX_midiHandleGetFromReference(i);
            if (PSX_midiIsPlaying(midi) == 0) {
                PSX_midiStop(midi);
                break;
            }
            changed = 0;
            changed |= PSX_audioAdjustShort(&psxAudio.midis[i].left, psxAudio.midis[i].leftTarget,
                                            psxAudio.midis[i].leftStep, &psxAudio.midis[i].leftRest);
            changed |= PSX_audioAdjustShort(&psxAudio.midis[i].right, psxAudio.midis[i].rightTarget,
                                            psxAudio.midis[i].rightStep, &psxAudio.midis[i].rightRest);
            if (changed != 0) {
                short num = PSX_audioSepAccessNum(psxAudio.midis[i].sep, psxAudio.midis[i].vab);
                if (psxAudio.seps[psxAudio.midis[i].sep].count > 0)
                    SsSepSetVol(num, psxAudio.midis[i].seq, psxAudio.midis[i].left * psxAudio.midiLeft / 127,
                                psxAudio.midis[i].right * psxAudio.midiRight / 127);
                else
                    SsSeqSetVol(num, psxAudio.midis[i].left * psxAudio.midiLeft / 127,
                                psxAudio.midis[i].right * psxAudio.midiRight / 127);
            } else if (psxAudio.midis[i].volumeCallback != 0) {
                midi = PSX_midiHandleGetFromReference(i);
                psxAudio.midis[i].volumeCallback(midi);
                psxAudio.midis[i].volumeCallback = 0;
            }
            if (PSX_audioAdjustLong(&psxAudio.midis[i].tempo, psxAudio.midis[i].tempoTarget,
                                    psxAudio.midis[i].tempoStep, &psxAudio.midis[i].tempoRest) != 0) {
                short num = PSX_audioSepAccessNum(psxAudio.midis[i].sep, psxAudio.midis[i].vab);
                if (psxAudio.seps[psxAudio.midis[i].sep].count > 0) {
                    PSX_audioSepInfo(psxAudio.seps[psxAudio.midis[i].sep].data, psxAudio.seps[psxAudio.midis[i].sep].size, &info);
                    SsSetTempo(num, psxAudio.midis[i].seq, psxAudio.midis[i].tempo);
                } else {
                    SsSetTempo(num, 0, psxAudio.midis[i].tempo);
                }
            } else if (psxAudio.midis[i].tempoCallback != 0) {
                midi = PSX_midiHandleGetFromReference(i);
                psxAudio.midis[i].tempoCallback(midi);
                psxAudio.midis[i].tempoCallback = 0;
            }
        }
    }
}

short PSX_midiPlay(short sep, short vab, short seq, short loops, short left, short right)
{
    short index;
    short midi;
    short count;
    short num;

    PSX_audioStereoAdjustVolume(&left, &right);
    count = psxAudio.seps[sep].count;
    num = PSX_audioSepAccessNum(sep, vab);
    if (num == -1) {
        if (count > 0)
            num = SsSepOpen(psxAudio.seps[sep].data, psxAudio.vabs[vab].id, psxAudio.seps[sep].count);
        else
            num = SsSeqOpen(psxAudio.seps[sep].data, psxAudio.vabs[vab].id);
        if (num >= 0) {
            psxAudio.seps[sep].open[psxAudio.seps[sep].openCount].accessNum = num;
            psxAudio.seps[sep].open[psxAudio.seps[sep].openCount].vab = vab;
            psxAudio.seps[sep].openCount++;
            psxAudio.openCount++;
        }
    }
    PSX_midiHandleNew(&midi, &index);
    if (midi != 0 && index != -1) {
        psxAudio.midis[index].sep = sep;
        psxAudio.midis[index].vab = vab;
        psxAudio.midis[index].seq = seq;
        psxAudio.midis[index].left = left;
        psxAudio.midis[index].right = right;
        psxAudio.midis[index].volumeCallback = 0;
        psxAudio.midis[index].leftTarget = left;
        psxAudio.midis[index].rightTarget = right;
        psxAudio.midis[index].tempoCallback = 0;
        psxAudio.midis[index].tempo = PSX_midiTempoOriginal(midi);
        psxAudio.midis[index].tempoTarget = psxAudio.midis[index].tempo;
        psxAudio.midis[index].leftSaved = left;
        psxAudio.midis[index].rightSaved = right;
        psxAudio.midis[index].muted = 0;
        psxAudio.midis[index].markCallback = 0;
        if (count > 0) {
            SsSepPlay(num, seq, 1, loops);
            SsSepSetVol(num, seq, left * psxAudio.midiLeft / 127, right * psxAudio.midiRight / 127);
            SsSetTempo(num, seq, psxAudio.midis[index].tempo);
        } else {
            SsSeqPlay(num, 1, loops);
            SsSeqSetVol(num, left * psxAudio.midiLeft / 127, right * psxAudio.midiRight / 127);
            SsSetTempo(num, seq, psxAudio.midis[index].tempo);
        }
    }
    return midi;
}

/* The place in psxAudio.midis of a handle, or -1. */
short PSX_midiReferenceGet(short midi)
{
    short i;

    if (midi != 0) {
        for (i = 0; i < psxAudio.midiCount; i++) {
            if (psxAudio.midiHandles[i].handle == midi)
                return psxAudio.midiHandles[i].index;
        }
    }
    return -1;
}

void PSX_midiStop(short midi)
{
    short index;
    short sep;
    short vab;
    short num;

    if (midi != 0) {
        index = PSX_midiReferenceGet(midi);
        if (index != -1 && psxAudio.midis[index].used != 0) {
            sep = psxAudio.midis[index].sep;
            vab = psxAudio.midis[index].vab;
            num = PSX_audioSepAccessNum(sep, vab);
            if (psxAudio.seps[sep].count > 0)
                SsSepStop(num, psxAudio.midis[index].seq);
            else
                SsSeqStop(num);
            PSX_midiHandleFree(midi);
        }
    }
}

/* Stopping music shortens the list, so this skips every other one. */
void PSX_midiStopAll(void)
{
    short i;

    for (i = 0; i < psxAudio.midiCount; i++)
        PSX_midiStop(psxAudio.midiHandles[i].handle);
}

void PSX_midiStopSep(short sep)
{
    short i = 0;
    short midi;
    short index;

    while (i < psxAudio.midiCount) {
        midi = psxAudio.midiHandles[i].handle;
        if (midi != 0) {
            index = PSX_midiReferenceGet(midi);
            if (index != -1 && psxAudio.midis[index].used != 0 && sep == psxAudio.midis[index].sep) {
                PSX_midiStop(midi);
                i = 0;
                continue;
            }
        }
        i++;
    }
}

void PSX_midiStopVab(short vab)
{
    short i = 0;
    short midi;
    short index;

    while (i < psxAudio.midiCount) {
        midi = psxAudio.midiHandles[i].handle;
        if (midi != 0) {
            index = PSX_midiReferenceGet(midi);
            if (index != -1 && psxAudio.midis[index].used != 0 && vab == psxAudio.midis[index].vab) {
                PSX_midiStop(midi);
                i = 0;
                continue;
            }
        }
        i++;
    }
}

/* Changes the tempo over a time in milliseconds. A tempo of 0 is meant to be the original one, but that asks for it
   with the place in the list instead of the handle. */
void PSX_midiTempoChange(short midi, int tempo, int time, AudioCallback callback)
{
    short index;
    int step;
    int frames;

    if (midi != 0) {
        index = PSX_midiReferenceGet(midi);
        if (index != -1 && psxAudio.midis[index].used != 0) {
            if (tempo == 0)
                tempo = PSX_midiTempoOriginal(index);
            step = (tempo - psxAudio.midis[index].tempo) << 5;
            frames = time / psxAudio.frameTime;
            if (frames > 0)
                step /= frames;
            psxAudio.midis[index].tempoTarget = tempo;
            if (step < 0)
                step = -step;
            else if (step == 0)
                step = 1;
            psxAudio.midis[index].tempoTarget = tempo;
            psxAudio.midis[index].tempoStep = step;
            psxAudio.midis[index].tempoRest = 0;
            psxAudio.midis[index].tempoCallback = callback;
        }
    }
}

/* The tempo in the music file. */
int PSX_midiTempoOriginal(short midi)
{
    SepInfo sepInfo;
    SeqInfo seqInfo;
    int tempo = 0;
    short index;
    short sep;
    short seq;

    if (midi == 0)
        return 0;
    index = PSX_midiReferenceGet(midi);
    if (index == -1)
        return 0;
    if (psxAudio.midis[index].used != 0) {
        tempo = psxAudio.midis[index].tempoOriginal;
        if (tempo <= 0) {
            sep = psxAudio.midis[index].sep;
            if (psxAudio.seps[sep].count > 0) {
                seq = psxAudio.midis[index].seq;
                PSX_audioSepInfo(psxAudio.seps[sep].data, psxAudio.seps[sep].size, &sepInfo);
                tempo = sepInfo.seqs[seq].tempo;
            } else {
                PSX_audioSeqInfo(psxAudio.seps[sep].data, psxAudio.seps[sep].size, &seqInfo);
                tempo = seqInfo.tempo;
            }
            psxAudio.midis[index].tempoOriginal = tempo;
        }
    }
    return tempo;
}

/* Sets how many voices are kept for music; the rest are for sounds. */
void PSX_midiVoiceMax(short voices)
{
    short i;

    if (voices < 0)
        voices = 8;
    for (i = voices; i < psxAudio.midiVoices; i++) {
        if (psxAudio.voices[i].handle != 0)
            PSX_sfxHandleFree(psxAudio.voices[i].handle);
    }
    for (i = psxAudio.midiVoices; i < voices; i++) {
        if (psxAudio.voices[i].handle != 0)
            PSX_sfxHandleFree(psxAudio.voices[i].handle);
    }
    psxAudio.midiVoices = voices;
    SsSetReservedVoice(psxAudio.midiVoices);
}

/* Changes the volume over a time in milliseconds. */
void PSX_midiVolumeChange(short midi, short left, short right, int time, AudioCallback callback)
{
    short index;
    int frames;
    int leftStep;
    int rightStep;

    if (midi != 0) {
        index = PSX_midiReferenceGet(midi);
        if (index != -1) {
            PSX_audioStereoAdjustVolume(&left, &right);
            if (psxAudio.midis[index].used != 0) {
                frames = time / psxAudio.frameTime;
                leftStep = (left - psxAudio.midis[index].left) << 7;
                rightStep = (right - psxAudio.midis[index].right) << 7;
                if (frames > 0) {
                    leftStep /= frames;
                    rightStep /= frames;
                }
                psxAudio.midis[index].leftTarget = left;
                psxAudio.midis[index].rightTarget = right;
                if (leftStep < 0)
                    leftStep = -leftStep;
                else if (leftStep == 0)
                    leftStep = 1;
                if (rightStep < 0)
                    rightStep = -rightStep;
                else if (rightStep == 0)
                    rightStep = 1;
                psxAudio.midis[index].leftStep = leftStep;
                psxAudio.midis[index].rightStep = rightStep;
                psxAudio.midis[index].leftRest = 0;
                psxAudio.midis[index].rightRest = 0;
                psxAudio.midis[index].volumeCallback = callback;
            }
        }
    }
}

void PSX_midiVolumeDeMuteAll(int time)
{
    short i;
    short index;
    short midi;

    for (i = 0; i < psxAudio.midiCount; i++) {
        index = psxAudio.midiHandles[i].index;
        midi = psxAudio.midiHandles[i].handle;
        if (psxAudio.midis[index].muted != 0) {
            psxAudio.midis[index].muted = 0;
            PSX_midiVolumeChange(midi, psxAudio.midis[index].leftSaved, psxAudio.midis[index].rightSaved, time, 0);
        }
    }
}

void PSX_midiVolumeMuteAll(int time)
{
    short i;
    short index;
    short midi;

    for (i = 0; i < psxAudio.midiCount; i++) {
        index = psxAudio.midiHandles[i].index;
        midi = psxAudio.midiHandles[i].handle;
        if (psxAudio.midis[index].muted == 0) {
            psxAudio.midis[index].leftSaved = psxAudio.midis[index].leftTarget;
            psxAudio.midis[index].rightSaved = psxAudio.midis[index].rightTarget;
            psxAudio.midis[index].muted = 1;
            PSX_midiVolumeChange(midi, 0, 0, time, 0);
        }
    }
}

void PSX_sfxFreeAll(void)
{
    while (psxAudio.vabCount > 0)
        PSX_sfxFreeVab(psxAudio.vabCount - 1);
    while (psxAudio.groupCount > 0)
        PSX_sfxGroupFree(psxAudio.groups[0].group);
}

void PSX_sfxFreeVab(short vab)
{
    PSX_sfxStopVab(vab);
    PSX_midiStopVab(vab);
    PSX_sfxPriorityFreeVab(vab);
    SsVabClose(psxAudio.vabs[vab].id);
    psxAudio.vabs[vab].id = 0;
    RTA_memFree2(psxAudio.vabs[vab].head);
    psxAudio.vabs[vab].head = 0;
    psxAudio.vabCount--;
}

void PSX_sfxFreeVabLastLoaded(void)
{
    if (psxAudio.vabCount > 0)
        PSX_sfxFreeVab(psxAudio.vabCount - 1);
}

/* Removes a group that has no sounds playing. */
void PSX_sfxGroupDelete(Group *group)
{
    short i;

    if (psxAudio.groupCount > 0 && group != 0 && group->count == 0) {
        i = 0;
        while (i < psxAudio.groupSfxCount) {
            if (psxAudio.groupSfx[i].group == group->group) {
                PSX_sfxGroupSfxDelete(&psxAudio.groupSfx[i]);
                i = 0;
            } else {
                i++;
            }
        }
        psxAudio.groupCount--;
        group->group = psxAudio.groups[psxAudio.groupCount].group;
        group->max = psxAudio.groups[psxAudio.groupCount].max;
        group->count = psxAudio.groups[psxAudio.groupCount].count;
    }
}

void PSX_sfxGroupFlagsDefault(short flags)
{
    psxAudio.groupFlags = flags;
}

void PSX_sfxGroupFree(short group)
{
    short i = 0;
    short j;

    while (i < psxAudio.groupCount) {
        if (psxAudio.groups[i].group == group) {
            j = 0;
            while (j < psxAudio.groupSfxCount) {
                if (psxAudio.groupSfx[j].group == group) {
                    while (psxAudio.groupSfx[j].count > 0)
                        PSX_sfxGroupSfxCountSubtract(psxAudio.groupSfx[j].voices[0]);
                    PSX_sfxGroupSfxDelete(&psxAudio.groupSfx[j]);
                    j = 0;
                } else {
                    j++;
                }
            }
            PSX_sfxGroupDelete(&psxAudio.groups[i]);
            i = 0;
        } else {
            i++;
        }
    }
}

Group *PSX_sfxGroupHandleGetPtr(short group)
{
    short i;

    for (i = 0; i < psxAudio.groupCount; i++) {
        if (psxAudio.groups[i].group == group)
            return &psxAudio.groups[i];
    }
    return 0;
}

/* Adds a voice to the group of its sound, if there is room. */
void PSX_sfxGroupSfxCountAdd(Voice *voice)
{
    GroupSfx *sfx;
    Group *group;

    if (voice != 0) {
        sfx = PSX_sfxGroupSfxGetPtr(voice->vab, voice->program, voice->tone);
        if (sfx != 0 && sfx->count + 1 <= sfx->max) {
            group = PSX_sfxGroupHandleGetPtr(sfx->group);
            if (group != 0 && group->count + 1 <= group->max && sfx->count < VOICE_MAX) {
                sfx->vab = voice->vab;
                sfx->program = voice->program;
                sfx->tone = voice->tone;
                sfx->voices[sfx->count] = voice;
                sfx->count++;
                group->count++;
            }
        }
    }
}

/* Takes a voice out of the group of its sound. */
void PSX_sfxGroupSfxCountSubtract(Voice *voice)
{
    GroupSfx *sfx;
    Group *group;
    short i;

    if (voice != 0) {
        sfx = PSX_sfxGroupSfxGetPtr(voice->vab, voice->program, voice->tone);
        if (sfx != 0) {
            group = PSX_sfxGroupHandleGetPtr(sfx->group);
            if (group != 0) {
                for (i = 0; i < sfx->count; i++) {
                    if (sfx->voices[i] == voice) {
                        sfx->count--;
                        sfx->voices[i] = sfx->voices[sfx->count];
                        sfx->voices[sfx->count] = 0;
                        break;
                    }
                }
                if (group->count > 0)
                    group->count--;
            }
        }
    }
}

void PSX_sfxGroupSfxDelete(GroupSfx *sfx)
{
    short i;

    if (psxAudio.groupSfxCount > 0 && sfx != 0 && sfx->count == 0) {
        psxAudio.groupSfxCount--;
        sfx->group = psxAudio.groupSfx[psxAudio.groupSfxCount].group;
        sfx->vab = psxAudio.groupSfx[psxAudio.groupSfxCount].vab;
        sfx->program = psxAudio.groupSfx[psxAudio.groupSfxCount].program;
        sfx->tone = psxAudio.groupSfx[psxAudio.groupSfxCount].tone;
        sfx->count = psxAudio.groupSfx[psxAudio.groupSfxCount].count;
        sfx->max = psxAudio.groupSfx[psxAudio.groupSfxCount].max;
        sfx->flags = psxAudio.groupSfx[psxAudio.groupSfxCount].flags;
        for (i = 0; i < VOICE_MAX; i++)
            sfx->voices[i] = psxAudio.groupSfx[psxAudio.groupSfxCount].voices[i];
        psxAudio.groupSfx[psxAudio.groupSfxCount].group = 0;
    }
}

GroupSfx *PSX_sfxGroupSfxGetPtr(short vab, short program, short tone)
{
    short i;

    for (i = 0; i < psxAudio.groupSfxCount; i++) {
        if (psxAudio.groupSfx[i].vab == vab && psxAudio.groupSfx[i].program == program && psxAudio.groupSfx[i].tone == tone)
            return &psxAudio.groupSfx[i];
    }
    return 0;
}

/* Picks a voice for a sound: a free one, or the oldest that is not more important. */
Voice *PSX_sfxGroupVoiceNew(short vab, short program, short tone, short priority)
{
    GroupSfx *sfx;
    Group *group;
    Voice *best;
    short i;
    short j;
    short age;
    short lowest;

    for (i = 0; i < VOICE_MAX; i++)
        psxAudio.voices[i].voice = i;
    group = 0;
    sfx = PSX_sfxGroupSfxGetPtr(vab, program, tone);
    if (sfx != 0)
        group = PSX_sfxGroupHandleGetPtr(sfx->group);
    if (sfx != 0 && group != 0) {
        if ((sfx->flags & 2) && !(sfx->flags & 1)) {
            if (sfx->count + 1 > sfx->max) {
                best = 0;
                age = 0;
                for (i = 0; i < sfx->count; i++) {
                    if (sfx->voices[i]->handle != 0 && sfx->voices[i]->age > age) {
                        age = sfx->voices[i]->age;
                        best = sfx->voices[i];
                    }
                }
                return best;
            }
        }
        if (group->count + 1 > group->max) {
            age = 0;
            best = 0;
            for (j = 0; j < psxAudio.groupSfxCount; j++) {
                if (psxAudio.groupSfx[j].group == sfx->group && (psxAudio.groupSfx[j].flags & 2)) {
                    for (i = 0; i < psxAudio.groupSfx[j].count; i++) {
                        if (sfx->voices[i]->handle != 0) {
                            if (psxAudio.groupSfx[j].voices[i]->priority <= priority && psxAudio.groupSfx[j].voices[i]->age > age) {
                                age = psxAudio.groupSfx[j].voices[i]->age;
                                best = psxAudio.groupSfx[j].voices[i];
                            }
                        }
                    }
                }
            }
            return best;
        }
    }
    for (i = psxAudio.midiVoices; i < VOICE_MAX; i++) {
        if (psxAudio.voices[i].handle == 0)
            return &psxAudio.voices[i];
    }
    for (i = psxAudio.midiVoices; i < VOICE_MAX; i++) {
        if (psxAudio.voices[i].keyOn == 0 && psxAudio.voices[i].stop == 1)
            return &psxAudio.voices[i];
    }
    if (sfx != 0 && (sfx->flags & 4)) {
        for (i = psxAudio.midiVoices - 1; i >= 0; i--) {
            if (psxAudio.voices[i].handle == 0 && psxAudio.voices[i].status == 0)
                return &psxAudio.voices[i];
        }
    }
    best = 0;
    lowest = priority;
    age = 0;
    for (i = psxAudio.midiVoices; i < VOICE_MAX; i++) {
        if (psxAudio.voices[i].priority <= lowest) {
            lowest = psxAudio.voices[i].priority;
            if (psxAudio.voices[i].age > age) {
                best = &psxAudio.voices[i];
                age = psxAudio.voices[i].age;
            }
        }
    }
    return best;
}

void PSX_sfxHandleFree(short handle)
{
    short i;

    for (i = 0; i < psxAudio.sfxCount; i++) {
        if (psxAudio.sfx[i].handle == handle) {
            SsUtKeyOffV(psxAudio.sfx[i].voice->voice);
            PSX_sfxGroupSfxCountSubtract(psxAudio.sfx[i].voice);
            psxAudio.sfx[i].voice->handle = 0;
            psxAudio.sfxCount--;
            psxAudio.sfx[i].handle = psxAudio.sfx[psxAudio.sfxCount].handle;
            psxAudio.sfx[i].voice = psxAudio.sfx[psxAudio.sfxCount].voice;
            psxAudio.sfx[psxAudio.sfxCount].handle = 0;
            psxAudio.sfx[psxAudio.sfxCount].voice = 0;
            break;
        }
    }
}

short PSX_sfxHandleNew(Voice *voice)
{
    short handle = 0;

    if (psxAudio.sfxCount < VOICE_MAX) {
        psxAudio.sfxReference++;
        if (psxAudio.sfxReference <= 0)
            psxAudio.sfxReference = 1;
        handle = psxAudio.sfxReference;
        psxAudio.sfx[psxAudio.sfxCount].handle = handle;
        psxAudio.sfx[psxAudio.sfxCount].voice = voice;
        psxAudio.sfxCount++;
    }
    return handle;
}

short PSX_sfxIsPlaying(short handle)
{
    short playing = 0;
    short i;

    if (handle != 0) {
        for (i = 0; i < psxAudio.sfxCount; i++) {
            if (psxAudio.sfx[i].handle == handle) {
                playing = 1;
                break;
            }
        }
    }
    return playing;
}

void PSX_sfxMasterVolumeGet(short *left, short *right)
{
    *left = psxAudio.sfxLeft;
    *right = psxAudio.sfxRight;
}

void PSX_sfxMasterVolumeSet(short left, short right)
{
    PSX_audioStereoAdjustVolume(&left, &right);
    psxAudio.sfxLeft = left;
    psxAudio.sfxRight = right;
    psxAudio.sfxVolumeChanged = 1;
}

/* Starts and stops voices, and changes their volume and pitch little by little. */
void PSX_sfxOncePerFrame(void)
{
    char status[VOICE_MAX];
    short i;
    int rest;
    int changed;

    SpuGetAllKeysStatus(status);
    for (i = 0; i < VOICE_MAX; i++) {
        psxAudio.voices[i].status = status[i];
        if (psxAudio.voices[i].handle != 0) {
            if (psxAudio.voices[i].age + 1 > 0)
                psxAudio.voices[i].age++;
            if (psxAudio.voices[i].keyOn != 0) {
                SsUtKeyOnV(i, psxAudio.vabs[psxAudio.voices[i].vab].id, psxAudio.voices[i].program, psxAudio.voices[i].tone,
                           psxAudio.voices[i].note, psxAudio.voices[i].fine, psxAudio.voices[i].left * psxAudio.sfxLeft / 127,
                           psxAudio.voices[i].right * psxAudio.sfxRight / 127);
                psxAudio.voices[i].keyOn = 0;
                psxAudio.voices[i].age = 0;
            } else if (psxAudio.voices[i].stop != 0) {
                PSX_sfxHandleFree(psxAudio.voices[i].handle);
            } else if ((psxAudio.voices[i].status == 0 || psxAudio.voices[i].status == 3) && psxAudio.voices[i].age >= 3) {
                PSX_sfxHandleFree(psxAudio.voices[i].handle);
            } else {
                if (psxAudio.voices[i].vab != -9) {
                    changed = psxAudio.sfxVolumeChanged;
                    changed |= PSX_audioAdjustShort(&psxAudio.voices[i].left, psxAudio.voices[i].leftTarget,
                                                    psxAudio.voices[i].leftStep, &psxAudio.voices[i].leftRest);
                    changed |= PSX_audioAdjustShort(&psxAudio.voices[i].right, psxAudio.voices[i].rightTarget,
                                                    psxAudio.voices[i].rightStep, &psxAudio.voices[i].rightRest);
                    if (changed != 0) {
                        SsUtSetVVol(i, psxAudio.voices[i].left * psxAudio.sfxLeft / 127,
                                    psxAudio.voices[i].right * psxAudio.sfxRight / 127);
                    } else if (psxAudio.voices[i].volumeCallback != 0) {
                        psxAudio.voices[i].volumeCallback(psxAudio.voices[i].handle);
                        psxAudio.voices[i].volumeCallback = 0;
                    }
                }
                rest = psxAudio.voices[i].pitchRest;
                changed = 0;
                changed |= PSX_audioAdjustShort(&psxAudio.voices[i].pitch, psxAudio.voices[i].pitchTarget,
                                                psxAudio.voices[i].pitchStep, &psxAudio.voices[i].pitchRest);
                if (changed != 0 || rest != psxAudio.voices[i].pitchRest) {
                    if (psxAudio.voices[i].pitch <= psxAudio.voices[i].pitchTarget)
                        psxAudio.voices[i].fine = psxAudio.voices[i].pitchRest;
                    else
                        psxAudio.voices[i].fine = 127 - psxAudio.voices[i].pitchRest;
                    SsUtChangePitch(i, psxAudio.vabs[psxAudio.voices[i].vab].id, psxAudio.voices[i].program,
                                    psxAudio.voices[i].note, psxAudio.voices[i].fine, psxAudio.voices[i].pitch,
                                    psxAudio.voices[i].fine);
                } else if (psxAudio.voices[i].pitchCallback != 0) {
                    psxAudio.voices[i].pitchCallback(psxAudio.voices[i].handle);
                    psxAudio.voices[i].pitchCallback = 0;
                }
            }
        } else {
            psxAudio.voices[i].age = 0;
        }
    }
    gPsxAudio = 0;
    for (i = psxAudio.midiVoices; i < VOICE_MAX; i++) {
        if (psxAudio.voices[i].handle == 0)
            gPsxAudio++;
    }
    psxAudio.sfxVolumeChanged = 0;
}

/* Starts a sound and returns its handle, or 0 when there is no voice for it. */
short PSX_sfxPlay(short vab, short program, short tone, short note, short fine, short left, short right, short flags)
{
    short handle;
    short priority;
    Voice *voice;

    PSX_audioStereoAdjustVolume(&left, &right);
    priority = PSX_sfxPriorityGet(vab, program, tone);
    handle = 0;
    voice = PSX_sfxGroupVoiceNew(vab, program, tone, priority);
    if (voice != 0) {
        if (voice->handle != 0)
            PSX_sfxHandleFree(voice->handle);
        voice->handle = PSX_sfxHandleNew(voice);
        voice->keyOn = 1;
        voice->stop = 0;
        voice->priority = priority;
        voice->vab = vab;
        voice->program = program;
        voice->tone = tone;
        voice->note = note;
        voice->fine = fine;
        voice->left = left;
        voice->right = right;
        voice->pitch = note;
        voice->flags = flags;
        voice->volumeCallback = 0;
        voice->leftTarget = left;
        voice->rightTarget = right;
        voice->leftSaved = left;
        voice->rightSaved = right;
        voice->muted = 0;
        voice->pitchCallback = 0;
        voice->pitchTarget = note;
        PSX_sfxGroupSfxCountAdd(voice);
        handle = voice->handle;
    }
    return handle;
}

/* Removes a changed priority. The last entry takes its place, but keeps this entry's priority. */
void PSX_sfxPriorityFree(short vab, short program, short tone)
{
    Priority *priority = PSX_sfxPriorityGetPtr(vab, program, tone);
    short i;

    if (priority != 0) {
        psxAudio.priorityCount--;
        priority->vab = psxAudio.priorities[psxAudio.priorityCount].vab;
        priority->program = psxAudio.priorities[psxAudio.priorityCount].program;
        priority->tone = psxAudio.priorities[psxAudio.priorityCount].tone;
    }
    for (i = 0; i < VOICE_MAX; i++) {
        if (psxAudio.voices[i].handle != 0 && psxAudio.voices[i].vab == vab && psxAudio.voices[i].program == program
            && psxAudio.voices[i].tone == tone)
            psxAudio.voices[i].priority = PSX_sfxPriorityGetOriginal(vab, program, tone);
    }
}

void PSX_sfxPriorityFreeVab(short vab)
{
    short i = 0;

    while (i < psxAudio.priorityCount) {
        if (psxAudio.priorities[i].vab == vab) {
            PSX_sfxPriorityFree(psxAudio.priorities[i].vab, psxAudio.priorities[i].program, psxAudio.priorities[i].tone);
            i = 0;
        } else {
            i++;
        }
    }
}

short PSX_sfxPriorityGet(short vab, short program, short tone)
{
    short priority = -1;
    short i;

    for (i = 0; i < psxAudio.priorityCount; i++) {
        if (psxAudio.priorities[i].vab == vab && psxAudio.priorities[i].program == program && psxAudio.priorities[i].tone == tone) {
            priority = psxAudio.priorities[i].priority;
            break;
        }
    }
    if (priority == -1)
        priority = PSX_sfxPriorityGetOriginal(vab, program, tone);
    return priority;
}

/* The priority in the sound bank. Each program has 16 tones of 32 bytes. */
unsigned char PSX_sfxPriorityGetOriginal(short vab, short program, short tone)
{
    return psxAudio.vabs[vab].head[0x820 + (tone + program * 16) * 32];
}

Priority *PSX_sfxPriorityGetPtr(short vab, short program, short tone)
{
    Priority *priority = 0;
    short i;

    for (i = 0; i < psxAudio.priorityCount; i++) {
        if (psxAudio.priorities[i].vab == vab && psxAudio.priorities[i].program == program && psxAudio.priorities[i].tone == tone)
            priority = &psxAudio.priorities[i];
    }
    return priority;
}

void PSX_sfxStop(short handle)
{
    Voice *voice = PSX_sfxVoiceGetPtr(handle);

    if (voice != 0)
        voice->stop = 1;
}

/* Starts at 1, so the first sound is not stopped. */
void PSX_sfxStopAll(void)
{
    short i;

    for (i = 1; i < VOICE_MAX; i++)
        PSX_sfxStop(psxAudio.sfx[i].handle);
}

void PSX_sfxStopVab(short vab)
{
    short i;

    for (i = 0; i < VOICE_MAX; i++) {
        if (psxAudio.voices[i].handle != 0 && psxAudio.voices[i].vab == vab)
            PSX_sfxHandleFree(psxAudio.voices[i].handle);
    }
}

Voice *PSX_sfxVoiceGetPtr(short handle)
{
    Voice *voice = 0;
    short i;

    if (handle != 0) {
        for (i = 0; i < psxAudio.sfxCount; i++) {
            if (psxAudio.sfx[i].handle == handle) {
                voice = psxAudio.sfx[i].voice;
                break;
            }
        }
    }
    return voice;
}

/* Changes the volume over a time in milliseconds. */
void PSX_sfxVolumeChange(short handle, short left, short right, int time, AudioCallback callback)
{
    Voice *voice;
    int frames;
    int leftStep;
    int rightStep;

    if (handle != 0) {
        voice = PSX_sfxVoiceGetPtr(handle);
        if (voice != 0) {
            PSX_audioStereoAdjustVolume(&left, &right);
            frames = time / psxAudio.frameTime;
            leftStep = (left - voice->left) << 7;
            rightStep = (right - voice->right) << 7;
            if (frames > 0) {
                leftStep /= frames;
                rightStep /= frames;
            }
            voice->leftTarget = left;
            voice->rightTarget = right;
            voice->volumeCallback = callback;
            if (leftStep < 0)
                leftStep = -leftStep;
            else if (leftStep == 0)
                leftStep = 1;
            if (rightStep < 0)
                rightStep = -rightStep;
            else if (rightStep == 0)
                rightStep = 1;
            voice->leftStep = leftStep;
            voice->rightStep = rightStep;
            voice->leftRest = 0;
            voice->rightRest = 0;
        }
    }
}

void PSX_sfxVolumeDeMuteAll(int time)
{
    short i;
    short handle;
    Voice *voice;

    for (i = 0; i < psxAudio.sfxCount; i++) {
        handle = psxAudio.sfx[i].handle;
        voice = PSX_sfxVoiceGetPtr(handle);
        if (voice->muted != 0) {
            voice->muted = 0;
            PSX_sfxVolumeChange(handle, voice->leftSaved, voice->rightSaved, time, 0);
        }
    }
}

void PSX_sfxVolumeMuteAll(int time)
{
    short i;
    short handle;
    Voice *voice;

    for (i = 0; i < psxAudio.sfxCount; i++) {
        handle = psxAudio.sfx[i].handle;
        voice = PSX_sfxVoiceGetPtr(handle);
        if (voice->muted == 0) {
            voice->muted = 1;
            voice->leftSaved = voice->leftTarget;
            voice->rightSaved = voice->rightTarget;
            PSX_sfxVolumeChange(handle, 0, 0, time, 0);
        }
    }
}

void PSX_vagFreeAll(void)
{
}

int PSX_vagLoadData(unsigned char *data, int size)
{
    return 0;
}

void PSX_vagOncePerFrame(void)
{
}

void PSX_vagStopAll(void)
{
}
