#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/command_ids.h"
typedef struct {
	short s;
	char c;
} THEMA_PREDIGT_EXTRA;
/* SIZE 0x4 */

/* ADDRESS: GOLD 0x004c50b0 */
/* ADDRESS: GOLDTL 0x004c5b00 */
/* ADDRESS: GOLDDETL 0x004b3430 */
/* ADDRESS: GOLDDE 0x004c50b0 */
int cm_RequestAllocThemaPredigt(int ownerId, int topic, THEMA_PREDIGT_EXTRA extra)
{
	char buf[0x9c];

	*(int*) (buf + 0x18) = topic;
	*(short*) (buf + 0x1c) = extra.s;
	buf[0] = cmdt_ALLOC_THEMA_PREDIGT;
	buf[0x1e] = extra.c;
	*(int*) (buf + 0x14) = ownerId;
	return cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}
