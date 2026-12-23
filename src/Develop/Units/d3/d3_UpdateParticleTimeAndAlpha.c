#include "Develop/DieGildeAddOn/game/client_script_runtime.h"
#include "Develop/Units/m_alloc/m_alloc_checks.h"

/* ADDRESS: GOLD 0x0040f4f0 */
/* ADDRESS: GOLDDE 0x0040f4f0 */
int d3_UpdateParticleTimeAndAlpha(char** a, int* x, int* y, int* z, int* w)
{
	char* e;

	e = *a;
	if (!m_is_tracked(e)) {
		evt_LogScriptError(
			evt_CurrentScript,
			*(int*) (evt_CurrentScript + 0x118),
			"SetEmitterTimeAndAlpha: invalid handle..."
		);
		return 0;
	}
	*(int*) (e + 0xbc) = *x;
	*(int*) (e + 0xc0) = *y;
	*(int*) (e + 0xc4) = *z;
	*(float*) (e + 0xb8) = *w;
	return 0;
}
