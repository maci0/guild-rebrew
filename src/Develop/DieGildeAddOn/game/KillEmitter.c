/* clang-format off */
#include "Develop/DieGildeAddOn/game/client_script_runtime.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/Units/m_alloc/m_alloc_checks.h"
/* clang-format on */

/* ADDRESS: GOLDTL 0x0040ffd0 */
/* ADDRESS: GOLDDETL 0x0040edd0 */
int KillEmitter(int* allocation)
{
	if (m_is_tracked((void*) *allocation) != 0) {
		d3_FreeMeshObject(*allocation);
	}
	else {
		evt_LogScriptError(evt_CurrentScript, *(int*) (evt_CurrentScript + 0x118), "KillEmitter: invalid handle...");
	}
	return 0;
}
