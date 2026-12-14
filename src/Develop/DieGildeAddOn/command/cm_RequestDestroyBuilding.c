


#include "Develop/DieGildeAddOn/command/command_ids.h"
#include "Develop/DieGildeAddOn/command/client_packet_queue.h"

/* ADDRESS: GOLD 0x004c5510 */
/* ADDRESS: GOLDTL 0x004c5fd0 */
/* ADDRESS: GOLDDE 0x004b3890 */
void cm_RequestDestroyBuilding(int value)
{
	char buf[0x9c];

	buf[0] = cmdt_DESTROY_BUILDING;
	*(int*) (buf + 0x10) = value;
	cm_EnqueueClientPacket(buf);
}
