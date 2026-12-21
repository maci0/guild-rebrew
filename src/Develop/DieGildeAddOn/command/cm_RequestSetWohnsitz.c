#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/client_queued_packet.h"
#include "Develop/DieGildeAddOn/command/cm_assign_residence_cmd.h"
#include "Develop/DieGildeAddOn/command/command_ids.h"
/* ADDRESS: GOLD 0x004c5540 */
/* ADDRESS: GOLDTL 0x004c6000 */
/* ADDRESS: GOLDDETL 0x004b38c0 */
/* ADDRESS: GOLDDE 0x004c5540 */
void cm_RequestSetWohnsitz(int entity_id, int building_id)
{
	char buf[0x9c];
	CM_ASSIGN_RESIDENCE_CMD* buf_record = (CM_ASSIGN_RESIDENCE_CMD*) buf;

	buf_record->command_id = cmdt_SET_WOHNSITZ;
	buf_record->entity_id = entity_id;
	buf_record->building_id = building_id;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}
