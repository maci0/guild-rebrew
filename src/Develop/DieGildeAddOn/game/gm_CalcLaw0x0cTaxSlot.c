#include "Develop/DieGildeAddOn/game/tax_slots.h"

/* SIZE 0x21c */
typedef struct {
	char pad0[4];
	int owner;
	char pad8[0x1a0 - 8];
	int count_a;
	int count_b;
	char pad1a8[0x21c - 0x1a8];
} Obj;

#include "Develop/DieGildeAddOn/game/entity_record.h"
extern int gm_QueuedCommandCount;
extern int g_99f7ac;

#include "Develop/DieGildeAddOn/game/game_law.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"
char* gm_GetGuildHall(int n);
char* gm_QueryEntities(int obj, int mode, ...);
void cm_RequestTransferCurrencyNoKill(int destination_entity_id, int source_entity_id, int slot_kind, int amount);

/* ADDRESS: GOLDDETL 0x004e8470 */
/* ADDRESS: GOLDDE 0x004fa2a0 */
int gm_CalcLaw0x0cTaxSlot(unsigned short id, GM_TAX_SLOTS* s, unsigned char flags)
{
	int amt;
	GM_LAW_ENTRY offer;
	int i;
	int n;
	int v;
	float f;
	char* p;

	gm_GetLawEntry(0xc, &offer);
	amt = offer.value;
	p = gm_GetGuildHall(1);
	gm_QueryEntities(*(int*) (p + 0x5d), 2, 6, 0, 0x115);
	n = (*&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[id].value_1a0) +
		(*&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[id].value_1a4);
	f = n * (amt * 0.01f);
	if (!(f > 0.0f)) {
		f = 0.0f;
	}
	v = (int) f;
	for (i = 0; i < 6; i++) {
		if (s->used[i] == 0) {
			break;
		}
	}
	if (i >= 6) {
		return 0;
	}
	if (n > 0) {
		s->used[i] = 4;
		s->amount[i] = amt;
		s->value[i] = v;
		if (flags & 1) {
			p = gm_GetGuildHall(1);
			p = gm_QueryEntities(*(int*) (p + 0x5d), 2, 6, 0, 0x115);
			cm_RequestTransferCurrencyNoKill(
				*(int*) (p + 2),
				(*&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[id].entity_id),
				0,
				v
			);
			gm_QueuedCommandCount++;
		}
		if (flags & 2) {
			g_99f7ac += v;
		}
	}
	return 1;
}
