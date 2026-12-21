#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

void* gm_QueryEntities(int list, int arg_count, int filter_kind, int filter_word_2, int filter_word_3);
int gm_GetEntityMood(unsigned char* e);

/* ADDRESS: GOLDDETL 0x004f74b0 */
/* ADDRESS: GOLDDE 0x005092e0 */
int gm_GetBuildingTechEffect(unsigned char* e, int kind, int flag)
{
	BUILDING_PROTOTYPE* t;
	int sum;
	int i;
	int w;

	sum = 0;
	t = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[e[0]];
	for (i = 0; i < 0x40; i++) {
		w = t->components[i] & 0x7fff;
		if (w != 0 && t->component_kind[i] == kind && gm_QueryEntities(*(int*) (e + 0x5d), 2, 6, 0, w)) {
			sum += t->component_value[i];
		}
	}
	if (flag) {
		return (sum * (gm_GetEntityMood(e) * 0.01) + 0.5);
	}
	return sum;
}
