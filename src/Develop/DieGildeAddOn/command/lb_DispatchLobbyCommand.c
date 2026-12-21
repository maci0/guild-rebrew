#include "Develop/Units/d3/d3_object.h"

/* ADDRESS: GOLDTL 0x004cd980 */
/* ADDRESS: GOLD 0x004cce00 */
/* ADDRESS: GOLDDETL 0x004bb160 */
/* ADDRESS: GOLDDE 0x004cce00 */
int lb_DispatchLobbyCommand(char* rec, char* out)
{
	return d3_ApplyLobbySceneUpdate(rec, out);
}
