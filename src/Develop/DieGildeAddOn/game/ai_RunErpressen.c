#include "Develop/DieGildeAddOn/game/spiel.h"

/* ADDRESS: GOLDTL 0x0049d160 */
/* ADDRESS: GOLDDE 0x0048bba0 */
int __cdecl ai_RunErpressen(int a1, int a2, int a3)
{
	return ai_DispatchPrivilege(a1, a2, a3) ? 0x2c : 0;
}
