


#include "Develop/Units/d3/client_scene_transform.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
void __cdecl d3_SetNodePosition(char*, float*);
void __cdecl d3_SetObjectRotation(char*, float*);

/* ADDRESS: GOLDDE 0x004baa80 */
void __cdecl cut_SyncEntityTransform(ENTITY_SLOT* entity, float* pos, float* rot, int state)
{
	if (entity != 0 && entity->f_184.p != 0) {
		if (CompareVector3WithinTolerance((float*) (*(char**) (entity->f_184.p + 0x34) + 0x4c), pos, 8.0f) == 0)
			d3_SetNodePosition(*(char**) (entity->f_184.p + 0x34), pos);
		if (CompareVector3WithinTolerance((float*) (*(char**) (entity->f_184.p + 0x34) + 0x84), rot, 8.0f) == 0)
			d3_SetObjectRotation(*(char**) (entity->f_184.p + 0x34), rot);
		entity->f_24 = state;
	}
}
