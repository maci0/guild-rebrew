#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/client_queued_packet.h"

/* ADDRESS: GOLD 0x004c5050 */
/* ADDRESS: GOLDTL 0x004c5aa0 */
/* ADDRESS: GOLDDETL 0x004b33d0 */
/* ADDRESS: GOLDDE 0x004c5050 */
int cm_SendChainRecordLookup(
	int entity_id,
	char grid_x,
	char grid_y,
	int plant_type_id,
	char lookup_mode,
	int action_serial
)
{
	char packet[0x9c];

	packet[0] = 0x2c;
	*(int*) (packet + 0x14) = entity_id;
	packet[0x18] = grid_x;
	packet[0x19] = grid_y;
	*(short*) (packet + 0x1a) = plant_type_id;
	packet[0x1c] = lookup_mode;
	*(int*) (packet + 0x1d) = action_serial;
	return cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) packet);
}
