#include "Develop/DieGildeAddOn/game/route_point.h"

/* ADDRESS: GOLD 0x004bda00 */
/* ADDRESS: GOLDTL 0x004be2a0 */
/* ADDRESS: GOLDDETL 0x004abe20 */
/* ADDRESS: GOLDDE 0x004bda00 */
ROUTING_NODE* rt_CloneRoutePoints(ROUTING_NODE* source)
{
	ROUTING_NODE* cloned_point;
	ROUTING_NODE* head;

	cloned_point = 0;
	head = 0;
	for (; source != 0; source = source->next) {
		cloned_point = rt_AllocRoutePoint(cloned_point);
		if (head == 0) {
			head = cloned_point;
		}
		cloned_point->upper_ware_slots = source->upper_ware_slots;
		cloned_point->target_table_id = source->target_table_id;
		cloned_point->lower_ware_slots = source->lower_ware_slots;
		cloned_point->owner_entity_id = source->owner_entity_id;
	}
	return head;
}
