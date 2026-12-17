typedef int(__stdcall* Fn3)(void* self, int a, int b);

/* clang-format off */
#include "Develop/Units/d8_vesa/d3d_device_view.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/m_alloc/m_alloc.h"
/* clang-format on */

/* ADDRESS: GOLDTL 0x00450c70 */
void d3_DisableAllLights(void)
{
	int i;

	for (i = 0; i < d3_MaxActiveLights; i++) {
		((Fn3) ((D3D_DEVICE_VIEW*) d3_Direct3DDevice8)
			 ->vtbl->before_render_state[8])(((void**) d3_Direct3DDevice8), i, 0);
		*(int*) (((char*) d3_ActiveLights) + i * 0xc + 4) = 0;
	}
}
