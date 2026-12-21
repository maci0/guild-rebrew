#include "Develop/DieGildeAddOn/game/spiel.h"

/* ADDRESS: GOLD 0x0049cda0 */
/* ADDRESS: GOLDTL 0x0049c7e0 */
/* ADDRESS: GOLDDETL 0x0048b220 */
/* ADDRESS: GOLDDE 0x0049cdb0 */
int ai_RunUseAmt(int entity, int command, int parameters)
{
	return ai_ExecuteAmtAction((char*) entity, (char*) command, (char*) parameters) ? 0x27 : 0;
}
