/* SIZE 0x21c */
/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_record.h"
/* clang-format on */

/* SIZE 0x8 */
/* clang-format off */
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
/* clang-format on */
typedef struct F8 {
	int mask;
	int b;
} F8;

/* clang-format off */
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern pos14_7f4c00 gm_GameTime;

char* gm_LookupEntityRecordById(int);
BUILDING_RECORD* gm_StartFilteredEntitySearch(int, int, int);
int cm_SendAllocCharacter(int, int, int, int, int, int, char*);
int ai_FindEntityInFavorRange(
	unsigned short* entity,
	int kind,
	int filterLo,
	int filterHi,
	float minimum,
	float maximum,
	int* resultId
);

/* ADDRESS: GOLDDETL 0x00548c30 */
/* ADDRESS: GOLDDE 0x0055a5f0 */
void he_AllocPruegelAction(char* action)
{
	ENTITY_SLOT* actor;
	BUILDING_RECORD* target;
	int found;

	gm_LookupEntityRecordById(*(int*) (action + 0xb4));
	*(pos14_7f4c00*) (action + 0x52) = gm_GameTime;
	if (*(int*) (action + 0x10) == -1) {
		target = gm_StartFilteredEntitySearch(1, 5, 0x16);
		if (target != 0 || (target = gm_StartFilteredEntitySearch(1, 5, 0xf)) != 0) {
			*(int*) (action + 0x10) = target->entity_id.s32;
		}
	}
	*(int*) (action + 0xc8) = -1;
	*(int*) (action + 0xcc) = cm_SendAllocCharacter(0x11, *(int*) (action + 0x10), -1, 0, 2, 0x154, "PRUEGEL");
	actor = (ENTITY_SLOT*) gm_LookupEntityRecordById(*(int*) (action + 0xb4));
	if (actor->current_building.p != 0) {
		target = (BUILDING_RECORD*) actor->current_building.p;
	}
	else {
		target = gm_StartFilteredEntitySearch(1, 4, actor->entity_index.u16);
	}
	if (target == 0) {
		if (((int (*)(ENTITY_RECORD* p, int kind, F8 f, int c, float r, int* out)) ai_FindEntityInFavorRange)(
				((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[*(unsigned short*) (action + 8)]),
				6,
				(*(F8*) &gm_TargetPersonTypeMask),
				0,
				100.0f,
				&found
			) != 0) {
			target = gm_StartFilteredEntitySearch(1, 1, found);
		}
	}
	*(int*) (action + 0xd0) = target->entity_id.s32;
}
