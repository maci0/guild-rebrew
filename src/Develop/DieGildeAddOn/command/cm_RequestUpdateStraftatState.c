#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/client_queued_packet.h"
#include "Develop/DieGildeAddOn/command/cm_ex_update_straftat_state_cmd.h"

/* ADDRESS: GOLD 0x004c5580 */
/* ADDRESS: GOLDTL 0x004c6040 */
/* ADDRESS: GOLDDETL 0x004b3900 */
/* ADDRESS: GOLDDE 0x004c5580 */
void cm_RequestUpdateStraftatState(int actor_id, int target_id, int action_id, int mode)
{
	CM_EX_UPDATE_STRAFTAT_STATE_CMD packet;

	packet.pad_0[0] = 0x3c;
	packet.actor_id = actor_id;
	packet.target_id = target_id;
	packet.action_id = action_id;
	packet.mode = mode;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) &packet);
}
