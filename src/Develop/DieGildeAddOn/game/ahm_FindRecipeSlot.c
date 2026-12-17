#include "Develop/DieGildeAddOn/game/alchemistry_logic.h"

/* ADDRESS: GOLDDETL 0x004d8da0 */
int* ahm_FindRecipeSlot(char* entity, int key)
{
	return ahm_FindRecipeSlotImpl(entity, key);
}
