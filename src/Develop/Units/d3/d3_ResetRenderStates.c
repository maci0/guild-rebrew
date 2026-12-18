/* clang-format off */
#include "Develop/Units/d8_vesa/d3d_device_view.h"


#include <string.h>
/* clang-format on */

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
/* ADDRESS: GOLDDETL 0x0042ffc0 */
void d3_ResetRenderStates(unsigned char* flags)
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
		((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)
			->vtbl->SetTextureStageState((d3_Direct3DDevice8), 0, 0x15, d3d_CapsMaxAnisotropy);
	}
	else {
		((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetTextureStageState((d3_Direct3DDevice8), 0, 0x10, 2);
		((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetTextureStageState((d3_Direct3DDevice8), 0, 0x12, 1);
		((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetTextureStageState((d3_Direct3DDevice8), 0, 0x11, 2);
	}
	if (flags != 0) {
		d3_AnisotropicFilterEnabled = ((*flags >> 1) & 1);
	}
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
	if (flags == 0) {
		return;
	}
	copy_size = 8;
#ifdef NOASM
    {
    	char* copy_dst_ = (char*) (&d3_RenderQualityFlags);
    	const char* copy_src_ = (const char*) (flags);
    	int copy_len_ = (int) (copy_size);

    	while (copy_len_-- > 0) {
    		*copy_dst_++ = *copy_src_++;
    	}
    }
#else
    /* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
     * destination boundary, then dwords, then the tail. Inputs: edi
     * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and edi;
     * the compiler saves the ebx, esi and edi it sees used. Asm because the
     * original likely used an inline asm copy macro, and no MSVC 6 memcpy
     * spelling emits this sequence (docs/handwritten-asm.md). */
    /* clang-format off */
    __asm {
        mov edi, offset d3_RenderQualityFlags ; edi = destination
        mov esi, flags                        ; esi = source
        mov ebx, copy_size                    ; ebx = byte count
        lea ecx, [edi+edi*2]                  ; ecx = 3 * destination
        and ecx, 3                            ; low 2 bits: bytes up to the next 4-byte boundary
        sub ebx, ecx                          ; bytes left after the head
        jle short L436aa0copy                 ; too short for the aligned path: do it all bytewise
        rep movsb                             ; copy one byte at a time
        mov ecx, ebx                          ; ecx = bytes after the head
        and ebx, 3                            ; ebx = tail bytes
        shr ecx, 2                            ; ecx = whole dwords
        rep movsd                             ; copy four bytes at a time
    L436aa0copy:
        add ecx, ebx                          ; ecx = remaining bytes
        rep movsb                             ; copy one byte at a time
    }
    /* clang-format on */
#endif
}
/* Layout scaffolding: shifts the next source object to its reference
 * VA. 0x90 filler, not reconstruction. Layout filler only. */
#pragma data_seg(".text")

/* Layout scaffolding: shifts the next source object to its reference
 * VA. 0x90 filler, not reconstruction. Layout filler only. */
#pragma data_seg(".text")
unsigned char _dpad_6b5d14[204] = {
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
