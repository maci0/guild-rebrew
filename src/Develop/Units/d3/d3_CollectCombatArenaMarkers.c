#include "Develop/Units/d3/client_scene_loader.h"
extern int d3_ActiveScene;
extern int cut_CombatUnitCount;
/* d3_CollectCombatArenaMarkers -- start the worker with the fixed queue geometry. */

#if !defined(REBREW_GOLD)
void d3_VisitSceneObjects(int scene, int node, int flags, int callback, int context);
#endif
#include "Develop/Units/d3/d3_gold_scene_visit.h"

/* ADDRESS: GOLD 0x004d0ca0 */
/* ADDRESS: GOLDTL 0x004d1cf0 */
/* ADDRESS: GOLDDETL 0x004befe0 */
/* ADDRESS: GOLDDE 0x004d0ca0 */
void d3_CollectCombatArenaMarkers(void)
{
	int handle;

	handle = d3_ActiveScene;
	*&cut_CombatUnitCount = 0;
	d3_VisitSceneObjects(handle, 0, 0x100, (int) d3_SpawnCombatFlagObjects, 0);
}
