/* A menu system: borders, buttons and a palette, each with the textures it uses and the
   places it puts them. Nothing is drawn from here, menuRenderAll is empty. */

#include "tim.h"

/* A texture loaded for a menu. */
typedef struct MenuTim {
    void *data;
    Tim tim;               /* 0x04 */
    short loaded;          /* 0x2C */
} MenuTim;

typedef struct MenuImage {
    unsigned short id;
    short freeData;        /* the file is not needed once it is in video memory */
    MenuTim *tim;
    signed char glob;      /* 0x08, a shared texture, or -1 */
} MenuImage;

typedef struct MenuItem {
    short id;
    unsigned short image;
    short x;
    short y;
    short w;               /* 0x08, the image is centered in this if it is not 0 */
    short h;
} MenuItem;

typedef struct MenuDisplay {
    struct MenuDisplay *next;
    struct MenuDisplay *previous;
    MenuImage *image;      /* 0x08 */
    short x;
    short y;
    short unk10;
    short unk12;
    unsigned char r;       /* 0x14 */
    unsigned char g;
    unsigned char b;
    short unk18;
    unsigned short id;     /* 0x1A */
} MenuDisplay;

typedef struct Menu {
    short x;
    short y;
    MenuImage *images;     /* 0x04 */
    short imageCount;
    MenuItem *items;       /* 0x0C */
    short itemCount;
    void *data;            /* 0x14 */
    int size;
    short current;         /* 0x1C, the next image to load */
    MenuDisplay *displays; /* 0x20 */
    short unk24;
    short unk26;
} Menu;

typedef struct MenuModule {
    Menu pal;
    Menu button;           /* 0x28 */
    Menu border;           /* 0x50 */
    char unk78[8];
    short unk80;
    char unk82[10];
} MenuModule;

extern void RTA_memFree2(void *data);
extern void memlistListInit(int list, int size);
extern void memlistListAlloc(int list, int count, int a);
extern void *memlistPtrGet(int list);
extern void menuHelpBoxInit(void);
extern void func_8002794C(void);
extern void menuGlobModuleInit(void);

extern MenuModule D_800CE740;
extern Tim D_8008A980;            /* an empty texture */
extern MenuImage D_80061C50[];
extern MenuItem D_80061D28[];
extern MenuImage D_80061D34[];
extern MenuItem D_80061DAC[];
extern MenuImage D_80061E54[];
extern MenuItem D_80061E60[];

void menuTimInit(MenuImage *image);
MenuImage *menuChunkDataGetPtr(unsigned short id);
void menuChunkHandler(Menu *menu);
Menu *menuChunkGetHeadPtr(unsigned short id);
MenuDisplay *menuDisplayGetPtr(unsigned short id);
MenuDisplay *menuDisplayGetHeadPtr(unsigned short id);
void menuPalInit(void);

int menuChunkHandlerBorder(void *data, int size)
{
    D_800CE740.border.data = data;
    D_800CE740.border.size = size;
    menuChunkHandler(&D_800CE740.border);
    return -2;
}

int menuChunkHandlerButton(void *data, int size)
{
    D_800CE740.button.data = data;
    D_800CE740.button.size = size;
    menuChunkHandler(&D_800CE740.button);
    return -2;
}

int menuChunkHandlerPal(void *data, int size)
{
    D_800CE740.pal.data = data;
    D_800CE740.pal.size = size;
    menuChunkHandler(&D_800CE740.pal);
    return -2;
}

void menuTimLoad(MenuImage *image)
{
    if (image && image->tim) {
        menuTimInit(image);
        RTA_timLoadImage(&image->tim->tim);
        image->tim->loaded = 1;
        if (image->freeData) {
            while (DrawSync(1)) {
            }
            RTA_memFree2(image->tim->data);
            image->tim->data = 0;
            image->tim->tim.pixels = 0;
            image->tim->tim.clut = 0;
        }
    }
}

