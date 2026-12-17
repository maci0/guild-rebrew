#include "Develop/DieGildeAddOn/game/spiel.h"

/* ADDRESS: GOLDDETL 0x004da120 */
void ahm_FindObjektByObName(int value)
{
	value += 3;
	gm_FindObjektPrototypeByName(value);
}
