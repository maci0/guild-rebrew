#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/command_ids.h"

#include <string.h>

/* ADDRESS: GOLDTL 0x004c64b0 */
/* ADDRESS: GOLD 0x004c59f0 */
/* ADDRESS: GOLDDETL 0x004b3d70 */
/* ADDRESS: GOLDDE 0x004c59f0 */
void cm_SendAllocCharacter(
	char entityType,
	int buildingId,
	int targetRecordId,
	char gender,
	char variant,
	char itemId,
	char* name
)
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
	cm_EnqueueClientPacket((struct pkt99*) buf);
}
