


#include "Develop/DieGildeAddOn/command/command_ids.h"
int cm_EnqueueClientPacket(char*);
char* strncpy(char*, char*, int);

/* ADDRESS: GOLDDE 0x004b2a50 */
int cm_SendAllocClientSpieler(int motherId, int fatherId, short look, char face, int seed, char hair, char body, char* name, char* familyName)
{
	char buf[0x9c];

	buf[0] = cmdt_ALLOC_CLIENT_SPIELER;
	*(int*) (buf + 0x14) = motherId;
	*(int*) (buf + 0x18) = fatherId;
	*(short*) (buf + 0x1c) = look;
	buf[0x1e] = face;
	*(int*) (buf + 0x1f) = seed;
	buf[0x23] = hair;
	buf[0x24] = body;
	strncpy(buf + 0x25, name, 0x10);
	strncpy(buf + 0x35, familyName, 0x10);
	return cm_EnqueueClientPacket(buf);
}
