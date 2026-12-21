/* clang-format off */
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOn/game/game_law.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"
/* clang-format on */

/* ADDRESS: GOLDDETL 0x004802f0 */
/* ADDRESS: GOLDDE 0x00491e80 */
int ai_EvaluateLaw0x10(char* e, int unused, int* out)
{
	GM_LAW_ENTRY info;
	double a;
	double b;
	float m;
	float x;
	float y;
	float z;
	int job;

	job = gm_MapEntityStatRange(*(unsigned char*) (e + 0x164));
	a = *(float*) (e + 0xd0) - 2.0;
	b = *(float*) (e + 0xdc) - 2.0;
	m = (a > b ? a : b);
	y = (*(float*) (e + 0xf4) - 2.0) * *(float*) (e + 0xfc);
	z = (*(float*) (e + 0x10c) - 2.0) * *(float*) (e + 0x114);
	if (job == 11 || job == 12) {
		x = m * 1.2f;
	}
	else if (job == 7) {
		x = m * 0.8f;
	}
	else {
		x = m * 1.1f;
	}
	gm_GetLawEntry(0x10, &info);
	if (x < 0.5f && info.value == 0) {
		if (!(y > z)) {
			return 0;
		}
		*out = 1;
		return 1;
	}
	if (!(x > 0.5) || info.value != 1 || !(z > y)) {
		return 0;
	}
	*out = 0;
	return info.value;
}
