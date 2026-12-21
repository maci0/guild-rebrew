#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/client_queued_packet.h"
#include "Develop/DieGildeAddOn/command/cm_assign_office_body.h"
#include "Develop/DieGildeAddOn/command/command_ids.h"

/* ADDRESS: GOLD 0x004c58a0 */
/* ADDRESS: GOLDTL 0x004c6360 */
/* ADDRESS: GOLDDETL 0x004b3c20 */
/* ADDRESS: GOLDDE 0x004c58a0 */
void cm_SendAssignOffice(CM_ASSIGN_OFFICE_BODY* body)
{
	char buf[0x9c];

	buf[0] = cmdt_ASSIGN_OFFICE;
	*(CM_ASSIGN_OFFICE_BODY*) (buf + 0x10) = *body;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}
