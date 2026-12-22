#include "Develop/DieGildeAddOn/command/cm_move_object_cmd.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
/* ADDRESS: GOLD 0x004c7c30 */
/* ADDRESS: GOLDTL 0x004c87d0 */
/* ADDRESS: GOLDDETL 0x004b5fb0 */
/* ADDRESS: GOLDDE 0x004c7c30 */
int cm_ExMoveObjekt(CM_MOVE_OBJECT_CMD* command, char* result)
{
	char* dyn;
	char* stat;
	OBJECT_INSTANCE* exist;
	char** src;
	char** dst;
	OBJECT_INSTANCE* prev;
	int key;

	command->source_owner_id = cm_ResolveSpecialEntityId((char*) command, command->source_owner_id);
	if (gm_ResolveEntityById((void**) (&dyn), (void**) (&exist), (void**) (&stat), command->source_owner_id) == 0) {
		return 1;
	}
	if (dyn != 0) {
		src = (char**) (dyn + 0x5d);
	}
	else if (exist != 0) {
		src = (char**) &exist->children;
	}
	else {
		src = (char**) (stat + 0x178);
	}
	command->destination_owner_id = cm_ResolveSpecialEntityId((char*) command, command->destination_owner_id);
	if (gm_ResolveEntityById((void**) (&dyn), (void**) (&exist), (void**) (&stat), command->destination_owner_id) ==
		0) {
		return 1;
	}
	if (dyn != 0) {
		dst = (char**) (dyn + 0x5d);
	}
	else if (exist != 0) {
		dst = (char**) &exist->children;
	}
	else {
		dst = (char**) (stat + 0x178);
	}
	key = cm_ResolveSpecialEntityId((char*) command, command->object_id);
	command->object_id = key;
	prev = 0;
	for (exist = (OBJECT_INSTANCE*) *src; exist != 0; exist = (OBJECT_INSTANCE*) exist->next) {
		if (exist->entity_id.s32 == key) {
			if (prev == 0) {
				*src = exist->next;
			}
			else {
				prev->next = exist->next;
			}
			break;
		}
		prev = exist;
	}
	if (exist == 0) {
		return 1;
	}
	exist->parent_entity_id.s32 = command->destination_owner_id;
	exist->next = *dst;
	*dst = (char*) exist;
	if (result != 0) {
		result[0] = 1;
	}
	return 0;
}
