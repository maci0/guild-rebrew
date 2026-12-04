#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
OBJECT_INSTANCE* __cdecl gm_QueryEntities(int a, int b, int c, int d, int e);
HE_ACTION_RECORD* __cdecl he_StartHandlungSearch(int a, int b, int c, int d, int e);
unsigned short __cdecl gm_RandomMod(int n);

/* ADDRESS: GOLD 0x00490560 */
/* ADDRESS: GOLDTL 0x0048fb10 */
/* ADDRESS: GOLDDE 0x0047e9e0 */
int __cdecl ai_PlanDeathPact(int unused, char* actor, char* req, char* out)
{
	char* worker;

	*(int*) (req + 0x10) = 3;
	*(int*) (req + 0xc) = ((BUILDING_RECORD*) actor)->entity_id.s32;
	if (!gm_QueryEntities(((BUILDING_RECORD*) actor)->f_5d.s32, 2, 0, 0x1fb, 6)) {
		return 0;
	}
	worker = ai_PickIdleGraveyardWorker(actor);
	if (!worker) {
		return 0;
	}
	if (he_StartHandlungSearch(2, 0, 0x8a, 3, ((BUILDING_RECORD*) actor)->entity_id.s32)) {
		return 0;
	}
	*(int*) (out + 4) = *(int*) (worker + 4);
	return !gm_RandomMod(3);
}
