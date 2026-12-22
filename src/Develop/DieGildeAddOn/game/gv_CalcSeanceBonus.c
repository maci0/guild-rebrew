#include "Develop/DieGildeAddOn/game/game_data.h"

#if defined(REBREW_SERVERDE)
unsigned short* gm_QueryEntities(int container, int count, int first, ...);
#else
int gm_QueryEntities(int container_id, int arg_count, int filter_kind, int filter_word_2, int filter_word_3);
#endif

/* ADDRESS: GOLDDETL 0x004e0830 */
/* ADDRESS: GOLDDE 0x004f2660 */
float gv_CalcSeanceBonus(char* p)
{
	float v;

	v = 0.0f;
	if (gm_QueryEntities(*(int*) (p + 0x5d), 2, 6, 0, 0x20f)) {
		v = 30.0f;
	}
	if (gm_QueryEntities(*(int*) (p + 0x5d), 2, 6, 0, 0x21f)) {
		v = v + 10.0f;
	}
	if (gm_QueryEntities(*(int*) (p + 0x5d), 2, 6, 0, 0x222)) {
		v = v + 15.0f;
	}
	if (gm_QueryEntities(*(int*) (p + 0x5d), 2, 6, 0, 0x223)) {
		v = v + 25.0f;
	}
	v *= 0.0125f;
	v *= 0.5f;
	return v + 0.5f;
}