void menuTimInit(MenuImage *image)
{
    if (image && image->tim) {
        RTA_timGetInfo(image->tim->data, &image->tim->tim);
    }
}

MenuDisplay *menuDisplayAlloc(MenuDisplay **head)
{
    MenuDisplay *display = memlistPtrGet(1);

    if (!*head) {
        display->next = 0;
        display->previous = 0;
        *head = display;
    } else {
        display->previous = *head;
        display->next = 0;
        (*head)->next = display;
        *head = display;
    }
    return display;
}

/* 1 to 18 are borders, 19 to 33 buttons, and 34 and 35 palettes. */
Menu *menuChunkGetHeadPtr(unsigned short id)
{
    Menu *menu = 0;

    if (id) {
        if (id < 19) {
            menu = &D_800CE740.border;
        } else if (id < 34) {
            menu = &D_800CE740.button;
        } else if (id < 36) {
            menu = &D_800CE740.pal;
        } else {
            menu = 0;
        }
    }
    return menu;
}

MenuDisplay *menuDisplayGetHeadPtr(unsigned short id)
{
    MenuDisplay *display = 0;

    if (id) {
        if (id < 19) {
            display = D_800CE740.border.displays;
        } else if (id < 34) {
            display = D_800CE740.button.displays;
        } else if (id < 36) {
            display = D_800CE740.pal.displays;
        } else {
            display = 0;
        }
    }
    return display;
}

int menuChunkDataFindClutId(unsigned short id)
{
    unsigned short clutId = 0;
    Tim *tim = 0;
    MenuImage *image = menuChunkDataGetPtr(id);

    if (image) {
        int glob = image->glob;

        if (glob == -1) {
            if (image->tim) {
                tim = &image->tim->tim;
            }
        } else {
            tim = menuGlobGetTim(glob);
        }
    }
    if (tim) {
        clutId = tim->clutId;
    }
    return clutId;
}

void menuRenderAll(void)
{
}

void menuBorderInit(void)
{
    D_800CE740.border.x = 0;
    D_800CE740.border.y = 0;
    D_800CE740.border.images = D_80061C50;
    D_800CE740.border.imageCount = 18;
    D_800CE740.border.items = D_80061D28;
    D_800CE740.border.itemCount = 1;
    D_800CE740.border.data = 0;
    D_800CE740.border.size = 0;
    D_800CE740.border.current = 0;
    D_800CE740.border.displays = 0;
    D_800CE740.border.unk24 = 1;
    D_800CE740.border.unk26 = 0;
}

MenuImage *menuChunkDataGetPtr(unsigned short id)
{
    MenuImage *image = 0;
    Menu *menu = menuChunkGetHeadPtr(id);
    MenuDisplay *display;
    short i;

    if (menu) {
        for (i = 0; i < menu->imageCount; i++) {
            if (id == menu->images[i].id) {
                image = &menu->images[i];
                break;
            }
        }
    }
    if (!image) {
        display = menuDisplayGetPtr(id);
        if (display) {
            image = display->image;
        }
    }
    return image;
}

MenuDisplay *menuDisplayGetPtr(unsigned short id)
{
    MenuDisplay *found = 0;
    MenuDisplay *display = menuDisplayGetHeadPtr(id);

    if (display) {
        while (display) {
            if (display->id == id) {
                found = display;
                break;
            }
            display = display->previous;
        }
    }
    return found;
}

void menuButtonInit(void)
{
    D_800CE740.button.x = 0;
    D_800CE740.button.y = 0;
    D_800CE740.button.images = D_80061D34;
    D_800CE740.button.imageCount = 10;
    D_800CE740.button.items = D_80061DAC;
    D_800CE740.button.itemCount = 14;
    D_800CE740.button.data = 0;
    D_800CE740.button.size = 0;
    D_800CE740.button.current = 0;
    D_800CE740.button.displays = 0;
    D_800CE740.button.unk24 = 1;
    D_800CE740.button.unk26 = 0;
}

