/* clang-format off */
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/game_law.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"
/* clang-format on */

/* ADDRESS: GOLDDETL 0x00480c30 */
/* ADDRESS: GOLDDE 0x004927c0 */
int ai_EvaluateLaw0x18(char* e, int unused, int* out)
{
	GM_LAW_ENTRY info;
	float m;
	float x;
	float y;
	float z;
	float w;
	int job;

	job = gm_MapEntityStatRange(*(unsigned char*) (e + 0x164));
	m = gm_GetEntitySkill(e, 2);
	x = (m - (gm_GetCitySkillAverage(2) + 1.0f) * 0.003968254f) * 0.023809524f;
	y = ((*(float*) (e + 0xf4) - 2.0) * *(float*) (e + 0xfc));
	w = ((*(float*) (e + 0x100) - 2.0) * *(float*) (e + 0x108));
	z = ((*(float*) (e + 0x10c) - 2.0) * *(float*) (e + 0x114));
	if (job == 11 || job == 12) {
		x *= 1.1f;
	}
	gm_GetLawEntry(0x18, &info);
	if (x < 1.0f && info.value == 0) {
		if (!(z > y)) {
			return 0;
		}
		*out = 1;
		return 1;
	}
	if (!(x > 1.0) || info.value != 1 || !(w > y)) {
		return 0;
	}
	*out = 0;
	return info.value;
}
