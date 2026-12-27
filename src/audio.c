/* Loads the music and the sounds of each room, and plays its background sounds. */

#include "level.h"

#define ROOM_COUNT 46

/* The files with the music and the sounds, as numbers in GAME.BAF. */
typedef struct AudioFiles {
    int midi;
    int vb2;               /* 0x04 */
    int vh2;
    int vb1;               /* 0x0C */
    int vh1;
    void (*callback)(short midi, short mark, short data); /* 0x14, called at marks in the music */
} AudioFiles;

/* The files that are loaded now, and the numbers they got. */
typedef struct AudioAsset {
    AudioFiles files;
    short sep;             /* 0x18 */
    short vab2;
    short vab1;            /* 0x1C */
} AudioAsset;

typedef struct Audio {
    AudioFiles unk00[2];
    AudioFiles system;     /* 0x30 */
    AudioAsset systemNow;  /* 0x48 */
    AudioAsset scenarioNow; /* 0x68 */
    AudioFiles scenarios[ROOM_COUNT]; /* 0x88 */
    AudioAsset roomNow;    /* 0x4D8 */
    AudioFiles rooms[ROOM_COUNT]; /* 0x4F8 */
    short voices[ROOM_COUNT]; /* 0x948, how many voices the music can use */
    short sepCount;        /* 0x9A4 */
    short vabCount;
} Audio;

typedef struct Room {
    int unk00;
    int file;              /* 0x04 */
    char *name;
    signed char scenario;  /* 0x0C */
    void (*init)(void);    /* 0x10 */
} Room;

typedef struct Globals {
    short scenarioMidi;    /* the music that is playing */
    short roomMidi;
    unsigned int time;     /* 0x04 */
    int flags;             /* 0x08 */
    int ambientTimer;      /* 0x0C, steps until the next background sound */
    int pick;              /* 0x10 */
    int lastPick;          /* 0x14 */
    int extraMusic;        /* 0x18, steps to play the hidden part of the music. Nothing sets it. */
} Globals;

typedef int (*ChunkHandler)(int data, int size);

extern int fileOpenBaf(int file);
extern int fileGetlength(int file);
extern int fileRead(int dest, int size, int file);
extern int fileClose(int file);
extern int bafIsFileType(int file, char *type);
extern int RTA_memAlloc2(int size);
extern void RTA_memSet(void *data, int value, int size);
extern Actor *findCharacter(Actor *after, char *name);
extern int xaIsPlaying(void);
extern void xaTest(int file, int channel, int seconds);

extern int PSX_audioChunkHandlerSfxVb(int data, int size);
extern int PSX_audioChunkHandlerSfxVh(int data, int size);
extern int PSX_audioChunkHandlerMidiSeq(int data, int size);
extern int PSX_audioChunkHandlerMidiSep(int data, int size);
extern int PSX_vagLoadData(int data, int size);
extern void PSX_sfxFreeVabLastLoaded(void);
extern void PSX_midiFreeSepLastLoaded(void);
extern void PSX_audioLevelInit(void);
extern void PSX_audioMillisecondsPerFrame(int ms);
extern void PSX_midiVoiceMax(short voices);
extern void PSX_audioReverbSet(int type, int left, int right, int delay, int feedback);
extern int PSX_sfxPlay(short vab, int program, int tone, int note, int fine, int left, int right, int flags);
extern int PSX_midiPlay(short sep, short vab, int seq, int a, int b, int c);
extern int PSX_midiChannelMuteGet(short midi);
extern void PSX_midiChannelMuteSet(short midi, int mute);
extern void PSX_midiVolumeChange(short midi, int left, int right, int time, int a);
extern int PSX_midiTempoOriginal(short midi);
extern void PSX_midiTempoChange(short midi, int tempo, int time, int a);
extern void PSX_midiMarkCallbackSet(short midi, void (*callback)(short midi, short mark, short data));

extern Globals g;
extern Audio audio;
extern Room D_8006176C[ROOM_COUNT];
extern signed char loadScreenData;
extern Actor *D_8008DF3C; /* the HUD in "Where the Wild Things Aren't" */
extern short gCallbackData;

int PSX_midiPlayS(int seq, int b, int c);
int PSX_midiPlayR(int seq, int b, int c);

