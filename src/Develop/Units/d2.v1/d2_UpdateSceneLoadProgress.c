/* clang-format off */
#include "Develop/Units/d3/client_scene_loader.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */

extern int d2_SceneLoadProgressLastPct;

/* ADDRESS: GOLDDETL 0x005261b0 */
/* ADDRESS: GOLDDE 0x00537b60 */
void d2_UpdateSceneLoadProgress(int mode, int a, int b)
{
	int v;

	if (mode == 0) {
		d2_SetProgressPercent(0, a * 70 / (b * 2) + 10);
	}
	else if (mode == 1) {
		v = a * 70 / (b * 2) + 0x2d;
		if (v != d2_SceneLoadProgressLastPct) {
			d2_SceneLoadProgressLastPct = v;
			d2_SetProgressPercent(0, v);
		}
	}
}
