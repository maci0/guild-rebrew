/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d8_vesa/d3d_device_view.h"
/* clang-format on */
typedef void(__stdcall* f)(void*, int, int, int);

/* ADDRESS: GOLDDETL 0x004663a0 */
void d3_AcquireBackBuffer(void)
{
	void* obj;

	obj = d3_Direct3DDevice8;
	(*(f) ((int*) *(int*) obj)[0x40 / 4])(obj, 0, 0, d2_ScreenSurface + 0x24);
}