/* The background sounds, and a hidden part of the music in three rooms. */
void audioAmbientRoom(int room)
{
    if (g.flags & 1) {
        goto music;
    }
    if (g.ambientTimer) {
        g.ambientTimer--;
    } else {
        g.ambientTimer = RTA_random(1, 100);
    }
    if (g.ambientTimer) {
        goto music;
    }
    switch (room) {
    case 17:
        switch (RTA_random(0, 4)) {
        case 0:
            PSX_sfxPlayR(0, 0, 60, 0, 80, 80);
            break;
        case 1:
            PSX_sfxPlayR(0, 1, 60, 0, 80, 80);
            break;
        case 2:
            PSX_sfxPlayR(0, 3, 60, 0, 80, 80);
            break;
        }
        break;
    case 28:
        while (g.pick == g.lastPick) {
            g.pick = RTA_random(0, 35);
        }
        g.lastPick = g.pick;
        switch (g.pick) {
        case 0:
            if (!xaIsPlaying()) {
                xaTest(1, 14, 3);
            }
            g.lastPick = 0;
            break;
        default:
            g.lastPick = 1;
            break;
        }
        break;
    case 29:
        while (g.pick == g.lastPick) {
            g.pick = RTA_random(0, 75);
        }
        switch (g.pick) {
        case 0:
            if (!xaIsPlaying()) {
                xaTest(1, 14, 3);
            }
            g.lastPick = 0;
            break;
        case 1:
            if (!xaIsPlaying()) {
                xaTest(1, 3, 2);
            }
            g.lastPick = 1;
            break;
        case 2:
            if (!xaIsPlaying()) {
                xaTest(1, 0, 3);
            }
            g.lastPick = 2;
            break;
        case 3:
            if (!xaIsPlaying()) {
                xaTest(1, 1, 3);
            }
            g.lastPick = 3;
            break;
        case 4:
            if (!xaIsPlaying()) {
                xaTest(2, 8, 2);
            }
            g.lastPick = 4;
            break;
        }
        break;
    case 30:
        while (g.pick == g.lastPick) {
            g.pick = RTA_random(0, 50);
        }
        g.lastPick = g.pick;
        switch (g.pick) {
        case 0:
            if (!xaIsPlaying()) {
                xaTest(1, 13, 4);
            }
            break;
        case 1:
            if (!xaIsPlaying()) {
                xaTest(1, 4, 3);
            }
            break;
        }
        break;
    case 31:
        switch (RTA_random(0, 14)) {
        case 0:
            PSX_sfxPlayR(0, 0, 60, 0, 80, 80);
            break;
        case 1:
            PSX_sfxPlayR(0, 1, 60, 0, 80, 80);
            break;
        case 2:
            PSX_sfxPlayR(0, 2, 60, 0, 80, 80);
            break;
        case 3:
            PSX_sfxPlayR(0, 3, 60, 0, 80, 80);
            break;
        case 4:
        case 6:
            PSX_sfxPlayR(0, 4, 60, 0, 80, 80);
            break;
        case 5:
        case 7:
            PSX_sfxPlayR(0, 5, 60, 0, 80, 80);
            break;
        case 8:
            PSX_sfxPlayR(0, 6, 60, 0, 80, 80);
            break;
        case 9:
            PSX_sfxPlayR(0, 7, 60, 0, 80, 80);
            break;
        }
        break;
    case 26:
        switch (RTA_random(0, 6)) {
        case 0:
            PSX_sfxPlayR(0, 1, 60, 0, 100, 100);
            break;
        case 1:
            PSX_sfxPlayR(0, 1, 60, 0, 50, 50);
            break;
        case 3:
            PSX_sfxPlayR(0, 1, 60, 0, 30, 30);
            break;
        }
        break;
    case 25:
        switch (RTA_random(0, 3)) {
        case 0:
            PSX_sfxPlayR(0, 1, 59, 0, 80, 80);
            break;
        case 1:
            PSX_sfxPlayR(0, 2, 58, 0, 80, 80);
            break;
        case 2:
            PSX_sfxPlayR(0, 3, 57, 0, 80, 80);
            break;
        case 3:
            PSX_sfxPlayR(0, 4, 56, 0, 80, 80);
            break;
        }
        break;
    case 27:
        switch (RTA_random(0, 3)) {
        case 0:
            PSX_sfxPlayR(0, 5, 60, 0, 110, 110);
            break;
        case 1:
            PSX_sfxPlayR(0, 5, 60, 0, 50, 50);
            break;
        case 2:
            PSX_sfxPlayR(0, 5, 60, 0, 15, 15);
            break;
        }
        break;
    case 2:
        if (!xaIsPlaying()) {
            switch (RTA_random(0, 450)) {
            case 0:
            case 1:
            case 4:
                break;
            case 2:
                xaTest(4, 3, 3);
                break;
            case 3:
                xaTest(4, 4, 4);
                break;
            }
        }
        break;
    case 37:
        switch (RTA_random(0, 5)) {
        case 0:
            PSX_sfxPlayR(0, 0, 60, 0, 80, 80);
            break;
        case 1:
            PSX_sfxPlayR(0, 1, 61, 0, 80, 80);
            break;
        case 2:
            PSX_sfxPlayR(0, 2, 60, 0, 80, 80);
            break;
        case 3:
            PSX_sfxPlayR(0, 0, 60, 0, 40, 40);
            break;
        case 4:
            PSX_sfxPlayR(0, 1, 61, 0, 40, 40);
            break;
        case 5:
            PSX_sfxPlayR(0, 2, 60, 0, 40, 40);
            break;
        }
        break;
    case 38:
        switch (RTA_random(0, 7)) {
        case 0:
            PSX_sfxPlayR(0, 0, 60, 0, 80, 80);
            break;
        case 1:
            PSX_sfxPlayR(0, 1, 61, 0, 80, 80);
            break;
        case 2:
            PSX_sfxPlayR(0, 2, 60, 0, 80, 80);
            break;
        case 3:
            PSX_sfxPlayR(0, 3, 60, 0, 80, 80);
            break;
        case 4:
            PSX_sfxPlayR(0, 0, 60, 0, 40, 40);
            break;
        case 5:
            PSX_sfxPlayR(0, 1, 61, 0, 40, 40);
            break;
        case 6:
            PSX_sfxPlayR(0, 2, 60, 0, 40, 40);
            break;
        case 7:
            PSX_sfxPlayR(0, 3, 60, 0, 40, 40);
            break;
        }
        break;
    case 40:
        switch (RTA_random(0, 3)) {
        case 0:
            PSX_sfxPlayR(0, 0, 60, 0, 80, 80);
            break;
        case 1:
            PSX_sfxPlayR(0, 1, 61, 0, 80, 80);
            break;
        case 2:
            PSX_sfxPlayR(0, 0, 60, 0, 40, 40);
            break;
        case 3:
            PSX_sfxPlayR(0, 1, 61, 0, 40, 40);
            break;
        }
        break;
    case 41:
        switch (RTA_random(0, 3)) {
        case 0:
            PSX_sfxPlayR(0, 1, 61, 0, 80, 80);
            break;
        case 1:
            PSX_sfxPlayR(0, 2, 60, 0, 80, 80);
            break;
        case 2:
            PSX_sfxPlayR(0, 1, 61, 0, 40, 40);
            break;
        case 3:
            PSX_sfxPlayR(0, 2, 60, 0, 40, 40);
            break;
        }
        break;
    case 42:
        switch (RTA_random(0, 3)) {
        case 0:
            PSX_sfxPlayR(0, 1, 61, 0, 40, 40);
            break;
        case 1:
            PSX_sfxPlayR(0, 2, 60, 0, 40, 40);
            break;
        case 2:
            PSX_sfxPlayR(0, 1, 61, 0, 20, 20);
            break;
        case 3:
            PSX_sfxPlayR(0, 2, 60, 0, 20, 20);
            break;
        }
        break;
    case 39:
        switch (RTA_random(0, 3)) {
        case 0:
            PSX_sfxPlayR(0, 0, 60, 0, 80, 80);
            break;
        case 1:
            PSX_sfxPlayR(0, 1, 61, 0, 80, 80);
            break;
        case 2:
            PSX_sfxPlayR(0, 0, 60, 0, 40, 40);
            break;
        case 3:
            PSX_sfxPlayR(0, 1, 61, 0, 40, 40);
            break;
        }
        break;
    case 43:
        switch (RTA_random(0, 7)) {
        case 0:
            PSX_sfxPlayR(0, 0, 60, 0, 80, 80);
            break;
        case 1:
            PSX_sfxPlayR(0, 1, 61, 0, 80, 80);
            break;
        case 2:
            PSX_sfxPlayR(0, 2, 60, 0, 80, 80);
            break;
        case 3:
            PSX_sfxPlayR(0, 3, 60, 0, 80, 80);
            break;
        case 4:
            PSX_sfxPlayR(0, 0, 60, 0, 40, 40);
            break;
        case 5:
            PSX_sfxPlayR(0, 1, 61, 0, 40, 40);
            break;
        case 6:
            PSX_sfxPlayR(0, 2, 60, 0, 40, 40);
            break;
        case 7:
            PSX_sfxPlayR(0, 3, 60, 0, 40, 40);
            break;
        }
        break;
    default:
        break;
    }
music:
    if (room == 28 || room == 29 || room == 30) {
        if (g.extraMusic) {
            if (PSX_midiChannelMuteGet(g.scenarioMidi) >= 0) {
                PSX_midiChannelMuteSet(g.scenarioMidi, PSX_midiChannelMuteGet(g.scenarioMidi) & ~0x4000);
                PSX_midiVolumeChange(g.scenarioMidi, 127, 127, 2000, 0);
                PSX_midiTempoChange(g.scenarioMidi, PSX_midiTempoOriginal(g.scenarioMidi) + 5, 250, 0);
            }
            g.extraMusic--;
        } else if (PSX_midiChannelMuteGet(g.scenarioMidi) == 0) {
            PSX_midiChannelMuteSet(g.scenarioMidi, 0x4000);
            PSX_midiVolumeChange(g.scenarioMidi, 65, 65, 1000, 0);
            PSX_midiTempoChange(g.scenarioMidi, PSX_midiTempoOriginal(g.scenarioMidi), 1000, 0);
        }
    }
}

