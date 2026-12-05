#include "Develop/DieGildeAddOn/game/alchemy_player_prototype.h"

/* ADDRESS: GOLDTL 0x004ee0b0 */
/* ADDRESS: GOLDDE 0x004da4f0 */
int ahm_CalcRecipeScore(ALCHEMY_DRAW_SLOT* p)
{
	ALCHEMY_RECIPE_PROTOTYPE* q;
	float s;
	float v;
	float alt;

	q = ahm_FindRecipePrototypeByKey(p->v.f);
	alt = 0.0f;
	v = (float) (unsigned char) p->v.b * 0.003968254f;
	s = v * v;
	v = (float) (unsigned char) p->v.c * 0.003968254f;
	s = s + v * v;
	v = (float) (unsigned char) p->v.d * 0.003968254f;
	s = s + v * v;
	v = (float) (unsigned char) p->v.e * 0.003968254f;
	s = s + v * v;
	if (q != 0) {
		alt = *(float*) &q->b + *(float*) &q->a;
	}
	alt = alt * 500.0f;
	return (int) (alt + s * 500.0f) << 5;
}
