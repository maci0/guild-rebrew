/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
extern char d2_CombatUnitCardFormId[];
void d2_DestroyForm(int);

/* ADDRESS: GOLD 0x004d6b70 */
/* ADDRESS: GOLDTL 0x004d7f70 */
/* ADDRESS: GOLDDETL 0x004c4ec0 */
/* ADDRESS: GOLDDE 0x004d6b70 */
void d2_DestroyCombatHud(void)
{
	d2_DestroyForm(*(unsigned int*) &d2_CombatUnitCardFormId);
	*(unsigned int*) &d2_CombatUnitCardFormId = 0;
	cut_ClearStatusOverlaySlots();
	d2_ClearCombatHudSlots();
}
