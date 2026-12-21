typedef struct {
	int a;
	int b;
	int c;
} V12;
/* SIZE 0xc */

typedef struct {
	int h0;
	int h4;
	int x8;
	V12 v;
	int x18;
	int x1c;
	int x20;
} Msg24;
/* SIZE 0x24 */

#include "Develop/DieGildeAddOn/game/alchemy_player_prototype.h"
int cm_SendAllocAlchemist(Msg24* m);

/* ADDRESS: GOLDDETL 0x004da660 */
/* ADDRESS: GOLDDE 0x004ec490 */
int ahm_DispatchAlchemistCommand(char* building, ALCHEMY_DRAW_SLOT* order)
{
	Msg24 m;
	ALCHEMY_RECIPE_PROTOTYPE* recipe;

	recipe = ahm_FindRecipePrototypeByKey(order->player_prototype.recipe_object_id);
	if (recipe == 0) {
		return -1;
	}
	m.x8 = *(int*) (building + 1);
	m.v = *(V12*) &order->player_prototype;
	m.x18 = order->screen_y;
	m.x1c = order->screen_x;
	m.x20 = recipe->score_bonus_attr1_bits;
	return cm_SendAllocAlchemist(&m);
}
