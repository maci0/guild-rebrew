/* clang-format off */
#include <string.h>
/* clang-format on */

extern char gm_EntitySlotTable[];

int gm_CheckEntityAgeLimit(unsigned short id);
/* clang-format off */
#include "Develop/DieGildeAddOn/game/spiel.h"
/* clang-format on */
int amt_CheckZunftTaxLaw(int k);
/* clang-format off */
#include "Develop/DieGildeAddOn/game/tax_slots.h"
/* clang-format on */

/* ADDRESS: GOLDTL 0x004fcb50 */
/* ADDRESS: GOLDDETL 0x004e8680 */
/* ADDRESS: GOLDDE 0x004fa4b0 */
int gm_CalcEntityTaxSlots(unsigned short id, int* out, int flag)
{
	int offset;

	offset = id * 0x21c;
	memset(out, 0, 0xe * sizeof(int));
	if (*(unsigned short*) (gm_EntitySlotTable + offset) == 0xffff) {
		return 0;
	}
	if (*(unsigned char*) (gm_EntitySlotTable + offset + 8) == 0) {
		return 0;
	}
	if (gm_CheckEntityAgeLimit(id) != 0) {
		return 0;
	}
	if (amt_CheckZunftTaxLaw(gm_MapEntityStatRange(*(unsigned char*) (gm_EntitySlotTable + offset + 0x164))) != 0) {
		gm_ApplySteuerLaw0aToSlots(id, (GM_TAX_SLOTS*) out, (unsigned char) flag);
	}
	else {
		gm_CollectCityTaxOffers(id, (GM_TAX_SLOTS*) out, (unsigned char) flag);
	}
	gm_ApplyLaw0x0bTaxSlot(id, out, flag);
	if (*(int*) (gm_EntitySlotTable + offset + 0x1a8) > 0) {
		gm_CalcLaw0x0dTaxSlot(id, (GM_TAX_SLOTS*) out, (unsigned char) flag);
	}
	gm_CalcLaw0x0cTaxSlot(id, (GM_TAX_SLOTS*) out, (unsigned char) flag);
	return 1;
}
