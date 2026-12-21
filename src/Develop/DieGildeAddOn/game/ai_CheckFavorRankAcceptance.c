#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
float gm_CalcEntityFavor(unsigned int entityId, unsigned int targetId, unsigned int flags);
float gm_RandomFloat01(void);

/* ADDRESS: GOLDTL 0x004943e0 */
/* ADDRESS: GOLDDETL 0x00482ea0 */
/* ADDRESS: GOLDDE 0x00494a30 */
int ai_CheckFavorRankAcceptance(ENTITY_SLOT* host, ENTITY_SLOT* guest)
{
	int hostRank;
	float score;

	if (host->entity_id.s32 == guest->patrol_target) {
		return 0;
	}
	hostRank = amt_GetEffectiveRoleLevel(host->entity_index.u16, 0);
	score = (amt_GetEffectiveRoleLevel(guest->entity_index.u16, 0) - hostRank) * 2.5f;
	score = gm_CalcEntityFavor(host->entity_index.u16, guest->entity_index.u16, 1) + score;
	if (gm_RandomFloat01() * 75.0f > score) {
		return 0;
	}
	return 1;
}
