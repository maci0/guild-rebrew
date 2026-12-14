#include "Develop/DieGildeAddOn/game/game_timestamp.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#if defined(REBREW_SERVERDE)
#define CM_GAME_CLOCK ((char*) &gm_CurrentYear)
#else
#define CM_GAME_CLOCK ((char*) &gm_GameTime)
#endif

#include "Develop/DieGildeAddOn/command/client_packet_queue.h"

int gm_CompareGameTime(pos14_7f4c00*, pos14_7f4c00*);

/* ADDRESS: GOLD 0x004c4d40 */
/* ADDRESS: GOLDTL 0x004c5700 */
/* ADDRESS: GOLDDE 0x004b30c0 */
int cm_RequestUpdateGameTime(pos14_7f4c00* stamp)
{
	char buf[0x9c];

	if (gm_CompareGameTime(stamp, (pos14_7f4c00*) CM_GAME_CLOCK) == 0) {
		return -1;
	}
	buf[0] = 0x1e;
	*(int*) (buf + 0x10) = stamp->a;
	*(int*) (buf + 0x14) = stamp->b;
	*(int*) (buf + 0x18) = stamp->c;
	*(short*) (buf + 0x1c) = stamp->d;
	return cm_EnqueueClientPacket((struct pkt99*) buf);
}
