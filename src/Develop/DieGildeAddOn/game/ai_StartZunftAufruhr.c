#include "Develop/DieGildeAddOn/game/client_method_registry.h"
#define max(a, b) ((a) > (b) ? (a) : (b))

typedef struct ENTITY_FAVOR_FILTER {
	int filterLo;
	int filterHi;
} ENTITY_FAVOR_FILTER;
/* SIZE 0x8 */

#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

unsigned short gm_RandomMod(int n);
int amt_CanUpgradeBuildingTier2(char* e);
#include "Develop/DieGildeAddOn/game/spiel.h"
int gm_GetSeasonTreasury(char* e, char k);
int ai_FindEntityInFavorRange(
	unsigned short* entity,
	int kind,
	int filterLo,
	int filterHi,
	float minimum,
	float maximum,
	int* resultId
);

/* ADDRESS: GOLDTL 0x0049fa80 */
/* Zunft Preismanipulation run callback: forwards {3, e+4, e+0x10, ., .} to
 * gm_ExecZunftPreismanipulation when the record is kind 0x15. */
/* ADDRESS: GOLD 0x004a0040 */
/* ADDRESS: GOLDDETL 0x0048e4b0 */
/* ADDRESS: GOLDDE 0x004a0040 */
int ai_RunZunftPreismanipulation(int actor, char* e)
{
	int m[5];

	if (e[0] == 0x15) {
		m[1] = *(int*) (e + 4);
		m[0] = 3;
		m[2] = *(int*) (e + 0x10);
		gm_ExecZunftPreismanipulation((char*) actor, m);
		return 0x36;
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x0048e500 */
/* ADDRESS: GOLDDE 0x004a0090 */
int ai_StartZunftAufruhr(int a1, char* e, int a3, char* out)
{
	int v;
	int targetId;
	char* target;
	int count;
	int i;
	ENTITY_FAVOR_FILTER f;

	if (a3 != 0) {
		return 0;
	}
	if (a1 != 0) {
		return 0;
	}
	if (amt_CanUpgradeBuildingTier2(e) != 1) {
		return 0;
	}
	v = (int) max(gm_CalcPersonWealth(*(unsigned short*) e) * 0.01f, 160.0f);
	if (v > (int) (gm_GetSeasonTreasury(e, (*(char*) &gm_ActiveTownIndex)) * 0.22f)) {
		return 0;
	}
	f.filterLo = 0x807d4190;
	f.filterHi = 1;
	if (((int (*)(char* p, int kind, ENTITY_FAVOR_FILTER f, int c, float r, int* out))
			 ai_FindEntityInFavorRange)(e, 6, f, 0, (gm_RandomMod(0x20) + 0x20), &targetId) == 0) {
		return 0;
	}
	gm_ResolveEntityById((void**) (&target), 0, 0, targetId);
	if (target == 0) {
		return 0;
	}
	count = 0;
	for (i = 0; i < 768; i++) {
		if ((*(char**) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].ptr_16c) == target) {
			count++;
		}
	}
	if (count == 0) {
		return 0;
	}
	*(int*) (out + 0x10) = v;
	out[0] = 4;
	*(int*) (out + 4) = targetId;
	return 0x37;
}
