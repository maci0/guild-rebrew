#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d8_vesa/d3d_device_view.h"
extern unsigned int g_10405fc;
extern int g_6b89b8;
extern void** g_1040610[];

long __stdcall D3DXCreateRenderToSurface(void*, unsigned int, unsigned int, int, int, int, void**);

/* ADDRESS: GOLDDE 0x0044c440 */
void __cdecl d3_AllocShadowTextures(void)
{
	unsigned int s;
	unsigned int i;

	s = g_104061c;
	if (s > 0 && g_10405fc > 0) {
		for (i = 0; s <= g_10405fc; s += s) {
			if (i > 2) {
				return;
			}
			D3DXCreateRenderToSurface(d3_Direct3DDevice8, s, s, g_6b89b8, 0, 0, &((void**)g_1040610)[i]);
			i++;
		}
	} else {
		i = 0;
	}
	for (; i <= 2; i++) {
		((void**)g_1040610)[i] = 0;
	}
}
