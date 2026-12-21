#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
int gm_QueryEntities(int container_id, int arg_count, int filter_kind, int filter_word_2, int filter_word_3);
int he_StartHandlungSearch(int a, int b, int c, int d, int e);
unsigned short gm_RandomMod(int n);

/* ADDRESS: GOLD 0x00490560 */
/* ADDRESS: GOLDTL 0x0048fb10 */
/* ADDRESS: GOLDDETL 0x0047e9e0 */
/* ADDRESS: GOLDDE 0x00490570 */
int ai_PlanDeathPact(int unused, char* actor, char* req, char* out)
{
	char* worker;

	*(int*) (req + 0x10) = 3;
	*(int*) (req + 0xc) = ((BUILDING_RECORD*) actor)->entity_id.s32;
	if (!gm_QueryEntities(((BUILDING_RECORD*) actor)->object_list_head.s32, 2, 0, 0x1fb, 6)) {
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
