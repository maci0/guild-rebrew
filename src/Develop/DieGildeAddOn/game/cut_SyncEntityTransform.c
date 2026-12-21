#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/Units/d3/client_scene_transform.h"
void d3_SetNodePosition(char*, float*);
void d3_SetObjectRotation(char*, float*);

/* ADDRESS: GOLDDETL 0x004baa80 */
/* ADDRESS: GOLDDE 0x004cc720 */
void cut_SyncEntityTransform(ENTITY_SLOT* entity, float* pos, float* rot, int state)
{
	if (entity != 0 && entity->character_instance.p != 0) {
		if (CompareVector3WithinTolerance(
				(float*) (*(char**) (entity->character_instance.p + 0x34) + 0x4c),
				pos,
				8.0f
			) == 0) {
			d3_SetNodePosition(*(char**) (entity->character_instance.p + 0x34), pos);
		}
		if (CompareVector3WithinTolerance(
				(float*) (*(char**) (entity->character_instance.p + 0x34) + 0x84),
				rot,
				8.0f
			) == 0) {
			d3_SetObjectRotation(*(char**) (entity->character_instance.p + 0x34), rot);
		}
		entity->f_24 = state;
	}
}
