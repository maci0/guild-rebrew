/* clang-format off */
#include <stdlib.h>
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern pos14_7f4c00 gm_GameTime;

/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_law.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"
/* clang-format on */
char* gm_GetGuildHall(int k);
char* gm_QueryEntities(int, int, int, int, int);
int gm_SumQueryEntryValues(int a, char b);

/* ADDRESS: GOLDDETL 0x004801f0 */
/* ADDRESS: GOLDDE 0x00491d80 */
int ai_EvalSteuernLaw0f(char* entity, char* unused, int* out)
{
	GM_LAW_ENTRY info;
	char* p;
	int v;
	int t;
	int lvl;

	if ((*(int*) &gm_GameTime) < 4) {
		return 0;
	}
	gm_GetLawEntry(0xf, &info);
	gm_GetBuildingLevelRatio();
	p = gm_GetGuildHall(1);
	p = gm_QueryEntities(*(int*) (p + 0x5d), 2, 6, 0, 0x115);
	v = gm_SumQueryEntryValues(*(int*) (p + 0x14), (*(char*) &gm_ActiveTownIndex));
	t = amt_CalcTotalOfficeSalaries();
	if (v < t * 3) {
		lvl = 4;
	}
	else if (v > t * 12) {
		lvl = 0;
	}
	else if (v > t * 8) {
		lvl = 1;
	}
	else {
		lvl = (v <= t * 6) + 2;
	}
	if (abs(info.value - lvl) < 2) {
		return 0;
	}
	if (lvl > info.value) {
		lvl = info.value + 1;
	}
	else if (lvl < info.value) {
		lvl = info.value - 1;
	}
	*out = max(min(lvl, info.maximum), info.minimum);
	return 1;
}
