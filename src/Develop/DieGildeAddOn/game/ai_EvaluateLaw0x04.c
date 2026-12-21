int gm_MapEntityStatRange(int a);
float gm_GetEntitySkill(char* p, int a);
int gm_GetCitySkillAverage(int a);
#include "Develop/DieGildeAddOn/game/game_law.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"

/* ADDRESS: GOLD 0x00491420 */
/* ADDRESS: GOLDTL 0x004909f0 */
/* ADDRESS: GOLDDETL 0x0047f8a0 */
/* ADDRESS: GOLDDE 0x00491430 */
int ai_EvaluateLaw0x04(char* entity, int unused, int* out)
{
	float rechtschaffenheit_score;
	float sicherheit_score;
	float gemeinheit_score;
	float score;
	int curVal;
	GM_LAW_ENTRY info;

	(void) unused;
	gm_MapEntityStatRange((unsigned char) entity[0x164]);
	score = (gm_GetEntitySkill(entity, 3) - ((float) (gm_GetCitySkillAverage(3) & 0xff) + 1.0f) * 0.00396825420f) *
			0.0238095243f;
	rechtschaffenheit_score = ((*(float*) (entity + 0xf4) - 2.0) * *(float*) (entity + 0xfc));
	gemeinheit_score = ((*(float*) (entity + 0x100) - 2.0) * *(float*) (entity + 0x108));
	sicherheit_score = ((*(float*) (entity + 0x10c) - 2.0) * *(float*) (entity + 0x114));
	score = score * 1.1f;
	gm_GetLawEntry(4, &info);
	curVal = info.value;
	if (score < 1.0f && curVal == 0) {
		if (sicherheit_score > rechtschaffenheit_score) {
			*out = 1;
			return 1;
		}
		return 0;
	}
	if (score > 1.0 && curVal == 1) {
		if (gemeinheit_score > rechtschaffenheit_score) {
			*out = 0;
			return curVal;
		}
	}
	return 0;
}
