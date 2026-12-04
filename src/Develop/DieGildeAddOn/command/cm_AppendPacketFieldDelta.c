extern unsigned int cm_AttributePacketBytes;
struct msgbuf_4c4570 {
	unsigned char n;
	unsigned char data[0x77];
};
// SIZE 0x78

extern unsigned char g_aed224;
#include "Develop/DieGildeAddOn/command/client_packet_builder.h"


/* ADDRESS: GOLDTL 0x004c4570 */
/* ADDRESS: GOLDDE 0x004b1f80 */
int __cdecl cm_AppendPacketFieldDelta(unsigned char size, unsigned char count, unsigned short off, char* src)
{
	unsigned char* p;
	char* base;
	unsigned int need;
	unsigned int i;

	if (size != 1 && size != 2 && size != 4)
		return 1;
	need = count * size + cm_AttributePacketBytes + 4;
	if (need >= 0x77)
		return 1;
	p = (*(struct msgbuf_4c4570*)&g_aed224).data + cm_AttributePacketBytes;
	cm_AttributePacketBytes = need;
	(*(struct msgbuf_4c4570*)&g_aed224).n++;
	*p++ = size;
	*p++ = count;
	*(unsigned short*) p = off;
	p += 2;
	base = cm_PacketDeltaBase + off;
	switch (size) {
	case 1:
		for (i = 0; i < count; i++)
			*p++ = *src++ - *base++;
		break;
	case 2:
		for (i = 0; i < count; i++) {
			*(short*) p = *(short*) src - *(short*) base;
			base += 2;
			p += 2;
			src += 2;
		}
		break;
	case 4:
		for (i = 0; i < count; i++) {
			*(int*) p = *(int*) src - *(int*) base;
			base += 4;
			p += 4;
			src += 4;
		}
		break;
	}
	return 0;
}
