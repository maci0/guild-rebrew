#include "Develop/DieGildeAddOn/command/client_packet_builder.h"

#include <string.h>

/* ADDRESS: GOLD 0x004c3d00 */
/* ADDRESS: GOLDTL 0x004c4670 */
/* ADDRESS: GOLDDE 0x004b2080 */
int cm_AppendPacketFieldValue(unsigned char type, unsigned char count, short id, void* data)
{
	unsigned int n;
	char* p;

	if (type != 1 && type != 2 && type != 4) {
		return 1;
	}
	n = cm_AttributePacketBytes + type * count + 4;
	if (n >= 0x77) {
		return 1;
	}
	p = (char*) cm_AttributePacketData.data + cm_AttributePacketBytes;
	cm_AttributePacketBytes = n;
	cm_AttributePacketData.count++;
	*p++ = type;
	*p++ = count;
	*(short*) p = id;
	memcpy(p + 2, data, type * count);
	return 0;
}
