#include "Develop/DieGildeAddOn/game/ch_motion.h"


#include "Develop/Units/m_alloc/m_alloc_checks.h"
void evt_LogScriptError(char* g, int h, const char* msg);

/* ADDRESS: GOLDTL 0x004101d0 */
/* ADDRESS: GOLDDE 0x0040efd0 */
int evt_SetEmitterSize(char** a1, int* a2, int* a3, int* a4)
{
	char* allocation;

	allocation = *a1;
	if (m_is_tracked(allocation) == 0) {
		evt_LogScriptError(evt_CurrentScript, *(int*) (evt_CurrentScript + 0x118), "SetEmitterSize: invalid handle...");
		return 0;
	}
	*(float*) (allocation + 0x68) = *a2;
	*(float*) (allocation + 0x6c) = *a3;
	*(float*) (allocation + 0x70) = *a4;
	return 0;
}
