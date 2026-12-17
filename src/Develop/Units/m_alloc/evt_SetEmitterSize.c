#include "Develop/DieGildeAddOn/game/ch_motion.h"
#include "Develop/DieGildeAddOn/game/client_script_runtime.h"
#include "Develop/Units/m_alloc/m_alloc_checks.h"

/* ADDRESS: GOLDTL 0x004101d0 */
/* ADDRESS: GOLDDETL 0x0040efd0 */
int evt_SetEmitterSize(char** objectRef, int* firstValue, int* secondValue, int* thirdValue)
{
	char* allocation;

	allocation = *objectRef;
	if (m_is_tracked(allocation) == 0) {
		evt_LogScriptError(evt_CurrentScript, *(int*) (evt_CurrentScript + 0x118), "SetEmitterSize: invalid handle...");
		return 0;
	}
	*(float*) (allocation + 0x68) = *firstValue;
	*(float*) (allocation + 0x6c) = *secondValue;
	*(float*) (allocation + 0x70) = *thirdValue;
	return 0;
}
