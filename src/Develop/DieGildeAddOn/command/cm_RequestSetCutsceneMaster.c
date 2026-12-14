#include "Develop/DieGildeAddOn/game/entity_slot.h"
void cm_EnqueueClientPacket(void*);

/* ADDRESS: GOLD 0x004c61f0 */
/* ADDRESS: GOLDTL 0x004c6d70 */
/* ADDRESS: GOLDDE 0x004b4570 */
void cm_RequestSetCutsceneMaster(char* event, ENTITY_SLOT* entity)
{
	char buf[0x9c];

	buf[0] = 0x65;
	*(int*) (buf + 0x10) = *(int*) event;
	*(int*) (buf + 0x14) = entity->entity_id.s32;
	cm_EnqueueClientPacket(buf);
}
