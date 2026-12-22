#include "Develop/DieGildeAddOn/game/aemter.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
extern unsigned char g_770b88[];
extern unsigned char g_770ce6[];
extern int g_770be0[];
extern int amt_GetRoleTemplate(int role, OFFICE_ROLE_TEMPLATE* out);
extern unsigned short* gm_LookupEntityRecordById(int id);

/* ADDRESS: GOLD 0x00505e60 */
/* ADDRESS: GOLDDE 0x00505e60 */
int amt_GetEffectiveRoleLevel(unsigned short entity, int local_only)
{
	int offset;
	int score;
	unsigned short* other;
	OFFICE_ROLE_TEMPLATE role;

	offset = (unsigned int) entity * 0x21c;
	if (*(int*) (gm_EntityIdField + offset) == -1 || g_770b88[offset] <= 0) {
		return 0;
	}

	if (!amt_GetRoleTemplate(g_770ce6[offset], &role)) {
		return 1;
	}

	score = (unsigned char) role.role_level + 1;
	if ((unsigned char) role.role_level == 10) {
		return score;
	}
	if (local_only) {
		return score;
	}

	other = gm_LookupEntityRecordById(*(int*) ((char*) g_770be0 + offset));
	if (other) {
		return score > amt_GetEffectiveRoleLevel(*other, 1) ? score : amt_GetEffectiveRoleLevel(*other, 1);
	}
	return score;
}
