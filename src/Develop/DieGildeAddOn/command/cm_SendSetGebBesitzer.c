#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/cm_set_geb_besitzer_cmd.h"
#include "Develop/DieGildeAddOn/command/command_ids.h"
/* ADDRESS: GOLD 0x004c54a0 */
/* ADDRESS: GOLDTL 0x004c5f60 */
/* ADDRESS: GOLDDETL 0x004b3820 */
/* ADDRESS: GOLDDE 0x004c54a0 */
void cm_SendSetGebBesitzer(int building_id, int new_owner_id, int previous_owner_id)
{
	char buf[0x9c];
	CM_SET_GEB_BESITZER_CMD* packet = (CM_SET_GEB_BESITZER_CMD*) buf;

	packet->command_id = cmdt_SET_GEB_BESITZER;
	packet->building_id = building_id;
	packet->new_owner_id = new_owner_id;
	packet->previous_owner_id = previous_owner_id;
	cm_EnqueueClientPacket((struct pkt99*) buf);
}
