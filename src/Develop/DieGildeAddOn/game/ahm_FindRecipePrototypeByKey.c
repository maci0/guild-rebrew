#include "Develop/DieGildeAddOn/game/alchemy_player_prototype.h"

extern int ahm_RecipePrototypeCount;
extern ALCHEMY_RECIPE_PROTOTYPE* ahm_RecipePrototypes;

/* ADDRESS: GOLDDE 0x004d9030 */
ALCHEMY_RECIPE_PROTOTYPE* ahm_FindRecipePrototypeByKey(int recipe_object_id)
{
	int prototype_index;

	for (prototype_index = 0; prototype_index < ahm_RecipePrototypeCount; prototype_index++) {
		if (ahm_RecipePrototypes[prototype_index].recipe_object_id == recipe_object_id) {
			return &ahm_RecipePrototypes[prototype_index];
		}
	}
	return 0;
}

#include "Develop/DieGildeAddOn/game/game_data.h"
char* ahm_GetWorkshopOwner(char*);

/* ADDRESS: GOLDTL 0x004ee160 */
/* ADDRESS: GOLDDE 0x004da5a0 */
int ahm_CalcWorkshopOutputScore(char* building)
{
	char* workshop_owner;
	char* workshop_state;
	char* recipe_prototype;
	char* recipe_slot_entry;
	float essence_square_sum;
	float recipe_bonus_sum;
	float normalized_essence_value;
	int remaining_recipe_slots;

	essence_square_sum = 0;
	recipe_bonus_sum = 0;
	workshop_owner = ahm_GetWorkshopOwner(building);
	if (workshop_owner == 0) {
		return -1;
	}
	workshop_state = *(char**) (building + 0x65);
	normalized_essence_value = ahm_GetEssenceValue(workshop_owner, 0);
	essence_square_sum = normalized_essence_value * normalized_essence_value;
	normalized_essence_value = ahm_GetEssenceValue(workshop_owner, 1);
	essence_square_sum = normalized_essence_value * normalized_essence_value + essence_square_sum;
	normalized_essence_value = ahm_GetEssenceValue(workshop_owner, 2);
	essence_square_sum = normalized_essence_value * normalized_essence_value + essence_square_sum;
	normalized_essence_value = ahm_GetEssenceValue(workshop_owner, 3);
	essence_square_sum = normalized_essence_value * normalized_essence_value + essence_square_sum;
	for (recipe_slot_entry = workshop_state + 0x10, remaining_recipe_slots = 6; remaining_recipe_slots != 0;
		 remaining_recipe_slots--, recipe_slot_entry += 8) {
		recipe_prototype = (char*) ahm_FindRecipePrototypeByKey(*(int*) (recipe_slot_entry - 4));
		if (recipe_prototype != 0) {
			recipe_bonus_sum += *(float*) (recipe_prototype + 4) + *(float*) recipe_slot_entry;
		}
	}
	recipe_bonus_sum *= 500.0f;
	essence_square_sum *= 500.0f;
	return (int) (recipe_bonus_sum + essence_square_sum) << 5;
}
