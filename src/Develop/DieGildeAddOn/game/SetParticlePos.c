#include "Develop/DieGildeAddOn/game/client_script_runtime.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/Units/m_alloc/m_alloc_checks.h"

/* ADDRESS: GOLD 0x0040f8f0 */
/* ADDRESS: GOLDTL 0x00410800 */
/* ADDRESS: GOLDDETL 0x0040f600 */
/* ADDRESS: GOLDDE 0x0040f8f0 */
int SetParticlePos(char** a, int* x, int* y, int* z)
{
	float v[4];
	char* e;

	e = *a;
	if (!m_is_tracked(e)) {
		evt_LogScriptError(evt_CurrentScript, *(int*) (evt_CurrentScript + 0x118), "SetParticlePos: invalid handle...");
		return 0;
	}
	v[0] = *x;
	v[1] = *y;
	v[2] = *z;
	d3_SetEffectPosition(e, v);
	return 0;
}
