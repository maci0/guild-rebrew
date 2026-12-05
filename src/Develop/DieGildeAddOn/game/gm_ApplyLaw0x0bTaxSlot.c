#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
extern float flt_0_0;
extern int gm_QueuedCommandCount;
extern int g_99f7f0;

#include "Develop/DieGildeAddOn/game/game_law.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"
void cm_RequestTransferCurrencyNoKill(int a, int b, int c, int d);

/* ADDRESS: GOLDDE 0x004e85a0 */
int gm_ApplyLaw0x0bTaxSlot(unsigned short id, unsigned char* s, unsigned char flags)
{
	GM_LAW_ENTRY info;
	int i;
	int n;
	int amt;
	float v;

	gm_GetLawEntry(0xb, &info);
	for (i = 0; i < 6; i++) {
		if (s[i] == 0) {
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
	amt = v;
	if (n > 0) {
		s[i] = 5;
		*(int*) (s + 8 + i * 4) = amt;
		*(int*) (s + 0x20 + i * 4) = info.value;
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
