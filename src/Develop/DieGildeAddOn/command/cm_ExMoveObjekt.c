#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/spiel.h"

/* ADDRESS: GOLD 0x004c7c30 */
/* ADDRESS: GOLDTL 0x004c87d0 */
/* ADDRESS: GOLDDE 0x004b5fb0 */
int cm_ExMoveObjekt(char* command, char* result)
{
	char* dyn;
	char* stat;
	OBJECT_INSTANCE* exist;
	char** src;
	char** dst;
	OBJECT_INSTANCE* prev;
	int key;

	*(int*) (command + 0x14) = cm_ResolveSpecialEntityId((int) command, *(int*) (command + 0x14));
	if (gm_ResolveEntityById((void**) (&dyn), (void**) (&exist), (void**) (&stat), *(int*) (command + 0x14)) == 0) {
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
	*(int*) (command + 0x10) = cm_ResolveSpecialEntityId((int) command, *(int*) (command + 0x10));
	if (gm_ResolveEntityById((void**) (&dyn), (void**) (&exist), (void**) (&stat), *(int*) (command + 0x10)) == 0) {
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
	key = cm_ResolveSpecialEntityId((int) command, *(int*) (command + 0x18));
	*(int*) (command + 0x18) = key;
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
	exist->f_6.s32 = *(int*) (command + 0x10);
	exist->next = *dst;
	*dst = (char*) exist;
	if (result != 0) {
		result[0] = 1;
	}
	return 0;
}
