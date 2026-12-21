#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/command_ids.h"
#include "Develop/DieGildeAddOn/game/building_record.h"

#include <string.h>
#pragma intrinsic(memcpy, memset)

/* ADDRESS: GOLD 0x004c6060 */
/* ADDRESS: GOLDTL 0x004c6be0 */
/* ADDRESS: GOLDDETL 0x004b43e0 */
/* ADDRESS: GOLDDE 0x004c6060 */
void cm_RequestAllocWarEvent(BUILDING_RECORD* entity, char* src)
{
	char buf[0x9c];

	buf[0] = cmdt_ALLOC_WAR_EVENT;
	*(int*) (buf + 0x14) = entity->entity_id.s32;
	memcpy(buf + 0x18, src, 0x1c);
	cm_EnqueueClientPacket((struct pkt99*) buf);
}
