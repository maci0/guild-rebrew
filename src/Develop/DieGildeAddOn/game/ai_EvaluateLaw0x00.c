extern char flt_1_0[];
int gm_MapEntityStatRange(int);
float gm_GetEntitySkill(char*, int);
int gm_GetCitySkillAverage(int);
int gm_SumStraftatSeverity(int);
#include "Develop/DieGildeAddOn/game/game_law.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"
int gm_RandomMod(int);

/* ADDRESS: GOLDTL 0x004903c0 */
/* ADDRESS: GOLDDETL 0x0047f270 */
/* ADDRESS: GOLDDE 0x00490e00 */
/* ADDRESS: GOLD 0x00490df0 */
int ai_EvaluateLaw0x00(char* obj, int unused, int* out)
{
	float skill;
	float rechtschaffenheit_score;
	float sicherheit_score;
	float gemeinheit_score;
	float sum;
	float q;
	int kind;
	int n;
	int e;
	GM_LAW_ENTRY info;

	kind = gm_MapEntityStatRange((unsigned char) obj[0x164]);
	skill = gm_GetEntitySkill(obj, 4);
	n = gm_GetCitySkillAverage(4) & 0xff;
	sum = (skill - ((float) n + *(float*) &flt_1_0) * 0.003968254f) * 0.023809524f;
	rechtschaffenheit_score = (*(float*) (obj + 0xf4) - 2.0) * *(float*) (obj + 0xfc);
	gemeinheit_score = (*(float*) (obj + 0x100) - 2.0) * *(float*) (obj + 0x108);
	sicherheit_score = (*(float*) (obj + 0x10c) - 2.0) * *(float*) (obj + 0x114);
	e = gm_SumStraftatSeverity(*(int*) (obj + 4));
	if (kind == 0xb || kind == 0xc) {
		sum += 6.0f;
	}
	else if (kind == 9 || kind == 7) {
		sum += 2.0f;
	}
	else {
		sum += 4.0f;
	}
	q = (float) e / sum;
	gm_GetLawEntry(0, &info);
	if (q > *(float*) &flt_1_0) {
		if (sicherheit_score > rechtschaffenheit_score && info.value < 2) {
			*out = (gm_RandomMod(2) & 0xffff) + info.value + 1;
			return 1;
		}
		if (q > 1.4f) {
			*out = 4;
			return 1;
		}
	}
	else {
		if (rechtschaffenheit_score > gemeinheit_score && info.value > 2) {
			*out = info.value - (gm_RandomMod(3) & 0xffff) - 1;
			return 1;
		}
	}
	return 0;
}
