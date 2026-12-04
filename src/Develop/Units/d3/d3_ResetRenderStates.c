#include "Develop/Units/d8_vesa/d3d_device_view.h"
















#include <string.h>

void* d3_Direct3DDevice8 = 0;
extern unsigned char d3_AnisotropicFilterEnabled;
extern int d3d_CapsMaxAnisotropy;
extern unsigned char d3_RenderAmbientOnly;
extern unsigned char d3_AdditiveBlendActive;
extern unsigned char d3_AlphaTestActive;
extern unsigned char d3_ScenePassFogActive;
extern unsigned char d3_SphereEnvMapActive;
extern char d3_RenderQualityFlags[];

#pragma optimize("y", off)
/* ADDRESS: GOLDTL 0x00436aa0 */
/* ADDRESS: GOLDDE 0x0042ffc0 */
void __cdecl d3_ResetRenderStates(unsigned char* flags)
{
    float m[16];
    int copy_size;
    float f;

    ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 0x8e, 0);
    ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 0x1a, 1);
    ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 0x8d, 0);
    ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 0x9c, 1);
    ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 0x9d, 1);
    f = 0.0f;
    ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 0x9e, *(int*) &f);
    f = 0.0f;
    ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 0x9f, *(int*) &f);
    f = 1.0f;
    ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 0xa0, *(int*) &f);
    ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 0x30, 1);
    ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 0x8c, 3);
    ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 0x19, 5);
    if ((flags != 0 && (*flags & 2) != 0) || d3_AnisotropicFilterEnabled != 0) {
        ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetTextureStageState((d3_Direct3DDevice8), 0, 0x10, 2);
        ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetTextureStageState((d3_Direct3DDevice8), 0, 0x12, 2);
        ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetTextureStageState((d3_Direct3DDevice8), 0, 0x11, 3);
        ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetTextureStageState((d3_Direct3DDevice8), 0, 0x15, d3d_CapsMaxAnisotropy);
    }
    else {
        ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetTextureStageState((d3_Direct3DDevice8), 0, 0x10, 2);
        ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetTextureStageState((d3_Direct3DDevice8), 0, 0x12, 1);
        ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetTextureStageState((d3_Direct3DDevice8), 0, 0x11, 2);
    }
    if (flags != 0)
        d3_AnisotropicFilterEnabled = ((*flags >> 1) & 1);
    ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetTextureStageState((d3_Direct3DDevice8), 0, 4, 3);
    ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetTextureStageState((d3_Direct3DDevice8), 0, 5, 2);
    ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetTextureStageState((d3_Direct3DDevice8), 0, 6, 0);
    ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetTextureStageState((d3_Direct3DDevice8), 0, 1, 4);
    ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetTextureStageState((d3_Direct3DDevice8), 0, 2, 2);
    ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetTextureStageState((d3_Direct3DDevice8), 0, 3, 0);
    ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 0x1b, 0);
    ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 0x14, 1);
    ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 0x13, 2);
    ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 0xf, 0);
    ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetTextureStageState((d3_Direct3DDevice8), 0, 0xb, 0);
    ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetTextureStageState((d3_Direct3DDevice8), 0, 0x18, 0);
    d3_RenderAmbientOnly = 0;
    d3_AdditiveBlendActive = 0;
    d3_AlphaTestActive = 0;
    d3_ScenePassFogActive = 0;
    d3_SphereEnvMapActive = 0;
    m[0] = 0.5f;
    m[1] = 0.0f;
    m[2] = 0.0f;
    m[3] = 0.0f;
    m[4] = 0.0f;
    m[5] = 0.5f;
    m[6] = 0.0f;
    m[7] = 0.0f;
    m[8] = 0.0f;
    m[9] = 0.0f;
    m[10] = 1.0f;
    m[11] = 0.0f;
    m[12] = 0.5f;
    m[13] = 0.5f;
    m[14] = 0.0f;
    m[15] = 1.0f;
    ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetTransform((d3_Direct3DDevice8), 0x10, m);
    if (flags == 0)
        return;
    copy_size = 8;
    __asm {
        mov edi, offset d3_RenderQualityFlags
        mov esi, flags
        mov ebx, copy_size
        lea ecx, [edi+edi*2]
        and ecx, 3
        sub ebx, ecx
        jle short L436aa0copy
        rep movsb
        mov ecx, ebx
        and ebx, 3
        shr ecx, 2
        rep movsd
    L436aa0copy:
        add ecx, ebx
        rep movsb
    }
}
/* Layout scaffolding: shifts the next source object to its reference
 * VA. 0x90 filler, not reconstruction. Generated by the text lead pass. */
#pragma data_seg(".text")

/* Layout scaffolding: shifts the next source object to its reference
 * VA. 0x90 filler, not reconstruction. Generated by the text lead pass. */
#pragma data_seg(".text")
unsigned char _dpad_6b5d14[204] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
