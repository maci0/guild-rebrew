#include <string.h>
#include "Develop/Units/d3/d3_d3d.h"
#include "Develop/Units/m_alloc/m_alloc.h"
extern void * d3d_VertexBuffer;
extern char str_D_develop_Units_d3_d3_d3d_c[];

int __stdcall d3d_SelectDepthPixelFormat(unsigned int*, unsigned int*);
char __cdecl dd_SetSurfaceStringTag(void*, char*, unsigned char);
void __cdecl d3d_ChooseTextureFormats(unsigned int, unsigned int, unsigned int);

/* Inferred name: creates Gold's depth surface, device and current viewport. */
/* ADDRESS: GOLD 0x00436160 */
char __cdecl d3d_CreateRenderDevice(unsigned int bits, unsigned int fourCC,
    unsigned int secondaryBits, int depthBits)
{
    unsigned int desc[31];
    void* object;
    float* vertex;
    int i;

    *(unsigned char*)0x63342d = 0;
    *(int*)0x5f942c = 4;
    *(unsigned char*)0x63342c = 0;
    *(unsigned char*)0x63342e = 0;
    *(unsigned char*)0x63342f = 0;
    *(unsigned char*)0x633430 = 0;
    *(unsigned char*)0x633431 = 0;
    *(unsigned char*)0x633432 = 0;
    *(unsigned char*)0x5f9448 = 1;
    *(unsigned int*)0x5f943c = 0xbf800000;
    *(unsigned int*)0x5f9438 = 0xbf800000;
    *(unsigned int*)0x5f9434 = 0xbf800000;
    *(unsigned int*)0x5f9430 = 0xbf800000;
    *(unsigned int*)0x5f9444 = 0xbf800000;
    *(unsigned int*)0x5f9440 = 0xbf800000;
    if ((*(unsigned char*)0xfe798c & 0x20) != 0) {
        *(int*)0xfe7620 = depthBits;
        object = *(void**)0x633414;
        d3d_LastResult = ((int (__stdcall*)(void*, void*, void*, void*))
            (*(void***)object)[10])(object, (void*)0xfe7680,
                (void*)d3d_SelectDepthPixelFormat, (void*)0xfe7620);
        if (d3d_LastResult != 0)
            d3d_LogResultError(str_D_develop_Units_d3_d3_d3d_c, 0x18d, (char*)0x5f9840);
        memset(desc, 0, 124);
        desc[0] = 124;
        desc[1] = 0x1007;
        desc[2] = *(unsigned int*)0x1463594;
        desc[3] = *(unsigned int*)0x1463598;
        desc[26] = *(unsigned int*)0xfe7608 | 0x20000;
        memcpy(desc + 18, (void*)0xfe7628, 32);
        object = *(void**)0x631204;
        d3d_LastResult = ((int (__stdcall*)(void*, void*, void**, void*))
            (*(void***)object)[6])(object, desc, (void**)0x633420, 0);
        if (d3d_LastResult != 0) {
            d3d_LogResultError(str_D_develop_Units_d3_d3_d3d_c, 0x195, (char*)0x5f97fc);
            if (d3d_LastResult != 0)
                return 0;
        }
        dd_SetSurfaceStringTag(*(void**)0x633420, (char*)0x5f97f0, 0);
        object = *(void**)0x631208;
        d3d_LastResult = ((int (__stdcall*)(void*, void*))
            (*(void***)object)[3])(object, *(void**)0x633420);
        if (d3d_LastResult != 0) {
            d3d_LogResultError(str_D_develop_Units_d3_d3_d3d_c, 0x199, (char*)0x5f97a8);
            if (d3d_LastResult != 0)
                return 0;
        }
    }
    object = *(void**)0x633414;
    d3d_LastResult = ((int (__stdcall*)(void*, void*, void*, void**, void*))
        (*(void***)object)[8])(object, (void*)0xfe7680, *(void**)0x631208,
            &d3d_Device, 0);
    if (d3d_LastResult != 0) {
        d3d_LogResultError(str_D_develop_Units_d3_d3_d3d_c, 0x19d, (char*)0x5f9748);
        if (d3d_LastResult != 0)
            return 0;
    }
    object = *(void**)0x633414;
    d3d_LastResult = ((int (__stdcall*)(void*, void**, void*))
        (*(void***)object)[6])(object, (void**)0x63341c, 0);
    if (d3d_LastResult != 0) {
        d3d_LogResultError(str_D_develop_Units_d3_d3_d3d_c, 0x1a1, (char*)0x5f9708);
        if (d3d_LastResult != 0)
            return 0;
    }
    object = d3d_Device;
    d3d_LastResult = ((int (__stdcall*)(void*, void*))
        (*(void***)object)[5])(object, *(void**)0x63341c);
    if (d3d_LastResult != 0) {
        d3d_LogResultError(str_D_develop_Units_d3_d3_d3d_c, 0x1a4, (char*)0x5f96cc);
        if (d3d_LastResult != 0)
            return 0;
    }
    object = d3d_Device;
    d3d_LastResult = ((int (__stdcall*)(void*, void*))
        (*(void***)object)[12])(object, *(void**)0x63341c);
    if (d3d_LastResult != 0) {
        d3d_LogResultError(str_D_develop_Units_d3_d3_d3d_c, 0x1a7, (char*)0x5f9688);
        if (d3d_LastResult != 0)
            return 0;
    }
    vertex = (float*) d3d_PrecacheBuffer;
    for (i = 0; i < 3; ++i) {
        vertex[0] = i;
        vertex[1] = i;
        vertex[2] = 0.0f;
        vertex[3] = 1.0f;
        ((unsigned int*)vertex)[4] = 0xffffffff;
        vertex[6] = i;
        vertex[7] = i;
        vertex += 8;
    }
    d3d_VertexBuffer = m_alloc(0x10000, (char*)0x5f9674);
    *(unsigned char*)0x633433 = 0;
    d3d_ChooseTextureFormats(bits, fourCC, secondaryBits);
    return 1;
}
