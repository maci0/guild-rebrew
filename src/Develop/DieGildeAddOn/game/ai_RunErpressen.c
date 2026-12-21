#include "Develop/DieGildeAddOn/game/spiel.h"

/* ADDRESS: GOLD 0x0049d720 */
/* ADDRESS: GOLDTL 0x0049d160 */
/* ADDRESS: GOLDDETL 0x0048bba0 */
/* ADDRESS: GOLDDE 0x0049d730 */
int ai_RunErpressen(int actor, int request, int context)
{
	return ai_DispatchPrivilege((unsigned short*) actor, (char*) request, (char*) context) ? 0x2c : 0;
}
