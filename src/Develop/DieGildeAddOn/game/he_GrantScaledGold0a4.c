/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

float gm_GetSeasonPrice(int, unsigned char);
double gm_RandomFloat01(void);
void cm_RequestTransferCurrencyNoKill(int, int, char, int);

static const float flt_1_0 = 1.0f;

/* ADDRESS: GOLDDETL 0x00563ba0 */
/* ADDRESS: GOLDDE 0x00575570 */
void he_GrantScaledGold0a4(ENTITY_SLOT* e)
{
	float v;

	v = gm_GetSeasonPrice(0x2b7, (*(char*) &gm_ActiveTownIndex));
	cm_RequestTransferCurrencyNoKill(
		e->entity_id.s32,
		-1,
		(*(char*) &gm_ActiveTownIndex),
		((gm_RandomFloat01() * 2.0 + flt_1_0) * v)
	);
}
