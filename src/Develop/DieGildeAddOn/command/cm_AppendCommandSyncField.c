#include "Develop/DieGildeAddOn/command/client_packet_builder.h"

/* ADDRESS: GOLD 0x004c3d90 */
/* ADDRESS: GOLDTL 0x004c4700 */
/* ADDRESS: GOLDDETL 0x004b2110 */
/* ADDRESS: GOLDDE 0x004c3d90 */
int cm_AppendCommandSyncField(unsigned char type, unsigned char count, short id, char* data)
{
	unsigned int size;
	unsigned int updated_packet_bytes;
	unsigned int i;
	char* output_cursor;

	if (type != 1 && type != 2 && type != 4) {
		return 1;
	}
	size = type * count;
	updated_packet_bytes = size + cm_AttributePacketBytes + 4;
	if (updated_packet_bytes >= 0x77) {
		return 1;
	}
	output_cursor = (char*) cm_AttributePacketData.data + cm_AttributePacketBytes;
	cm_AttributePacketData.count++;
	cm_AttributePacketBytes = updated_packet_bytes;
	*output_cursor++ = type;
	*output_cursor++ = count;
	*(short*) output_cursor = id;
	output_cursor += 2;
	switch (type) {
	case 1:
		for (i = 0; i < count; i++) {
			*output_cursor = *data;
			output_cursor++;
			data++;
		}
		break;
	case 2:
		for (i = 0; i < count; i++) {
			*(short*) output_cursor = *(short*) data;
			output_cursor += 2;
			data += 2;
		}
		break;
	case 4:
		for (i = 0; i < count; i++) {
			*(int*) output_cursor = *(int*) data;
			output_cursor += 4;
			data += 4;
		}
		break;
	}
	return 0;
}
