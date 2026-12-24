#ifdef REBREW_GOLD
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
#else
/* clang-format off */
#include "Develop/Units/d3/d3_camera.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

void d3_SetObjectRotation(char*, char*);

/* ADDRESS: GOLDDETL 0x004329b0 */
void d3_RegisterSceneObject(char* o)
{
	if (*(int*) (o + 0x218) == 3 && d3_ActiveCamera == 0) {
		d3_SetActiveCamera(o);
		d3_SetObjectRotation(o, o + 0x84);
	}
	if (*(int*) (o + 0x218) != 0) {
		*(char**) (o + 0x1f8) = d3_SceneRootSentinelTail;
		*(char**) (o + 0x1f4) = d3_SceneObjectSentinel;
		*(char**) (d3_SceneRootSentinelTail + 0x1f4) = o;
		d3_SceneRootSentinelTail = o;
		o[0x214] |= 3;
	}
	*(int*) (o + 0x20c) = d3_ActiveScene;
}
#endif
