/* clang-format off */
#include "Develop/Units/d3/d3_camera.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

void d3_SetObjectRotation(char*, char*);

/* Offsets of the list links, the flags and the scene of an object. */
#ifdef REBREW_GOLD
#define OBJECT_NEXT 0x1f0
#define OBJECT_PREVIOUS 0x1f4
#define OBJECT_SCENE 0x208
#define OBJECT_LIST_FLAGS 0x210
#else
#define OBJECT_NEXT 0x1f4
#define OBJECT_PREVIOUS 0x1f8
#define OBJECT_SCENE 0x20c
#define OBJECT_LIST_FLAGS 0x214
#endif

/* ADDRESS: GOLD 0x0043ca20 */
/* ADDRESS: GOLDDETL 0x004329b0 */
/* ADDRESS: GOLDDE 0x0043ca20 */
void d3_RegisterSceneObject(char* object)
{
	if (*(int*) (object + 0x218) == 3 && d3_ActiveCamera == 0) {
		d3_SetActiveCamera(object);
		d3_SetObjectRotation(object, object + 0x84);
	}
	if (*(int*) (object + 0x218) != 0) {
		*(char**) (object + OBJECT_PREVIOUS) = d3_SceneRootSentinelTail;
		*(char**) (object + OBJECT_NEXT) = d3_SceneRootSentinel;
		*(char**) (d3_SceneRootSentinelTail + OBJECT_NEXT) = object;
		d3_SceneRootSentinelTail = object;
		object[OBJECT_LIST_FLAGS] |= 3;
	}
	*(int*) (object + OBJECT_SCENE) = d3_ActiveScene;
}
