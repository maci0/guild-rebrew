/* clang-format off */
#include "Develop/Units/d8_vesa/d3d_device_view.h"
/* clang-format on */
typedef long(__stdcall* D3_SET_TRANSFORM_FN)(D3D_DEVICE_VIEW*, int, void*);
typedef long(__stdcall* D3_SET_TEXTURE_FN)(D3D_DEVICE_VIEW*, int, void*);

extern unsigned char d3_ShadowRenderEnabled;
extern char* d3_VisibleObjectListHead;
extern char* d3_CulledObjectListHead;
extern float d3_ProjectionMatrix[16];

void d3_SetRenderMaterialState(int, int, int, int, int);
void d3_ProjectNodeShadows(char*);

/* ADDRESS: GOLDDETL 0x0044c610 */
void d3_BuildSceneShadows(void)
{
	char* p;

	d3_SetRenderMaterialState(0xff, 0, 0, 0, 1);
	((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 7, 0);
	((D3_SET_TEXTURE_FN) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)
		 ->vtbl->before_texture_stage_state[10])((d3_Direct3DDevice8), 0, 0);
	if (d3_ShadowRenderEnabled != 0) {
		for (p = d3_VisibleObjectListHead; p != 0; p = *(char**) (p + 0x1f0)) {
			d3_ProjectNodeShadows(p);
		}
		for (p = d3_CulledObjectListHead; p != 0; p = *(char**) (p + 0x1f0)) {
			d3_ProjectNodeShadows(p);
		}
	}
	((D3_SET_TRANSFORM_FN) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)
		 ->vtbl->SetTransform)((d3_Direct3DDevice8), 3, ((char*) d3_ProjectionMatrix));
}
