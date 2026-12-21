#include "Develop/DieGildeAddOn/command/cm_assign_residence_cmd.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#define BUILDING_PROTOTYPE_ENTITY_CHAR
#define BUILDING_PROTOTYPE_LP_UNSIGNED_CHAR
#include "Develop/DieGildeAddOn/game/building_prototype.h"
struct BUILDING_SLOT_LIMITS {
	unsigned short capacity;
	short pad2;
	int pad4;
};
/* SIZE 0x8 */
unsigned char* gm_StartFilteredEntitySearch(int, int, int);
char* gm_LookupEntityRecordById(int);
int gm_GetBuildingSlotLimits(int, struct BUILDING_SLOT_LIMITS*);

#if defined(REBREW_GOLD)
#define lpGebaeudePROT ((unsigned char*) g_entity_type_table)
#endif

/* ADDRESS: GOLD 0x004cab40 */
/* ADDRESS: GOLDTL 0x004cb6f0 */
/* ADDRESS: GOLDDETL 0x004b8ed0 */
/* ADDRESS: GOLDDE 0x004cab40 */
int cm_ExAssignResidence(CM_ASSIGN_RESIDENCE_CMD* request, char* result)
{
	struct BUILDING_SLOT_LIMITS slot_limits;
	unsigned char* new_building;
	unsigned char* previous_building;
	ENTITY_SLOT* resident_slot;

	new_building = gm_StartFilteredEntitySearch(1, 1, request->building_id);
	if (new_building == 0) {
		return 1;
	}
	resident_slot = (ENTITY_SLOT*) gm_LookupEntityRecordById(request->entity_id);
	if (resident_slot == 0 && request->entity_id != -1) {
		return 1;
	}
	if (((BUILDING_PROTOTYPE*) lpGebaeudePROT)[new_building[0]].category == 1) {
		gm_GetBuildingSlotLimits(new_building[0], &slot_limits);
		if (new_building[0x65] >= slot_limits.capacity) {
			return 1;
		}
		new_building[0x65]++;
	}
	previous_building = resident_slot->current_building.up;
	if (previous_building != 0 && ((BUILDING_PROTOTYPE*) lpGebaeudePROT)[previous_building[0]].category == 1 &&
		previous_building[0x65] > 0) {
		previous_building[0x65]--;
	}
	resident_slot->current_building.up = new_building;
	if (result != 0) {
		result[0] = 1;
		result[1] = 0;
		*(int*) (result + 6) = 0;
	}
	return 0;
}
