#include "Develop/DieGildeAddOn/command/client_packet_queue.h"

/* ADDRESS: GOLD 0x004c5b90 */
/* ADDRESS: GOLDTL 0x004c6650 */
/* ADDRESS: GOLDDETL 0x004b3f10 */
/* ADDRESS: GOLDDE 0x004c5b90 */
void cm_RequestCancelEntityEvent(int entity_id)
{
	char buf[0x9c];

	buf[0] = 0x4d;
	*(int*) (buf + 0x10) = entity_id;
	cm_EnqueueClientPacket((struct pkt99*) buf);
}
