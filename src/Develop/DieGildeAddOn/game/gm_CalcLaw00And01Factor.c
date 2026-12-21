#include "Develop/DieGildeAddOn/game/game_data.h"
extern const double dbl_0_75;

#include "Develop/DieGildeAddOn/game/game_law.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"

/* ADDRESS: GOLDDETL 0x004e7eb0 */
/* ADDRESS: GOLDDE 0x004f9ce0 */
double gm_CalcLaw00And01Factor(void)
{
	GM_LAW_ENTRY a;
	GM_LAW_ENTRY b;

	gm_GetLawEntry(0, &a);
	gm_GetLawEntry(1, &b);
	return (4 - a.value) * 0.25f * dbl_0_75 + (1 - b.value) * 0.25;
}
