


#include <string.h>

int cm_EnqueueClientPacket(char*);

/* ADDRESS: GOLDDE 0x004b3f40 */
int cm_RequestChTalkAction(char* actorName, int destX, int destY, char* targetName)
{
	char buf[0x9c];

	buf[0] = 0x4e;
	strcpy(buf + 0x10, actorName);
	*(int*) (buf + 0x28) = destX;
	*(int*) (buf + 0x2c) = destY;
	if (targetName != 0)
		strcpy(buf + 0x30, targetName);
	else
		buf[0x30] = 0;
	return cm_EnqueueClientPacket(buf);
}
