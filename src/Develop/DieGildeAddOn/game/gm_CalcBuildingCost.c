#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/game_law.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"

/* ADDRESS: GOLDDETL 0x004f7f90 */
/* ADDRESS: GOLDDE 0x00509dc0 */
int gm_CalcBuildingCost(unsigned char* p, int k)
{
	GM_LAW_ENTRY info;
	int total;
	float m;

	total = gm_GetTypeProductValue(k);
	m = 0.85f;
	if (p[0x166] != 0xe) {
		m = 1.0f;
	}
	gm_GetLawEntry(6, &info);
	return (((4 - info.value) * 0.1f + 0.8f) * total * m);
}
