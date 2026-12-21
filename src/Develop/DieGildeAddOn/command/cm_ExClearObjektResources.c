#include "Develop/DieGildeAddOn/command/command_internal.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/spiel.h"

/* ADDRESS: GOLD 0x004cd2f0 */
/* ADDRESS: GOLDTL 0x004cde70 */
/* ADDRESS: GOLDDETL 0x004bb650 */
/* ADDRESS: GOLDDE 0x004cd2f0 */
int cm_ExClearObjektResources(char* packet, char* reply)
{
	OBJECT_INSTANCE* node;
	void* record;

	if (reply != 0) {
		reply[0] = 2;
		reply[1] = 0;
		*(int*) (reply + 6) = 0;
	}
	record = gm_FindRecordById(*(int*) (packet + 0x10));
	node = (OBJECT_INSTANCE*) record;
	if (node == 0) {
		return -1;
	}
	if (node->route_points.s32 != 0) {
		rt_FreeRoutePoints(node->route_points.p);
		node->route_points.s32 = 0;
	}
	if (reply != 0) {
		*reply = 1;
	}
	return 0;
}
