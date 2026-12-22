#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
extern char d3_Universes[];
#include "Develop/DieGildeAddOn/game/building_prototype.h"

#if !defined(REBREW_GOLD)
char* d3_FindSceneObject(char* rootObj, int flags, int matchPtr, char* matchName);
#endif
#include "Develop/Units/d3/d3_gold_scene_lookup.h"
void d3_TransformPoint(char*, char*, float*);
#include "Develop/Units/d3/client_scene_transform.h"

/* ADDRESS: GOLDDETL 0x00512920 */
/* ADDRESS: GOLDDE 0x00524810 */
int ch_IsEntityNearBuildingDoor(OBJECT_INSTANCE* actor, unsigned char* building)
{
	float radius;
	float pos[4];
	char* fig;
	char* door;

	radius = 650.0f;
	if (((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*building].category == 10) {
		radius = 1950.0f;
	}
	fig = actor->scene_object;
	if (*(char**) (building + 0x61) != 0) {
		if (fig == 0) {
			return 0;
		}
		if (*(char**) (fig + 0x88) == d3_Universes) {
			door = d3_FindSceneObject(*(char**) (building + 0x61), 0x100, 0, "dummy_TUER");
			if (door != 0) {
				d3_TransformPoint(door, door + 0x4c, pos);
			}
			else {
				d3_TransformPoint(*(char**) (building + 0x61), *(char**) (building + 0x61) + 0x4c, pos);
				radius = 3250.0f;
			}
			if (CompareVector3WithinTolerance((float*) (*(char**) (fig + 0x34) + 0x4c), pos, radius) != 0) {
				return 1;
			}
		}
	}
	if (fig != 0 && *(int*) (fig + 0x2c) == *(int*) (building + 1)) {
		return 1;
	}
	return 0;
}
