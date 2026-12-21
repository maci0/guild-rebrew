/* clang-format off */
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/game_law.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"
/* clang-format on */

/* ADDRESS: GOLD 0x004912d0 */
/* ADDRESS: GOLDDETL 0x0047f750 */
/* ADDRESS: GOLDDE 0x004912e0 */
int ai_EvaluateLaw0x03(char* entity, int unused, int* out)
{
	GM_LAW_ENTRY info;
	float m;
	float t;
	float y;
	float z;
	float w;
	int job;

	job = gm_MapEntityStatRange(*(unsigned char*) (entity + 0x164));
	t = gm_GetEntitySkill(entity, 4);
	m = (t - (gm_GetCitySkillAverage(4) + 1.0f) * 0.003968254f) * 0.023809524f;
	y = ((*(float*) (entity + 0xf4) - 2.0) * *(float*) (entity + 0xfc));
	w = ((*(float*) (entity + 0x100) - 2.0) * *(float*) (entity + 0x108));
	z = ((*(float*) (entity + 0x10c) - 2.0) * *(float*) (entity + 0x114));
	if (job == 7) {
		m = m * 1.1f;
	}
	else if (job == 11 || job == 12) {
		m = m * 0.9f;
	}
	gm_GetLawEntry(3, &info);
	if (m < 1.0f && info.value == 0) {
		if (!(z > y)) {
			return 0;
		}
		*out = 1;
		return 1;
	}
	if (!(m > 1.0) || info.value != 1 || !(w > y)) {
		return 0;
	}
	*out = 0;
	return info.value;
}
