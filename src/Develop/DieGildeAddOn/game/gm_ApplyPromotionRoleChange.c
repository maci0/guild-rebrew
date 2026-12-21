#include "Develop/DieGildeAddOn/command/client_packet_builder.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
void cm_AppendCommandSyncField(int a, int b, int c, int* d);

/* ADDRESS: GOLD 0x00504840 */
/* ADDRESS: GOLDTL 0x00507870 */
/* ADDRESS: GOLDDETL 0x004f2a10 */
/* ADDRESS: GOLDDE 0x00504840 */
int gm_ApplyPromotionRoleChange(ENTITY_SLOT* e)
{
	int v;

	v = 0;
	if (e->home_building.p != 0 && *e->home_building.p == 0x20) {
		v = 0xc;
	}
	else if (e->home_building.p != 0 && *e->home_building.p == 0x1f) {
		v = 0xb;
	}
	else {
		v = e->role_id.u8 - 1;
	}
	cm_BeginPacketFieldDelta((char*) e, e->entity_id.s32);
	cm_AppendCommandSyncField(1, 1, 0x165, &v);
	cm_SendSetAttribute();
	v = 0;
	cm_BeginPacketFieldDelta((char*) e, e->entity_id.s32);
	cm_AppendCommandSyncField(4, 1, 0x174, &v);
	cm_SendSetAttribute();
	return -1;
}
