#include "Develop/Units/d3/g_9baa20.h"

extern Rec9baa20 lb_LobbyPlayerIdTable;

/* ADDRESS: GOLDTL 0x004ce180 */
/* ADDRESS: GOLDDE 0x004bb930 */
Rec9baa20* __cdecl lb_GetPlayerList(void)
{
	return &lb_LobbyPlayerIdTable;
}
