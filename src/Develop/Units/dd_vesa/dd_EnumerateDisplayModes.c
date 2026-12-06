#include <windows.h>
#include "Develop/Units/d3/d3_d3d.h"
#include "Develop/Unassigned/unassigned.h"
#include "Develop/Units/d3/d3_object.h"

char dd_SelectDirectDrawDriver(int, int, HWND, int);

extern void* g_631204;
extern unsigned char g_631225;
extern unsigned char g_631226;
extern unsigned char g_631227;
extern char g_5f65e0[];
extern char g_5f6878[];

/* Inferred from the DirectDraw4 enumeration and resolution-flag callback. */
/* ADDRESS: GOLD 0x0041d230 */
char dd_EnumerateDisplayModes(int mode, int depth, HWND owner, int dialogOption)
{
    char temporary;
    void* object;

    object = g_631204;
    temporary = 0;
    g_631225 = 0;
    g_631226 = 0;
    g_631227 = 0;
    if (object == 0) {
        dd_SelectDirectDrawDriver(mode, depth, owner, dialogOption);
        object = g_631204;
        temporary = 1;
    }
    if (object != 0) {
        d3d_LastResult = ((int (__stdcall*)(void*, int, void*, int,
            int (__stdcall*)(int, int))) (*(void***) object)[8])(
                object, 2, 0, depth, dd_CollectSupportedDisplayModes);
        if (d3d_LastResult != 0)
            d3d_LogResultError(g_5f65e0, 0x4b9, g_5f6878);
        object = g_631204;
        if (object != 0 && temporary) {
            dd_ComResult = ((int (__stdcall*)(void*)) (*(void***) object)[2])(object);
            g_631204 = 0;
        }
        return 1;
    }
    return 0;
}
