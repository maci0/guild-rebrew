#include "Develop/Units/d3/d3_camera.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

void __cdecl d3_InvalidateSceneRenderCache(unsigned char a);
void __cdecl d3_InvalidateSubTreeFlags(char* p, int a);
void __cdecl d3_TraverseSceneObjects(int list, char* p, int mask, void(__cdecl* fn)(void));
void __cdecl d3_ClearAuxSlotState(void);

/* ADDRESS: GOLDTL 0x00438b40 */
/* ADDRESS: GOLDDE 0x00431d20 */
void __cdecl d3_SetNodePosition(char* p, int* v)
{
	if (p == (d3_ActiveCamera)) {
		d3_InvalidateSceneRenderCache(1);
	} else {
		d3_InvalidateSubTreeFlags(p, 1);
	}
	d3_TraverseSceneObjects(d3_ActiveScene, p, 0xc0, d3_ClearAuxSlotState);
	*(int*) (p + 0x4c) = v[0];
	*(int*) (p + 0x50) = v[1];
	*(int*) (p + 0x54) = v[2];
}
