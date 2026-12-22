/* clang-format off */
#include <string.h>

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

int ahm_FindRecipeSlot(void* p, int id);
int cm_RequestAhmCommand(void* m);

/* Inferred name; native Gold recipe-slot fraction request. */
/* ADDRESS: GOLD 0x004ecc30 */
/* ADDRESS: GOLDDE 0x004ecc30 */
int ahm_RequestSetMatchingSlotValue(void* obj, int id, float fraction)
{
	Msg18F m;

	if (ahm_CheckFlag(obj) == 0) {
		return -1;
	}
	if (ahm_FindRecipeSlot(obj, id) == 0) {
		return -1;
	}
	memset(&m, 0, sizeof(m));
	m.tag = ahm_SET_MATCHING_SLOT_VALUE;
	m.obj = *(int*) ((char*) obj + 4);
	m.id = id;
	{
		int positive;
		float clamped;
		positive = fraction > 0.0f;
		clamped = positive ? fraction : 0.0f;
		if (clamped < 1.0f) {
			m.f = positive ? fraction : 0.0f;
		}
		else {
			m.f = 1.0f;
		}
	}
	return cm_RequestAhmCommand(&m);
}
