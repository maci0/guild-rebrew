#include "Develop/Units/d3/d3_object.h"
/* Mark eligible scene objects for the edition's quadtree update. */

/* ADDRESS: GOLDTL 0x00514f90 */
/* ADDRESS: GOLDDETL 0x004ffa00 */
/* ADDRESS: GOLDDE 0x00511810 */
void d3_MarkSceneObjectForQuadtree(char* a)
{
	int t;
	t = ((D3_OBJECT*) a)->scene_kind;
	if (t == 3 || t == 4 || t == 1 || t == 0) {
#if defined(REBREW_GOLD)
		a[0x213] |= 4;
#else
		a[0x217] |= 1;
#endif
	}
}
