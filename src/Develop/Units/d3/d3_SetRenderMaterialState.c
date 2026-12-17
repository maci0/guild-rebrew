/* clang-format off */
#include "Develop/Units/d8_vesa/d3d_device_view.h"


#include "Develop/client_types.h"
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */

extern float d3_CachedMaterialAlpha;
extern int d3_CachedMaterialColor;
extern char d3_CachedMaterialFlags;
extern char d3_RenderAmbientOnly;
extern unsigned char d3_AdditiveBlendActive;
extern unsigned char d3_AlphaTestActive;
extern unsigned char d3_ScenePassFogActive;
extern unsigned char d3_CullDisabled;
extern unsigned char d3_SphereEnvMapActive;
extern char d3_ReflectionPassActive;
char d3_LightingEnabled = 1;

/* ADDRESS: GOLDDETL 0x004307d0 */
void d3_SetRenderMaterialState(
	unsigned char alpha,
	unsigned char flags,
	int color,
	unsigned char test,
	unsigned char cull
)
{
	float f;
	unsigned char b;

	f = (float) alpha * (1.0f / 255.0f);
	if (alpha < 0xff || (flags & 1) != 0) {
		if (d3_RenderAmbientOnly == 0) {
			if (d3_LightingEnabled) {
				((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState(d3_Direct3DDevice8, 0x2f, 0x10);
				((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState(d3_Direct3DDevice8, 0xe, 0);
			}
			((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState(d3_Direct3DDevice8, 0x1b, 1);
			d3_RenderAmbientOnly = 1;
		}
		if ((flags & 1) != 0 && d3_AdditiveBlendActive == 0) {
			((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState(d3_Direct3DDevice8, 0x14, 2);
			((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState(d3_Direct3DDevice8, 0x13, 2);
			if (d3_ScenePassFogActive) {
				((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState(d3_Direct3DDevice8, 0x1c, 0);
			}
			d3_AdditiveBlendActive = 1;
		}
		else if ((flags & 1) == 0) {
			((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState(d3_Direct3DDevice8, 0x14, 6);
			((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState(d3_Direct3DDevice8, 0x13, 5);
			if (d3_ScenePassFogActive) {
				((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState(d3_Direct3DDevice8, 0x1c, 1);
			}
			d3_AdditiveBlendActive = 0;
		}
	}
	else if (d3_RenderAmbientOnly != 0) {
		if (d3_LightingEnabled) {
			((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState(d3_Direct3DDevice8, 0x2f, 0);
			((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState(d3_Direct3DDevice8, 0xe, 1);
		}
		((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState(d3_Direct3DDevice8, 0x1b, 0);
		((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState(d3_Direct3DDevice8, 0x14, 1);
		((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState(d3_Direct3DDevice8, 0x13, 2);
		d3_RenderAmbientOnly = 0;
		d3_AdditiveBlendActive = 0;
	}
	if (f != d3_CachedMaterialAlpha || color != d3_CachedMaterialColor) {
		d3_SetScaledMaterial((float) alpha * (1.0f / 255.0f), (float*) &d3_SceneAmbientColor, color, flags & 1);
		d3_CachedMaterialAlpha = f;
		d3_CachedMaterialFlags = flags;
		d3_CachedMaterialColor = color;
	}
	if (test != d3_AlphaTestActive) {
		((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState(d3_Direct3DDevice8, 0xf, test);
		((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetTextureStageState(d3_Direct3DDevice8, 0, 4, test ? 4 : 3);
		d3_AlphaTestActive = test;
	}
	if (test) {
		((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)
			->vtbl->SetRenderState(d3_Direct3DDevice8, 0x18, d3_RenderAmbientOnly ? 0 : 0xbf);
	}
	if (cull != d3_CullDisabled) {
		((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)
			->vtbl->SetRenderState(d3_Direct3DDevice8, 0x16, cull ? 1 : (d3_ReflectionPassActive ? 2 : 3));
		d3_CullDisabled = cull;
	}
	b = (flags >> 1) & 1;
	if (b != d3_SphereEnvMapActive) {
		d3_SphereEnvMapActive = b;
		((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)
			->vtbl->SetTextureStageState(d3_Direct3DDevice8, 0, 0xb, b ? 0x30000 : 0);
		((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)
			->vtbl->SetTextureStageState(d3_Direct3DDevice8, 0, 0x18, d3_SphereEnvMapActive ? 2 : 0);
	}
}
