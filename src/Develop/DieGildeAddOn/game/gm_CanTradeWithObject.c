#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
void d3_TransformPoint(int, int, float*);
#include "Develop/Units/d3/client_scene_transform.h"

/* ADDRESS: GOLDDETL 0x0059c820 */
/* ADDRESS: GOLDDE 0x005ae8e0 */
int gm_CanTradeWithObject(BUILDING_RECORD* building, OBJECT_INSTANCE* target)
{
	char* s;
	int id;
	char* owner;
	OBJECT_INSTANCE* next;
	int last;
	float pos[4];

	s = target->scene_object;
	if (s == 0) {
		return 0;
	}
	if (building->scene_object.s32 != 0) {
		d3_TransformPoint(building->scene_object.s32, building->scene_object.s32 + 0x4c, pos);
		if (CompareVector3WithinTolerance((float*) (*(char**) (s + 0x34) + 0x4c), pos, 1350.0f) != 0 &&
			*(int*) (s + 0x128) == 0) {
			return 1;
		}
	}
	id = target->parent_entity_id.s32;
	while (id != -1) {
		if (gm_ResolveEntityById((void**) (&owner), (void**) (&next), (void**) (&last), id) == 0) {
			return 0;
		}
		if (owner != 0) {
			return owner == building;
		}
		if (next != 0) {
			id = next->parent_entity_id.s32;
		}
		if (last != 0) {
			return 0;
		}
	}
	return 0;
}
