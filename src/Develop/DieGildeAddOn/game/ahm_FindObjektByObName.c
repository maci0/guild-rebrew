
#include "Develop/DieGildeAddOn/game/spiel.h"

/* ADDRESS: GOLDDE 0x004da120 */
void __cdecl ahm_FindObjektByObName(int value)
{
	value += 3;
	gm_FindObjektPrototypeByName(value);
}
