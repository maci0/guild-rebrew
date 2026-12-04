


#include "Develop/DieGildeAddOn/game/alchemy_player_prototype.h"

extern int ahm_RecipePrototypeCount;
extern ALCHEMY_RECIPE_PROTOTYPE* ahm_RecipePrototypes;

/* ADDRESS: GOLDDE 0x004d9030 */
ALCHEMY_RECIPE_PROTOTYPE* __cdecl ahm_FindRecipePrototypeByKey(int key)
{
	int i;

	for (i = 0; i < ahm_RecipePrototypeCount; i++) {
		if (ahm_RecipePrototypes[i].key == key) {
			return &ahm_RecipePrototypes[i];
		}
	}
	return 0;
}
