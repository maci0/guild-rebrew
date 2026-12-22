/* Preserve the source order of the translation unit includes. */
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/alchemy_player_prototype.h"
/* clang-format on */

int* ahm_FindRecipeSlot(char*, unsigned int);
int ahm_CalcResearchDuration(char*, char*);

/* ADDRESS: GOLDTL 0x004ecd50 */
/* ADDRESS: GOLDDETL 0x004d91a0 */
/* ADDRESS: GOLDDE 0x004eafd0 */
/* ADDRESS: GOLD 0x004eafd0 */
float ahm_CalcResearchStep(char* actor, ALCHEMY_RECIPE_PROTOTYPE* recipe, int* maxDuration)
{
	float x;
	int* obj;
	int requested;
	int adjusted;
	int amount;

	x = ahm_GetEssenceValue(actor, 2);
	obj = ahm_FindRecipeSlot(actor, recipe->recipe_object_id);
	if (obj == 0) {
		return 0.0f;
	}
	if (*((float*) obj + 1) >= 1.0f) {
		return 0.0f;
	}
	requested = *maxDuration;
	if (requested <= 0) {
		return 0.0f;
	}
	adjusted =
		((float) ahm_CalcResearchDuration(actor, (char*) recipe) * (1.0f - x * 0.5f) * (1.0f - *((float*) obj + 1)));
	if (adjusted <= 0) {
		return 0.0f;
	}
	if (requested < adjusted) {
		amount = requested;
	}
	else {
		amount = adjusted;
	}
	*maxDuration = amount;
	return ((float) amount / (float) adjusted) * (1.0f - *((float*) obj + 1));
}
