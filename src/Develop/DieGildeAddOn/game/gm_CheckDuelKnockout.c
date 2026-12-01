

typedef struct {
	char c[0x19];
} blk19;
// SIZE 0x19

extern blk19 str_bewegung_zu_boden_sinken;
#include "Develop/DieGildeAddOn/game/game_data.h"

float __cdecl gm_GetEntityHealthRatio(char*);
void __cdecl d3_SpawnBlutEffect(char*, int, float, float, float, float);
#include "Develop/DieGildeAddOn/game/ch_queue.h"
#include "Develop/Units/d3/client_scene_loader.h"
char* __cdecl ch_CreateQueuedAction(char*, void*, int, int, int);

/* ADDRESS: GOLDDE 0x004cc860 */
int __cdecl gm_CheckDuelKnockout(char* e)
{
	char* o;

	if (gm_GetEntityHealthRatio(e) < 0.2) {
		d3_SpawnBlutEffect(*(char**) (*(char**) (e + 0x184) + 0x34), 0x40, 0.25f, 0.1f, 0.14f, 55.0f);
		ch_CancelActionQueue(*(char**) (e + 0x184));
		o = ch_CreateQueuedAction(*(char**) (e + 0x184), d3_SpawnBlutlacheEffect, 0x12, 0x36, 1);
		*(blk19*) (o + 0xf0) = str_bewegung_zu_boden_sinken;
		*(int*) (*(char**) (*(char**) (e + 0x184) + 0x34) + 0x220) = 0;
		g_772f44 = 1;
		return 1;
	}
	return 0;
}
