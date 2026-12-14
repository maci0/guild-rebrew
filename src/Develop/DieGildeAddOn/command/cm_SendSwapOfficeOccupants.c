

#include "Develop/DieGildeAddOn/command/command_ids.h"
#include "Develop/DieGildeAddOn/command/client_packet_queue.h"

#pragma pack(push, 1)

typedef struct
{
	int entity_id;
	unsigned char first_office_kind;
	unsigned char second_office_kind;
	int cost;
} OFFICE_SWAP_BODY;
/* SIZE 0xa */

#pragma pack(pop)

/* ADDRESS: GOLD 0x004c5fe0 */
/* ADDRESS: GOLDTL 0x004c6b60 */
/* ADDRESS: GOLDDE 0x004b4360 */
void cm_SendSwapOfficeOccupants(OFFICE_SWAP_BODY* body)
{
	char buf[0x9c];

	buf[0] = cmdt_SIM_COMMAND;
	*(OFFICE_SWAP_BODY*) (buf + 0x10) = *body;
	cm_EnqueueClientPacket(buf);
}
