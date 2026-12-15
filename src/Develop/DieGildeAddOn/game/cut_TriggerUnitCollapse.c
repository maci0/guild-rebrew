#include "Develop/Units/d3/d3_object_view_tl.h"

typedef struct {
	char c[0x19];
} blk19;
/* SIZE 0x19 */

blk19 str_bewegung_zu_boden_sinken = {"bewegung/zu_boden_sinken"};
#include "Develop/DieGildeAddOn/game/game_data.h"

void d3_SpawnBlutEffect(char*, int, float, float, float, float);
#include "Develop/DieGildeAddOn/game/ch_queue.h"
#include "Develop/Units/d3/client_scene_loader.h"
char* ch_CreateQueuedAction(char*, void*, int, int, int);

int cut_TriggerUnitCollapse(char* e)
{
	char* o;

	if (gm_GetEntityHealthRatio(e) < 0.1) {
		d3_SpawnBlutEffect(*(char**) (*(char**) (e + 0x184) + 0x34), 0x40, 0.25f, 0.1f, 0.14f, 55.0f);
		ch_CancelActionQueue(*(char**) (e + 0x184));
		o = ch_CreateQueuedAction(*(char**) (e + 0x184), d3_SpawnBlutlacheEffect, 0x12, 0x36, 1);
		*(blk19*) (o + 0xf0) = str_bewegung_zu_boden_sinken;
		(*(D3_OBJECT_VIEW_TL**) (*(char**) (e + 0x184) + 0x34))->scene_kind = 0;
		cut_DuelFinishedFlag = 1;
		return 1;
	}
	return 0;
}
