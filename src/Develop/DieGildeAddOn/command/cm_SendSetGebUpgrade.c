


#include "Develop/DieGildeAddOn/command/command_ids.h"
void cm_EnqueueClientPacket(void*);

/* ADDRESS: GOLDDE 0x004b3860 */
void cm_SendSetGebUpgrade(int building_id)
{
	char buf[0x9c];

	buf[0] = cmdt_SET_GEB_UPGRADE;
	*(int*) (buf + 0x10) = building_id;
	cm_EnqueueClientPacket(buf);
}
