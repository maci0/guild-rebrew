#include "Develop/DieGildeAddOn/game/spiel.h"

/* ADDRESS: GOLDDETL 0x004da120 */
/* ADDRESS: GOLDDE 0x004ebf50 */
void ahm_FindObjektByObName(int value)
{
	value += 3;
	gm_FindObjektPrototypeByName(value);
}
