#include "Develop/DieGildeAddOn/game/game_data.h"



#include <string.h>

#include "Develop/DieGildeAddOn/command/command_ids.h"
void __cdecl cm_EnqueueClientPacket(void*);


/* ADDRESS: GOLDDE 0x004b31c0 */
void __cdecl cm_SendAddStraftat(void* crimeRecord)
{
	char buf[0x9c];

	buf[0] = cmdt_ADD_STRAFTAT;
	memcpy(buf + 0x10, crimeRecord, 0x2d);
	*(int*) (buf + 0x10) = cm_LastCrimeId;
	*(int*) (buf + 0x35) = 1;
	*(int*) (buf + 0x39) = rand();
	cm_EnqueueClientPacket(buf);
}
