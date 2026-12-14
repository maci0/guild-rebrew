#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

#include <stdio.h>

extern char str_cm_RequestSendCutInfo_PlayerId_Time[];

/* ADDRESS: GOLD 0x004c4f50 */
/* ADDRESS: GOLDTL 0x004c5930 */
/* ADDRESS: GOLDDE 0x004b32d0 */
int cm_RequestSendCutInfo(int a1, int a2)
{
	char buf[0x19c];

	buf[0] = 0x26;
	*(int*) (buf + 0x10) = a1;
	*(int*) (buf + 0x14) = a2;
	sprintf(buf + 0x9c, str_cm_RequestSendCutInfo_PlayerId_Time, a1, gm_GameTicks);
	return cm_EnqueueClientPacket((struct pkt99*) buf);
}
