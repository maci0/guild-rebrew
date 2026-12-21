#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/client_method_result.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
typedef struct Kind {
	char pad0[0x247];
	unsigned char cap;
	char pad248[0x24d - 0x248];
} Kind;
/* SIZE 0x24d */
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

BUILDING_RECORD* gm_StartFilteredEntitySearch(int a, int b, int id, int c, int d);
char* gm_AddObjekt(void);
BUILDING_RECORD* gm_FindNextFilteredEntity(void);
OBJECT_INSTANCE* gm_QueryEntities(int container_id, int arg_count, int filter_kind, int filter_word_2);
HE_ACTION_RECORD* he_StartHandlungSearch(int a, int b, int c, int d, int e);

/* ADDRESS: GOLDTL 0x004ab010 */
/* ADDRESS: GOLDDETL 0x00499350 */
/* ADDRESS: GOLDDE 0x004aaef0 */
int ai_FindDunkleEckeTarget(unsigned short* actor, AM_METHOD_RESULT* first_out, AM_METHOD_RESULT* second_out)
{
	BUILDING_RECORD* building;
	OBJECT_INSTANCE* room;

	for (building = gm_StartFilteredEntitySearch(2, 4, *actor, 5, 0x16); building;
		 building = gm_FindNextFilteredEntity()) {
		if (((BUILDING_PROTOTYPE*) lpGebaeudePROT)[building->type.u8].level > 1) {
			room = gm_QueryEntities(building->object_list_head.s32, 1, 0, 0x120);
			if (room && gm_QueryEntities(room->children, 1, 0, 0x12c) &&
				!he_StartHandlungSearch(2, 0, 0x74, 3, building->entity_id.s32)) {
				first_out->type = 4;
				first_out->object = building->entity_id.s32;
				second_out->type = 1;
				second_out->object = room->entity_id.s32;
				return 1;
			}
		}
	}
	return 0;
}