void menuChunkHandlerInit(void)
{
    RTA_levelRegisterDataType("MENU_BORDER", menuChunkHandlerBorder);
    RTA_levelRegisterDataType("MENU_BUTTON", menuChunkHandlerButton);
    RTA_levelRegisterDataType("MENU_PAL", menuChunkHandlerPal);
}

/* Pixels in each 16 bits of video memory. */
#define TIM_PIXELS(tim) ((tim)->mode & 7 ? ((tim)->mode & 1 ? 2 : 1) : 4)

/* Loads the menu's next image, and places every item that shows it. */
void menuChunkHandler(Menu *menu)
{
    void *data = menu->data;
    int id = *(short *)&menu->images[menu->current].id;
    MenuDisplay *display;
    MenuTim *menuTim;
    Tim *tim;
    short i;
    short width;
    short height;

    if (menu->images[menu->current].glob == -1) {
        menuTim = memlistPtrGet(2);
        menu->images[menu->current].tim = menuTim;
        menuTim->data = data;
        menuTim->tim = D_8008A980;
        menuTim->loaded = 0;
        if (menu->images[menu->current].freeData) {
            menuTimLoad(&menu->images[menu->current]);
        } else {
            menuTimInit(&menu->images[menu->current]);
        }
    }
    for (i = 0; i < menu->itemCount; i++) {
        if (id == menu->items[i].image) {
            display = menuDisplayAlloc(&menu->displays);
            display->id = menu->items[i].id;
            display->image = &menu->images[menu->current];
            display->x = menu->x + menu->items[i].x;
            display->y = menu->y + menu->items[i].y;
            if (menu->images[menu->current].glob != -1) {
                tim = menuGlobGetTim(menu->images[menu->current].glob);
            } else {
                tim = &menu->images[menu->current].tim->tim;
            }
            if (menu->items[i].w > 0) {
                width = tim->rect.w * TIM_PIXELS(tim);
                if (width < menu->items[i].w) {
                    display->x += (short)((menu->items[i].w - width) / 2);
                }
            }
            if (menu->items[i].h > 0) {
                height = tim->rect.h;
                if (height < menu->items[i].h) {
                    display->y += (short)((menu->items[i].h - height) / 2);
                }
            }
            display->unk10 = 0;
            display->unk12 = 0;
            display->r = 128;
            display->g = 128;
            display->b = 128;
        }
    }
    menu->current++;
    if (menu->current < menu->imageCount && menu->images[menu->current].glob != -1) {
        menuChunkHandler(menu);
    }
}

void menuModuleInit(void)
{
    RTA_memSet(&D_800CE740, 0, sizeof(D_800CE740));
    D_800CE740.unk80 = 1;
    memlistListInit(1, 32);
    memlistListAlloc(1, 16, 1);
    memlistListInit(2, 48);
    memlistListAlloc(2, 29, 1);
    menuChunkHandlerInit();
    menuHelpBoxInit();
    func_8002794C();
    menuBorderInit();
    menuButtonInit();
    menuPalInit();
    menuGlobModuleInit();
}

void menuPalInit(void)
{
    D_800CE740.pal.x = 0;
    D_800CE740.pal.y = 0;
    D_800CE740.pal.images = D_80061E54;
    D_800CE740.pal.imageCount = 1;
    D_800CE740.pal.items = D_80061E60;
    D_800CE740.pal.itemCount = 1;
    D_800CE740.pal.data = 0;
    D_800CE740.pal.size = 0;
    D_800CE740.pal.current = 0;
    D_800CE740.pal.displays = 0;
    D_800CE740.pal.unk24 = 1;
    D_800CE740.pal.unk26 = 0;
}

short menuPalGetClutId(unsigned short id)
{
    return menuChunkDataFindClutId(id);
}
