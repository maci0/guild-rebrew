#include "Develop/DieGildeAddOn/game/aemter.h"
#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/DieGildeAddOn/game/game_law.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"

extern const float amt_OfficePayLawMultipliers[];

/* ADDRESS: GOLDDETL 0x004d8b60 */
/* ADDRESS: GOLDDE 0x004ea990 */
int amt_CalcTotalOfficeSalaries(void)
{
	GM_LAW_ENTRY pay_law;
	int pay_multiplier;
	int total;
	int slot_index;

	gm_GetLawEntry(0xf, &pay_law);
	pay_multiplier = amt_OfficePayLawMultipliers[pay_law.value];
	total = 0;
	for (slot_index = 0; slot_index < 42; slot_index++) {
		if (amt_OfficeSlots[slot_index].x4 != -1) {
			total += (int) ((float) (amt_OfficeRoleTemplates[amt_OfficeSlots[slot_index].type].base_pay_units << 5) *
							pay_multiplier);
		}
	}
	return total;
}