int audioLoad(int file, ChunkHandler handler)
{
    int handle = fileOpenBaf(file);
    int size = fileGetlength(handle);
    int data = RTA_memAlloc2(size);
    int result;

    fileRead(data, size, handle);
    fileClose(handle);
    if (handler) {
        result = handler(data, size);
        if (handler == PSX_vagLoadData) {
            return result;
        }
    }
    return data;
}

void audioAssetSfxFree(AudioAsset *asset, AudioFiles *files, int which)
{
    if ((which & 1) && asset->files.vb1) {
        PSX_sfxFreeVabLastLoaded();
        asset->files.vb1 = 0;
        asset->files.vh1 = 0;
        asset->vab1 = -1;
        audio.vabCount--;
    }
    if ((which & 2) && asset->files.vb2) {
        PSX_sfxFreeVabLastLoaded();
        asset->files.vb2 = 0;
        asset->files.vh2 = 0;
        asset->vab2 = -1;
        audio.vabCount--;
    }
}

void audioAssetSfxLoad(AudioAsset *asset, AudioFiles *files, int which)
{
    if (which & 1) {
        audioLoad(files->vh1, PSX_audioChunkHandlerSfxVh);
        audioLoad(files->vb1, PSX_audioChunkHandlerSfxVb);
        asset->files.vb1 = files->vb1;
        asset->files.vh1 = files->vh1;
        asset->vab1 = audio.vabCount;
        audio.vabCount++;
    }
    if (which & 2) {
        audioLoad(files->vh2, PSX_audioChunkHandlerSfxVh);
        audioLoad(files->vb2, PSX_audioChunkHandlerSfxVb);
        asset->files.vb2 = files->vb2;
        asset->files.vh2 = files->vh2;
        asset->vab2 = audio.vabCount;
        audio.vabCount++;
    }
}

