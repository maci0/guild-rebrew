


#include "Develop/DieGildeAddOn/command/command_ids.h"
void __cdecl cm_EnqueueClientPacket(void*);

typedef struct
{
	int a;
	int b;
	int c;
} Small3i;
// SIZE 0xc

/* ADDRESS: GOLDDE 0x004b4100 */
void __cdecl cm_RequestJoinLeaveElection(Small3i* data)
{
	char buf[0x9c];

	buf[0] = cmdt_JOIN_LEAVE_ELECTION;
	*(Small3i*) (buf + 0x10) = *data;
	cm_EnqueueClientPacket(buf);
}
