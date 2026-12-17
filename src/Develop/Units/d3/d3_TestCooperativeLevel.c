/* clang-format off */
#include "Develop/Units/d8_vesa/d3d_device_view.h"
/* clang-format on */

/* ADDRESS: GOLDTL 0x0041baa0 */
/* ADDRESS: GOLDDETL 0x00419740 */
int d3_TestCooperativeLevel(void)
{
	int hr = 0x80004005;

	if (d3_Direct3DDevice8 != 0) {
		hr = (*(int(__stdcall**)(int))((int) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)->vtbl + 0xc))(
			(int) d3_Direct3DDevice8
		);
	}
	return hr;
}