void audioAssetMidiFree(AudioAsset *asset, AudioFiles *files)
{
    if (asset->files.midi) {
        PSX_midiFreeSepLastLoaded();
        asset->files.midi = 0;
        asset->sep = -1;
        audio.sepCount--;
    }
}

void audioAssetMidiLoad(AudioAsset *asset, AudioFiles *files)
{
    if (bafIsFileType(files->midi, ".SEQ")) {
        audioLoad(files->midi, PSX_audioChunkHandlerMidiSeq);
    } else if (bafIsFileType(files->midi, ".SEP")) {
        audioLoad(files->midi, PSX_audioChunkHandlerMidiSep);
    }
    asset->files.midi = files->midi;
    asset->sep = audio.sepCount;
    audio.sepCount++;
}

/* The music has reached a mark: everyone in "Where the Wild Things Aren't" is told about the beat. */
void DANA_CallBack(short midi, short mark, short data)
{
    Actor *actor;

    if (!(D_8008DA88->unk18 & 3)) {
        gCallbackData = mark;
        actor = findCharacter(0, "wdonnie");
        if (actor) {
            actor->response(4, actor);
        }
        actor = findCharacter(0, "pebbles");
        if (actor) {
            actor->response(4, actor);
        }
        if (D_8008DF3C) {
            D_8008DF3C->response(4, D_8008DF3C);
        }
    }
}

