/* clang-format off */
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
/* clang-format on */
OBJECT_INSTANCE* gm_QueryEntities(int, int, int, int, int);
int gm_LookupSpecialObject(unsigned int);

/* ADDRESS: GOLDDETL 0x005a8540 */
/* ADDRESS: GOLDDE 0x005ba700 */
int gm_HasActiveSpecialObjectOnEntity(BUILDING_RECORD* entity, int objekt_id)
{
	OBJECT_INSTANCE* obj;

	obj = gm_QueryEntities(0, 2, 7, 0, objekt_id);
	if (obj != 0 && gm_LookupSpecialObject(obj->type.u16) != 0 && obj->f_21.s32 != 0 &&
		obj->f_25.s32 == entity->entity_id.s32) {
		return 1;
	}
	return 0;
}
