#include "Develop/Units/d8_vesa/d3d_device_view.h"
typedef int (__stdcall* D2_SET_TEXTURE_FN)(D3D_DEVICE_VIEW*, int, int);
typedef int (__stdcall* D2_SET_STREAM_SOURCE_FN)(D3D_DEVICE_VIEW*, int, int, int);









extern int g_772618;



/* ADDRESS: GOLDTL 0x0047c520 */
/* ADDRESS: GOLDDE 0x0046b4f0 */
void __cdecl d2_ResetQuadDeviceState(void)
{
	if (g_772618 != 0) {
		((D2_SET_STREAM_SOURCE_FN) ((void**)((D3D_DEVICE_VIEW*)d3_Direct3DDevice8)->vtbl)[0x14c / 4])((d3_Direct3DDevice8), 0, 0, 0);
		((D2_SET_TEXTURE_FN) ((void**)((D3D_DEVICE_VIEW*)d3_Direct3DDevice8)->vtbl)[0xf4 / 4])((d3_Direct3DDevice8), 0, 0);
		g_772618 = 0;
	}
}
