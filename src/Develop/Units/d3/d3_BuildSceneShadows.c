

#include "Develop/Units/d8_vesa/d3d_device_view.h"
typedef long (__stdcall* D3_SET_TRANSFORM_FN)(D3D_DEVICE_VIEW*, int, void*);
typedef long (__stdcall* D3_SET_TEXTURE_FN)(D3D_DEVICE_VIEW*, int, void*);














extern unsigned char g_1040600;
extern char* g_6b86ec;
extern char* g_1041d00;
extern float g_1052c00[16];

void __cdecl d3_SetRenderMaterialState(int, int, int, int, int);
void __cdecl d3_ProjectNodeShadows(char*);

/* ADDRESS: GOLDDE 0x0044c610 */
void __cdecl d3_BuildSceneShadows(void)
{
	char* p;

	d3_SetRenderMaterialState(0xff, 0, 0, 0, 1);
	((D3D_DEVICE_VIEW*)d3_Direct3DDevice8)->vtbl->SetRenderState((d3_Direct3DDevice8), 7, 0);
	((D3_SET_TEXTURE_FN) ((D3D_DEVICE_VIEW*)d3_Direct3DDevice8)->vtbl->unk_cc[10])((d3_Direct3DDevice8), 0, 0);
	if (g_1040600 != 0) {
		for (p = g_6b86ec; p != 0; p = *(char**) (p + 0x1f0)) {
			d3_ProjectNodeShadows(p);
		}
		for (p = g_1041d00; p != 0; p = *(char**) (p + 0x1f0)) {
			d3_ProjectNodeShadows(p);
		}
	}
	((D3_SET_TRANSFORM_FN) ((D3D_DEVICE_VIEW*)d3_Direct3DDevice8)->vtbl->SetTransform)((d3_Direct3DDevice8), 3, ((char*)g_1052c00));
}
