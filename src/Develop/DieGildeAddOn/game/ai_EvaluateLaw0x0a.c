#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
extern int gm_GameTime;
extern char gm_ActiveTownIndex;
extern float g_664188, flt_0_22, flt_0_44, flt_0_66;
extern double dbl_0_66;

int gm_MapEntityStatRange(int);
BUILDING_RECORD* gm_StartFilteredEntitySearch(int, int, int);
#include "Develop/DieGildeAddOn/game/game_law.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"
float gm_GetBuildingLevelRatio(void);
int gm_GetGuildHall(int);
OBJECT_INSTANCE* gm_QueryEntities(int, int, int, int, int);
int gm_SumQueryEntryValues(int, char);
int amt_CalcTotalOfficeSalaries(void);
int gm_RandomMod(int n);

/* ADDRESS: GOLD 0x00491850 */
/* ADDRESS: GOLDTL 0x00490e20 */
/* ADDRESS: GOLDDETL 0x0047fcd0 */
/* ADDRESS: GOLDDE 0x00491860 */
int ai_EvaluateLaw0x0a(char* actor, int unused, int* outValue)
{
	GM_LAW_ENTRY lawInfo;
	int mode;
	int cnt;
	int r;
	int cur;
	OBJECT_INSTANCE* p;
	float f;
	int d;
	int owner;

	mode = gm_MapEntityStatRange(*(unsigned char*) (actor + 0x164));
	cnt = 0;
	if (gm_GameTime >= 10) {
		if (gm_StartFilteredEntitySearch(1, 5, 0x17)) {
			cnt = 1;
		}
		if (gm_StartFilteredEntitySearch(1, 5, 0x18)) {
			cnt++;
		}
		if (gm_StartFilteredEntitySearch(1, 5, 0x19)) {
			cnt++;
		}
		if (gm_StartFilteredEntitySearch(1, 5, 0x1a)) {
			cnt++;
		}
		if (cnt != 0) {
			gm_GetLawEntry(10, &lawInfo);
			f = gm_GetBuildingLevelRatio();
			d = lawInfo.maximum - lawInfo.minimum;
			if (f < g_664188) {
				r = ((float) d * flt_0_22 + lawInfo.minimum);
			}
			else if (f < dbl_0_66) {
				r = ((float) d * flt_0_44 + lawInfo.minimum);
			}
			else {
				r = ((float) d * flt_0_66 + lawInfo.minimum);
			}
			if (mode == 1 || mode == 2 || mode == 3 || mode == 5) {
				r--;
			}
			owner = gm_GetGuildHall(1);
			p = gm_QueryEntities(((BUILDING_RECORD*) owner)->object_list_head.s32, 2, 6, 0, 0x115);
			cur = gm_SumQueryEntryValues(p->children, gm_ActiveTownIndex);
			if (cur < amt_CalcTotalOfficeSalaries() * 3) {
				r = r + 1 + (gm_RandomMod(3) & 0xffff);
			}
			if (lawInfo.value - 3 > r) {
				*outValue = lawInfo.value - (gm_RandomMod(2) & 0xffff) - 1;
				*outValue = lawInfo.minimum > *outValue ? lawInfo.minimum : *outValue;
				return 1;
			}
			if (lawInfo.value + 3 < r) {
				*outValue = (gm_RandomMod(2) & 0xffff) + lawInfo.value + 1;
				*outValue = lawInfo.maximum < *outValue ? lawInfo.maximum : *outValue;
				return 1;
			}
		}
	}
	return 0;
}
