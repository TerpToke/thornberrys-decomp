/* The start of the game, and what it does in every frame. */

#include "level.h"

typedef struct Globals {
    int unk00;
    int frame;             /* 0x04 */
    char unk08[20];
} Globals;

extern Globals g;
extern int D_8008DA94;
extern int D_8008DE48;            /* the opening has been seen */
extern int padOld;                /* nothing sets this */
extern unsigned char loopcheck;
extern unsigned char renderSnow;
extern unsigned char renderRain;
extern unsigned char glEngineIsRunning;
extern unsigned char glLevelIsRunning;
extern int gHeapSize;
extern int *D_80094BE8[];
extern char D_800C893A[8];

extern void *RTA_memSet(void *data, int value, unsigned int size);
extern void RTA_bgloadUpdate(void);
extern void demoHandle(void);
extern void RTA_inputUpdate(void);
extern void lightUpdate(void);
extern int RTA_getControllerValue(int pad);
extern void menuRenderAll(int *ot);
extern int pauseGet(void);
extern void audioAi(int buttons, int old);
extern void checkCD(void);
extern void pauseMenuAi(void);
extern void runChars(void);
extern void displayLayers(void);
extern void postRoomProcess(void);
extern void examineMemoryUsage(void);
extern void muteXa(void);
extern void PSX_audioOncePerFrame(void);
extern void xaUpdate(void);
extern void RTA_colorUpdate(int step);
extern void fontTaskUpdateAll(void);
extern void PSX_weatherSnowRender(int *ot);
extern void PSX_weatherRainRender(int *ot);
extern void RTA_videoUpdate(void);
extern void updateRoomCam(void);

extern void InitMemory(void);
extern void RTA_memInitModule(void);
extern void RTA_memInitHeap(int start, int size);
extern void memlistInitModule(void);
extern void RTA_levelInitModule(void);
extern void fileInitModule(void);
extern void xaModuleInit(void);
extern void RTA_inputInitModule(void);
extern void PSX_audioModuleInit(void);
extern void PSX_audioChunkHandlerInit(void);
extern void PSX_audioLevelInit(void);
extern void audioModuleInit(void);
extern void RTA_colorInitModule(void);
extern void RTA_videoInitModule(void);
extern void RTA_cameraInitModule(void);
extern void RTA_max3dInitModule(void);
extern void initSprite2dSystem(void);
extern void initLoadScreenSystem(void);
extern void RTA_particleInitModule(void);
extern void asyncInitModule(void);
extern void RTA_bgloadInitModule(void);
extern void RTA_textInitModule(void);
extern void fontDataModuleInit(void);
extern void fontTaskModuleInit(void);
extern void menuModuleInit(void);
extern void pauseModuleInit(void);
extern void roomModuleInit(void);
extern void RTA_randomInitModule(int seed);
extern void lightModuleInit(void);
extern void RTA_createPlayer(int player);
extern void RTA_activateInputQueue(int queue);
extern void RTA_addPlayerToQueue(int player, int queue);
extern void RTA_max3dLevelInit(void);
extern int RTA_levelLoadWDL(int file, int a);
extern void ScenarioInit(int room, int camera);
extern int fontDataGetHandleFromId(int id);
extern void fontDataSetClutId(int handle, int clut);
extern int menuPalGetClutId(int id);
extern int RTA_levelIsRunning(void);
extern void RTA_colorFreePaletteVRAM(void);
extern void RTA_initVram(int mode);
extern void PSX_audioModuleFree(void);

void initGlobals(void)
{
    RTA_memSet(&g, 0, sizeof(g));
    D_8008DA94 = -1;
    D_8008DA88->unk21 = 0;
    D_8008DA88->unk22 = 0;
    D_8008DA88->unk23 = 0;
    D_8008DA88->unk24 = 0;
    D_8008DA88->unk26 = 1;
    D_8008DE48 = 0;
}

void mainLoop(void)
{
    int buttons;

    loopcheck++;
    g.frame++;
    RTA_bgloadUpdate();
    demoHandle();
    RTA_inputUpdate();
    lightUpdate();
    buttons = RTA_getControllerValue(0);
    buttons |= RTA_getControllerValue(1);
    menuRenderAll(D_80094BE8[0] + 1999);
    if (!(pauseGet() & 2)) {
        if (!(D_8008DA88->unk18 & 3)) {
            if (!(pauseGet() & 1)) {
                audioAi(buttons, padOld);
            }
            checkCD();
            pauseMenuAi();
            runChars();
            if (!(pauseGet() & 8)) {
                displayLayers();
            }
        }
        postRoomProcess();
        examineMemoryUsage();
    }
    muteXa();
    PSX_audioOncePerFrame();
    xaUpdate();
    RTA_colorUpdate(1);
    fontTaskUpdateAll();
    if (renderSnow == 1) {
        PSX_weatherSnowRender(D_80094BE8[0] + 1999);
    } else if (renderRain == 1) {
        PSX_weatherRainRender(D_80094BE8[0] + 1999);
    }
    RTA_videoUpdate();
    updateRoomCam();
}

int main(void)
{
    int font;

    glEngineIsRunning = 0;
    glLevelIsRunning = 0;
    InitMemory();
    RTA_memInitModule();
    RTA_memInitHeap(0, gHeapSize - 32);
    memlistInitModule();
    initGlobals();
    RTA_levelInitModule();
    fileInitModule();
    xaModuleInit();
    RTA_inputInitModule();
    PSX_audioModuleInit();
    PSX_audioChunkHandlerInit();
    PSX_audioLevelInit();
    audioModuleInit();
    RTA_colorInitModule();
    RTA_videoInitModule();
    RTA_cameraInitModule();
    RTA_max3dInitModule();
    initSprite2dSystem();
    initLoadScreenSystem();
    RTA_particleInitModule();
    asyncInitModule();
    RTA_bgloadInitModule();
    RTA_textInitModule();
    fontDataModuleInit();
    fontTaskModuleInit();
    menuModuleInit();
    pauseModuleInit();
    roomModuleInit();
    RTA_randomInitModule(3478);
    lightModuleInit();
    RTA_createPlayer(0);
    RTA_activateInputQueue(1);
    RTA_activateInputQueue(0);
    RTA_addPlayerToQueue(0, 1);
    RTA_addPlayerToQueue(0, 0);
    glEngineIsRunning = 1;
    while (glEngineIsRunning) {
        glLevelIsRunning = 1;
        RTA_max3dLevelInit();
        D_800C893A[0] = 2;
        RTA_levelLoadWDL(265, -1);
        RTA_inputUpdate();
        ScenarioInit(35, 1);
        font = fontDataGetHandleFromId(0);
        fontDataSetClutId(font, menuPalGetClutId(35));
        while (glLevelIsRunning) {
            mainLoop();
            glLevelIsRunning = RTA_levelIsRunning();
        }
        RTA_colorFreePaletteVRAM();
        RTA_initVram(1);
    }
    PSX_audioModuleFree();
    return 0;
}
