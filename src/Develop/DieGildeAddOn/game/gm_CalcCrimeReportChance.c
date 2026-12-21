/* clang-format off */
#include "Develop/DieGildeAddOn/game/building_prototype.h"
/* clang-format on */

/* clang-format off */
extern unsigned char* lpGebaeudeINST;
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

int gm_GetBuildingTechEffect(unsigned char* rec, int a, int b);

/* ADDRESS: GOLDDETL 0x004e0f70 */
/* ADDRESS: GOLDDE 0x004f2da0 */
float gm_CalcCrimeReportChance(unsigned short* key)
{
	unsigned char* rec;
	int best;
	int v;
	int i;

	best = 0;
	rec = lpGebaeudeINST;
	for (i = 0; i < 256; i++, rec += 0xa9) {
		if (rec[0] != 0 && *(unsigned short*) (rec + 0x27) == *key &&
			((BUILDING_PROTOTYPE*) lpGebaeudePROT)[rec[0]].category == 7) {
			v = gm_GetBuildingTechEffect(rec, 10, 1);
			if (v == 0x4b) {
				return flt_0_75;
			}
			if (v > best) {
				best = v;
			}
		}
	}
	return best * 0.01f;
}
