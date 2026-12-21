#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/command_ids.h"

typedef struct {
	int v[0x12];
} CUTSCENE_READY_BODY;
/* SIZE 0x48 */

/* ADDRESS: GOLD 0x004c5f20 */
/* ADDRESS: GOLDTL 0x004c6aa0 */
/* ADDRESS: GOLDDETL 0x004b42a0 */
/* ADDRESS: GOLDDE 0x004c5f20 */
void cm_RequestCutsceneReady(CUTSCENE_READY_BODY* body)
{
	char buf[0x9c];

	buf[0] = cmdt_CUTSCENE_READY;
	*(CUTSCENE_READY_BODY*) (buf + 0x10) = *body;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}
