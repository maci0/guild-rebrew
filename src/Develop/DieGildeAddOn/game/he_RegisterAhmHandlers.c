/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
int he_RegisterHandler(int, void*, void*);
void he_RunAhmUnlockRecipe(void);
void he_StartAhmRefineRecipe(void);
void he_StartAhmBoostEssence(void);
/* clang-format off */
#include "Develop/DieGildeAddOn/game/he_action.h"
/* clang-format on */
void he_RunAhmAction0x98(void);

/* ADDRESS: GOLDDETL 0x0055b830 */
/* ADDRESS: GOLDDE 0x0056d220 */
int he_RegisterAhmHandlers(void)
{
	if (he_RegisterHandler(0x95, (void*) he_StartAhmUnlockRecipe, (void*) he_RunAhmUnlockRecipe) != 0 ||
		he_RegisterHandler(0x96, (void*) he_StartAhmRefineRecipe, (void*) he_RunAhmRefineRecipe) != 0 ||
		he_RegisterHandler(0x97, (void*) he_StartAhmBoostEssence, (void*) he_RunAhmBoostEssence) != 0 ||
		he_RegisterHandler(0x98, (void*) he_StartAhmAction0x98, (void*) he_RunAhmAction0x98) != 0) {
		return 1;
	}
	he_RegisterActionMeta(0x95, "erforschen", 1, 0x500, -1);
	he_RegisterActionMeta(0x96, "erforschen", 1, 0x500, -1);
	return 0;
}
