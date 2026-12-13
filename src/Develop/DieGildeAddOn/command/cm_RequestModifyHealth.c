


#include "Develop/DieGildeAddOn/command/client_packet_queue.h"

#include "Develop/DieGildeAddOn/command/command_ids.h"
/* ADDRESS: GOLD 0x004c5f60 */
/* ADDRESS: GOLDTL 0x004c6ae0 */
/* ADDRESS: GOLDDE 0x004b42e0 */
void cm_RequestModifyHealth(int entityId, int delta)
{
	char buf[0x9c];

	buf[0] = cmdt_MODIFY_HEALTH;
	*(int*) (buf + 0x10) = entityId;
	*(int*) (buf + 0x14) = delta;
	cm_EnqueueClientPacket((struct pkt99*) buf);
}
