/* clang-format off */
#include <string.h>

#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/alchemy_command_tags.h"
/* clang-format on */
typedef struct {

	int tag;
	int obj;
	int id;
	int xc;
	float f;
	int x14;
} Msg18F;

/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

int ahm_CheckFlag(void* p);
int ahm_FindRecipeSlot(void* p, int id);
int cm_RequestAhmCommand(void* m);
/* ADDRESS: GOLDDETL 0x004dae00 */
/* ADDRESS: GOLDTL 0x004eea30 */
int ahm_RequestSetMatchingSlotValue(ENTITY_SLOT* obj, int id, float fraction)
{
	Msg18F m;
	int positive;

	if (ahm_CheckFlag(obj) == 0) {
		return -1;
	}
	if (ahm_FindRecipeSlot(obj, id) == 0) {
		return -1;
	}
	memset(&m, 0, sizeof(m));
	m.tag = ahm_SET_MATCHING_SLOT_VALUE;
	m.obj = obj->entity_id.s32;
	m.id = id;
	if ((positive = fraction > 0.0f) && fraction < 1.0f) {
		m.f = fraction;
	}
	else if (!positive) {
		m.f = 0.0f;
	}
	else {
		m.f = 1.0f;
	}
	return cm_RequestAhmCommand(&m);
}
