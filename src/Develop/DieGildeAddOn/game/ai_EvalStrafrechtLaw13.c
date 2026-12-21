/* clang-format off */
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/game_law.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"
/* clang-format on */

/* ADDRESS: GOLDDETL 0x00480640 */
/* ADDRESS: GOLDDE 0x004921d0 */
int ai_EvalStrafrechtLaw13(char* actor, int unused, int* out)
{
	GM_LAW_ENTRY info;
	float skill_val;
	float weight;
	float axis_good;
	float axis_evil;
	int job;

	job = gm_MapEntityStatRange(*(unsigned char*) (actor + 0x164));
	skill_val = gm_GetEntitySkill(actor, 4);
	skill_val = (skill_val - (gm_GetCitySkillAverage(4) + 1.0f) * 0.003968254f) * 0.023809524f;
	axis_good = ((*(float*) (actor + 0xf4) - 2.0) * *(float*) (actor + 0xfc));
	axis_evil = ((*(float*) (actor + 0x10c) - 2.0) * *(float*) (actor + 0x114));
	weight = skill_val * 0.8f;
	gm_GetLawEntry(0x13, &info);
	if (weight < 1.0f && info.value == 0) {
		if (!(axis_good > axis_evil)) {
			return 0;
		}
		*out = 1;
		return 1;
	}
	if (!(weight > 1.0) || info.value != 1 || !(axis_evil > axis_good)) {
		return 0;
	}
	*out = 0;
	return info.value;
}
