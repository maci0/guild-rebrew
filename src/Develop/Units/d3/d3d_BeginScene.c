#include "d3_d3d.h"
extern char str_D_develop_Units_d3_d3_d3d_c[];

typedef int (__stdcall *D3D_BEGIN_METHOD)(void*);
typedef int (__stdcall *D3D_STATE_METHOD)(void*, int, int);

/* ADDRESS: GOLD 0x004385a0 */
void __cdecl d3d_BeginScene(unsigned char fog, int color, unsigned char light)
{
    void* device;
    int result;
    int state;
    device = d3d_Device;
    result = ((D3D_BEGIN_METHOD)(*(int**)device)[9])(device);
    d3d_LastResult = result;
    if (result != 0) {
        d3d_LogResultError(str_D_develop_Units_d3_d3_d3d_c, 0x4cb, (char*)0x5faedc);
    }
    device = d3d_Device;
    result = ((D3D_STATE_METHOD)(*(int**)device)[38])(device, 0, 0);
    d3d_LastResult = result;
    if (result != 0) {
        d3d_LogResultError(str_D_develop_Units_d3_d3_d3d_c, 0x4cc, (char*)0x5faea8);
    }
    device = d3d_Device;
    result = ((D3D_STATE_METHOD)(*(int**)device)[22])(device, 0x18, 0xbf);
    d3d_LastResult = result;
    if (result != 0) {
        d3d_LogResultError(str_D_develop_Units_d3_d3_d3d_c, 0x4cd, (char*)0x5fae58);
    }
    device = d3d_Device;
    result = ((D3D_STATE_METHOD)(*(int**)device)[22])(device, 0x19, 5);
    d3d_LastResult = result;
    if (result != 0) {
        d3d_LogResultError(str_D_develop_Units_d3_d3_d3d_c, 0x4ce, (char*)0x5fadf8);
    }
    if (fog) {
        device = d3d_Device;
        result = ((D3D_STATE_METHOD)(*(int**)device)[22])(device, 0x22, color);
        d3d_LastResult = result;
        if (result != 0) {
            d3d_LogResultError(str_D_develop_Units_d3_d3_d3d_c, 0x4d1, (char*)0x5fada8);
        }
    }
    device = d3d_Device;
    result = ((D3D_STATE_METHOD)(*(int**)device)[22])(device, 0x1c, fog);
    d3d_LastResult = result;
    if (result != 0) {
        d3d_LogResultError(str_D_develop_Units_d3_d3_d3d_c, 0x4d2, (char*)0x5fad58);
    }
    state = -(light != 0) & *(int*)0xfe79a0;
    device = d3d_Device;
    result = ((D3D_STATE_METHOD)(*(int**)device)[22])(device, 7, state);
    d3d_LastResult = result;
    if (result != 0) {
        d3d_LogResultError(str_D_develop_Units_d3_d3_d3d_c, 0x4d4, (char*)0x5face0);
    }
    state = light && !*(unsigned char*)0x63342e;
    device = d3d_Device;
    result = ((D3D_STATE_METHOD)(*(int**)device)[22])(device, 0xe, state);
    d3d_LastResult = result;
    if (result != 0) {
        d3d_LogResultError(str_D_develop_Units_d3_d3_d3d_c, 0x4d5, (char*)0x5fac78);
    }
    *(unsigned char*)0x5f9448 = light;
    *(unsigned char*)0x633432 = fog;
}
