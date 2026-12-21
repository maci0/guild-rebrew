/* clang-format off */
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOn/game/game_data.h"


#include "Develop/DieGildeAddOn/game/he_action_record.h"
/* clang-format on */
extern float flt_inv_60;
extern double dbl_75_0;
extern double dbl_25_0;

char* gm_LookupEntityRecordById(int);

int gm_GetBuildingTechEffect(int, int, int);
float gm_RandomFloat01(void);

/* ADDRESS: GOLDDETL 0x00563660 */
/* ADDRESS: GOLDDE 0x00575030 */
void he_AccumulateEvent0a1Yield(char* u, int count)
{
	int found;
	float sq;
	char* h;
	int n;
	float mult;
	float g;
	int i;

	h = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) u)->owner);
	if (h == 0) {
		return;
	}
	gm_ResolveEntityById((void**) (&found), 0, 0, ((HE_ACTION_RECORD*) u)->f_10);
	if (found == 0) {
		return;
	}
	n = gm_GetBuildingTechEffect(found, 0x1d, 1);
	mult = n * flt_inv_60 + 1.0f;
	g = gm_GetEntitySkill(h, 2);
	sq = g * g;
	for (i = count; i > 0; i--) {
		((HE_ACTION_RECORD*) u)->f_ac.s32 += (int) (((gm_RandomFloat01() + sq) * dbl_75_0 + dbl_25_0) * mult) << 5;
	}
	if (gm_RandomFloat01() + 1.0f < mult) {
		for (i = 0; i < 4; i++) {
			if (*(unsigned short*) (u + 0xc8 + i * 2) == 0) {
				if (gm_RandomFloat01() > 0.4) {
					*(unsigned short*) (u + 0xc8 + i * 2) = gm_PickUniqueOfferId(i, (unsigned short*) (u + 0xc8));
				}
				break;
			}
		}
	}
}
