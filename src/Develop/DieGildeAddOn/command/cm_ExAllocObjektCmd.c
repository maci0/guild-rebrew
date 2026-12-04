#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
extern char g_699364[];
extern char cm_LastObjectId[];
#include <string.h>

int __cdecl cm_ResolveSpecialEntityId(char*, int);

/* ADDRESS: GOLDTL 0x004c89c0 */
/* ADDRESS: GOLDDE 0x004b61a0 */
int __cdecl cm_ExAllocObjektCmd(char* packet, char* response)
{
	char* p;
	int parentId;

	if (*&nt_ClientSocket != -1) {
		*(int*) &g_699364 = *(int*) (packet + 0x35);
	}
	parentId = cm_ResolveSpecialEntityId(packet, *(int*) (packet + 0x10));
	*(int*) (packet + 0x10) = parentId;
	p = gm_AllocObjekt(parentId, *(unsigned short*) (packet + 0x14), 1);
	if (p == 0) {
		return 1;
	}
	*(int*) &cm_LastObjectId = ((OBJECT_INSTANCE*) p)->entity_id.s32;
	memcpy(p + 0x1c, packet + 0x16, 0x1f);
	if (response != 0) {
		*response = 1;
	}
	return 0;
}
