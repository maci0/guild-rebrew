#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/cm_set_law_body.h"
#include "Develop/DieGildeAddOn/command/command_ids.h"

/* ADDRESS: GOLD 0x004c5930 */
/* ADDRESS: GOLDTL 0x004c63f0 */
/* ADDRESS: GOLDDETL 0x004b3cb0 */
/* ADDRESS: GOLDDE 0x004c5930 */
void cm_RequestSetLaw(CM_SET_LAW_BODY* body)
{
	char buf[0x9c];

	buf[0] = cmdt_SET_LAW;
	*(CM_SET_LAW_BODY*) (buf + 0x10) = *body;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}
