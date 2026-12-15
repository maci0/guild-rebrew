#include "Develop/DieGildeAddOn/game/alchemy_player_prototype.h"

/* ADDRESS: GOLDTL 0x004ee0b0 */
/* ADDRESS: GOLDDE 0x004da4f0 */
int ahm_CalcRecipeScore(ALCHEMY_DRAW_SLOT* p)
{
	ALCHEMY_RECIPE_PROTOTYPE* q;
	float s;
	float v;
	float alt;

	q = ahm_FindRecipePrototypeByKey(p->player_prototype.recipe_object_id);
	alt = 0.0f;
	v = (float) (unsigned char) p->player_prototype.essence_0 * 0.003968254f;
	s = v * v;
	v = (float) (unsigned char) p->player_prototype.essence_1 * 0.003968254f;
	s = s + v * v;
	v = (float) (unsigned char) p->player_prototype.essence_2 * 0.003968254f;
	s = s + v * v;
	v = (float) (unsigned char) p->player_prototype.essence_3 * 0.003968254f;
	s = s + v * v;
	if (q != 0) {
		alt = *(float*) &q->score_bonus_attr1_bits + *(float*) &q->score_bonus_attr0_bits;
	}
	alt = alt * 500.0f;
	return (int) (alt + s * 500.0f) << 5;
}
