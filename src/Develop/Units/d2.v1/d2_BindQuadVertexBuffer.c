#include "Develop/Units/d8_vesa/d3d_device_view.h"
typedef int (__stdcall* Shader47c4e0Fn)(D3D_DEVICE_VIEW*, int);
typedef int (__stdcall* Stream47c4e0Fn)(D3D_DEVICE_VIEW*, int, int, int);









extern int g_772618;
extern int tp_d2_QuadVertexBuffer;



/* ADDRESS: GOLDTL 0x0047c4e0 */
/* ADDRESS: GOLDDE 0x0046b4b0 */
void __cdecl d2_BindQuadVertexBuffer(void)
{
	if (g_772618 == 0) {
		((Stream47c4e0Fn) ((void**)((D3D_DEVICE_VIEW*)d3_Direct3DDevice8)->vtbl)[0x14c / 4])((d3_Direct3DDevice8), 0, tp_d2_QuadVertexBuffer, 0x1c);
		((Shader47c4e0Fn) ((void**)((D3D_DEVICE_VIEW*)d3_Direct3DDevice8)->vtbl)[0x130 / 4])((d3_Direct3DDevice8), 0x144);
		g_772618 = 1;
	}
}
