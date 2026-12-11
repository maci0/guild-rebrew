#include <windows.h>
#include "Develop/Units/d3/d3_d3d.h"
#include "Develop/Units/dd_vesa/dd_vesa.h"
#include "Develop/Units/d3/d3_object.h"

char dd_SelectDirectDrawDriver(int, int, HWND, int);

extern void* dd_DD;
extern unsigned char dd_HasMode800x600;
extern unsigned char dd_HasMode1024x768;
extern unsigned char dd_HasMode1152x864;
extern char str_D_develop_Units_dd_vesa_Dd_vesa_c[];
extern char str_dd_DD_EnumDisplayModes_bpp[];
extern unsigned int g_1463568;
extern unsigned int g_146357c;
extern unsigned int g_1463588;
extern unsigned int g_1464fa0;
extern unsigned int g_1464fb4;
extern unsigned int g_14661a0;

/* ADDRESS: GOLD 0x0041c460 */
int dd_EnumDevicesCallback(void)
{
	/* stub */
	return 0;
}

/* Inferred from the DirectDraw4 enumeration and resolution-flag callback. */
/* ADDRESS: GOLD 0x0041d230 */
char dd_EnumerateDisplayModes(int mode, int depth, HWND owner, int dialogOption)
{
    char temporary;
    void* object;

    object = dd_DD;
    temporary = 0;
    dd_HasMode800x600 = 0;
    dd_HasMode1024x768 = 0;
    dd_HasMode1152x864 = 0;
    if (object == 0) {
        dd_SelectDirectDrawDriver(mode, depth, owner, dialogOption);
        object = dd_DD;
        temporary = 1;
    }
    if (object != 0) {
        d3d_LastResult = ((int (__stdcall*)(void*, int, void*, int,
            int (__stdcall*)(int, int))) (*(void***) object)[8])(
                object, 2, 0, depth, dd_CollectSupportedDisplayModes);
        if (d3d_LastResult != 0)
            d3d_LogResultError(str_D_develop_Units_dd_vesa_Dd_vesa_c, 0x4b9, str_dd_DD_EnumDisplayModes_bpp);
        object = dd_DD;
        if (object != 0 && temporary) {
            dd_ComResult = ((int (__stdcall*)(void*)) (*(void***) object)[2])(object);
            dd_DD = 0;
        }
        return 1;
    }
    return 0;
}

/* ADDRESS: GOLD 0x0041ddb0 */
void* dd_LockPrimarySurface(void* surface)
{
    unsigned int desc[31];
    unsigned int bits;
    unsigned int pitch;
    unsigned long quotient;
    int result;

    desc[0] = 124;
    do {
        result = ((int (__stdcall*)(void*, void*, void*, unsigned int, void*))
            (*(void***)surface)[25])(surface, 0, desc, 1, 0);
        if (result == 0)
            goto locked;
    } while (result == (int)0x887601c2 &&
        ((int (__stdcall*)(void*))(*(void***)surface)[27])(surface) == 0);
    return 0;
locked:
    bits = desc[21];
    pitch = desc[4];
    g_1464fb4 = bits;
    g_146357c = pitch;
    g_1463588 = pitch;
    quotient = pitch / g_1463568;
    bits = bits >> 3;
    g_1464fa0 = bits;
    g_14661a0 = quotient;
    return (void*)desc[9];
}
