#include "Develop/DieGildeAddOn/game/alchemy_player_prototype.h"

extern int ahm_RecipePrototypeCount;
extern ALCHEMY_RECIPE_PROTOTYPE* ahm_RecipePrototypes;

/* ADDRESS: GOLDDE 0x004d9030 */
ALCHEMY_RECIPE_PROTOTYPE* ahm_FindRecipePrototypeByKey(int key)
{
	int i;

	for (i = 0; i < ahm_RecipePrototypeCount; i++) {
		if (ahm_RecipePrototypes[i].recipe_object_id == key) {
			return &ahm_RecipePrototypes[i];
		}
	}
	return 0;
}

#include "Develop/DieGildeAddOn/game/game_data.h"
char* ahm_GetWorkshopOwner(char*);

/* ADDRESS: GOLDTL 0x004ee160 */
/* ADDRESS: GOLDDE 0x004da5a0 */
int ahm_CalcWorkshopOutputScore(char* a0)
{
	char* p;
	char* e;
	char* p2;
	float total;
	float sum;
	float r;
	int n;

	total = 0;
	sum = 0;
	p = ahm_GetWorkshopOwner(a0);
	if (p == 0) {
		return -1;
	}
	e = *(char**) (a0 + 0x65);
	r = ahm_GetEssenceValue(p, 0);
	total = r * r;
	r = ahm_GetEssenceValue(p, 1);
	total = r * r + total;
	r = ahm_GetEssenceValue(p, 2);
	total = r * r + total;
	r = ahm_GetEssenceValue(p, 3);
	total = r * r + total;
	for (p2 = e + 0x10, n = 6; n != 0; n--, p2 += 8) {
		e = (char*) ahm_FindRecipePrototypeByKey(*(int*) (p2 - 4));
		if (e != 0) {
			sum += *(float*) (e + 4) + *(float*) p2;
		}
	}
	sum *= 500.0f;
	total *= 500.0f;
	return (int) (sum + total) << 5;
}
