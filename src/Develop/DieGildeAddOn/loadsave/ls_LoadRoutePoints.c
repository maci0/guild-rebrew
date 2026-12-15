#include "Develop/DieGildeAddOn/game/object_instance.h"

#include <string.h>
extern char str_rt_load[8];
typedef struct Rec24 {
	int v[6];
} Rec24;
/* SIZE 0x18 */

typedef struct Rec64 {
	int owner_entity_id;
	int target_table_id;
	Rec24 a;
	Rec24 b;
	int pad[2];
} Rec64;
/* SIZE 0x40 */

int ls_ReadVfsDataChecked(void* dst, int size, int count, int fileHandle);
void* m_alloc(int size, char* file);
void m_FreeTracked(void* p);
OBJECT_INSTANCE* gm_FindRecordById(int id);
char* rt_AllocRoutePoint(int head);

#if defined(REBREW_GOLDDE)
#define LS_ROUTE_ALLOC_TAG str_rt_load
#elif defined(REBREW_GOLD)
#define LS_ROUTE_ALLOC_TAG ((char*) 0x602ae0)
#else
#define LS_ROUTE_ALLOC_TAG ((char*) 0x681748)
#endif

/* Reads a table of 0x40-byte records and appends each record to its owner list. */
/* ADDRESS: GOLD 0x004c0040 */
/* ADDRESS: GOLDTL 0x004c0840 */
/* ADDRESS: GOLDDE 0x004ae3c0 */
int ls_LoadRoutePoints(int streamHandle)
{
	Rec64* routeRecord;
	Rec64* savedRouteRecords;
	OBJECT_INSTANCE* ownerEntity;
	char* routePointNode;
	int fileHandle;
	int recordIndex;
	int recordCount;

	fileHandle = streamHandle;
	if (ls_ReadVfsDataChecked(&recordCount, 4, 1, fileHandle) == 0) {
		return 0;
	}
	savedRouteRecords = m_alloc(recordCount * sizeof(Rec64), LS_ROUTE_ALLOC_TAG);
	for (recordIndex = 0; recordIndex < recordCount; recordIndex++) {
		if (ls_ReadVfsDataChecked(&savedRouteRecords[recordIndex].owner_entity_id, 4, 1, fileHandle) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(&savedRouteRecords[recordIndex].target_table_id, 4, 1, fileHandle) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(&savedRouteRecords[recordIndex].a, 0x18, 1, fileHandle) == 0) {
			return 0;
		}
		if (ls_ReadVfsDataChecked(&savedRouteRecords[recordIndex].b, 0x18, 1, fileHandle) == 0) {
			return 0;
		}
	}
	recordIndex = 0;
	while (recordIndex < recordCount) {
		routeRecord = &savedRouteRecords[recordIndex];
		ownerEntity = gm_FindRecordById(routeRecord->owner_entity_id);
		ownerEntity->route_points.s32 = 0;
		do {
			routePointNode = rt_AllocRoutePoint(ownerEntity->route_points.s32);
			if (ownerEntity->route_points.s32 == 0) {
				ownerEntity->route_points.s32 = (int) routePointNode;
			}
			*(int*) (routePointNode + 4) = routeRecord->target_table_id;
			*(int*) routePointNode = routeRecord->owner_entity_id;
			*(Rec24*) (routePointNode + 8) = routeRecord->a;
			*(Rec24*) (routePointNode + 0x20) = routeRecord->b;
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
