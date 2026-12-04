#include "Develop/Units/m_alloc/m_alloc_checks.h"

extern char* evt_CurrentScript;
extern char str_SetEmitterMaxTrigger_invalid_handle[40];
void __cdecl evt_LogScriptError(char* g, int h, const char* msg);

#if defined(REBREW_GOLDDE)
#define SET_EMITTER_MAX_TRIGGER_ERROR str_SetEmitterMaxTrigger_invalid_handle
#else
#define SET_EMITTER_MAX_TRIGGER_ERROR "SetEmitterMaxTris"
#endif

/* ADDRESS: GOLDTL 0x00410760 */
int __cdecl SetEmitterMaxTrigger(char** a, int* c)
{
	char* e;

	e = *a;
	if (!m_is_tracked(e)) {
		evt_LogScriptError(evt_CurrentScript, *(int*) (evt_CurrentScript + 0x118), SET_EMITTER_MAX_TRIGGER_ERROR);
		return 0;
	}
	*(float*) (e + 0xb4) = *c;
	return 0;
}
