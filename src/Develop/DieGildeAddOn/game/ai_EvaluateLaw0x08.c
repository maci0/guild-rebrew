/* clang-format off */
extern unsigned char* lpGebaeudeINST;
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

/* clang-format off */
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOn/game/game_law.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"
/* clang-format on */

/* ADDRESS: GOLDDETL 0x00480ff0 */
/* ADDRESS: GOLDDE 0x00492b80 */
int ai_EvaluateLaw0x08(char* e, int unused, int* out)
{
	GM_LAW_ENTRY info;
	float m;
	float s;
	float x;
	float y;
	float z;
	float w;
	int cnt;
	int owned;
	int i;
	unsigned char* rec;

	s = gm_GetEntitySkill(e, 2);
	m = (s - (gm_GetCitySkillAverage(2) + 1.0f) * 0.003968254f) * 0.023809524f;
	y = ((*(float*) (e + 0xf4) - 2.0) * *(float*) (e + 0xfc));
	w = ((*(float*) (e + 0x100) - 2.0) * *(float*) (e + 0x108));
	z = ((*(float*) (e + 0x10c) - 2.0) * *(float*) (e + 0x114));
	cnt = 0;
	owned = 0;
	rec = lpGebaeudeINST;
	for (i = 0; i < 0x100; i++, rec += 0xa9) {
		if (rec[0] == 0x4b || rec[0] == 0x4c || rec[0] == 0x4d) {
			cnt++;
			if (e[2] != 5) {
				break;
			}
			if (*(unsigned short*) (rec + 0x27) == *(unsigned short*) e) {
				owned = 1;
				break;
			}
		}
	}
	if (cnt == 0) {
		return 0;
	}
	gm_GetLawEntry(8, &info);
	if (e[2] == 5) {
		if (owned) {
			if (info.value != 1) {
				return 0;
			}
			*out = 0;
			return 1;
		}
		if (info.value != 0) {
			return 0;
		}
		*out = 1;
		return 1;
	}
	if (e[2] == 3) {
		x = m * 1.2f;
	}
	else {
		x = m * 0.8f;
	}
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
