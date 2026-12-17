/* clang-format off */
#include "Develop/Units/d8_vesa/d3d_device_view.h"
/* clang-format on */
typedef int(__stdcall* D2_SET_TEXTURE_FN)(D3D_DEVICE_VIEW*, int, int);
typedef int(__stdcall* D2_SET_STREAM_SOURCE_FN)(D3D_DEVICE_VIEW*, int, int, int);

extern int d2_QuadVertexBufferBound;

/* ADDRESS: GOLDTL 0x0047c520 */
/* ADDRESS: GOLDDETL 0x0046b4f0 */
void d2_ResetQuadDeviceState(void)
{
	if (d2_QuadVertexBufferBound != 0) {
		((D2_SET_STREAM_SOURCE_FN) ((void**) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)
										->vtbl)[0x14c / 4])((d3_Direct3DDevice8), 0, 0, 0);
		((D2_SET_TEXTURE_FN) ((void**) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl)[0xf4 / 4])(
			(d3_Direct3DDevice8),
			0,
			0
		);
		d2_QuadVertexBufferBound = 0;
	}
}
