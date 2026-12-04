#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
extern float flt_1_0;

float __cdecl gm_GetSeasonPrice(int, unsigned char);
double __cdecl gm_RandomFloat01(void);
void __cdecl cm_RequestTransferCurrencyNoKill(int, int, char, int);

/* ADDRESS: GOLDDE 0x00563ba0 */
void __cdecl he_GrantScaledGold0a4(ENTITY_SLOT* e)
{
	float v;

	v = gm_GetSeasonPrice(0x2b7, (*(char*)&gm_ActiveTownIndex));
	cm_RequestTransferCurrencyNoKill(e->entity_id.s32, -1, (*(char*)&gm_ActiveTownIndex), ((gm_RandomFloat01() * 2.0 + flt_1_0) * v));
}
