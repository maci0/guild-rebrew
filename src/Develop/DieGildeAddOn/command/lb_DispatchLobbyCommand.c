#include "Develop/Units/d3/d3_object.h"

/* ADDRESS: GOLDDE 0x004bb160 */
int __cdecl lb_DispatchLobbyCommand(char* rec, char* out)
{
	return d3_ApplyLobbySceneUpdate(rec, out);
}
