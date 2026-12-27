/* The level's list of texts. */

typedef struct TextEntry {
    int id;
    char *text;            /* an offset from the start of the list until it is loaded */
} TextEntry;

typedef struct TextList {
    unsigned short unk00;
    unsigned short count;
    TextEntry entries[1];
} TextList;

extern void RTA_levelRegisterDataType(char *name, int (*handler)());

extern TextList *textListPtr;
extern int textListSize;

void RTA_textFreeList(void)
{
    textListPtr = 0;
    textListSize = 0;
}

int textChunkHandler(TextList *list, int size)
{
    int i;

    if (textListPtr) {
        RTA_textFreeList();
    }
    textListPtr = list;
    textListSize = size;
    if (list) {
        for (i = 0; i < textListPtr->count; i++) {
            textListPtr->entries[i].text = (char *)textListPtr + (int)textListPtr->entries[i].text;
        }
    }
    return -1;
}

void RTA_textInitModule(void)
{
    RTA_levelRegisterDataType("TEXT", textChunkHandler);
    textListPtr = 0;
    textListSize = 0;
}
