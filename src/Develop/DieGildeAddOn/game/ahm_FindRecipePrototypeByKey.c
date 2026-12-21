#include "Develop/DieGildeAddOn/game/alchemy_player_prototype.h"

extern int ahm_RecipePrototypeCount;
extern ALCHEMY_RECIPE_PROTOTYPE* ahm_RecipePrototypes;

/* ADDRESS: GOLDDETL 0x004d9030 */
/* ADDRESS: GOLDDE 0x004eae60 */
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

/* ADDRESS: GOLDTL 0x004ee0b0 */
/* ADDRESS: GOLDDETL 0x004da4f0 */
/* ADDRESS: GOLDDE 0x004ec320 */
int ahm_CalcRecipeScore(ALCHEMY_DRAW_SLOT* draw_slot)
{
	ALCHEMY_RECIPE_PROTOTYPE* recipe_prototype;
	float essence_square_sum;
	float normalized_essence;
	float recipe_bonus_score;

	recipe_bonus_score = 0.0f;
	recipe_prototype = ahm_FindRecipePrototypeByKey(draw_slot->player_prototype.recipe_object_id);
	normalized_essence = (float) (unsigned char) draw_slot->player_prototype.essence_0 * 0.003968254f;
	essence_square_sum = normalized_essence * normalized_essence;
	normalized_essence = (float) (unsigned char) draw_slot->player_prototype.essence_1 * 0.003968254f;
	essence_square_sum = essence_square_sum + normalized_essence * normalized_essence;
	normalized_essence = (float) (unsigned char) draw_slot->player_prototype.essence_2 * 0.003968254f;
	essence_square_sum = essence_square_sum + normalized_essence * normalized_essence;
	normalized_essence = (float) (unsigned char) draw_slot->player_prototype.essence_3 * 0.003968254f;
	essence_square_sum = essence_square_sum + normalized_essence * normalized_essence;
	if (recipe_prototype != 0) {
		recipe_bonus_score =
			*(float*) &recipe_prototype->score_bonus_attr1_bits + *(float*) &recipe_prototype->score_bonus_attr0_bits;
	}
	recipe_bonus_score = recipe_bonus_score * 500.0f;
	return (int) (recipe_bonus_score + essence_square_sum * 500.0f) << 5;
}

#include "Develop/DieGildeAddOn/game/game_data.h"
char* ahm_GetWorkshopOwner(char*);

/* ADDRESS: GOLDTL 0x004ee160 */
/* ADDRESS: GOLDDETL 0x004da5a0 */
/* ADDRESS: GOLDDE 0x004ec3d0 */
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
