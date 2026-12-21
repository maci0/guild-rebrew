#include "Develop/DieGildeAddOn/game/client_script_runtime.h"
#include "Develop/Units/m_alloc/m_alloc_checks.h"

/* ADDRESS: GOLD 0x0040f2c0 */
/* ADDRESS: GOLDDE 0x0040f2c0 */
int SetEmitterSize(char** objectRef, int* firstValue, int* secondValue, int* thirdValue)
{
	char* p;
	char* script;

	p = *objectRef;
	if (m_is_tracked(p) == 0) {
		script = evt_CurrentScript;
		evt_LogScriptError(script, *(int*) (script + 0x118), "SetEmitterSize: invalid handle...");
		return 0;
	}
	*(float*) (p + 0x60) = *firstValue;
	*(float*) (p + 0x64) = *secondValue;
	*(float*) (p + 0x68) = *thirdValue;
	return 0;
}
