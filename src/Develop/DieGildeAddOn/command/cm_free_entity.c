#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

/* The native caller 0x4C7A60 keeps a live ecx across the call to 0x4C4DC0
 * and stores through it after the call, which MSVC 6 only emits when the callee
 * is defined in the same translation unit. Both bodies live in this file. */

/* ADDRESS: GOLD 0x004c4450 */
/* ADDRESS: GOLDTL 0x004c4dc0 */
/* ADDRESS: GOLDDETL 0x004b27d0 */
/* ADDRESS: GOLDDE 0x004c4450 */
int cm_ResolveSpecialEntityId(char* unused_packet, int value)
{
	if (value == -2) {
		return cm_LastEntityId;
	}
	if (value == -3) {
		return *(int*) cm_LastBuildingId;
	}
	if (value == -4) {
		return *(int*) cm_LastObjectId;
	}
	return value;
}

typedef struct {
	char pad[0x10];
	unsigned short entity_id;
} CM_FREE_ENTITY_CMD;

/* No subsystem header declares this yet; TU-local prototype kept. */
void gm_KillSpieler(int entity_id, int flag);

/* ADDRESS: GOLD 0x004c6ec0 */
/* ADDRESS: GOLDTL 0x004c7a60 */
/* ADDRESS: GOLDDETL 0x004b5240 */
/* ADDRESS: GOLDDE 0x004c6ec0 */
int cm_ExFreeEntity(void* e, char* flag)
{
	void* existing;
	void* stat;
	unsigned short id;

	id = cm_ResolveSpecialEntityId((char*) e, ((CM_FREE_ENTITY_CMD*) e)->entity_id);
	((CM_FREE_ENTITY_CMD*) e)->entity_id = id;
	if (!gm_ResolveEntityById(&e, &existing, &stat, id)) {
		return 1;
	}
	if (e != 0) {
		if (gm_FreeGebaeude(e)) {
			return 1;
		}
	}
	else {
		if (existing != 0) {
			return 1;
		}
		gm_KillSpieler(((ENTITY_SLOT*) stat)->entity_index.u16, 1);
	}
	if (flag != 0) {
		*flag = 1;
	}
	return 0;
}
