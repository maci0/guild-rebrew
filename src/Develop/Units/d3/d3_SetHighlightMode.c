#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"

#if !defined(REBREW_GOLD)
void d3_VisitSceneObjects(int scene, int node, int mask, char (*fn)(char*, char), int arg);
#endif
#include "Develop/Units/d3/client_lighting.h"
#include "Develop/Units/d3/d3_gold_scene_visit.h"

/* ADDRESS: GOLD 0x0043e180 */
/* ADDRESS: GOLDTL 0x0043ace0 */
/* ADDRESS: GOLDDETL 0x00433aa0 */
/* ADDRESS: GOLDDE 0x0043e180 */
void d3_SetHighlightMode(unsigned char a)
{
	d3_VisitSceneObjects(d3_ActiveScene, 0, 6, d3_ToggleObjectHighlightCallback, a);
	UpdateSceneLighting(1);
}
