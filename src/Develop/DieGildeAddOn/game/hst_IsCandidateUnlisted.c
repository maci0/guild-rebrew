typedef struct {
	int entity_id;
	int context_index;
} HST_GROUP_SLOT_PAIR;

typedef struct {
	int enabled;
	HST_GROUP_SLOT_PAIR e[8];
} HST_GROUP_SLOT_DESC;
/* SIZE 0x44 */

#include "Develop/DieGildeAddOn/game/game_data.h"

/* ADDRESS: GOLDTL 0x004ae0f0 */
/* ADDRESS: GOLDDETL 0x0049c410 */
/* ADDRESS: GOLDDE 0x004adfb0 */
int hst_IsCandidateUnlisted(int id)
{
	int j;
	int i;

	for (j = 0; j < 4; j++) {
		for (i = 0; i < 8; i++) {
			if (((HST_GROUP_SLOT_DESC*) hst_HistoryGroups)[j].e[i].entity_id == id) {
				return 0;
			}
		}
	}
	return 1;
}
