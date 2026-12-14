

#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/command_ids.h"

/* ADDRESS: GOLD 0x004c4920 */
/* ADDRESS: GOLDTL 0x004c5290 */
/* ADDRESS: GOLDDE 0x004b2ca0 */
void cm_RequestMoveObjekt(int srcObjId, int dstObjId, int count)
{
	char buf[0x9c];

	buf[0] = cmdt_MOVE_OBJEKT;
	*(int*) (buf + 0x10) = srcObjId;
	*(int*) (buf + 0x14) = dstObjId;
	*(int*) (buf + 0x18) = count;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}
