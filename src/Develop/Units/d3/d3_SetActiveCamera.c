/* clang-format off */
#include "Develop/Units/d3/d3_camera.h"
/* clang-format on */

void d3_InvalidateSceneRenderCache(unsigned char);

/* ADDRESS: GOLDDETL 0x00432b70 */
/* ADDRESS: GOLDDE 0x0043cbe0 */
void d3_SetActiveCamera(char* camera)
{
	if (camera == d3_ActiveCamera) {
		return;
	}
	if (*(int*) (camera + 0x218) != 3) {
		return;
	}
	d3_ActiveCamera = camera;
	d3_InvalidateSceneRenderCache(0);
}
