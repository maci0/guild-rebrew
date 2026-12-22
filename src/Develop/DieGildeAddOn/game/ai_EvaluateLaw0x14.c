/* Compiler literal pool used by this body. */

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/game_law.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"

/* ADDRESS: GOLDTL 0x004918a0 */
/* ADDRESS: GOLDDETL 0x00480750 */
/* ADDRESS: GOLDDE 0x004922e0 */
/* ADDRESS: GOLD 0x004922d0 */
int ai_EvaluateLaw0x14(char* entity, int unused, int* out)
{
	float rechtschaffenheit_score;
	float sicherheit_score;
	float gemeinheit_score;
	float score;
	float partial;
	int curVal;
	GM_LAW_ENTRY info;

	(void) unused;
	gm_MapEntityStatRange((unsigned char) entity[0x164]);
	partial = (gm_GetEntitySkill(entity, 3) - ((float) gm_GetCitySkillAverage(3) + 1.0f) * 0.003968254197388887f) *
			  0.02380952425301075f;
	rechtschaffenheit_score = ((*(float*) (entity + 0xf4) - 2.0) * *(float*) (entity + 0xfc));
	gemeinheit_score = ((*(float*) (entity + 0x100) - 2.0) * *(float*) (entity + 0x108));
	sicherheit_score = ((*(float*) (entity + 0x10c) - 2.0) * *(float*) (entity + 0x114));
	score = (partial * 1.1f);
	gm_GetLawEntry(0x14, &info);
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
