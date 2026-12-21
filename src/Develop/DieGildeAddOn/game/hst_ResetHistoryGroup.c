typedef struct {
	int entity_id;
	int context_index;
} HST_GROUP_PAIR;

typedef struct {
	int enabled;
	HST_GROUP_PAIR e[8];
} HST_GROUP_SLOT;
/* SIZE 0x44 */

#include "Develop/DieGildeAddOn/game/game_data.h"

/* ADDRESS: GOLDTL 0x004b2020 */
/* ADDRESS: GOLDDETL 0x004a0340 */
/* ADDRESS: GOLDDE 0x004b1ee0 */
int hst_ResetHistoryGroup(unsigned short g)
{
	int i;

	if (g >= 4) {
		return 0;
	}
	((HST_GROUP_SLOT*) hst_HistoryGroups)[g].enabled = 1;
	for (i = 0; i < 4; i++) {
		((HST_GROUP_SLOT*) hst_HistoryGroups)[g].e[i].entity_id = -1;
		((HST_GROUP_SLOT*) hst_HistoryGroups)[g].e[i].context_index = 0xffff;
	}
	return 1;
}
