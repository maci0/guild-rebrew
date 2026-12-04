#include "Develop/Units/d3/d3_object.h"
typedef struct SCENE_RESOURCE SCENE_RESOURCE;
void d3_LoadTextureSurface(SCENE_RESOURCE* resource, int selector);
typedef int (__stdcall *ReleaseFn)(void *);
extern int dd_ComResult;
/* ADDRESS: GOLD 0x00461130 */
unsigned char d3_ReloadTextureSurfaces(char *p)
{
    void *object;
    if (p && *(unsigned char *)0x633450 && !(p[0x68] & 2)) {
        object = *(void **)(p + 0x60);
        if (object) {
            dd_ComResult = (*(ReleaseFn **)object)[2](object);
            *(void **)(p + 0x60) = 0;
        }
        object = *(void **)(p + 0x64);
        if (object) {
            dd_ComResult = (*(ReleaseFn **)object)[2](object);
            *(void **)(p + 0x64) = 0;
        }
        if (*(int *)(p + 0x4c) && *p != '*')
            d3_LoadTextureSurface((SCENE_RESOURCE *)p, 0);
    }
    return 0;
}
