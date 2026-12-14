#include "Develop/DieGildeAddOn/command/cm_clear_storage_slot_cmd.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
int cm_ResolveSpecialEntityId(void*, int);

#include "Develop/DieGildeAddOn/command/command_internal.h"
OBJECT_INSTANCE* gm_QueryEntities(int, int, int, ...);

/* ADDRESS: GOLD 0x004c7d80 */
/* ADDRESS: GOLDTL 0x004c8920 */
/* ADDRESS: GOLDDE 0x004b6100 */
int cm_ExClearStorageSlot(CM_CLEAR_STORAGE_SLOT_CMD* request, char* result)
{
	OBJECT_INSTANCE* f;
	OBJECT_INSTANCE* e;

	request->f_10 = cm_ResolveSpecialEntityId(request, request->f_10);
	if (gm_ResolveEntityById(0, (void**) (&f), 0, request->f_10) == 0) {
		return 1;
	}
	if (f->type.s16 != 0x2a && f->type.s16 != 0x116) {
		return 1;
	}
	e = gm_QueryEntities(f->children, 1, 0, request->f_14);
	if (e == 0) {
		return 1;
	}
	if (e->f_e != 1) {
		return 1;
	}
	gm_RemoveObjectByType((void**) &f->children, request->f_14);
	if (result != 0) {
		*result = 1;
	}
	return 0;
}
