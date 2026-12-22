#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
#if !defined(REBREW_GOLD)
void d3_VisitSceneObjects(int scene, int node, int mask, char (*fn)(void*, int), int arg);
#endif
#include "Develop/Units/d3/d3_gold_scene_visit.h"

/* ADDRESS: GOLDTL 0x00442d50 */
/* ADDRESS: GOLDDETL 0x0043b1a0 */
/* ADDRESS: GOLDDE 0x00447300 */
char d3_SetSubtreeVisible(int a, unsigned char b)
{
	if (a != 0) {
		d3_VisitSceneObjects(d3_ActiveScene, a, 0x3ff, d3_SetSubObjectVisibleCallback, b);
		return 1;
	}
	return 0;
}
