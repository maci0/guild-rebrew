#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/tax_slots.h"

/* SIZE 0x21c */
typedef struct {
	char pad0[4];
	int owner;
	char pad8[0x1a8 - 8];
	int count;
	char pad1ac[0x21c - 0x1ac];
} Obj;

extern int g_99f768;

#include "Develop/DieGildeAddOn/game/game_law.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"
char* gm_GetGuildHall(int n);
char* gm_QueryEntities(int obj, int mode, ...);
void cm_RequestTransferCurrencyNoKill(int destination_entity_id, int source_entity_id, char slot_kind, int amount);
int gm_AccumulateTyped2(Obj* o);

/* ADDRESS: GOLDDETL 0x004e8330 */
/* ADDRESS: GOLDDE 0x004fa160 */
int gm_CalcLaw0x0dTaxSlot(unsigned short id, GM_TAX_SLOTS* s, unsigned char flags)
{
	int amt;
	GM_LAW_ENTRY offer;
	int i;
	int n;
	int v;
	float f;
	char* p;

	gm_GetLawEntry(0xd, &offer);
	amt = offer.value;
	p = gm_GetGuildHall(1);
	gm_QueryEntities(*(int*) (p + 0x5d), 2, 6, 0, 0x115);
	for (i = 0; i < 6; i++) {
		if (s->used[i] == 0) {
			break;
		}
	}
	if (i >= 6) {
		return 0;
	}
	n = ((Obj*) gm_EntitySlotTable)[id].count;
	f = n * (amt * 0.01f);
	if (!(f > 0.0f)) {
		f = 0.0f;
	}
	v = (int) f;
	if (n > 0) {
		s->used[i] = 3;
		s->value[i] = v;
		s->amount[i] = amt;
		if (flags & 1) {
			p = gm_GetGuildHall(1);
			p = gm_QueryEntities(*(int*) (p + 0x5d), 2, 6, 0, 0x115);
			if (gm_AccumulateTyped2(&((Obj*) gm_EntitySlotTable)[id]) >= v) {
				cm_RequestTransferCurrencyNoKill(
					*(int*) (p + 2),
					((Obj*) gm_EntitySlotTable)[id].owner,
					(*(char*) &gm_ActiveTownIndex),
					v
				);
			}
		}
		if (flags & 2) {
			g_99f768 += v;
			((Obj*) gm_EntitySlotTable)[id].count = 0;
		}
	}
	return 1;
}
