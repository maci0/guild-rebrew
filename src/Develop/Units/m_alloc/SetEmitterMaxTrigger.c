#include "Develop/Units/m_alloc/m_alloc_checks.h"

extern char* evt_CurrentScript;
void __cdecl evt_LogScriptError(char* g, int h, const char* msg);

#if defined(REBREW_GOLDDE)
#define evt_CurrentScript (*(char**)0x006611b8)
#define SET_EMITTER_MAX_TRIGGER_ERROR ((const char*)0x00621c40)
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
	*(float*) (e + 0xb4) = (float) *c;
	return 0;
}
