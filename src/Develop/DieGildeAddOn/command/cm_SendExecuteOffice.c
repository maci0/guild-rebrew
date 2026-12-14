#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/command_ids.h"
#pragma pack(push, 1)

typedef struct {
	int a;
	int b;
	int c;
	short d;
	char e;
} Packed15;

#pragma pack(pop)
/* SIZE 0xf */

/* ADDRESS: GOLDTL 0x004c63a0 */
/* ADDRESS: GOLD 0x004c58e0 */
/* ADDRESS: GOLDDE 0x004b3c60 */
int cm_SendExecuteOffice(char* data)
{
	char buf[0x9c];

	buf[0] = cmdt_EXECUTE_OFFICE;
	*(Packed15*) (buf + 0x10) = *(Packed15*) data;
	return cm_EnqueueClientPacket((struct pkt99*) buf);
}