void audioModuleInit(void)
{
    short i;

    RTA_memSet(&audio, 0, sizeof(audio));
    audio.roomNow.sep = -1;
    audio.roomNow.vab2 = -1;
    audio.roomNow.vab1 = -1;

    audio.rooms[35].midi = 0;
    audio.rooms[35].vb2 = 0;
    audio.rooms[35].vh2 = 0;
    audio.rooms[35].vb1 = 242;
    audio.rooms[35].vh1 = 243;
    audio.rooms[35].callback = 0;

    audio.rooms[28].midi = 212;
    audio.rooms[28].vb2 = 213;
    audio.rooms[28].vh2 = 214;
    audio.rooms[28].vb1 = 215;
    audio.rooms[28].vh1 = 216;
    audio.rooms[28].callback = 0;

    audio.rooms[29].midi = 212;
    audio.rooms[29].vb2 = 213;
    audio.rooms[29].vh2 = 214;
    audio.rooms[29].vb1 = 215;
    audio.rooms[29].vh1 = 216;
    audio.rooms[29].callback = 0;

    audio.rooms[30].midi = 212;
    audio.rooms[30].vb2 = 213;
    audio.rooms[30].vh2 = 214;
    audio.rooms[30].vb1 = 215;
    audio.rooms[30].vh1 = 216;
    audio.rooms[30].callback = 0;

    audio.rooms[4].midi = 255;
    audio.rooms[4].vb2 = 256;
    audio.rooms[4].vh2 = 257;
    audio.rooms[4].vb1 = 258;
    audio.rooms[4].vh1 = 259;
    audio.rooms[4].callback = DANA_CallBack;

    audio.rooms[0].midi = 130;
    audio.rooms[0].vb2 = 131;
    audio.rooms[0].vh2 = 132;
    audio.rooms[0].vb1 = 133;
    audio.rooms[0].vh1 = 134;
    audio.rooms[0].callback = 0;

    audio.rooms[1].midi = 130;
    audio.rooms[1].vb2 = 131;
    audio.rooms[1].vh2 = 132;
    audio.rooms[1].vb1 = 133;
    audio.rooms[1].vh1 = 134;
    audio.rooms[1].callback = 0;

    audio.rooms[27].midi = 207;
    audio.rooms[27].vb2 = 210;
    audio.rooms[27].vh2 = 211;
    audio.rooms[27].vb1 = 208;
    audio.rooms[27].vh1 = 209;
    audio.rooms[27].callback = 0;

    audio.rooms[25].midi = 197;
    audio.rooms[25].vb2 = 198;
    audio.rooms[25].vh2 = 199;
    audio.rooms[25].vb1 = 200;
    audio.rooms[25].vh1 = 201;
    audio.rooms[25].callback = 0;

    audio.rooms[18].midi = 180;
    audio.rooms[18].vb2 = 183;
    audio.rooms[18].vh2 = 184;
    audio.rooms[18].vb1 = 181;
    audio.rooms[18].vh1 = 182;
    audio.rooms[18].callback = 0;

    audio.rooms[19].midi = 180;
    audio.rooms[19].vb2 = 183;
    audio.rooms[19].vh2 = 184;
    audio.rooms[19].vb1 = 181;
    audio.rooms[19].vh1 = 182;
    audio.rooms[19].callback = 0;

    audio.rooms[20].midi = 180;
    audio.rooms[20].vb2 = 183;
    audio.rooms[20].vh2 = 184;
    audio.rooms[20].vb1 = 181;
    audio.rooms[20].vh1 = 182;
    audio.rooms[20].callback = 0;

    audio.rooms[21].midi = 180;
    audio.rooms[21].vb2 = 183;
    audio.rooms[21].vh2 = 184;
    audio.rooms[21].vb1 = 181;
    audio.rooms[21].vh1 = 182;
    audio.rooms[21].callback = 0;

    audio.rooms[22].midi = 180;
    audio.rooms[22].vb2 = 183;
    audio.rooms[22].vh2 = 184;
    audio.rooms[22].vb1 = 181;
    audio.rooms[22].vh1 = 182;
    audio.rooms[22].callback = 0;

    audio.rooms[23].midi = 180;
    audio.rooms[23].vb2 = 183;
    audio.rooms[23].vh2 = 184;
    audio.rooms[23].vb1 = 181;
    audio.rooms[23].vh1 = 182;
    audio.rooms[23].callback = 0;

    audio.rooms[24].midi = 180;
    audio.rooms[24].vb2 = 183;
    audio.rooms[24].vh2 = 184;
    audio.rooms[24].vb1 = 181;
    audio.rooms[24].vh1 = 182;
    audio.rooms[24].callback = 0;

    audio.rooms[2].midi = 151;
    audio.rooms[2].vb2 = 152;
    audio.rooms[2].vh2 = 153;
    audio.rooms[2].vb1 = 154;
    audio.rooms[2].vh1 = 155;
    audio.rooms[2].callback = 0;

    audio.rooms[3].midi = 151;
    audio.rooms[3].vb2 = 152;
    audio.rooms[3].vh2 = 153;
    audio.rooms[3].vb1 = 154;
    audio.rooms[3].vh1 = 155;
    audio.rooms[3].callback = 0;

    audio.rooms[5].midi = 163;
    audio.rooms[5].vb2 = 164;
    audio.rooms[5].vh2 = 165;
    audio.rooms[5].vb1 = 166;
    audio.rooms[5].vh1 = 167;
    audio.rooms[5].callback = 0;

    audio.rooms[6].midi = 163;
    audio.rooms[6].vb2 = 164;
    audio.rooms[6].vh2 = 165;
    audio.rooms[6].vb1 = 166;
    audio.rooms[6].vh1 = 167;
    audio.rooms[6].callback = 0;

    audio.rooms[7].midi = 163;
    audio.rooms[7].vb2 = 164;
    audio.rooms[7].vh2 = 165;
    audio.rooms[7].vb1 = 166;
    audio.rooms[7].vh1 = 167;
    audio.rooms[7].callback = 0;

    audio.rooms[8].midi = 163;
    audio.rooms[8].vb2 = 164;
    audio.rooms[8].vh2 = 165;
    audio.rooms[8].vb1 = 166;
    audio.rooms[8].vh1 = 167;
    audio.rooms[8].callback = 0;

    audio.rooms[9].midi = 163;
    audio.rooms[9].vb2 = 164;
    audio.rooms[9].vh2 = 165;
    audio.rooms[9].vb1 = 166;
    audio.rooms[9].vh1 = 167;
    audio.rooms[9].callback = 0;

    audio.rooms[10].midi = 163;
    audio.rooms[10].vb2 = 164;
    audio.rooms[10].vh2 = 165;
    audio.rooms[10].vb1 = 166;
    audio.rooms[10].vh1 = 167;
    audio.rooms[10].callback = 0;

    audio.rooms[11].midi = 163;
    audio.rooms[11].vb2 = 164;
    audio.rooms[11].vh2 = 165;
    audio.rooms[11].vb1 = 166;
    audio.rooms[11].vh1 = 167;
    audio.rooms[11].callback = 0;

    audio.rooms[12].midi = 163;
    audio.rooms[12].vb2 = 164;
    audio.rooms[12].vh2 = 165;
    audio.rooms[12].vb1 = 166;
    audio.rooms[12].vh1 = 167;
    audio.rooms[12].callback = 0;

    audio.rooms[13].midi = 163;
    audio.rooms[13].vb2 = 164;
    audio.rooms[13].vh2 = 165;
    audio.rooms[13].vb1 = 166;
    audio.rooms[13].vh1 = 167;
    audio.rooms[13].callback = 0;

    audio.rooms[14].midi = 163;
    audio.rooms[14].vb2 = 164;
    audio.rooms[14].vh2 = 165;
    audio.rooms[14].vb1 = 166;
    audio.rooms[14].vh1 = 167;
    audio.rooms[14].callback = 0;

    audio.rooms[15].midi = 163;
    audio.rooms[15].vb2 = 164;
    audio.rooms[15].vh2 = 165;
    audio.rooms[15].vb1 = 166;
    audio.rooms[15].vh1 = 167;
    audio.rooms[15].callback = 0;

    audio.rooms[16].midi = 168;
    audio.rooms[16].vb2 = 169;
    audio.rooms[16].vh2 = 170;
    audio.rooms[16].vb1 = 171;
    audio.rooms[16].vh1 = 172;
    audio.rooms[16].callback = 0;

    audio.rooms[17].midi = 173;
    audio.rooms[17].vb2 = 174;
    audio.rooms[17].vh2 = 175;
    audio.rooms[17].vb1 = 176;
    audio.rooms[17].vh1 = 177;
    audio.rooms[17].callback = 0;

    audio.rooms[26].midi = 202;
    audio.rooms[26].vb2 = 203;
    audio.rooms[26].vh2 = 204;
    audio.rooms[26].vb1 = 205;
    audio.rooms[26].vh1 = 206;
    audio.rooms[26].callback = 0;

    audio.rooms[31].midi = 217;
    audio.rooms[31].vb2 = 218;
    audio.rooms[31].vh2 = 219;
    audio.rooms[31].vb1 = 220;
    audio.rooms[31].vh1 = 221;
    audio.rooms[31].callback = 0;

    audio.rooms[32].midi = 244;
    audio.rooms[32].vb2 = 245;
    audio.rooms[32].vh2 = 246;
    audio.rooms[32].vb1 = 247;
    audio.rooms[32].vh1 = 248;
    audio.rooms[32].callback = 0;

    audio.rooms[34].midi = 250;
    audio.rooms[34].vb2 = 251;
    audio.rooms[34].vh2 = 252;
    audio.rooms[34].vb1 = 253;
    audio.rooms[34].vh1 = 254;
    audio.rooms[34].callback = 0;

    audio.rooms[33].midi = 249;
    audio.rooms[33].vb2 = 251;
    audio.rooms[33].vh2 = 252;
    audio.rooms[33].vb1 = 253;
    audio.rooms[33].vh1 = 254;
    audio.rooms[33].callback = 0;

    audio.rooms[36].midi = 146;
    audio.rooms[36].vb2 = 147;
    audio.rooms[36].vh2 = 148;
    audio.rooms[36].vb1 = 0;
    audio.rooms[36].vh1 = 0;
    audio.rooms[36].callback = 0;

    audio.rooms[37].midi = 0;
    audio.rooms[37].vb2 = 0;
    audio.rooms[37].vh2 = 0;
    audio.rooms[37].vb1 = 232;
    audio.rooms[37].vh1 = 233;
    audio.rooms[37].callback = 0;

    audio.rooms[38].midi = 0;
    audio.rooms[38].vb2 = 0;
    audio.rooms[38].vh2 = 0;
    audio.rooms[38].vb1 = 135;
    audio.rooms[38].vh1 = 136;
    audio.rooms[38].callback = 0;

    audio.rooms[39].midi = 0;
    audio.rooms[39].vb2 = 0;
    audio.rooms[39].vh2 = 0;
    audio.rooms[39].vb1 = 142;
    audio.rooms[39].vh1 = 143;
    audio.rooms[39].callback = 0;

    audio.rooms[40].midi = 0;
    audio.rooms[40].vb2 = 0;
    audio.rooms[40].vh2 = 0;
    audio.rooms[40].vb1 = 144;
    audio.rooms[40].vh1 = 145;
    audio.rooms[40].callback = 0;

    audio.rooms[41].midi = 0;
    audio.rooms[41].vb2 = 0;
    audio.rooms[41].vh2 = 0;
    audio.rooms[41].vb1 = 156;
    audio.rooms[41].vh1 = 157;
    audio.rooms[41].callback = 0;

    audio.rooms[42].midi = 0;
    audio.rooms[42].vb2 = 0;
    audio.rooms[42].vh2 = 0;
    audio.rooms[42].vb1 = 178;
    audio.rooms[42].vh1 = 179;
    audio.rooms[42].callback = 0;

    audio.rooms[43].midi = 0;
    audio.rooms[43].vb2 = 0;
    audio.rooms[43].vh2 = 0;
    audio.rooms[43].vb1 = 185;
    audio.rooms[43].vh1 = 186;
    audio.rooms[43].callback = 0;

    audio.rooms[44].midi = 146;
    audio.rooms[44].vb2 = 147;
    audio.rooms[44].vh2 = 148;
    audio.rooms[44].vb1 = 149;
    audio.rooms[44].vh1 = 150;
    audio.rooms[44].callback = 0;

    audio.rooms[45].midi = 146;
    audio.rooms[45].vb2 = 147;
    audio.rooms[45].vh2 = 148;
    audio.rooms[45].vb1 = 149;
    audio.rooms[45].vh1 = 150;
    audio.rooms[45].callback = 0;

    for (i = 0; i < ROOM_COUNT; i++) {
        audio.voices[i] = 16;
    }
    audio.voices[28] = 16;
    audio.scenarioNow.sep = -1;
    audio.scenarioNow.vab2 = -1;
    audio.scenarioNow.vab1 = -1;
    audio.systemNow.sep = -1;
    audio.systemNow.vab2 = -1;
    audio.systemNow.vab1 = -1;
    audio.system.midi = 0;
    audio.system.vb2 = 0;
    audio.system.vh2 = 0;
    audio.system.vb1 = 0;
    audio.system.vh1 = 0;
    audio.system.callback = 0;
}

