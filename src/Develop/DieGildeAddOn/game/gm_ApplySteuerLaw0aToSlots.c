#include "Develop/DieGildeAddOn/game/tax_slots.h"

/* SIZE 0x21c */
typedef struct {
	char pad0[4];
	int owner;
	char pad8[0x19c - 8];
	int count;
	char pad1a0[0x21c - 0x1a0];
} Obj;

#include "Develop/DieGildeAddOn/game/entity_record.h"
extern int gm_QueuedCommandCount;
extern int g_99f724;

#include "Develop/DieGildeAddOn/game/game_law.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"
char* gm_GetGuildHall(int n);
char* gm_QueryEntities(int obj, int mode, ...);
void cm_RequestTransferCurrencyNoKill(int destination_entity_id, int source_entity_id, int slot_kind, int amount);

/* ADDRESS: GOLDDETL 0x004e8230 */
/* ADDRESS: GOLDDE 0x004fa060 */
int gm_ApplySteuerLaw0aToSlots(unsigned short id, GM_TAX_SLOTS* slots, unsigned char flags)
{
	GM_LAW_ENTRY offer;
	int i;
	int wealth;
	int tax_amount;
	float calc_amount;
	char* treasury;

	gm_GetLawEntry(10, &offer);
	for (i = 0; i < 6; i++) {
		if (slots->used[i] == 0) {
			break;
		}
	}
	if (i >= 6) {
		return 0;
	}
	wealth = (*&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[id].value_19c);
	calc_amount = wealth * (offer.value * 0.01f);
	if (!(calc_amount > 0.0f)) {
		calc_amount = 0.0f;
	}
	tax_amount = calc_amount;
	if (wealth > 0) {
		slots->used[i] = 2;
		slots->value[i] = tax_amount;
		slots->amount[i] = offer.value;
		if (flags & 1) {
			treasury = gm_GetGuildHall(1);
			treasury = gm_QueryEntities(*(int*) (treasury + 0x5d), 2, 6, 0, 0x115);
			cm_RequestTransferCurrencyNoKill(
				*(int*) (treasury + 2),
				(*&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[id].entity_id),
				0,
				tax_amount
			);
			gm_QueuedCommandCount++;
		}
		if (flags & 2) {
			g_99f724 += tax_amount;
		}
	}
	return 1;
}
