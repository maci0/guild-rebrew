


#include <string.h>

#include "Develop/DieGildeAddOn/command/command_ids.h"
void __cdecl cm_EnqueueClientPacket(void*);

/* ADDRESS: GOLDDE 0x004b3d70 */
void __cdecl cm_SendAllocCharacter(char entityType, int buildingId, int targetRecordId, char gender, char variant, char itemId, char* name)
{
	char buf[0x9c];

	buf[0] = cmdt_ALLOC_CHARACTER;
	buf[0x14] = entityType;
	*(int*) (buf + 0x17) = buildingId;
	*(int*) (buf + 0x1b) = targetRecordId;
	buf[0x1f] = gender;
	buf[0x20] = variant;
	buf[0x21] = itemId;
	strcpy(buf + 0x26, name);
	cm_EnqueueClientPacket(buf);
}
