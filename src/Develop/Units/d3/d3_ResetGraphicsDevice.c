/* clang-format off */
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/d8_vesa/d3d_device_view.h"
/* clang-format on */

typedef struct {
	char pad[0x38];
	int(__stdcall* fn)(void*, void*);
} D3_DEVICE_RESET_VTBL;
/* SIZE 0x3c */

/* ADDRESS: GOLDDETL 0x00419490 */
char d3_ResetGraphicsDevice(void)
{
	int hr;

	hr = 0x80004005;
	if (((int*) d3_Direct3DDevice8) != 0) {
		hr =
			(*(D3_DEVICE_RESET_VTBL**) ((int*) d3_Direct3DDevice8))->fn(((int*) d3_Direct3DDevice8), d3d_PresentParams);
	}
	return hr == 0;
}
