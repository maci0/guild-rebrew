/* clang-format off */
#include "Develop/Units/d8_vesa/d3d_device_view.h"
/* clang-format on */
typedef long(__stdcall* SetVertexShaderFn)(D3D_DEVICE_VIEW*, unsigned int);
typedef long(__stdcall* SetStreamSourceFn)(D3D_DEVICE_VIEW*, unsigned int, void*, unsigned int);

extern unsigned int d3_RenderVertexStride;
extern unsigned int d3_RenderVertexFvf;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

void d3_UpdateAndRenderEffect(char*);

/* ADDRESS: GOLDDETL 0x00448470 */
void d3_RenderSceneList(void)
{
	char* p;
	char* next;

	((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 0x8d, 1);
	((SetStreamSourceFn) ((void**) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl)[0x14c / 4])(
		((D3D_DEVICE_VIEW*) d3_Direct3DDevice8),
		0,
		tp_d3_RenderVertexBuffer,
		d3_RenderVertexStride
	);
	((SetVertexShaderFn) ((void**) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl)[0x130 / 4])(
		(d3_Direct3DDevice8),
		d3_RenderVertexFvf
	);
	for (p = d3_SceneRenderListHead; p != d3_SceneRenderListTailSentinel; p = next) {
		next = *(char**) (p + 0x314);
		d3_UpdateAndRenderEffect(p);
	}
	((SetStreamSourceFn) ((void**) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)
							  ->vtbl)[0x14c / 4])((d3_Direct3DDevice8), 0, 0, 0);
	((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 0x8d, 0);
}
