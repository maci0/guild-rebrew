#include "Develop/DieGildeAddOn/game/ch_motion.h"
extern char str_TriggerEmitter_invalid_handle[];


#include "Develop/DieGildeAddOn/game/client_script_runtime.h"
#include "Develop/Units/m_alloc/m_alloc_checks.h"

/* ADDRESS: GOLD 0x0040f8a0 */
int d3_TriggerEmitter(char** objectRef)
{
	char* p;

	p = *objectRef;
	if (m_is_tracked(p) == 0) {
		evt_LogScriptError(evt_CurrentScript, *(int*) (evt_CurrentScript + 0x118), str_TriggerEmitter_invalid_handle);
		return 0;
	}
	p[0xcd] |= 2;
	return 0;
}
