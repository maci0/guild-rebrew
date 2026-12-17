/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d8_vesa/d3d_device_view.h"
/* clang-format on */
extern unsigned int d3_ShadowMaxTextureSize;
extern int d3_ShadowTextureFormat;
extern void** d3_ShadowRenderToSurfaces[];

long __stdcall D3DXCreateRenderToSurface(void*, unsigned int, unsigned int, int, int, int, void**);

/* ADDRESS: GOLDDETL 0x0044c440 */
void d3_AllocShadowTextures(void)
{
	unsigned int s;
	unsigned int i;

	s = d3_ShadowTextureSize;
	if (s > 0 && d3_ShadowMaxTextureSize > 0) {
		for (i = 0; s <= d3_ShadowMaxTextureSize; s += s) {
			if (i > 2) {
				return;
			}
			D3DXCreateRenderToSurface(
				d3_Direct3DDevice8,
				s,
				s,
				d3_ShadowTextureFormat,
				0,
				0,
				&((void**) d3_ShadowRenderToSurfaces)[i]
			);
			i++;
		}
	}
	else {
		i = 0;
	}
	for (; i <= 2; i++) {
		((void**) d3_ShadowRenderToSurfaces)[i] = 0;
	}
}
