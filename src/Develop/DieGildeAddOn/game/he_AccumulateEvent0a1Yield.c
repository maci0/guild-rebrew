#include "Develop/DieGildeAddOn/game/spiel.h"



#include "Develop/DieGildeAddOn/game/he_action_record.h"
extern float g_6652c4;
extern float flt_1_0;
extern double g_665f00;
extern double g_664f08;


char* __cdecl gm_LookupEntityRecordById(int);

int __cdecl gm_GetBuildingTechEffect(int, int, int);
float __cdecl gm_RandomFloat01(void);
unsigned short __cdecl gm_PickUniqueOfferId(int, unsigned short*);

/* ADDRESS: GOLDDE 0x00563660 */
void __cdecl he_AccumulateEvent0a1Yield(char* u, int count)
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
	mult = n * g_6652c4 + 1.0f;
	g = gm_GetEntitySkill(h, 2);
	sq = g * g;
	for (i = count; i > 0; i--) {
		((HE_ACTION_RECORD*) u)->f_ac.s32 += (int) (((gm_RandomFloat01() + sq) * g_665f00 + g_664f08) * mult) << 5;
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
