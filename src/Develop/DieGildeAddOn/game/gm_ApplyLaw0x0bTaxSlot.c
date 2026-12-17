#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
extern float flt_0_0;
extern int gm_QueuedCommandCount;
extern int g_99f7f0;

#include "Develop/DieGildeAddOn/game/game_law.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"
#include "Develop/DieGildeAddOn/game/tax_slots.h"
void cm_RequestTransferCurrencyNoKill(int destination_entity_id, int source_entity_id, int slot_kind, int amount);

/* ADDRESS: GOLDDETL 0x004e85a0 */
int gm_ApplyLaw0x0bTaxSlot(unsigned short id, unsigned char* s, unsigned char flags)
{
	GM_LAW_ENTRY info;
	int i;
	int n;
	int amt;
	float v;
	GM_TAX_SLOTS* slots;

	slots = (GM_TAX_SLOTS*) s;
	gm_GetLawEntry(0xb, &info);
	for (i = 0; i < 6; i++) {
		if (slots->used[i] == 0) {
			break;
		}
	}
	if (i >= 6) {
		return 0;
	}
	n = ((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[id].value_19c;
	v = n * (info.value * 0.01f);
	if (!(v > flt_0_0)) {
		v = flt_0_0;
	}
	amt = (int) v;
	if (n > 0) {
		slots->used[i] = 5;
		slots->value[i] = amt;
		slots->amount[i] = info.value;
		if (flags & 1) {
			cm_RequestTransferCurrencyNoKill(-1, ((ENTITY_RECORD*) gm_EntitySlotTable)[id].entity_id, 0, amt);
			gm_QueuedCommandCount++;
		}
		if (flags & 2) {
			g_99f7f0 += amt;
		}
	}
	return 1;
}
