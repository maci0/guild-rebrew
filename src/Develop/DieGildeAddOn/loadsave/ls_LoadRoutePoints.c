#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/route_point.h"

#include <string.h>
extern char str_rt_load[8];
typedef struct LS_SAVED_ROUTE_POINT {
	int owner_entity_id;
	int target_table_id;
	ROUTE_POINT_WARE_LIST upper_ware_slots;
	ROUTE_POINT_WARE_LIST lower_ware_slots;
	int reserved_tail[2];
} LS_SAVED_ROUTE_POINT;
/* SIZE 0x40 */

int ls_ReadVfsDataChecked(void* dst, int size, int count, int fileHandle);
void* m_alloc(int size, char* file);
void m_FreeTracked(void* p);
OBJECT_INSTANCE* gm_FindRecordById(int id);

#if defined(REBREW_GOLDDETL)
#define LS_ROUTE_ALLOC_TAG str_rt_load
#elif defined(REBREW_GOLD)
#define LS_ROUTE_ALLOC_TAG "rt_load"
#else
#define LS_ROUTE_ALLOC_TAG "rt_load"
#endif

/* Reads a table of 0x40-byte records and appends each record to its owner list. */
/* ADDRESS: GOLD 0x004c0040 */
/* ADDRESS: GOLDTL 0x004c0840 */
/* ADDRESS: GOLDDETL 0x004ae3c0 */
/* ADDRESS: GOLDDE 0x004c0040 */
int ls_LoadRoutePoints(int streamHandle)
{
	LS_SAVED_ROUTE_POINT* routeRecord;
	LS_SAVED_ROUTE_POINT* savedRouteRecords;
	OBJECT_INSTANCE* ownerEntity;
	ROUTING_NODE* routePointNode;
	int fileHandle;
	int recordIndex;
	int recordCount;

	fileHandle = streamHandle;
	if (ls_ReadVfsDataChecked(&recordCount, 4, 1, fileHandle) == 0) {
		return 0;
	}
	savedRouteRecords = m_alloc(recordCount * sizeof(LS_SAVED_ROUTE_POINT), LS_ROUTE_ALLOC_TAG);
	for (recordIndex = 0; recordIndex < recordCount; recordIndex++) {
		if (ls_ReadVfsDataChecked(&savedRouteRecords[recordIndex].owner_entity_id, 4, 1, fileHandle) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(&savedRouteRecords[recordIndex].target_table_id, 4, 1, fileHandle) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(&savedRouteRecords[recordIndex].upper_ware_slots, 0x18, 1, fileHandle) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(&savedRouteRecords[recordIndex].lower_ware_slots, 0x18, 1, fileHandle) == 0) {
			return 0;
		}
	}
	recordIndex = 0;
	while (recordIndex < recordCount) {
		routeRecord = &savedRouteRecords[recordIndex];
		ownerEntity = gm_FindRecordById(routeRecord->owner_entity_id);
		ownerEntity->route_points.s32 = 0;
		do {
			routePointNode = rt_AllocRoutePoint((ROUTING_NODE*) ownerEntity->route_points.s32);
			if (ownerEntity->route_points.s32 == 0) {
				ownerEntity->route_points.s32 = (int) routePointNode;
			}
			routePointNode->target_table_id = routeRecord->target_table_id;
			routePointNode->owner_entity_id = routeRecord->owner_entity_id;
			routePointNode->upper_ware_slots = routeRecord->upper_ware_slots;
			routePointNode->lower_ware_slots = routeRecord->lower_ware_slots;
			recordIndex++;
			if (recordIndex < recordCount) {
				routeRecord = &savedRouteRecords[recordIndex];
			}
			else {
				routeRecord = 0;
			}
		} while (routeRecord != 0 && ownerEntity->entity_id.s32 == routeRecord->owner_entity_id);
	}
	m_FreeTracked(savedRouteRecords);
	return 1;
}
