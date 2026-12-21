#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"

/* ADDRESS: GOLD 0x004c61f0 */
/* ADDRESS: GOLDTL 0x004c6d70 */
/* ADDRESS: GOLDDETL 0x004b4570 */
/* ADDRESS: GOLDDE 0x004c61f0 */
void cm_RequestSetCutsceneMaster(char* event, ENTITY_SLOT* entity)
{
	char buf[0x9c];

	buf[0] = 0x65;
	*(int*) (buf + 0x10) = *(int*) event;
	*(int*) (buf + 0x14) = entity->entity_id.s32;
	cm_EnqueueClientPacket((struct pkt99*) buf);
}
