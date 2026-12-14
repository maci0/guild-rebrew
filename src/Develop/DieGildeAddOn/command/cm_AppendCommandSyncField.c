#include "Develop/DieGildeAddOn/command/client_packet_builder.h"

/* ADDRESS: GOLD 0x004c3d90 */
/* ADDRESS: GOLDTL 0x004c4700 */
/* ADDRESS: GOLDDE 0x004b2110 */
int cm_AppendCommandSyncField(unsigned char type, unsigned char count, short id, char* data)
{
	unsigned int size;
	unsigned int n;
	unsigned int i;
	char* p;

	if (type != 1 && type != 2 && type != 4) {
		return 1;
	}
	size = type * count;
	n = size + cm_AttributePacketBytes + 4;
	if (n >= 0x77) {
		return 1;
	}
	p = (char*) cm_AttributePacketData.data + cm_AttributePacketBytes;
	cm_AttributePacketData.count++;
	cm_AttributePacketBytes = n;
	*p++ = type;
	*p++ = count;
	*(short*) p = id;
	p += 2;
	switch (type) {
	case 1:
		for (i = 0; i < count; i++) {
			*p = *data;
			p++;
			data++;
		}
		break;
	case 2:
		for (i = 0; i < count; i++) {
			*(short*) p = *(short*) data;
			p += 2;
			data += 2;
		}
		break;
	case 4:
		for (i = 0; i < count; i++) {
			*(int*) p = *(int*) data;
			p += 4;
			data += 4;
		}
		break;
	}
	return 0;
}
