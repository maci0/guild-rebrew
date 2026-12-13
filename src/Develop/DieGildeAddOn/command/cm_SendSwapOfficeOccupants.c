

#include "Develop/DieGildeAddOn/command/command_ids.h"
#include "Develop/DieGildeAddOn/command/client_packet_queue.h"

#pragma pack(push, 1)

typedef struct
{
	int a;
	int b;
	short c;
} Small10;
/* SIZE 0xa */

#pragma pack(pop)

/* ADDRESS: GOLD 0x004c5fe0 */
/* ADDRESS: GOLDTL 0x004c6b60 */
/* ADDRESS: GOLDDE 0x004b4360 */
void cm_SendSwapOfficeOccupants(Small10* body)
{
	char buf[0x9c];

	buf[0] = cmdt_SIM_COMMAND;
	*(Small10*) (buf + 0x10) = *body;
	cm_EnqueueClientPacket(buf);
}
