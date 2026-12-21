#include "Develop/DieGildeAddOn/game/alchemistry_logic.h"

/* ADDRESS: GOLDDETL 0x004d8da0 */
/* ADDRESS: GOLDDE 0x004eabd0 */
int* ahm_FindRecipeSlot(char* entity, int key)
{
	return ahm_FindRecipeSlotImpl(entity, key);
}
