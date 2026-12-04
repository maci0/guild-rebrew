


#include "Develop/DieGildeAddOn/command/command_ids.h"
int __cdecl cm_EnqueueClientPacket(char*);
char* __cdecl strncpy(char*, char*, int);

/* ADDRESS: GOLDDE 0x004b2a50 */
int __cdecl cm_SendAllocClientSpieler(int a, int b, short c, char d, int e, char f, char g, char* s1, char* s2)
{
	char buf[0x9c];

	buf[0] = cmdt_ALLOC_CLIENT_SPIELER;
	*(int*) (buf + 0x14) = a;
	*(int*) (buf + 0x18) = b;
	*(short*) (buf + 0x1c) = c;
	buf[0x1e] = d;
	*(int*) (buf + 0x1f) = e;
	buf[0x23] = f;
	buf[0x24] = g;
	strncpy(buf + 0x25, s1, 0x10);
	strncpy(buf + 0x35, s2, 0x10);
	return cm_EnqueueClientPacket(buf);
}
