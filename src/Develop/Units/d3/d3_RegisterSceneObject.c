#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"

void d3_SetObjectRotation(char*, char*);

/* ADDRESS: GOLD 0x0043ca20 */
/* ADDRESS: GOLDDE 0x0043ca20 */
void d3_RegisterSceneObject(char* o)
{
	if (*(int*) (o + 0x218) == 3 && d3_ActiveCamera == 0) {
		d3_SetActiveCamera(o);
		d3_SetObjectRotation(o, o + 0x84);
	}
	if (*(int*) (o + 0x218) != 0) {
		*(char**) (o + 0x1f4) = d3_SceneRootSentinelTail;
		*(char**) (o + 0x1f0) = d3_SceneRootSentinel;
		*(char**) (d3_SceneRootSentinelTail + 0x1f0) = o;
		d3_SceneRootSentinelTail = o;
		o[0x210] |= 3;
	}
	*(int*) (o + 0x208) = d3_ActiveScene;
}
