/* clang-format off */
#include "Develop/Units/d8_vesa/d3d_device_view.h"
/* clang-format on */
typedef long(__stdcall* D3_SCENE_METHOD_FN)(D3D_DEVICE_VIEW*);
typedef long(__stdcall* D3_TEXTURE_SET_FN)(D3D_DEVICE_VIEW*, int, int);

/* clang-format off */
#include "Develop/client_types.h"
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */
extern float d3_CachedMaterialAlpha;
extern int d3_CachedMaterialColor;
extern char d3_CachedMaterialFlags;
extern unsigned char d3_WBufferEnabled;
extern char d3_RenderAmbientOnly;
extern unsigned char d3_ScenePassFogActive;
extern char d3_LightingEnabled;

/* ADDRESS: GOLDTL 0x00437160 */
/* ADDRESS: GOLDDETL 0x00430660 */
void d3_BeginScenePass(unsigned char fog, int color, char light)
{
	((D3_SCENE_METHOD_FN) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->unk_00[34])((d3_Direct3DDevice8));
	((D3_TEXTURE_SET_FN) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)
		 ->vtbl->before_texture_stage_state[10])((d3_Direct3DDevice8), 0, 0);
	d3_SetScaledMaterial(1.0f, (float*) &(*(char*) &d3_SceneAmbientColor), 0, 0);
	d3_CachedMaterialAlpha = 1.0f;
	d3_CachedMaterialColor = 0;
	d3_CachedMaterialFlags = 0;
	((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 0x1c, fog);
	if (fog) {
		((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 0x22, color);
	}
	((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)
		->vtbl->SetRenderState((d3_Direct3DDevice8), 7, light ? ((*(char*) &d3_WBufferEnabled) != 0) + 1 : 0);
	if (light) {
		((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)
			->vtbl->SetRenderState((d3_Direct3DDevice8), 0xe, light && d3_RenderAmbientOnly == 0);
		((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)
			->vtbl->SetRenderState((d3_Direct3DDevice8), 0x2f, d3_RenderAmbientOnly ? 0x10 : 0);
	}
	d3_ScenePassFogActive = fog;
	d3_LightingEnabled = light;
}
