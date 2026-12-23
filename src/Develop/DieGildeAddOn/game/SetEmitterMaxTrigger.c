#include "Develop/DieGildeAddOn/game/client_script_runtime.h"
#include "Develop/Units/m_alloc/m_alloc_checks.h"

extern char str_SetEmitterMaxTrigger_invalid_handle[40];
#ifdef REBREW_GOLD
#define EMITTER_MAX_TRIGGER 0xac
#else
#define EMITTER_MAX_TRIGGER 0xb4
#endif

/* ADDRESS: GOLDTL 0x00410760 */
/* ADDRESS: GOLD 0x0040f850 */
/* ADDRESS: GOLDDE 0x0040f850 */
int SetEmitterMaxTrigger(char** a, int* c)
{
	char* e;

	e = *a;
	if (!m_is_tracked(e)) {
		evt_LogScriptError(
			evt_CurrentScript,
			*(int*) (evt_CurrentScript + 0x118),
			str_SetEmitterMaxTrigger_invalid_handle
		);
		return 0;
	}
	*(float*) (e + EMITTER_MAX_TRIGGER) = *c;
	return 0;
}
