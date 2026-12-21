#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"
#include "Develop/DieGildeAddOn/game/tax_slots.h"

/* SIZE 0x21c */
typedef struct {
	char pad0[4];
	int owner;
	char pad8[0x19c - 8];
	int count;
	char pad1a0[0x21c - 0x1a0];
} Obj;

extern int gm_QueuedCommandCount;
extern int g_99f6e0;

#include "Develop/DieGildeAddOn/game/game_law.h"
char* gm_GetGuildHall(int n);
char* gm_QueryEntities(int obj, int mode, ...);
void cm_RequestTransferCurrencyNoKill(int destination_entity_id, int source_entity_id, int slot_kind, int amount);

/* ADDRESS: GOLDDETL 0x004e8130 */
/* ADDRESS: GOLDDE 0x004f9f60 */
int gm_CollectCityTaxOffers(unsigned short id, GM_TAX_SLOTS* s, unsigned char flags)
{
	GM_LAW_ENTRY offer;
	int i;
	int n;
	int v;
	float f;
	char* p;

	gm_GetLawEntry(9, &offer);
	for (i = 0; i < 6; i++) {
		if (s->used[i] == 0) {
			break;
		}
	}
	if (i >= 6) {
		return 0;
	}
	n = ((Obj*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[id])->count;
	f = n * (offer.value * 0.01f);
	if (!(f > 0.0f)) {
		f = 0.0f;
	}
	v = f;
	if (n > 0) {
		s->used[i] = 1;
		s->value[i] = v;
		s->amount[i] = offer.value;
		if (flags & 1) {
			p = gm_GetGuildHall(1);
			p = gm_QueryEntities(*(int*) (p + 0x5d), 2, 6, 0, 0x115);
			cm_RequestTransferCurrencyNoKill(
				*(int*) (p + 2),
				((Obj*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[id])->owner,
				0,
				v
			);
			gm_QueuedCommandCount++;
		}
		if (flags & 2) {
			g_99f6e0 += v;
		}
	}
	return 1;
}
