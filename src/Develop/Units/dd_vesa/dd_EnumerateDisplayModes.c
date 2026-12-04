#include <windows.h>
#include "Develop/Units/d3/d3_d3d.h"
#include "Develop/Unassigned/unassigned.h"
#include "Develop/Units/d3/d3_object.h"

char __cdecl dd_SelectDirectDrawDriver(int, int, HWND, int);

/* Inferred from the DirectDraw4 enumeration and resolution-flag callback. */
/* ADDRESS: GOLD 0x0041d230 */
char __cdecl dd_EnumerateDisplayModes(int mode, int depth, HWND owner, int dialogOption)
{
    char temporary;
    void* object;

    object = *(void**) 0x631204;
    temporary = 0;
    *(unsigned char*) 0x631225 = 0;
    *(unsigned char*) 0x631226 = 0;
    *(unsigned char*) 0x631227 = 0;
    if (object == 0) {
        dd_SelectDirectDrawDriver(mode, depth, owner, dialogOption);
        object = *(void**) 0x631204;
        temporary = 1;
    }
    if (object != 0) {
        d3d_LastResult = ((int (__stdcall*)(void*, int, void*, int,
            int (__stdcall*)(int, int))) (*(void***) object)[8])(
                object, 2, 0, depth, dd_CollectSupportedDisplayModes);
        if (d3d_LastResult != 0)
            d3d_LogResultError((char*) 0x5f65e0, 0x4b9, (char*) 0x5f6878);
        object = *(void**) 0x631204;
        if (object != 0 && temporary) {
            dd_ComResult = ((int (__stdcall*)(void*)) (*(void***) object)[2])(object);
            *(void**) 0x631204 = 0;
        }
        return 1;
    }
    return 0;
}
