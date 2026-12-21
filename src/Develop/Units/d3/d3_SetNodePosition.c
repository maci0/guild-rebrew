/* clang-format off */
#include "Develop/Units/d3/d3_camera.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

void d3_InvalidateSceneRenderCache(unsigned char a);
void d3_InvalidateSubTreeFlags(char* p, int a);
void d3_TraverseSceneObjects(int list, char* p, int mask, void (*fn)(void));
void d3_ClearAuxSlotState(void);

/* ADDRESS: GOLDTL 0x00438b40 */
/* ADDRESS: GOLDDETL 0x00431d20 */
/* ADDRESS: GOLDDE 0x0043b790 */
void d3_SetNodePosition(char* p, int* v)
{
	if (p == (d3_ActiveCamera)) {
		d3_InvalidateSceneRenderCache(1);
	}
	else {
		d3_InvalidateSubTreeFlags(p, 1);
	}
	d3_TraverseSceneObjects(d3_ActiveScene, p, 0xc0, d3_ClearAuxSlotState);
	*(int*) (p + 0x4c) = v[0];
	*(int*) (p + 0x50) = v[1];
	*(int*) (p + 0x54) = v[2];
}
