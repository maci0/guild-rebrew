#include "Develop/DieGildeAddOn/game/alchemy_player_prototype.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* game_data.h declares ahm_PlayerPrototypeCount/ahm_RecipePrototypeCount
 * only under !REBREW_SERVER; keep the local extern for other targets. */
extern int ahm_RecipePrototypeCount;
extern ALCHEMY_PLAYER_PROTOTYPE* ahm_PlayerPrototypes;
extern ALCHEMY_RECIPE_PROTOTYPE* ahm_RecipePrototypes;

void m_FreeTracked(int);

/* ADDRESS: GOLD 0x004ebf60 */
/* ADDRESS: GOLDTL 0x004edce0 */
/* ADDRESS: GOLDDETL 0x004da130 */
void ahm_FreeAlchemyPrototypes(void)
{
	if (ahm_PlayerPrototypes != 0) {
		m_FreeTracked((int) ahm_PlayerPrototypes);
		ahm_PlayerPrototypes = 0;
	}
	if (ahm_RecipePrototypes != 0) {
		m_FreeTracked((int) ahm_RecipePrototypes);
		ahm_RecipePrototypes = 0;
	}
	ahm_RecipePrototypeCount = 0;
	ahm_PlayerPrototypeCount = 0;
}
