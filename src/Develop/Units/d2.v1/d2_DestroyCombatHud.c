#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
extern char d2_CombatUnitCardFormId[];
void __cdecl d2_DestroyForm(int);

/* ADDRESS: GOLDTL 0x004d7f70 */
/* ADDRESS: GOLDDE 0x004c4ec0 */
void __cdecl d2_DestroyCombatHud(void)
{
    d2_DestroyForm(*(unsigned int*) &d2_CombatUnitCardFormId);
    *(unsigned int*) &d2_CombatUnitCardFormId = 0;
    cut_ClearStatusOverlaySlots();
    d2_ClearCombatHudSlots();
}
