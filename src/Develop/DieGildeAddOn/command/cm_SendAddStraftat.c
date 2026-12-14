#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/client_queued_packet.h"
#include "Develop/DieGildeAddOn/command/command_ids.h"
#include "Develop/DieGildeAddOn/game/client_straftat.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

#include <stdlib.h>
#include <string.h> /* NOLINT(readability-duplicate-include): This source also compiles as a standalone translation unit. */
#if defined(REBREW_SERVERDE)
extern int g_sequence_counter;
#define cm_LastCrimeId g_sequence_counter
#endif

/* ADDRESS: GOLD 0x004c4e40 */
/* ADDRESS: GOLDTL 0x004c5820 */
/* ADDRESS: GOLDDE 0x004b31c0 */
int cm_SendAddStraftat(void* crimeRecord)
{
	char buf[0x9c];

	buf[0] = cmdt_ADD_STRAFTAT;
	memcpy(buf + 0x10, crimeRecord, 0x2d);
	*(int*) (buf + 0x10) = cm_LastCrimeId;
	*(int*) (buf + 0x35) = 1;
	*(int*) (buf + 0x39) = rand();
	return cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}

#if defined(REBREW_SERVERDE)
#undef cm_LastCrimeId
#endif