void audioAi(void)
{
    audioAmbientRoom(D_8008DA88->level);
}

int PSX_sfxPlayR(int bank, int sound, int note, int fine, short left, short right)
{
    return PSX_sfxPlay(audio.roomNow.vab1, bank, sound, note, fine, left, right, 0);
}

/* Loads what a room needs, and frees what it doesn't. The last loaded has to be freed first. */
void audioStart(short room)
{
    int scenario = D_8006176C[room].scenario;
    AudioFiles *roomFiles = &audio.rooms[room];
    AudioFiles *scenarioFiles = &audio.scenarios[scenario];
    AudioFiles *systemFiles = &audio.system;
    AudioAsset *roomNow = &audio.roomNow;
    AudioAsset *scenarioNow = &audio.scenarioNow;
    AudioAsset *systemNow = &audio.systemNow;
    short system2, system1, scenario2, scenario1, room2, room1;
    short systemMidi, scenarioMidi, roomMidi;

    system2 = systemNow->files.vb2 && systemNow->files.vb2 != systemFiles->vb2;
    system1 = system2 || (systemNow->files.vb1 && systemNow->files.vb1 != systemFiles->vb1);
    scenario2 = system1 || (scenarioNow->files.vb2 && scenarioNow->files.vb2 != scenarioFiles->vb2);
    scenario1 = scenario2 || (scenarioNow->files.vb1 && scenarioNow->files.vb1 != scenarioFiles->vb1);
    room2 = scenario1 || roomNow->files.vb2;
    room1 = room2 || roomNow->files.vb1;
    if (room1) {
        audioAssetSfxFree(roomNow, roomFiles, 1);
    }
    if (room2) {
        audioAssetSfxFree(roomNow, roomFiles, 2);
    }
    if (scenario1) {
        audioAssetSfxFree(scenarioNow, scenarioFiles, 1);
    }
    if (scenario2) {
        audioAssetSfxFree(scenarioNow, scenarioFiles, 2);
    }
    if (system1) {
        audioAssetSfxFree(systemNow, systemFiles, 1);
    }
    if (system2) {
        audioAssetSfxFree(systemNow, systemFiles, 2);
    }

    systemMidi = systemNow->files.midi && systemNow->files.midi != systemFiles->midi;
    scenarioMidi = systemMidi || (scenarioNow->files.midi && scenarioNow->files.midi != scenarioFiles->midi);
    roomMidi = scenarioMidi || roomNow->files.midi;
    if (roomMidi) {
        audioAssetMidiFree(roomNow, roomFiles);
    }
    if (scenarioMidi) {
        audioAssetMidiFree(scenarioNow, scenarioFiles);
    }
    if (systemMidi) {
        audioAssetMidiFree(systemNow, systemFiles);
    }

    if (systemNow->files.vb2 != systemFiles->vb2) {
        audioAssetSfxLoad(systemNow, systemFiles, 2);
    }
    loadScreenData = 2;
    if (systemNow->files.vb1 != systemFiles->vb1) {
        audioAssetSfxLoad(systemNow, systemFiles, 1);
    }
    loadScreenData = 3;
    if (scenarioNow->files.vb2 != scenarioFiles->vb2) {
        audioAssetSfxLoad(scenarioNow, scenarioFiles, 2);
    }
    loadScreenData = 4;
    if (scenarioNow->files.vb1 != scenarioFiles->vb1) {
        audioAssetSfxLoad(scenarioNow, scenarioFiles, 1);
    }
    loadScreenData = 5;
    if (roomFiles->vb2) {
        audioAssetSfxLoad(roomNow, roomFiles, 2);
    }
    loadScreenData = 6;
    if (roomFiles->vb1) {
        audioAssetSfxLoad(roomNow, roomFiles, 1);
    }
    loadScreenData = 7;
    if (systemNow->files.midi != systemFiles->midi) {
        audioAssetMidiLoad(systemNow, systemFiles);
    }
    if (scenarioNow->files.midi != scenarioFiles->midi) {
        audioAssetMidiLoad(scenarioNow, scenarioFiles);
    }
    if (roomFiles->midi) {
        audioAssetMidiLoad(roomNow, roomFiles);
    }

    PSX_audioLevelInit();
    PSX_audioMillisecondsPerFrame(33);
    PSX_midiVoiceMax(audio.voices[room]);
    PSX_audioReverbSet(3, 25, 25, 0, 0);
    if (g.scenarioMidi == 0 && audio.scenarios[scenario].midi) {
        g.scenarioMidi = PSX_midiPlayS(0, 0, 0);
        PSX_midiVolumeChange(g.scenarioMidi, 65, 65, 5000, 0);
        PSX_midiChannelMuteSet(g.scenarioMidi, 0x4000);
        if (audio.scenarios[scenario].callback) {
            PSX_midiMarkCallbackSet(g.scenarioMidi, audio.scenarios[scenario].callback);
        }
    }
    if (audio.rooms[room].midi) {
        g.roomMidi = PSX_midiPlayR(0, 0, 0);
        PSX_midiVolumeChange(g.roomMidi, 65, 65, 2000, 0);
        if (audio.rooms[room].callback) {
            PSX_midiMarkCallbackSet(g.roomMidi, audio.rooms[room].callback);
        }
    }
}

/* Plays the scenario's music. */
int PSX_midiPlayS(int seq, int b, int c)
{
    return PSX_midiPlay(audio.scenarioNow.sep, audio.scenarioNow.vab2, seq, 0, b, c);
}

/* Plays the room's music. */
int PSX_midiPlayR(int seq, int b, int c)
{
    return PSX_midiPlay(audio.roomNow.sep, audio.roomNow.vab2, seq, 0, b, c);
}
