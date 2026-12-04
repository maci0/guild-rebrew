

#include <string.h>

#include "Develop/DieGildeAddOn/command/command_ids.h"
#pragma intrinsic(memcpy, memset)

void __cdecl cm_EnqueueClientPacket(void*);

void __cdecl cm_SendAllocObjekt(int a1, unsigned short a2, char* data)
{
	char buf[0x9c];

	buf[0] = cmdt_ALLOC_OBJEKT;
	*(int*) (buf + 0x10) = a1;
	*(unsigned short*) (buf + 0x14) = a2;
	memcpy(buf + 0x16, data, 0x1f);
	cm_EnqueueClientPacket(buf);
}
