#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/Units/net/nt_connection.h"

#include <string.h>

/* ADDRESS: GOLDTL 0x004c89c0 */
/* ADDRESS: GOLDDETL 0x004b61a0 */
/* ADDRESS: GOLDDE 0x004c7e20 */
/* ADDRESS: GOLD 0x004c7e20 */
int cm_ExAllocObjektCmd(char* packet, char* response)
{
	char* object;
	int parentId;

	if (*&nt_ClientSocket != -1) {
		gm_NextEntityId = *(int*) (packet + 0x35);
	}
	parentId = cm_ResolveSpecialEntityId(packet, *(int*) (packet + 0x10));
	*(int*) (packet + 0x10) = parentId;
	object = gm_AllocObjekt(parentId, *(unsigned short*) (packet + 0x14), 1);
	if (object == 0) {
		return 1;
	}
	*(int*) cm_LastObjectId = ((OBJECT_INSTANCE*) object)->entity_id.s32;
	memcpy(object + 0x1c, packet + 0x16, 0x1f);
	if (response != 0) {
		*response = 1;
	}
	return 0;
}
