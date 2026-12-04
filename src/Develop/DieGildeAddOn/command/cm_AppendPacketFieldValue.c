


#include <string.h>

extern unsigned int cm_AttributePacketBytes;
extern unsigned char g_aed224;
extern char g_aed225[];

/* ADDRESS: GOLDDE 0x004b2080 */
int __cdecl cm_AppendPacketFieldValue(unsigned char type, unsigned char count, short id, void* data)
{
	unsigned int n;
	char* p;

	if (type != 1 && type != 2 && type != 4)
		return 1;
	n = cm_AttributePacketBytes + type * count + 4;
	if (n >= 0x77)
		return 1;
	p = g_aed225 + cm_AttributePacketBytes;
	cm_AttributePacketBytes = n;
	g_aed224++;
	*p++ = type;
	*p++ = count;
	*(short*) p = id;
	memcpy(p + 2, data, type * count);
	return 0;
}
