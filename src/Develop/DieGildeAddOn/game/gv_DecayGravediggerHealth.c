#include "Develop/DieGildeAddOn/game/game_data.h"
#if defined(REBREW_SERVERDE)
#define gm_CityEntity gv_SlotTableEnd
#define gv_CalcDecayReduction gv_GetUpgradeBonus
#define flt_50_0 50.0f
#define flt_0_0 0.0f
#else
extern char* gm_CityEntity;
extern float flt_50_0;
extern float flt_0_0;
#endif

void cm_RequestChangeFloat(int id, int kind, float v);

/* ADDRESS: GOLDDE 0x004df830 */
int gm_DecayServantHealth(char* entity)
{
	char* graveyard;
	float decay;
	float remaining;

	if (entity == 0 || entity[2] != 0x14 || entity[8] == 0) {
		return 0;
	}
	graveyard = *(char**) (entity + 0x16c);
	if (graveyard != 0 && *(unsigned short*) (graveyard + 0x27) != 0xffff && *(unsigned short*) (graveyard + 0x27) != *((unsigned short*)gm_CityEntity)) {
		decay = *(float*) (entity + 0x14) - gv_CalcDecayReduction(graveyard) * flt_50_0;
		remaining = *(float*) (entity + 0x1c) - decay;
		cm_RequestChangeFloat(*(int*) (entity + 4), 0x1c, -decay);
		if (!(remaining <= flt_0_0)) {
			return 0;
		}
	} else {
		cm_RequestChangeFloat(*(int*) (entity + 4), 0x1c, -1000.0f);
	}
	return 1;
}

#if defined(REBREW_SERVERDE)
#undef gm_CityEntity
#undef gv_CalcDecayReduction
#undef flt_50_0
#undef flt_0_0
#endif
