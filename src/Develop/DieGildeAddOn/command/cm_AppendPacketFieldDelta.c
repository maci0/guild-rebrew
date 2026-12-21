#include "Develop/DieGildeAddOn/command/client_packet_builder.h"

/* ADDRESS: GOLD 0x004c3c00 */
/* ADDRESS: GOLDTL 0x004c4570 */
/* ADDRESS: GOLDDETL 0x004b1f80 */
/* ADDRESS: GOLDDE 0x004c3c00 */
int cm_AppendPacketFieldDelta(
	unsigned char element_size,
	unsigned char element_count,
	unsigned short field_offset,
	char* current_field
)
{
	unsigned char* write_cursor;
	char* previous_field;
	unsigned int packet_bytes_needed;
	unsigned int element_index;

	if (element_size != 1 && element_size != 2 && element_size != 4) {
		return 1;
	}
	packet_bytes_needed = element_count * element_size + cm_AttributePacketBytes + 4;
	if (packet_bytes_needed >= 0x77) {
		return 1;
	}
	write_cursor = cm_AttributePacketData.data + cm_AttributePacketBytes;
	cm_AttributePacketBytes = packet_bytes_needed;
	cm_AttributePacketData.count++;
	*write_cursor++ = element_size;
	*write_cursor++ = element_count;
	*(unsigned short*) write_cursor = field_offset;
	write_cursor += 2;
	previous_field = cm_PacketDeltaBase + field_offset;
	switch (element_size) {
	case 1:
		for (element_index = 0; element_index < element_count; element_index++) {
			*write_cursor++ = *current_field++ - *previous_field++;
		}
		break;
	case 2:
		for (element_index = 0; element_index < element_count; element_index++) {
			*(short*) write_cursor = *(short*) current_field - *(short*) previous_field;
			previous_field += 2;
			write_cursor += 2;
			current_field += 2;
		}
		break;
	case 4:
		for (element_index = 0; element_index < element_count; element_index++) {
			*(int*) write_cursor = *(int*) current_field - *(int*) previous_field;
			previous_field += 4;
			write_cursor += 4;
			current_field += 4;
		}
		break;
	}
	return 0;
}
