#include <string.h>

#include "Develop/DieGildeAddOn/game/alchemy_command_tags.h"
typedef struct {

	int tag;
	int obj;
	int id;
	int xc;
	float f;
	int x14;
} Msg18F;

extern float flt_0_0;
#include "Develop/DieGildeAddOn/game/game_data.h"

int __cdecl ahm_CheckFlag(void* p);
int __cdecl ahm_FindRecipeSlot(void* p, int id);
int __cdecl cm_RequestAhmCommand(void* m);

/* Inferred name; native Gold recipe-slot fraction request. */
/* ADDRESS: GOLD 0x004ecc30 */
int __cdecl ahm_RequestRecipeSlotFraction(void* obj, int id, float fraction)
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
	if (fraction > 0.0f) {
		if (fraction < 1.0f) {
			m.f = fraction;
			goto send;
		}
		goto clamp_one;
	}
	m.f = 0.0f;
	goto send;
clamp_one:
	m.f = 1.0f;
send:
	return cm_RequestAhmCommand(&m);
}
