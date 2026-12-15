#include "Develop/DieGildeAddOn/game/alchemy_player_prototype.h"

/* ADDRESS: GOLDTL 0x004ee0b0 */
/* ADDRESS: GOLDDE 0x004da4f0 */
int ahm_CalcRecipeScore(ALCHEMY_DRAW_SLOT* draw_slot)
{
	ALCHEMY_RECIPE_PROTOTYPE* recipe_prototype;
	float essence_square_sum;
	float normalized_essence;
	float recipe_bonus_score;

	recipe_prototype = ahm_FindRecipePrototypeByKey(draw_slot->player_prototype.recipe_object_id);
	recipe_bonus_score = 0.0f;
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
