/* Loads the code of a level, unless it is the level that was loaded last. */

extern int fileOpenBaf(int file);
extern int fileGetlength(int file);
extern int fileRead(void *dest, int size, int file);
extern int overlayLastLoaded;

int overlayLoad(int file, void *dest)
{
    int handle;

    if (overlayLastLoaded == file) {
        return 1;
    }
    handle = fileOpenBaf(file);
    if (handle == -1) {
        return 0;
    }
    fileRead(dest, fileGetlength(handle), handle);
    overlayLastLoaded = file;
    return 1;
}
