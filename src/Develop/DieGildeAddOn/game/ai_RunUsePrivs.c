#include "Develop/DieGildeAddOn/game/spiel.h"

/* ADDRESS: GOLDDETL 0x0048bc40 */
/* ADDRESS: GOLDDE 0x0049d7d0 */
int ai_RunUsePrivs(int actor, int request, int context)
{
	return ai_DispatchPrivilege((unsigned short*) actor, (char*) request, (char*) context) ? 0x2d : 0;
}
