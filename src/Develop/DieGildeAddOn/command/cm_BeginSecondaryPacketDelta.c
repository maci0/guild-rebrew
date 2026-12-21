#include "Develop/DieGildeAddOn/command/client_packet_builder.h"

#include <string.h>

#pragma intrinsic(memset)

COMMAND_PACKET_DELTA cm_SecondaryPacketDelta;
unsigned int cm_SecondaryPacketBytes;
int* cm_SecondaryPacketSource;

/* ADDRESS: GOLD 0x004c3e70 */
/* ADDRESS: GOLDTL 0x004c47e0 */
/* ADDRESS: GOLDDETL 0x004b21f0 */
/* ADDRESS: GOLDDE 0x004c3e70 */
void cm_BeginSecondaryPacketDelta(int* entity)
{
	int entity_id;

	entity_id = entity[1];
	cm_SecondaryPacketDelta.count = 0;
	cm_SecondaryPacketDelta.id = entity_id;
	memset(cm_SecondaryPacketDelta.data, 0, sizeof(cm_SecondaryPacketDelta.data));
	cm_SecondaryPacketBytes = 0;
	cm_SecondaryPacketSource = entity;
}
