#pragma pack(push, 1)
typedef struct Recipe {
	unsigned char id;
	unsigned short goods[10];
} Recipe;
/* SIZE 0x15 */
#pragma pack(pop)

typedef struct Calc {
	int id;
	int count;
	int goods[10];
	int need[10];
	int price[10];
	float ratio[10];
	float avg;
	int best;
	int worst;
} Calc;
/* SIZE 0xb4 */

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/client_types.h"
extern GM_RECIPE_ENTRY gm_RecipeTable[37];

float gm_GetSeasonPrice(int id, unsigned char a);
float eval_ObjektPreis2Credits(int id, int k);

/* ADDRESS: GOLDDETL 0x00492af0 */
/* ADDRESS: GOLDDE 0x004a4680 */
int ai_EvalRecipePriceRatios(Calc* price_calculation)
{
	int recipe_index;
	int goods_index;
	int goods_count;
	float ratio_sum;

	for (recipe_index = 0; recipe_index < 0x25; recipe_index++) {
		if (((Recipe*) gm_RecipeTable)[recipe_index].id == price_calculation->id) {
			break;
		}
	}
	if (recipe_index >= 0x25) {
		return 0;
	}
	goods_count = 0;
	for (goods_index = 0; goods_index < 10; goods_index++) {
		if (((Recipe*) gm_RecipeTable)[recipe_index].goods[goods_index] != 0) {
			price_calculation->goods[goods_count] = ((Recipe*) gm_RecipeTable)[recipe_index].goods[goods_index];
			goods_count++;
		}
	}
	price_calculation->count = goods_count;
	if (goods_count == 0) {
		return 0;
	}
	price_calculation->best = 0;
	price_calculation->worst = 0;
	ratio_sum = 0;
	for (goods_index = 0; goods_index < price_calculation->count; goods_index++) {
		price_calculation->price[goods_index] =
			gm_GetSeasonPrice(price_calculation->goods[goods_index], (*(char*) &gm_ActiveTownIndex));
		price_calculation->need[goods_index] = eval_ObjektPreis2Credits(price_calculation->goods[goods_index], 100);
		price_calculation->ratio[goods_index] =
			(float) price_calculation->price[goods_index] / price_calculation->need[goods_index];
		ratio_sum += price_calculation->ratio[goods_index];
		if (price_calculation->ratio[goods_index] > price_calculation->ratio[price_calculation->best]) {
			price_calculation->best = goods_index;
		}
		if (price_calculation->ratio[goods_index] < price_calculation->ratio[price_calculation->worst]) {
			price_calculation->worst = goods_index;
		}
	}
	price_calculation->avg = ratio_sum / price_calculation->count;
	return 1;
}
