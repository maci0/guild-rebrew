/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/client_types.h"
/* clang-format on */

int amt_GetRoleTemplate(int idx, Rec18_68da68* out);
ENTITY_SLOT* gm_LookupEntityRecordById(int a1);

/* ADDRESS: GOLDTL 0x00508eb0 */
/* ADDRESS: GOLDDETL 0x004f4030 */
int amt_GetEffectiveRoleLevel(unsigned short id, int a1)
{
	Rec18_68da68 rec;
	int level;
	ENTITY_SLOT* entity;
	int idx;

	idx = id * 0x21c;
	if (*(int*) ((int) &gm_EntityIdField + idx) == -1 ||
		*(unsigned char*) (((int) &gm_EntityIdField + 0x4) + idx) <= 0) {
		return 0;
	}
	if (!amt_GetRoleTemplate(*(unsigned char*) (((int) &gm_EntityIdField + 0x162) + idx), &rec)) {
		return 1;
	}
	level = (*(unsigned int*) ((char*) &rec + 8) & 0xff) + 1;
	if ((char) *(unsigned int*) ((char*) &rec + 8) == '\n') {
		return level;
	}
	if (a1 != 0) {
		return level;
	}
	entity = gm_LookupEntityRecordById(*(int*) (((int) &gm_EntityIdField + 0x5c) + idx));
	if (entity != 0) {
		if (level > amt_GetEffectiveRoleLevel(entity->entity_index.u16, 1)) {
			return level;
		}
		return amt_GetEffectiveRoleLevel(entity->entity_index.u16, 1);
	}
	return level;
}
