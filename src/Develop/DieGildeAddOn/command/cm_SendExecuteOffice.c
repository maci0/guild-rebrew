#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/cm_execute_office_body.h"
#include "Develop/DieGildeAddOn/command/command_ids.h"

/* ADDRESS: GOLDTL 0x004c63a0 */
/* ADDRESS: GOLD 0x004c58e0 */
/* ADDRESS: GOLDDETL 0x004b3c60 */
/* ADDRESS: GOLDDE 0x004c58e0 */
int cm_SendExecuteOffice(char* data)
{
	char buf[0x9c];

	buf[0] = cmdt_EXECUTE_OFFICE;
	*(CM_EXECUTE_OFFICE_BODY*) (buf + 0x10) = *(CM_EXECUTE_OFFICE_BODY*) data;
	return cm_EnqueueClientPacket((struct pkt99*) buf);
}
