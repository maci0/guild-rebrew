/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
/* clang-format on */
/* ADDRESS: GOLDTL 0x0050bbb0 */
/* ADDRESS: GOLDDETL 0x004f6bf0 */
/* ADDRESS: GOLDDE 0x00508a20 */
float gm_CalcLevelProductionBonus(int idx)
{
	char* p;
	float v;

	p = ((char*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[idx]);
	if (p == 0) {
		return 1.0f;
	}
	v = *&((ENTITY_RECORD_VIEW*) p)->levels[0];
	if (v <= 42.0f) {
		return 1.0f;
	}
	return (v * (1.0 / 1008.0) + 1.0);
}
