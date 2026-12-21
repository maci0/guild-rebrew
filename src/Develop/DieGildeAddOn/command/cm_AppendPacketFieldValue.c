#include "Develop/DieGildeAddOn/command/client_packet_builder.h"

#include <string.h>

/* ADDRESS: GOLD 0x004c3d00 */
/* ADDRESS: GOLDTL 0x004c4670 */
/* ADDRESS: GOLDDETL 0x004b2080 */
/* ADDRESS: GOLDDE 0x004c3d00 */
int cm_AppendPacketFieldValue(unsigned char type, unsigned char count, short id, void* data)
{
	unsigned int new_packet_size;
	char* entry_cursor;

	if (type != 1 && type != 2 && type != 4) {
		return 1;
	}
	new_packet_size = cm_AttributePacketBytes + type * count + 4;
	if (new_packet_size >= 0x77) {
		return 1;
	}
	entry_cursor = (char*) cm_AttributePacketData.data + cm_AttributePacketBytes;
	cm_AttributePacketBytes = new_packet_size;
	cm_AttributePacketData.count++;
	*entry_cursor++ = type;
	*entry_cursor++ = count;
	*(short*) entry_cursor = id;
	memcpy(entry_cursor + 2, data, type * count);
	return 0;
}
