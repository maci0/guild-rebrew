typedef int (__stdcall *D3D_BEGIN_METHOD)(void*);
typedef int (__stdcall *D3D_STATE_METHOD)(void*, int, int);

extern void* g_633418;
extern int g_14661a4;
extern int g_fe79a0;
extern unsigned char g_63342e;
extern unsigned char g_5f9448;
extern unsigned char g_633432;

void d3d_LogResultError(char* file, int line, char* msg);
/* ADDRESS: GOLD 0x004385a0 */
void d3d_BeginScene(unsigned char fog, int color, unsigned char light)
{
    void* device;
    int result;
    int state;

    device = g_633418;
    result = ((D3D_BEGIN_METHOD)(*(int**)device)[9])(device);
    g_14661a4 = result;
    if (result != 0) {
        d3d_LogResultError((char*)0x5f944c, 0x4cb, (char*)0x5faedc);
    }

    device = g_633418;
    result = ((D3D_STATE_METHOD)(*(int**)device)[38])(device, 0, 0);
    g_14661a4 = result;
    if (result != 0) {
        d3d_LogResultError((char*)0x5f944c, 0x4cc, (char*)0x5faea8);
    }

    device = g_633418;
    result = ((D3D_STATE_METHOD)(*(int**)device)[22])(device, 0x18, 0xbf);
    g_14661a4 = result;
    if (result != 0) {
        d3d_LogResultError((char*)0x5f944c, 0x4cd, (char*)0x5fae58);
    }

    device = g_633418;
    result = ((D3D_STATE_METHOD)(*(int**)device)[22])(device, 0x19, 5);
    g_14661a4 = result;
    if (result != 0) {
        d3d_LogResultError((char*)0x5f944c, 0x4ce, (char*)0x5fadf8);
    }

    if (fog) {
        device = g_633418;
        result = ((D3D_STATE_METHOD)(*(int**)device)[22])(device, 0x22, color);
        g_14661a4 = result;
        if (result != 0) {
            d3d_LogResultError((char*)0x5f944c, 0x4d1, (char*)0x5fada8);
        }
    }

    device = g_633418;
    result = ((D3D_STATE_METHOD)(*(int**)device)[22])(device, 0x1c, fog);
    g_14661a4 = result;
    if (result != 0) {
        d3d_LogResultError((char*)0x5f944c, 0x4d2, (char*)0x5fad58);
    }

    device = g_633418;
    result = ((D3D_STATE_METHOD)(*(int**)device)[22])(device, 7, light ? g_fe79a0 : 0);
    g_14661a4 = result;
    if (result != 0) {
        d3d_LogResultError((char*)0x5f944c, 0x4d4, (char*)0x5face0);
    }

    state = light && !g_63342e;
    device = g_633418;
    result = ((D3D_STATE_METHOD)(*(int**)device)[22])(device, 0xe, state);
    g_14661a4 = result;
    if (result != 0) {
        d3d_LogResultError((char*)0x5f944c, 0x4d5, (char*)0x5fac78);
    }

    g_5f9448 = light;
    g_633432 = fog;
}
