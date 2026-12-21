#include "Develop/DieGildeAddOn/command/client_packet_builder.h"
#include "Develop/DieGildeAddOn/command/command_internal.h"

#include <string.h>

COMMAND_PACKET_DELTA cm_AttributePacketData;
unsigned int cm_AttributePacketBytes;
char* cm_PacketDeltaBase;

/* ADDRESS: GOLD 0x004c3ba0 */
/* ADDRESS: GOLDTL 0x004c4510 */
/* ADDRESS: GOLDDETL 0x004b1f20 */
/* ADDRESS: GOLDDE 0x004c3ba0 */
void cm_BeginPacketFieldDelta(char* src, int id)
{
	void* l0;
	void* l1;
	void* static_ptr;

	cm_AttributePacketData.id = id;
	cm_AttributePacketData.count = 0;
	memset(cm_AttributePacketData.data, 0, sizeof(cm_AttributePacketData.data));
	cm_AttributePacketBytes = 0;
	if (gm_ResolveEntityById(&l1, &l0, &static_ptr, id) != 0) {
		cm_PacketDeltaBase = src;
	}
}
