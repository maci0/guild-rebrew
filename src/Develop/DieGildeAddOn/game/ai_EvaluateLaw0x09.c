extern int gm_GameTime;
extern char gm_ActiveTownIndex;

int gm_MapEntityStatRange(int);
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_law.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"
/* clang-format on */
float gm_GetBuildingLevelRatio(void);
int gm_GetGuildHall(int);
int gm_QueryEntities(int, int, int, int, int);
int gm_SumQueryEntryValues(int, char);
int amt_CalcTotalOfficeSalaries(void);
int gm_RandomMod(int);

extern double dbl_0_66;
extern float flt_0_22;
extern float flt_0_33;
extern float flt_0_44;
extern float flt_0_66;
/* ADDRESS: GOLDTL 0x00490c90 */
/* ADDRESS: GOLDDETL 0x0047fb40 */
/* ADDRESS: GOLDDE 0x004916d0 */
int ai_EvaluateLaw0x09(char* entity, int unused, int* outResult)
{
	GM_LAW_ENTRY law;
	int mode;
	int targetVal;
	int guildItem;
	int treasuryStock;
	float levelRatio;
	float scaledVal;
	int rangeSpan;

	mode = gm_MapEntityStatRange(*(unsigned char*) (entity + 0x164));
	if (gm_GameTime >= 4) {
		gm_GetLawEntry(9, &law);
		levelRatio = gm_GetBuildingLevelRatio();
		rangeSpan = law.maximum - law.minimum;
		if (levelRatio < flt_0_33) {
			scaledVal = (float) rangeSpan * flt_0_22 + law.minimum;
		}
		else if (levelRatio < dbl_0_66) {
			scaledVal = (float) rangeSpan * flt_0_44 + law.minimum;
		}
		else {
			scaledVal = (float) rangeSpan * flt_0_66 + law.minimum;
		}
		targetVal = scaledVal;
		if (mode != 1 && mode != 2 && mode != 3 && mode != 5) {
			targetVal--;
		}
		guildItem = gm_GetGuildHall(1);
		guildItem = gm_QueryEntities(*(int*) ((char*) guildItem + 0x5d), 2, 6, 0, 0x115);
		treasuryStock = gm_SumQueryEntryValues(*(int*) ((char*) guildItem + 0x14), gm_ActiveTownIndex);
		if (treasuryStock < 3 * (int) ((float) amt_CalcTotalOfficeSalaries() * 0.25f)) {
			targetVal = targetVal + 1 + (gm_RandomMod(3) & 0xffff);
		}
		if (law.value - 3 > targetVal) {
			*outResult = law.value - (gm_RandomMod(3) & 0xffff) - 1;
			*outResult = law.minimum > *outResult ? law.minimum : *outResult;
			return 1;
		}
		if (law.value + 3 < targetVal) {
			*outResult = (gm_RandomMod(3) & 0xffff) + law.value + 1;
			*outResult = law.maximum < *outResult ? law.maximum : *outResult;
			return 1;
		}
	}
	return 0;
}
