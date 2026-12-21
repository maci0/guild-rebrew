#include "Develop/DieGildeAddOn/command/cm_clear_storage_slot_cmd.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
int cm_ResolveSpecialEntityId(void*, int);

#include "Develop/DieGildeAddOn/command/command_internal.h"
OBJECT_INSTANCE* gm_QueryEntities(int, int, int, ...);

/* ADDRESS: GOLD 0x004c7d80 */
/* ADDRESS: GOLDTL 0x004c8920 */
/* ADDRESS: GOLDDETL 0x004b6100 */
/* ADDRESS: GOLDDE 0x004c7d80 */
int cm_ExClearStorageSlot(CM_CLEAR_STORAGE_SLOT_CMD* request, char* result)
{
	OBJECT_INSTANCE* container_object;
	OBJECT_INSTANCE* stored_object;

	request->entity_id = cm_ResolveSpecialEntityId(request, request->entity_id);
	if (gm_ResolveEntityById(0, (void**) (&container_object), 0, request->entity_id) == 0) {
		return 1;
	}
	if (container_object->type.s16 != 0x2a && container_object->type.s16 != 0x116) {
		return 1;
	}
	stored_object = gm_QueryEntities(container_object->children, 1, 0, request->item_id);
	if (stored_object == 0) {
		return 1;
	}
	if (stored_object->quantity != 1) {
		return 1;
	}
	gm_RemoveObjectByType((void**) &container_object->children, request->item_id);
	if (result != 0) {
		*result = 1;
	}
	return 0;
}
