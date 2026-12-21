#include "Develop/DieGildeAddOn/game/game_data.h"

int ahm_CountActiveSlots(char*);

/* ADDRESS: GOLDDETL 0x004d8df0 */
/* ADDRESS: GOLDDE 0x004eac20 */
int ahm_HasRecipeSlotCapacity(char* entity)
{
	int count;

	if (ahm_CheckFlag(entity) == 0) {
		return 0;
	}
	count = ahm_CountActiveSlots(entity);
	return (int) (ahm_GetEssenceValue(entity, 2) * flt_6) > count;
}
