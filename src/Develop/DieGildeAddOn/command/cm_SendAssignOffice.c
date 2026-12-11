


#include "Develop/DieGildeAddOn/command/command_ids.h"
#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/client_queued_packet.h"

#pragma pack(push, 1)

typedef struct
{
	int owner;
	short sel;
	char id;
} ASSIGN_OFFICE_CMD;
/* SIZE 0x7 */

#pragma pack(pop)

/* ADDRESS: GOLD 0x004c58a0 */
/* ADDRESS: GOLDTL 0x004c6360 */
/* ADDRESS: GOLDDE 0x004b3c20 */
void cm_SendAssignOffice(ASSIGN_OFFICE_CMD* body)
{
	char buf[0x9c];

	buf[0] = cmdt_ASSIGN_OFFICE;
	*(ASSIGN_OFFICE_CMD*) (buf + 0x10) = *body;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}
