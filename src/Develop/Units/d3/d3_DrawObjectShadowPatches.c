

#include "Develop/Units/d8_vesa/d3d_device_view.h"
#include "Develop/Units/d3/d3_shadow_patch.h"
typedef long (__stdcall* D3_SHADOW_TEXTURE_FN)(D3D_DEVICE_VIEW*, int, void*);
typedef long (__stdcall* D3_SHADOW_DRAW_FN)(D3D_DEVICE_VIEW*, int, unsigned int, unsigned int, unsigned int, unsigned int);
typedef long (__stdcall* D3_SHADOW_STREAM_FN)(D3D_DEVICE_VIEW*, unsigned int, void*, unsigned int);
typedef long (__stdcall* D3_SHADOW_INDICES_FN)(D3D_DEVICE_VIEW*, void*, unsigned int);













#include "Develop/DieGildeAddOn/game/game_data.h"

/* ADDRESS: GOLDDE 0x0044e4e0 */
void __cdecl d3_DrawObjectShadowPatches(char* o)
{
	int i;
	char* e;

	for (i = 0; i < 4; i++) {
		e = *(char**) (o + 0x1ec) + i * 0x9c + 0x1384;
		if (((D3_SHADOW_PATCH*) e)->f0 != 0 && ((D3_SHADOW_PATCH*) e)->f_90.s32 > 0) {
			((D3_SHADOW_STREAM_FN) ((void**)((D3D_DEVICE_VIEW*)d3_Direct3DDevice8)->vtbl)[0x14c / 4])((d3_Direct3DDevice8), 0, ((D3_SHADOW_PATCH*) e)->f_80, 0x18);
			((D3_SHADOW_INDICES_FN) ((void**)((D3D_DEVICE_VIEW*)d3_Direct3DDevice8)->vtbl)[0x154 / 4])((d3_Direct3DDevice8), ((D3_SHADOW_PATCH*) e)->f_84, 0);
			((D3_SHADOW_TEXTURE_FN) ((void**)((D3D_DEVICE_VIEW*)d3_Direct3DDevice8)->vtbl)[0xf4 / 4])((d3_Direct3DDevice8), 0, *(void**) (((D3_SHADOW_PATCH*) e)->f0 + 0x50));
			((D3_SHADOW_DRAW_FN) ((void**)((D3D_DEVICE_VIEW*)d3_Direct3DDevice8)->vtbl)[0x11c / 4])((d3_Direct3DDevice8), 4, 0, ((D3_SHADOW_PATCH*) e)->f_94.u32, 0, ((D3_SHADOW_PATCH*) e)->f_90.u32);
			d3_RenderedVertexCount += ((D3_SHADOW_PATCH*) e)->f_94.s32;
			d3_RenderedFaceCount += ((D3_SHADOW_PATCH*) e)->f_90.s32;
		}
	}
}
