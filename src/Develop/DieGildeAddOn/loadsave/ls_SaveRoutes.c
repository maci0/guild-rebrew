#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/route_point.h"
OBJECT_INSTANCE* gm_QueryEntities(int, int, int, int, int);
OBJECT_INSTANCE* gm_NextEntityQueryMatch(void);
unsigned int vfs_fwrite(void*, int, int, void*);

/* ADDRESS: GOLD 0x004bff40 */
/* ADDRESS: GOLDTL 0x004c0740 */
/* ADDRESS: GOLDDETL 0x004ae2c0 */
/* ADDRESS: GOLDDE 0x004bff40 */
int ls_SaveRoutes(void* stream)
{
	int count;
	OBJECT_INSTANCE* owner;
	ROUTING_NODE* point;

	count = 0;
	for (owner = gm_QueryEntities(0, 2, 7, 4, 0x1d); owner != 0; owner = gm_NextEntityQueryMatch()) {
		if (owner->route_points.p != 0) {
			count += rt_CountRoutePoints(owner->route_points.p);
		}
	}
	if (!(vfs_fwrite(&count, 4, 1, stream) > 0)) {
		return 0;
	}
	for (owner = gm_QueryEntities(0, 2, 7, 4, 0x1d); owner != 0; owner = gm_NextEntityQueryMatch()) {
		if (owner->route_points.p != 0) {
			for (point = (ROUTING_NODE*) owner->route_points.p; point != 0; point = point->next) {
				if (!(vfs_fwrite(&point->owner_entity_id, 4, 1, stream) > 0)) {
					return 0;
				}
				if (!(vfs_fwrite(&point->target_table_id, 4, 1, stream) > 0)) {
					return 0;
				}
				if (!(vfs_fwrite(&point->upper_ware_slots, sizeof(point->upper_ware_slots), 1, stream) > 0)) {
					return 0;
				}
				if (!(vfs_fwrite(&point->lower_ware_slots, sizeof(point->lower_ware_slots), 1, stream) > 0)) {
					return 0;
				}
			}
		}
	}
	return 1;
}
