#if defined(REBREW_GOLD)
#include "Develop/Units/d3/d3_object_view_gold.h"
typedef D3_OBJECT_VIEW_GOLD COMBAT_OBJECT_VIEW;
#else
#include "Develop/Units/d3/d3_object_view_tl.h"
typedef D3_OBJECT_VIEW_TL COMBAT_OBJECT_VIEW;
#endif

typedef struct {
	char c[0x19];
} blk19;
/* SIZE 0x19 */

#if defined(REBREW_GOLD) || defined(REBREW_GOLDDETL)
/* Only GOLDTL has cut_TriggerUnitCollapse.c, which defines the name there. */
blk19 str_bewegung_zu_boden_sinken = {"bewegung/zu_boden_sinken"};
#else
extern blk19 str_bewegung_zu_boden_sinken;
#endif
#include "Develop/DieGildeAddOn/game/game_data.h"

void d3_SpawnBlutEffect(char*, int, float, float, float, float);
#include "Develop/DieGildeAddOn/game/ch_queue.h"
#include "Develop/Units/d3/client_scene_loader.h"
char* ch_CreateQueuedAction(char*, void*, int, int, int);

/* ADDRESS: GOLDDETL 0x004cc860 */
/* ADDRESS: GOLDDE 0x004de530 */
int gm_CheckDuelKnockout(char* e)
{
	char* o;

	if (gm_GetEntityHealthRatio(e) < 0.2) {
		d3_SpawnBlutEffect(*(char**) (*(char**) (e + 0x184) + 0x34), 0x40, 0.25f, 0.1f, 0.14f, 55.0f);
		ch_CancelActionQueue(*(char**) (e + 0x184));
		o = ch_CreateQueuedAction(*(char**) (e + 0x184), d3_SpawnBlutlacheEffect, 0x12, 0x36, 1);
		*(blk19*) (o + 0xf0) = str_bewegung_zu_boden_sinken;
		(*(COMBAT_OBJECT_VIEW**) (*(char**) (e + 0x184) + 0x34))->scene_kind = 0;
		cut_DuelFinishedFlag = 1;
		return 1;
	}
	return 0;
}
