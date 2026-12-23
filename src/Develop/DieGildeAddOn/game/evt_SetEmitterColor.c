#include "Develop/DieGildeAddOn/game/client_script_runtime.h"
#include "Develop/Units/m_alloc/m_alloc_checks.h"

/* ADDRESS: GOLDDE 0x0040f560 */
int evt_SetEmitterColor(char** a, char* r, char* g, char* b, char* al)
{
	char* e;

	e = *a;
	if (!m_is_tracked(e)) {
		evt_LogScriptError(
			evt_CurrentScript,
			*(int*) (evt_CurrentScript + 0x118),
			"SetEmitterColor: invalid handle..."
		);
		return 0;
	}
	e[0xca] = *r;
	e[0xc9] = *g;
	e[0xc8] = *b;
	e[0xcb] = *al;
	return 0;
}
